//Include my header files for function outsourcing
#include "Algorithm_functions.h"

//Include external header files
#include "gurobi_c++.h"
#include <algorithm>


void setGurobiParameters(GRBEnv& GurobiEnvironment, GRBModel& Model, int& Model_Number, double& Time)
{
	Model.write("Mathematical_programming_model.lp");
	//Model.set(GRB_DoubleParam_NodeLimit, 1000);  // Explore up to 1000 nodes


	if (OS_Windows == 1)
	{
		Model.set(GRB_IntParam_Threads, 10);
	}
	else
	{
		Model.set(GRB_IntParam_Threads, 6);
	}
	Model.set(GRB_IntParam_MIPFocus, 1);
	Model.set(GRB_DoubleParam_MIPGap, 0);
	Model.set(GRB_DoubleParam_TimeLimit, Time);

	return;
}

//void FixAndOptimizeHeuristic(GRBEnv& GurobiEnvironment, int ModelNumber, double ElapsedTime, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<int>>> IncumbentSolution)
//{
//	int iteration = 0;
//	while (ElapsedTime < 28800)
//	{
//		auto StartingTime = std::chrono::steady_clock::now();
//		GRBModel modelfixed = GRBModel(GurobiEnvironment); //create model
//		modelfixed.set(GRB_StringAttr_ModelName, "Fix_and_optimize_model"); //name model	
//		if (ModelNumber == CONTACTMINIMIZATIONMODEL)
//		{
//			modelfixed.set(GRB_IntAttr_ModelSense, GRB_MINIMIZE); //set objective to minimize the overall idle time
//		}
//		else
//		{
//			modelfixed.set(GRB_IntAttr_ModelSense, GRB_MAXIMIZE); //set objective to minimize the overall idle time
//		}
//
//
//		std::vector<std::vector<int>> Reoptimize = SelectReoptimization(iteration, Exams, TimeSlots, IncumbentSolution);
//		for (int i = 0; i < Reoptimize[0].size(); i++)
//		{
//			std::cout << "Relaxed time slot " << Reoptimize[0][i] << std::endl;
//		}
//		for (int i = 0; i < Reoptimize[1].size(); i++)
//		{
//			std::cout << "Relaxed exam " << Reoptimize[1][i] + 1 << std::endl;
//		}
//
//
//		// Creating variables
//		std::vector<std::vector<std::vector<GRBVar>>> Assignment(Invigilators.size(), std::vector<std::vector<GRBVar>>(Exams.size(), std::vector<GRBVar>(Data.MaxExamRooms)));
//		std::vector<std::vector<GRBVar>> Understaffing(Exams.size(), std::vector<GRBVar>(Data.MaxExamDemand));
//		std::vector<std::vector<GRBVar>> Contacts(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));
//		std::vector<std::vector<std::vector<std::vector<GRBVar>>>> ContactsExam(Invigilators.size(), std::vector<std::vector<std::vector<GRBVar>>>(Invigilators.size(), std::vector<std::vector<GRBVar>>(Exams.size(), std::vector<GRBVar>(Data.MaxExamRooms))));
//		std::vector<std::vector<GRBVar>> FairnessOver(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));
//		std::vector<std::vector<GRBVar>> FairnessUnder(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));
//
//
//		// Adding variables
//		addAssignmentVariables(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
//		addUnderstaffingVariables(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Understaffing, Reoptimize, IncumbentSolution);
//		if (ModelNumber == CONTACTMINIMIZATIONMODEL)
//		{
//			addContactVariablesMinimization(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Contacts, Reoptimize, IncumbentSolution);
//		}
//		else if (ModelNumber == CONTACTMAXIMIZATIONMODEL)
//		{
//			addContactVariablesMaximization(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Contacts, ContactsExam, Reoptimize, IncumbentSolution);
//		}
//		else if (ModelNumber == FAIRNESSMODELPREFERENCES || ModelNumber == FAIRNESSMODELLOAD)
//		{
//			addFairnessVariables(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
//		}
//
//		// Adding constraints
//		addInvigilatorTimeConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
//		addExamRoomDemandConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
//		addExamDemandConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Understaffing, Reoptimize, IncumbentSolution);
//		addInvigilatorWorkloadConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
//		if (ModelNumber == CONTACTMINIMIZATIONMODEL)
//		{
//			addInvigilatorContactConstraintsMinimization(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Contacts, Reoptimize, IncumbentSolution);
//		}
//		else if (ModelNumber == CONTACTMAXIMIZATIONMODEL)
//		{
//			addInvigilatorContactConstraintsMaximization(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Contacts, ContactsExam, Reoptimize, IncumbentSolution);
//		}
//		else if (ModelNumber == FAIRNESSMODELLOAD)
//		{
//			addInvigilatorLoadFairnessConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
//		}
//		else if (ModelNumber == FAIRNESSMODELPREFERENCES)
//		{
//			addInvigilatorPreferenceFairnessConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
//		}
//
//		// Set Objective
//		setObjective(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Understaffing, Contacts, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
//
//		double Time = 30.00;// std::max(0.00, 3600.00 - ElapsedTime);
//		setGurobiParameters(GurobiEnvironment, modelfixed, ModelNumber, Time);
//
//
//		modelfixed.optimize();
//		if (modelfixed.get(GRB_IntAttr_Status) == 3)
//		{
//			modelfixed.computeIIS();
//			modelfixed.write("Infeasibility_model_contact.ilp");
//		}
//		else
//		{
//			//writeresults(&modelfixed, Assignmentfixed, Contactfixed, Slackfixed, iteration, Reservefixed);
//			for (size_t i = 0; i < Invigilators.size(); i++)
//			{
//				for (size_t e : Invigilators[i].SupervisibleExams)
//				{
//					for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
//					{
//						if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > 0.9)
//						{
//							IncumbentSolution[i][e][r] = 1;
//						}
//						else
//						{
//							IncumbentSolution[i][e][r] = 0;
//						}
//					}
//				}
//			}
//			iteration++;
//		}
//		auto TimeAfterIteration = std::chrono::steady_clock::now();
//		double Elapsed_Time = (double)(std::chrono::duration_cast<std::chrono::milliseconds>(TimeAfterIteration - StartingTime).count() / 1000.00);
//	}
//}

void FixAndOptimizeHeuristic(GRBEnv& GurobiEnvironment, int ModelNumber, double ElapsedTime, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, data_class& Data, std::vector<std::vector<std::vector<int>>> IncumbentSolution)
{
	int iteration = 0;
	double totalElapsed = ElapsedTime;//Track total elapsed time

	while (totalElapsed < 3600.0)  
	{
		auto StartingTime = std::chrono::steady_clock::now();
		GRBModel modelfixed = GRBModel(GurobiEnvironment);  // Create model
		modelfixed.set(GRB_StringAttr_ModelName, "Fix_and_optimize_model");  // Name model

		if (ModelNumber == CONTACTMINIMIZATIONMODEL)
		{
			modelfixed.set(GRB_IntAttr_ModelSense, GRB_MINIMIZE);  // Minimize the objective
		}
		else
		{
			modelfixed.set(GRB_IntAttr_ModelSense, GRB_MAXIMIZE);  // Maximize the objective
		}

		// Select which variables to reoptimize
		std::vector<std::vector<int>> Reoptimize = SelectReoptimization(iteration, ModelNumber, Exams, TimeSlots, IncumbentSolution);

		//for (int i = 0; i < Reoptimize[0].size(); i++)
		//{
		//	std::cout << "Relaxed time slot " << Reoptimize[0][i] << std::endl;
		//}
		//for (int i = 0; i < Reoptimize[1].size(); i++)
		//{
		//	std::cout << "Relaxed exam " << Reoptimize[1][i] + 1 << std::endl;
		//}
		std::cout << "Variables selected" << std::endl;

		// Create and add variables
		std::cout << "Create model" << std::endl;
		std::vector<std::vector<std::vector<GRBVar>>> Assignment(Invigilators.size(), std::vector<std::vector<GRBVar>>(Exams.size(), std::vector<GRBVar>(Data.MaxExamRooms)));
		std::vector<std::vector<GRBVar>> Understaffing(Exams.size(), std::vector<GRBVar>(Data.MaxExamDemand));
		std::vector<std::vector<GRBVar>> Contacts(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));
		std::vector<std::vector<std::vector<std::vector<GRBVar>>>> ContactsExam(Invigilators.size(), std::vector<std::vector<std::vector<GRBVar>>>(Invigilators.size(), std::vector<std::vector<GRBVar>>(Exams.size(), std::vector<GRBVar>(Data.MaxExamRooms))));
		std::vector<std::vector<GRBVar>> FairnessOver(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));
		std::vector<std::vector<GRBVar>> FairnessUnder(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));

		addAssignmentVariables(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
		addUnderstaffingVariables(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Understaffing, Reoptimize, IncumbentSolution);

		if (ModelNumber == CONTACTMINIMIZATIONMODEL)
		{
			addContactVariablesMinimization(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Contacts, Reoptimize, IncumbentSolution);
		}
		else if (ModelNumber == CONTACTMAXIMIZATIONMODEL)
		{
			addContactVariablesMaximization(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Contacts, ContactsExam, Reoptimize, IncumbentSolution);
		}
		else if (ModelNumber == FAIRNESSMODELPREFERENCES || ModelNumber == FAIRNESSMODELLOAD)
		{
			addFairnessVariables(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
		}

		// Add constraints
		try {
			addInvigilatorTimeConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);
		}
		catch (GRBException& e) {
			std::cerr << "Gurobi exception: " << e.getMessage() << std::endl;
		}

		
		addExamRoomDemandConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment,Understaffing, Reoptimize, IncumbentSolution);
		addExamDemandConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Understaffing, Reoptimize, IncumbentSolution);
		addInvigilatorWorkloadConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Reoptimize, IncumbentSolution);

		if (ModelNumber == CONTACTMINIMIZATIONMODEL)
		{
			addInvigilatorContactConstraintsMinimization(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Contacts, Reoptimize, IncumbentSolution);
		}
		else if (ModelNumber == CONTACTMAXIMIZATIONMODEL)
		{
			addInvigilatorContactConstraintsMaximization(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Contacts, ContactsExam, Reoptimize, IncumbentSolution);
		}
		else if (ModelNumber == FAIRNESSMODELLOAD)
		{
			addInvigilatorLoadFairnessConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
		}
		else if (ModelNumber == FAIRNESSMODELPREFERENCES)
		{
			addInvigilatorPreferenceFairnessConstraints(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);
		}

		// Set objective
		setObjective(GurobiEnvironment, modelfixed, ModelNumber, Invigilators, Exams, TimeSlots, Data, Assignment, Understaffing, Contacts, FairnessOver, FairnessUnder, Reoptimize, IncumbentSolution);

		// Calculate remaining time and set the time limit for the solver
		double remainingTime = std::max(0.0, 3600.0 - totalElapsed);
		double Time = 30.00;  // Time per iteration capped at 30 seconds
		setGurobiParameters(GurobiEnvironment, modelfixed, ModelNumber, Time);
		std::cout << "Model created" << std::endl;

		modelfixed.optimize();

		if (modelfixed.get(GRB_IntAttr_Status) == 3)
		{
			modelfixed.computeIIS();
			modelfixed.write("Infeasibility_model_contact.ilp");
		}
		else
		{
			for (size_t i = 0; i < Invigilators.size(); i++)
			{
				for (size_t e : Invigilators[i].SupervisibleExams)
				{
					for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
					{
						if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > 0.9)
						{
							IncumbentSolution[i][e][r] = 1;
						}
						else
						{
							IncumbentSolution[i][e][r] = 0;
						}
					}
				}
			}
			iteration++;
		}

		auto TimeAfterIteration = std::chrono::steady_clock::now();
		double ElapsedTimeThisIteration = std::chrono::duration_cast<std::chrono::milliseconds>(TimeAfterIteration - StartingTime).count() / 1000.0;
		totalElapsed += ElapsedTimeThisIteration;
	}
}




std::vector<std::vector<int>> SelectReoptimization(int Iteration, int ModelNumber, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, std::vector<std::vector<std::vector<int>>> IncumbentSolution)
{
	std::vector<std::vector<int>> Reoptimize(2);
	int NumberRelaxedTimeSlots = 4;
	int NumberRelaxedExamSlots = 6;



	std::cout << "Selecting relaxations" << std::endl;
	double sumvalues = 0.00;
	std::vector<int> NoCliqueInExam(Exams.size(), 0);
	for (int e = 0; e < Exams.size(); e++)
	{
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
		{
			for (int i : Exams[e].PossibleInvigilators)
			{
				for (int j : Exams[e].PossibleInvigilators)
				{
					if (i < j && IncumbentSolution[i][e][r] == 1 && IncumbentSolution[j][e][r] == 1)
					{
						bool anotherexam = false;
						//If above criterions are met check if they supervise another exam together
						for (int e1 = 0; e1 < Exams.size(); e1++)
						{
							for (int r1 = 0; r1 < Exams[e].DemandRooms.size(); r1++)
							{
								if (e1 != e && IncumbentSolution[i][e1][r1] == 1 && IncumbentSolution[j][e1][r1] == 1)
								{
									anotherexam = true;
									break;
								}
							}
						}
						if (!anotherexam)
						{
							NoCliqueInExam[e]++;
						}
					}
				}
			}
		}
		sumvalues += NoCliqueInExam[e];
		//std::cout << "Exam " << e + 1 << " has a value of " << NoCliqueInExam[e] << std::endl;
	}


	std::vector<double> distributionexams;
	for (int e = 0; e < Exams.size(); e++)
	{
		if (sumvalues > 0)
		{
			if (ModelNumber == 2)
			{
				distributionexams.push_back((double)(NoCliqueInExam[e]) / sumvalues);
			}
			else if (ModelNumber == 3)
			{
				distributionexams.push_back((double)(NoCliqueInExam[e]) + 1);
			}
		}
		else
		{
			distributionexams.push_back(1.00);
		}
		//std::cout << "Probability for exam " << e + 1 << " is " << distributionexams[e] << std::endl;
	}

	//Select new exams to shuffle based on distribution created above

	std::default_random_engine rdexam;
	rdexam.seed((Iteration + 1000) * (Iteration + 1000) + (Iteration + 1000) + rand() % 999999);

	std::discrete_distribution<> distributionexam(distributionexams.begin(), distributionexams.end());


	int stuck = 0;
	for (int i = 0; i < NumberRelaxedExamSlots; i++)
	{
		int number = distributionexam(rdexam);
		if (std::binary_search(Reoptimize[1].begin(), Reoptimize[1].end(), number))
		{
			//std::cout << "Repeadetly selected exam " << number << std::endl;
			stuck++;
			if (stuck < 4)
			{
				i--;
			}
		}
		else
		{
			Reoptimize[1].push_back(number);
			//std::cout << "Added exam " << number << std::endl;
			std::sort(Reoptimize[1].begin(), Reoptimize[1].end());
			stuck = 0;
		}
	}

	//Select new timeslots to shuffle
	std::vector<double> distributiontimeslots;
	for (int t = 0; t < TimeSlots.size(); t++)
	{
		double val = 0;
		for (int e : TimeSlots[t].ExamsInTimeslot)
		{
			val += NoCliqueInExam[e];
		}
		if (sumvalues > 0)
		{
			if (ModelNumber == 2)
			{
				distributiontimeslots.push_back(val / sumvalues);
			}
			else if (ModelNumber == 3)
			{
				distributiontimeslots.push_back(val + 1);
			}
		}
		else
		{
			distributiontimeslots.push_back(1.00);
		}
	}


	stuck = 0;
	//Select new time slots to shuffle based on distribution created above
	std::default_random_engine rdtime;
	rdtime.seed((Iteration + 1000) * (Iteration + 1000) + (Iteration + 1000) + rand() % 999999);
	std::discrete_distribution<> distributiontime(distributiontimeslots.begin(), distributiontimeslots.end());

	for (int i = 0; i < NumberRelaxedTimeSlots; i++)
	{
		int number = rand() % TimeSlots.size();
		//std::cout << "Added time slot " << number << std::endl;
		if (std::binary_search(Reoptimize[0].begin(), Reoptimize[0].end(), number))
		{
			stuck++;
			if (stuck < 4)
			{
				rdtime.seed((Iteration + 1000) * (Iteration + 1000) + (Iteration + 1000) + stuck + rand() % 999999);
				//std::cout << "Repeadetly selected time slot" << number << std::endl;
				i--;
			}
		}
		else
		{
			Reoptimize[0].push_back(number);
			//std::cout << "Added time slot " << number << std::endl;
			std::sort(Reoptimize[0].begin(), Reoptimize[0].end());
			stuck = 0;
		}
		//stuck = 0;
		/*int number = distributiontime(rdtime);
		if (std::binary_search(RelaxedTimeSlots.begin(), RelaxedTimeSlots.end(), number))
		{
			stuck++;
			if (stuck < 4)
			{
				rdtime.seed((Iteration + 1000) * (Iteration + 1000) + (Iteration + 1000) + stuck + rand() % 999999);
				std::cout << "Repeadetly selected time slot" << number << std::endl;
				i--;
			}
		}
		else
		{
			RelaxedTimeSlots.push_back(number);
			std::cout << "Added time slot " << number << std::endl;
			std::sort(RelaxedTimeSlots.begin(), RelaxedTimeSlots.end());
			stuck = 0;
		}*/
	}
	return Reoptimize;
}
