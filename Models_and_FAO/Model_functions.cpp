#include <cstdio>
#include <iostream>
#include <queue>
#include <sstream>
#include <algorithm>
#include <list>
#include <set>
#include "limits.h"
#include <random>
#include "assert.h"
#include <fstream>
#include <vector>
#include <string>

// A very small number (rounding errors: RC_EPS is considered as 0)
#define EPS 1.0e-6  

//Include my header files for objects
#include "Exams.h"
#include "Invigilators.h"
#include "TimeSlots.h"
#include "Data.h"
#include "Data.h"

//Include my header files for function outsourcing
#include "Model_functions.h"

int runModelNico(int ModelNumber, std::vector<invigilator_class> &Invigilators, std::vector<exam_class> &Exams, std::vector<time_slot_class> &TimeSlots, data_class &Data, int RunHeuristicsWithModel, std::string solFile){
	GRBEnv GurobiEnvironment = GRBEnv(); // Create Gurobi environment
	GRBModel Model = GRBModel(GurobiEnvironment); // Create Gurobi model
	setModelName(GurobiEnvironment, Model, ModelNumber);

	// Creating variables
	std::cout << "Assginment vars" << std::endl;
	std::vector<std::vector<std::vector<GRBVar>>> Assignment(Invigilators.size(), std::vector<std::vector<GRBVar>>(Exams.size(), std::vector<GRBVar>(Data.MaxExamRooms)));
	std::cout << "Understaffing vars" << std::endl;
	std::vector<std::vector<GRBVar>> Understaffing(Exams.size(), std::vector<GRBVar>(Data.MaxExamDemand));
	std::cout << "Contacts" << std::endl;
	std::vector<std::vector<GRBVar>> Contacts(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));
	std::cout << "ContactsExam" << std::endl;
	// Very large --> only initialize if needed
	std::vector<std::vector<std::vector<std::vector<GRBVar>>>> ContactsExam;
//	std::cout << Invigilators.size()*Invigilators.size()*Exams.size()*Data.MaxExamRooms*sizeof(GRBVar) << " bytes for this vector..." << std::endl;

	std::cout << "Fairness Over" << std::endl;
	std::vector<std::vector<GRBVar>> FairnessOver(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));
	std::cout << "Fairness Under" << std::endl;
	std::vector<std::vector<GRBVar>> FairnessUnder(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));

	std::cout << "Vectors made" << std::endl;

	//Create empty vector to be passed as a dummy to the functions (normally it should contain all the time slots and exams to be reoptimized)
	std::vector<std::vector<int>> Reoptimize(2);
	for (size_t t = 0; t < TimeSlots.size(); t++)
	{
		Reoptimize[0].push_back(t);
	}
	for (size_t e = 0; e < Exams.size(); e++)
	{
		Reoptimize[1].push_back(e);
	}
	//Similarly: create empty vector to be passed with the incumbent solution 
	std::vector<std::vector<std::vector<int>>> IncumbentSolution(Invigilators.size(), std::vector<std::vector<int>>(Exams.size(), std::vector<int>(Data.MaxExamRooms, 0)));


	// Adding variables
	std::cout << "Starting with vars" << std::endl;
	addAssignmentVariables(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
	addUnderstaffingVariables(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Understaffing, Reoptimize, IncumbentSolution);
	if (ModelNumber == CONTACTMINIMIZATIONMODEL)
	{
		addContactVariablesMinimization(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Contacts, Reoptimize, IncumbentSolution);
	}
	else if (ModelNumber == CONTACTMAXIMIZATIONMODEL)
	{
		ContactsExam = std::vector<std::vector<std::vector<std::vector<GRBVar>>>>(Invigilators.size(), std::vector<std::vector<std::vector<GRBVar>>>(Invigilators.size(), std::vector<std::vector<GRBVar>>(Exams.size(), std::vector<GRBVar>(Data.MaxExamRooms))));
		addContactVariablesMaximization(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Contacts, ContactsExam, Reoptimize, IncumbentSolution);
	}
	else if (ModelNumber == FAIRNESSMODELPREFERENCES || ModelNumber == FAIRNESSMODELLOAD) {
		addFairnessVariables(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
	}

	std::cout << "Adding vars done" << std::endl;

	// Adding constraints
	std::cout << "Adding constraints" << std::endl;
	addInvigilatorTimeConstraints(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
	addExamRoomDemandConstraints(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Understaffing, Reoptimize, IncumbentSolution);
	addExamDemandConstraints(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Understaffing, Reoptimize, IncumbentSolution);
	addInvigilatorWorkloadConstraints(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
	std::cout << "Base cons done" << std::endl;

	if (ModelNumber == CONTACTMINIMIZATIONMODEL) {
		addInvigilatorContactConstraintsMinimization(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Contacts, Reoptimize, IncumbentSolution);
	}
	if (ModelNumber == CONTACTMAXIMIZATIONMODEL) {
		addInvigilatorContactConstraintsMaximization(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Contacts, ContactsExam, Reoptimize, IncumbentSolution);
	}
	if (ModelNumber == FAIRNESSMODELLOAD) {
		addInvigilatorLoadFairnessConstraints(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
	}
	if (ModelNumber == FAIRNESSMODELPREFERENCES) {
		addInvigilatorPreferenceFairnessConstraints(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
	}
	std::cout << "Adding constraints done" << std::endl;

	// Set Objective
	setObjective(GurobiEnvironment, Model, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Understaffing, Contacts, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
	double time = 7200.00;
	setGurobiParameters(GurobiEnvironment, Model, ModelNumber, time);


	Model.optimize();
	try {
		int status = Model.get(GRB_IntAttr_Status);  // Try to get the model's status

		if (status == 17) {  // Out of memory status
			std::cerr << "Model ran out of memory.\n";
			// Perform any cleanup or fallback actions here
			return 1;  // Non-zero return indicates an error
		}
		else if (status == 3) {  // Infeasible model (status 3)
			// Model is infeasible
			writeInfeasibilityFile(GurobiEnvironment, Model, ModelNumber);
		}
		else if (status == 9) {
			std::cerr << "Time limit was reached. \n";

			std::cout << "Objective: " << Model.get(GRB_DoubleAttr_ObjVal) << std::endl;
			std::cout << "Time: " << Model.get(GRB_DoubleAttr_Runtime) << std::endl;

		}
		else if (status == 2) {  // Feasible or optimal model (status 2)
			// Model is feasible
			writeResults(GurobiEnvironment, Model, ModelNumber, Exams, Invigilators, Assignment, solFile);

			for (size_t e = 0; e < Exams.size(); e++) {
				for (size_t u = 0; u < Exams[e].Demand; u++) {
					if (Understaffing[e][u].get(GRB_DoubleAttr_X) > .9) {
						std::cout << "Understaffing exam " << e + 1 << " by " << u + 1 << " units\n";
					}
				}
			}
			// Show meetings
			if (ModelNumber == 2 || ModelNumber == 3) {
				for (size_t i = 0; i < Invigilators.size(); i++) {
					for (size_t j = i + 1; j < Invigilators.size(); j++) {
						if (Data.PossibleContact[i][j]) {
							if (Contacts[i][j].get(GRB_DoubleAttr_X) > .9) {
								std::cout << "Invigilator " << i + 1 << " and " << j + 1 << " meet\n";
								for (size_t e : Invigilators[i].SupervisibleExams) {
									for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
										if (std::count(Invigilators[j].SupervisibleExams.begin(), Invigilators[j].SupervisibleExams.end(), e)) {
											if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > .9 && Assignment[j][e][r].get(GRB_DoubleAttr_X) > .9) {
												std::cout << "During exam " << e + 1 << " in room " << r + 1 << "\n";
											}
										}
									}
								}
							}
						}
					}
				}
			}
			// Save incumbent solution
			for (size_t i = 0; i < Invigilators.size(); i++) {
				for (size_t e : Invigilators[i].SupervisibleExams) {
					for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
						if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > 0.9) {
							IncumbentSolution[i][e][r] = 1;
						}
						else {
							IncumbentSolution[i][e][r] = 0;
						}
					}
				}
			}

			std::cout << "Objective: " << Model.get(GRB_DoubleAttr_ObjVal) << std::endl;
			std::cout << "Time: " << Model.get(GRB_DoubleAttr_Runtime) << std::endl;
		}
		else {
			std::cerr << "Unhandled model status: " << status << ". Check the documentation for details.\n";
		}
	} catch (GRBException& e) {
		// If accessing the status fails (optimization was interrupted or any other issue)
		std::cerr << "Optimization was interrupted. Error: " << e.getMessage() << std::endl;
		writeResults(GurobiEnvironment, Model, ModelNumber, Exams, Invigilators, Assignment, solFile);
	}

	if(RunHeuristicsWithModel != 0){
		ModelNumber = RunHeuristicsWithModel;
		double ElapsedTime = Model.get(GRB_DoubleAttr_Runtime);
		FixAndOptimizeHeuristic(GurobiEnvironment, ModelNumber, ElapsedTime, Invigilators, Exams, TimeSlots, Data, IncumbentSolution);
	}


	//// Write results of first model
	//try {
	//	int status = Model.get(GRB_IntAttr_Status);  // Try to get the model's status

	//	if (status == 3) {  // Infeasible model (status 3)
	//		// Model is infeasible
	//		writeInfeasibilityFile(GurobiEnvironment, Model, ModelNumber);
	//	}
	//	else {
	//		// Model is feasible
	//		writeResults(GurobiEnvironment, Model, ModelNumber, Exams, Invigilators, Assignment);

	//		for (size_t e = 0; e < Exams.size(); e++) {
	//			for (size_t u = 0; u < Exams[e].Demand; u++) {
	//				if (Understaffing[e][u].get(GRB_DoubleAttr_X) > .9) {
	//					std::cout << "Understaffing exam " << e + 1 << " by " << u + 1 << " units\n";
	//				}
	//			}
	//		}
	//		// Show meetings
	//		if (ModelNumber == 2 || ModelNumber == 3) {
	//			for (size_t i = 0; i < Invigilators.size(); i++) {
	//				for (size_t j = i + 1; j < Invigilators.size(); j++) {
	//					if (Data.PossibleContact[i][j]) {
	//						if (Contacts[i][j].get(GRB_DoubleAttr_X) > .9) {
	//							std::cout << "Invigilator " << i + 1 << " and " << j + 1 << " meet\n";
	//							for (size_t e : Invigilators[i].SupervisibleExams) {
	//								for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
	//									if (std::count(Invigilators[j].SupervisibleExams.begin(), Invigilators[j].SupervisibleExams.end(), e)) {
	//										if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > .9 && Assignment[j][e][r].get(GRB_DoubleAttr_X) > .9) {
	//											std::cout << "During exam " << e + 1 << " in room " << r + 1 << "\n";
	//										}
	//									}
	//								}
	//							}
	//						}
	//					}
	//				}
	//			}
	//		}
	//		// Save incumbent solution
	//		for (size_t i = 0; i < Invigilators.size(); i++) {
	//			for (size_t e : Invigilators[i].SupervisibleExams) {
	//				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
	//					if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > 0.9) {
	//						IncumbentSolution[i][e][r] = 1;
	//					}
	//					else {
	//						IncumbentSolution[i][e][r] = 0;
	//					}
	//				}
	//			}
	//		}
	//	}

	//}
	//catch (GRBException& e) {
	//	// If accessing the status fails (optimization was interrupted or any other issue)
	//	std::cout << "Optimization was interrupted. Error: " << e.getMessage() << std::endl;
	//	writeResults(GurobiEnvironment, Model, ModelNumber, Exams, Invigilators, Assignment);
	//}

	// std::cout << "Removing all constraints...\n";
	// int numConstraints = Model.get(GRB_IntAttr_NumConstrs); // Get the number of constraints
	// GRBConstr* constraints = Model.getConstrs();            // Retrieve the constraints
	// for (int i = 0; i < numConstraints; i++) {
	//     Model.remove(constraints[i]);
	// }
	// Model.update(); // Apply changes

	// std::cout << "Removing all variables...\n";
	// int numVariables = Model.get(GRB_IntAttr_NumVars); // Get the number of variables
	// GRBVar* variables = Model.getVars();               // Retrieve the variables
	// for (int i = 0; i < numVariables; i++) {
	//     Model.remove(variables[i]);
	// }
	// Model.update(); // Apply changes



//	if (Model.get(GRB_IntAttr_Status) == 3)
//	{
//		//Model is infeasible
//		writeInfeasibilityFile(GurobiEnvironment, Model, ModelNumber);
//	}
//	else
//	{
//		//Model is feasible
//		writeResults(GurobiEnvironment, Model, ModelNumber, Exams, Invigilators, Assignment);
//
//		for (size_t e = 0; e < Exams.size(); e++)
//		{
//			for (size_t u = 0; u < Exams[e].Demand; u++)
//			{
//				if (Understaffing[e][u].get(GRB_DoubleAttr_X) > .9)
//				{
//					std::cout << "Understaffing exam " << e + 1 << " by " << u + 1 << " units\n";
//				}
//			}
//		}
//		//Show meetings
//		if (ModelNumber == 2 || ModelNumber == 3)
//		{
//			for (size_t i = 0; i < Invigilators.size(); i++)
//			{
//				for (size_t j = i + 1; j < Invigilators.size(); j++)
//				{
//					if (Data.PossibleContact[i][j])
//					{
//						if (Contacts[i][j].get(GRB_DoubleAttr_X) > .9)
//						{
//							std::cout << "Invigilator " << i + 1 << " and " << j + 1 << " meet\n";
//							for (size_t e : Invigilators[i].SupervisibleExams)
//							{
//								for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
//								{
//									if (std::count(Invigilators[j].SupervisibleExams.begin(), Invigilators[j].SupervisibleExams.end(), e))
//									{
//										if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > .9 && Assignment[j][e][r].get(GRB_DoubleAttr_X) > .9)
//										{
//											std::cout << "During exam " << e + 1 << " in room " << r + 1 << "\n";
//										}
//									}
//								}
//							}
//						}
//					}
//				}
//			}
//		}
//		//Save incumbent solution
//		for (size_t i = 0; i < Invigilators.size(); i++)
//		{
//			for (size_t e : Invigilators[i].SupervisibleExams)
//			{
//				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
//				{
//					if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > 0.9)
//					{
//						IncumbentSolution[i][e][r] = 1;
//					}
//					else
//					{
//						IncumbentSolution[i][e][r] = 0;
//					}
//				}
//			}
//
//		}
//	}
//
//	//std::cout << "Removing all constraints...\n";
//	//int numConstraints = Model.get(GRB_IntAttr_NumConstrs); // Get the number of constraints
//	//GRBConstr* constraints = Model.getConstrs();            // Retrieve the constraints
//	//for (int i = 0; i < numConstraints; i++) {
//	//	Model.remove(constraints[i]);
//	//}
//	//Model.update(); // Apply changes
//
//	//std::cout << "Removing all variables...\n";
//	//int numVariables = Model.get(GRB_IntAttr_NumVars); // Get the number of variables
//	//GRBVar* variables = Model.getVars();               // Retrieve the variables
//	//for (int i = 0; i < numVariables; i++) {
//	//	Model.remove(variables[i]);
//	//}
//	//Model.update(); // Apply changes
//
//
//	if (RunHeuristicsWithModel)
//	{
//		ModelNumber = RunHeuristicsWithModel;
//		double ElapsedTime = Model.get(GRB_DoubleAttr_Runtime);
//		FixAndOptimizeHeuristic(GurobiEnvironment, ModelNumber, ElapsedTime, Invigilators, Exams, TimeSlots, Data, IncumbentSolution);
//	}
//	return 0;
//}
	return 0;

}



// Model naming
void setModelName(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber)
{
	switch (ModelNumber)
	{
	case 1:
		Model.set(GRB_StringAttr_ModelName, "Preference based exam invigilator assignment"); // name model
		break;
	case 2:
		Model.set(GRB_StringAttr_ModelName, "Contact reducing invigilator assignment"); // name model
		break;
	case 3:
		Model.set(GRB_StringAttr_ModelName, "Contact maximization invigilator assignment"); // name model
		break;
	case 4:
		Model.set(GRB_StringAttr_ModelName, "Number supervision fairness oriented exam invigilator assignment"); // name model
		break;
	case 5:
		Model.set(GRB_StringAttr_ModelName, "Preference fairness oriented exam invigilator assignment"); // name model
		break;
	default:
		std::cout << "No valid model number has been selected to define Model name. Please check the parameter ModelNumber" << std::endl;
		break;
	}
	return;
}

//Adding variables

// Adding variables
void addAssignmentVariables(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		for (size_t e : Invigilators[i].SupervisibleExams)
		{
			for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
			{
				std::stringstream vname;
				vname << "Assigning_invigilator_" << i + 1 << "_to_exam_" << e + 1 << "_and_room_" << r + 1 << std::endl;
				bool relaxedtime = true;
				for (int t = 0; t < Exams[e].TimeSlots.size(); t++)
				{
					if (!std::count(Reoptimize[0].begin(), Reoptimize[0].end(), Exams[e].TimeSlots[t]))
					{
						relaxedtime = false;
					}
				}

				if (relaxedtime || std::count(Reoptimize[1].begin(), Reoptimize[1].end(), e) > 0)
				{
					//std::cout << "relaxing time slot " << iteration + 1 << "and exam " << e + 1 << "\n";
					Assignment[i][e][r] = Model.addVar(0, 1, 0, GRB_BINARY, vname.str());
					if (IncumbentSolution[i][e][r] > 0.89)
					{
						//std::cout << "Setting starting solution for invigilator " << i + 1 << " exam " << e + 1 << " which is in time slot " << ExamTimeSlot[e] << " and room " << r + 1 << std::endl;
						Assignment[i][e][r].set(GRB_DoubleAttr_Start, 1);
						//std::cout << "Assigning_invigilator_" << i + 1 << "_to_exam_" << e + 1 << "_and_room_" << r + 1 << std::endl;
					}
					else
					{
						// Just leave the var open --> If incumbent is completely empty, no start is provided
						//Assignment[i][e][r].set(GRB_DoubleAttr_Start, 0);
						//std::cout << "Assigning_invigilator_" << i + 1 << "_to_exam_" << e + 1 << "_and_room_" << r + 1 << std::endl;
					}
				}
				else
				{
					if (IncumbentSolution[i][e][r] > 0.9)
					{
						Assignment[i][e][r] = Model.addVar(1, 1, 0, GRB_BINARY, vname.str());
						//std::cout << "Assigning_invigilator_" << i + 1 << "_to_exam_" << e + 1 << "_and_room_" << r + 1 << std::endl;
					}
					else
					{
						// Just leave the var open --> If incumbent is completely empty, no start is provided
						Assignment[i][e][r] = Model.addVar(0, 0, 0, GRB_BINARY, vname.str());
						//std::cout << "Assigning_invigilator_" << i + 1 << "_to_exam_" << e + 1 << "_and_room_" << r + 1 << std::endl;
					}
				}
			}
		}
	}
	return;
}

void addUnderstaffingVariables(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<GRBVar>>& Understaffing, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t e = 0; e < Exams.size(); e++)
	{
		// TODO TODO TODO
		// David
		// Do we not have to add a constraint that at most one uVar can be positive?
		//GRBLinExpr uVars = 0;
		for (size_t u = 0; u < Exams[e].Demand; u++)
		{
			std::stringstream vname;
			vname << "Exam_" << e + 1 << "_is_understaffed_by_at_least_" << u + 1 << "_invigilator" << std::endl;
			Understaffing[e][u] = Model.addVar(0, 1, 0, GRB_BINARY, vname.str());

			//uVars += Understaffing[e][u];
		}

		// TODO TODO TODO 
		// David
		//Model.addConstr(uVars <= 1);
	}

	return;
}

void addContactVariablesMinimization(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<GRBVar>>& Contacts, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		for (size_t j = i + 1; j < Invigilators.size(); j++)
		{
			if (Data.PossibleContact[i][j])
			{
				std::stringstream vname;
				vname << "Invigilator_" << i + 1 << "_and_invigilator_" << j + 1 << "_will_meet" << std::endl;
				Contacts[i][j] = Model.addVar(0, 1, 0, GRB_BINARY, vname.str());
			}
		}
	}
	return;
}

void addContactVariablesMaximization(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<GRBVar>>& Contacts, std::vector<std::vector<std::vector<std::vector<GRBVar>>>>& ContactsExam, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		for (size_t j = i + 1; j < Invigilators.size(); j++)
		{
			if (Data.PossibleContact[i][j])
			{
				std::stringstream vname;
				vname << "Invigilator_" << i + 1 << "_and_invigilator_" << j + 1 << "_will_meet" << std::endl;
				Contacts[i][j] = Model.addVar(0, 1, 0, GRB_BINARY, vname.str());

				for (size_t e = 0; e < Exams.size(); e++)
				{
					if (std::count(Exams[e].PossibleInvigilators.begin(), Exams[e].PossibleInvigilators.end(), i) && std::count(Exams[e].PossibleInvigilators.begin(), Exams[e].PossibleInvigilators.end(), j))
					{
						for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
						{
							std::stringstream vnameexam;
							vnameexam << "Invigilator_" << i + 1 << "_and_invigilator_" << j + 1 << "_will_meet_during_exam_" << e + 1 << "_in_room_" << r + 1 << std::endl;
							ContactsExam[i][j][e][r] = Model.addVar(0, 1, 0, GRB_BINARY, vnameexam.str());
						}
					}
				}
			}
		}
	}
	return;
}


void addFairnessVariables(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<GRBVar>>& FairnessOver, std::vector<std::vector<GRBVar>>& FairnessUnder, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		for (size_t j = i + 1; j < Invigilators.size(); j++)
		{
			std::stringstream vnameover;
			vnameover << "There_is_a_fairness_difference_between_invigilator_" << i + 1 << "_and_invigilator_" << j + 1 << "_in_this_direction" << std::endl;
			FairnessOver[i][j] = Model.addVar(0, 1, 0, GRB_BINARY, vnameover.str());

			std::stringstream vnameunder;
			vnameunder << "There_is_a_fairness_difference_between_invigilator_" << i + 1 << "_and_invigilator_" << j + 1 << "_in_the_opposite_direction" << std::endl;
			FairnessUnder[i][j] = Model.addVar(0, 1, 0, GRB_BINARY, vnameunder.str());
		}
	}
	return;
}



//Adding constraints
void addInvigilatorTimeConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t t = 0; t < TimeSlots.size(); t++)
	{
		for (size_t i : TimeSlots[t].InvigilatorsInTimeslot)
		{
			bool possible = false;
			GRBLinExpr ExamsInSameSlot = 0;
			for (size_t e : TimeSlots[t].ExamsInTimeslotSupervisibleByInvigilator[i])
			{
				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
				{
					ExamsInSameSlot += Assignment[i][e][r];
					possible = true;
				}
			}
			std::stringstream cname;
			cname << "Invigilator_" << i + 1 << "_cannot_supervise_more_than_one_exam_in_time_slot_" << t + 1 << std::endl;
			if (possible)
			{
				Model.addConstr(ExamsInSameSlot <= 1, cname.str());
			}
		}
	}
}

void addExamRoomDemandConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<GRBVar>>& Understaffing, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t e = 0; e < Exams.size(); e++)
	{
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
		{
			GRBLinExpr ExamRoomAssignment = 0;
			for (size_t i : Exams[e].PossibleInvigilators)
			{
				ExamRoomAssignment += Assignment[i][e][r];
			}
			for (size_t u = 0; u < Exams[e].Demand; u++)
			{
				// TODO TODO TODO TODO
				//ExamAssignment += Understaffing[e][u];
				// David: We should multiply with u+1??-->>no, multiple variables are use to fill the slack
				ExamRoomAssignment += Understaffing[e][u];
			}
			std::stringstream cname;
			cname << "Assigning_no_more_than_" << Exams[e].DemandRooms[r] << "_invigilators_to_exam_" << e + 1 << "_and_room_" << r + 1 << std::endl;
			Model.addConstr(ExamRoomAssignment == Exams[e].DemandRooms[r], cname.str());
		}
	}
}
void addExamDemandConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<GRBVar>>& Understaffing, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t e = 0; e < Exams.size(); e++)
	{
		GRBLinExpr ExamAssignment = 0;
		//Considering actual assignment
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
		{
			for (size_t i : Exams[e].PossibleInvigilators)
			{
				ExamAssignment += Assignment[i][e][r];
			}
		}
		//Considering understaffing
		for (size_t u = 0; u < Exams[e].Demand; u++)
		{
			// TODO TODO TODO TODO
			//ExamAssignment += Understaffing[e][u];
			// David: We should multiply with u+1??-->>no, multiple variables are use to fill the slack
			ExamAssignment += Understaffing[e][u];
		}
		std::stringstream cname;
		cname << "Staffing_" << Exams[e].Demand << "_invigilators_to_exam_" << e + 1 << std::endl;
		Model.addConstr(ExamAssignment == Exams[e].Demand, cname.str());
	}
}
void addInvigilatorWorkloadConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		GRBLinExpr InvigilatorWorkload = 0;
		for (size_t e : Invigilators[i].SupervisibleExams)
		{
			for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
			{
				InvigilatorWorkload += Assignment[i][e][r];
			}
		}
		std::stringstream cnameLB;
		cnameLB << "Staffing_invigilators_" << i + 1 << "_not_less_than_" << Invigilators[i].MinimumWorkload << "_times" << std::endl;
		Model.addConstr(InvigilatorWorkload >= Invigilators[i].MinimumWorkload, cnameLB.str());
		std::stringstream cnameUB;
		cnameUB << "Staffing_invigilators_" << i + 1 << "_not_more_than_" << Invigilators[i].MaximumWorkload << "_times" << std::endl;
		Model.addConstr(InvigilatorWorkload <= Invigilators[i].MaximumWorkload, cnameUB.str());
	}
}
void addInvigilatorContactConstraintsMinimization(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<GRBVar>>& Contacts, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	int cntr=0;
	for (size_t e = 0; e < Exams.size(); e++)
	{
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
		{
			for (size_t i : Exams[e].PossibleInvigilators)
			{
				for (size_t j : Exams[e].PossibleInvigilators)
				{
					if (i < j)
					{
						if(++cntr%100000 == 0){
							std::cout << cntr << std::endl;
						}
						std::stringstream cname;
						cname << "Checking_whether_invigilators_" << i + 1 << "_and_" << j + 1 << "_supervise_exam_" << e + 1 << "_together_in_room_" << r + 1 << std::endl;
						Model.addConstr(Assignment[i][e][r] + Assignment[j][e][r] - Contacts[i][j] <= 1, cname.str());
					}
				}
			}
		}
	}
	std::cout << "Added " << cntr << " constraints" << std::endl;
}
void addInvigilatorContactConstraintsMaximization(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<GRBVar>>& Contacts, std::vector<std::vector<std::vector<std::vector<GRBVar>>>>& ContactsExam, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	std::cout << "Adding contact maximization constraints\n";
	for (size_t e = 0; e < Exams.size(); e++)
	{
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
		{
			for (size_t i : Exams[e].PossibleInvigilators)
			{
				for (size_t j : Exams[e].PossibleInvigilators)
				{
					if (i < j)
					{
						std::stringstream cname;
						cname << "Checking_whether_invigilators_" << i + 1 << "_and_" << j + 1 << "_supervise_exam_" << e + 1 << "_together_in_room_" << r + 1 << std::endl;
						Model.addConstr(Assignment[i][e][r] + Assignment[j][e][r] >= 2 * ContactsExam[i][j][e][r], cname.str());
					}
				}
			}
		}
	}

	//Save incumbent solution
	std::cout << "Saving incumbent" << std::endl;
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		//Save incumbent solution
		for (size_t j = i + 1; j < Invigilators.size(); j++)
		{
			if (Data.PossibleContact[i][j])
			{
				GRBLinExpr Sum = 0;
				for (size_t e : Invigilators[i].SupervisibleExams)
				{

					if (std::count(Invigilators[j].SupervisibleExams.begin(), Invigilators[j].SupervisibleExams.end(), e))
					{
						for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
						{
							Sum += ContactsExam[i][j][e][r];
						}
					}
				}
				std::stringstream cname;
				cname << "Checking_whether_invigilators_" << i + 1 << "_and_" << j + 1 << "_supervise_exams_together" << std::endl;
				Model.addConstr(Sum >= Contacts[i][j], cname.str());
			}
		}
	}
}
void addInvigilatorLoadFairnessConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<GRBVar>>& FairnessOver, std::vector<std::vector<GRBVar>>& FairnessUnder, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		GRBLinExpr LoadInvigilator1 = 0;
		for (size_t e : Invigilators[i].SupervisibleExams)
		{
			for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
			{
				LoadInvigilator1 += Assignment[i][e][r];
			}
		}

		for (size_t j = i + 1; j < Invigilators.size(); j++)
		{
			GRBLinExpr LoadInvigilator2 = 0;
			for (size_t e : Invigilators[j].SupervisibleExams)
			{
				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
				{
					LoadInvigilator2 += Assignment[j][e][r];
				}
			}
			std::stringstream cname;
			cname << "Comparing_loads_of_invigilator_" << i + 1 << "_and_invigilator_" << j + 1 << std::endl;
			Model.addConstr(LoadInvigilator1 - LoadInvigilator2 - FairnessOver[i][j] + FairnessUnder[i][j] == 0, cname.str());
		}
	}
}


void addInvigilatorPreferenceFairnessConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<GRBVar>>& FairnessOver, std::vector<std::vector<GRBVar>>& FairnessUnder, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		GRBLinExpr LoadInvigilator1 = 0;
		for (size_t e : Invigilators[i].SupervisibleExams)
		{
			for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
			{
				LoadInvigilator1 += Assignment[i][e][r] * Invigilators[i].AvailabilitiesExam[e];
			}
		}

		for (size_t j = i + 1; j < Invigilators.size(); j++)
		{
			GRBLinExpr LoadInvigilator2 = 0;
			for (size_t e : Invigilators[j].SupervisibleExams)
			{
				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
				{
					LoadInvigilator2 += Assignment[j][e][r] * Invigilators[j].AvailabilitiesExam[e];
				}
			}
			std::stringstream cname;
			cname << "Comparing_loads_of_invigilator_" << i + 1 << "_and_invigilator_" << j + 1 << std::endl;
			Model.addConstr(LoadInvigilator1 - LoadInvigilator2 - FairnessOver[i][j] + FairnessUnder[i][j] == 0, cname.str());
		}
	}
}

//Adding objective
void setObjective(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<GRBVar>>>& Assignment, std::vector<std::vector<GRBVar>>& Understaffing, std::vector<std::vector<GRBVar>>& Contacts, std::vector<std::vector<GRBVar>>& FairnessOver, std::vector<std::vector<GRBVar>>& FairnessUnder, std::vector<std::vector<int>>& Reoptimize, std::vector<std::vector<std::vector<int>>>& IncumbentSolution)
{
	GRBLinExpr ObjectiveFunction = 0.00;
	switch (ModelNumber)
	{
	case 1:
		for (size_t i = 0; i < Invigilators.size(); i++)
		{
			for (size_t e : Invigilators[i].SupervisibleExams)
			{
				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
				{
					ObjectiveFunction += Assignment[i][e][r] * Invigilators[i].AvailabilitiesExam[e];
				}
			}
		}
		for (size_t e = 0; e < Exams.size(); e++)
		{
			for (size_t u = 0; u < Exams[e].Demand; u++)
			{
				ObjectiveFunction += Understaffing[e][u] * Data.UnderstaffingCost[e][u];
			}
		}
		Model.setObjective(ObjectiveFunction, GRB_MINIMIZE);
		std::cout << "Added objective for model 1\n";
		break;
	case 2:
		for (size_t i = 0; i < Invigilators.size(); i++)
		{
			for (size_t j = i + 1; j < Invigilators.size(); j++)
			{
				ObjectiveFunction += Contacts[i][j];
			}
		}

		for (size_t e = 0; e < Exams.size(); e++)
		{
			for (size_t u = 0; u < Exams[e].Demand; u++)
			{
				ObjectiveFunction += Understaffing[e][u] * Data.UnderstaffingCost[e][u];
			}
		}
		std::cout << "Added objective for model 2\n";
		Model.setObjective(ObjectiveFunction, GRB_MINIMIZE);
		break;
	case 3:
		for (size_t i = 0; i < Invigilators.size(); i++)
		{
			for (size_t j = i + 1; j < Invigilators.size(); j++)
			{
				ObjectiveFunction += Contacts[i][j];
			}
		}

		for (size_t e = 0; e < Exams.size(); e++)
		{
			for (size_t u = 0; u < Exams[e].Demand; u++)
			{
				ObjectiveFunction -= Understaffing[e][u] * Data.UnderstaffingCost[e][u];
			}
		}
		Model.setObjective(ObjectiveFunction, GRB_MAXIMIZE);
		std::cout << "Added objective for model 3\n";
		break;
	case 4:
		for (size_t i = 0; i < Invigilators.size(); i++)
		{
			for (size_t j = i + 1; j < Invigilators.size(); j++)
			{
				ObjectiveFunction += FairnessOver[i][j] + FairnessUnder[i][j];
			}
		}

		for (size_t e = 0; e < Exams.size(); e++)
		{
			for (size_t u = 0; u < Exams[e].Demand; u++)
			{
				ObjectiveFunction += Understaffing[e][u] * Data.UnderstaffingCost[e][u];
			}
		}
		Model.setObjective(ObjectiveFunction, GRB_MINIMIZE);
		std::cout << "Added objective for model 4\n";
		break;
	case 5:
		for (size_t i = 0; i < Invigilators.size(); i++)
		{
			for (size_t j = i + 1; j < Invigilators.size(); j++)
			{
				ObjectiveFunction += FairnessOver[i][j] + FairnessUnder[i][j];
			}
		}

		for (size_t e = 0; e < Exams.size(); e++)
		{
			for (size_t u = 0; u < Exams[e].Demand; u++)
			{
				ObjectiveFunction += Understaffing[e][u] * Data.UnderstaffingCost[e][u];
			}
		}
		Model.setObjective(ObjectiveFunction, GRB_MINIMIZE);
		std::cout << "Added objective for model 5\n";
		break;
	default:
		std::cout << "No valid model number has been selected to define model objective. Please check the parameter ModelNumber" << std::endl;
		break;
	}
	return;
}


