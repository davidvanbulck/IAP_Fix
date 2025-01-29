#include "MCNFP.h"
#include <queue>

int boundMinSlot(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& TimeSlots, const int s, std::priority_queue<int, std::vector<int>, std::greater<int>> &demandVecInS, std::vector<int> &slotsConsidered, int &invUsed){
	int bound = 0;

	// Demand for invigilators in increasing order
	int totalDemandS = 0;
	// Smallest first
	for(auto &e : TimeSlots[s].ExamsInTimeslot){
		demandVecInS.push(Exams[e].Demand);
		totalDemandS += Exams[e].Demand;
	}

	// How many of the invigilators did we potentially used before?
	int usedBefore = 0;
	for(auto &i : TimeSlots[s].InvigilatorsInTimeslot){
		for(auto &s : slotsConsidered){
			if(Invigilators[i].AvailabitiesTimeslots[s]){
				usedBefore++;
				break;
			}
		}	
	}

	// Minimal number of new invigilators needed
	int minNewNeeded = std::max(0,totalDemandS - usedBefore);
	invUsed = minNewNeeded;

	while(minNewNeeded > 0){
		// Cheapest option is to use the smallest possible exams...
		int smallest = demandVecInS.top();
		demandVecInS.pop();
		bound += smallest-1;
		minNewNeeded--;
		if(smallest > 1){
			demandVecInS.push(smallest-1);
		}
	}

	return bound;
}


void computeBound(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& TimeSlots, const int ModelNumber) {

	std::cout << "Computing a bound..." << std::endl;
	if(ModelNumber == 2){
		int boundMin = 0;

		/****************************
		*  Step 1. Min inv needed  *
		****************************/
		// The minimal number of invigilators needed is the max between:
		// 	- Number of inv with min workload > 0
		//        - Min number of inv such that cum cap > total demand	

		int totalDemand = 0;
		for(auto &e: Exams){
			totalDemand += e.Demand;
		}

		// Determine:
		// 	- Inv with min cap > 0
		// 	- Sorted array of max caps
		int minInvNeededByWorkload = 0;
		std::vector<int> invCap;
		for(auto &i: Invigilators){
			invCap.push_back(i.MaximumWorkload);
			if(i.MinimumWorkload > 0){
				minInvNeededByWorkload++;
			}
		}
		std::sort(invCap.begin(), invCap.end(), std::greater<int>());


		// Determine: Min number of inv such that cum cap > total demand
		int minInvNeededByDemand = 0;
		// Sort in decreasing order
		while(totalDemand > 0){
			// Total cap >= total demand
			assert(minInvNeededByDemand < Invigilators.size());
			totalDemand -= invCap[minInvNeededByDemand];
			minInvNeededByDemand++;
		}
		int minInvNeeded = std::max(minInvNeededByDemand, minInvNeededByWorkload);

		/*************************************************************
		*  Step 2. Determine for each time slot min number new inv  *
		*************************************************************/
		// Idea: determine min number of invigilators that do their first supervision in each slot
		// At each step add slot that improves bound by the most

		// Initially no slots considered, all slots left
		std::vector<int> slotsConsidered;
		std::set<int> slotsLeft;
		for(auto &s : TimeSlots){
			slotsLeft.insert(s.Number);
		}

		// All exam demand in each slot not yet assigned to invigilators.
		// Used for post improving the bound
		std::priority_queue<int, std::vector<int>, std::greater<int>> examDemandLeft;

		// Total number of invigilators used
		// Used for post improving the bound
		int invUsed = 0;

		while(slotsLeft.size() > 0){
			// Determine time slot that improves the bound the most
			int bestS = -1; // Tie breaker: first slot first
			int bestImp = -1;
			int bestInvUsed = -1;
			std::priority_queue<int, std::vector<int>, std::greater<int>> demandVecInBestS;
			for(auto &s : slotsLeft){
				std::priority_queue<int, std::vector<int>, std::greater<int>> demandVecInS;
				int invUsedS = 0;
				const int temp = boundMinSlot(Exams, Invigilators, TimeSlots, s, demandVecInS, slotsConsidered, invUsedS);
				std::cout << "Slot " << s << " has bound " << temp << std::endl;
				if(temp > bestImp){
					bestImp = temp;
					bestS = s;
					demandVecInBestS = demandVecInS;
					bestInvUsed = invUsedS;
				}
			}

			assert(bestS != -1);

			// Update with unfilfilled exam demand
			boundMin += bestImp;
			invUsed += bestInvUsed;
			while(!demandVecInBestS.empty()){
				examDemandLeft.push(demandVecInBestS.top());
				demandVecInBestS.pop();
			}

			std::cout << "Slot " << bestS << " chosen" << std::endl;
			std::cout << "New bound: " << boundMin << std::endl;

			slotsConsidered.push_back(bestS);
			slotsLeft.erase(bestS);
		}

		std::cout << "All slots considered. Have a look at total inv needed..." << std::endl;
		while(invUsed < minInvNeeded){
			// Cheapest option is to use the smallest possible exams...
			int smallest = examDemandLeft.top();
			examDemandLeft.pop();
			boundMin += smallest-1;
			invUsed++;
			if(smallest > 1){
				examDemandLeft.push(smallest-1);
			}
			std::cout << "Bound min: " << boundMin << " thanks to: " << smallest << std::endl;
		}


		std::cout << "\n\n\n------------------------------------" << std::endl;
		std::cout << "Bound minimal contacts: " << boundMin << std::endl;
		std::cout << "------------------------------------\n\n\n" << std::endl;
	} else if (ModelNumber == 3){
		int boundMax = 0;
		for (size_t e = 0; e < Exams.size(); e++) {
			for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
				boundMax += (Exams[e].DemandRooms[r]*(Exams[e].DemandRooms[r]-1))/2;
			}
		}	
		std::cout << "\n\n\n------------------------------------" << std::endl;
		std::cout << "Bound maximal contacts: " << boundMax << std::endl;
		std::cout << "------------------------------------\n\n\n" << std::endl;
	} else {
		std::cout << "No bound is known for model " << ModelNumber << "..." << std::endl;
	}

	std::vector<int> boundMins(TimeSlots.size(), 0);
	std::vector<int> demand(TimeSlots.size(), 0);
	std::vector<std::priority_queue<int>> examDemandSlots(TimeSlots.size(), std::priority_queue<int>());
	int max = 0;
	int maxSlot = -1;
	for (int s = 0; s < TimeSlots.size(); ++s) {
		for(auto &e : TimeSlots[s].ExamsInTimeslot){
			boundMins[s] += Exams[e].DemandRooms[0]*(Exams[e].DemandRooms[0]-1)/2;
			demand[s] += Exams[e].DemandRooms[0];
			examDemandSlots[s].push(Exams[e].DemandRooms[0]);
		}		
			if(boundMins[s] > max){
				max = boundMins[s];
				maxSlot = s;
			}
	}

	//std::cout << "Bound min 1: " << (*std::max_element(boundMins.begin(), boundMins.end())) << std::endl;
	//std::cin.get();
	//for (int s1 = 0; s1 < TimeSlots.size(); ++s1) {
	//	assert(std::is_sorted(TimeSlots[s1].InvigilatorsInTimeslot.begin(), TimeSlots[s1].InvigilatorsInTimeslot.end()));
	//	int augment = 0; 
	//		for (int s2 = 0; s2 < TimeSlots.size(); ++s2) {
	//			std::cout << "Combin " << s1 << " - " << s2 << std::endl;
	//			if(s1==s2) continue;
	//				assert(std::is_sorted(TimeSlots[s2].InvigilatorsInTimeslot.begin(), TimeSlots[s2].InvigilatorsInTimeslot.end()));
	//			std::vector<int> intersection;
	//			    std::set_intersection(TimeSlots[s1].InvigilatorsInTimeslot.begin(), TimeSlots[s1].InvigilatorsInTimeslot.end(),
	//								      TimeSlots[s2].InvigilatorsInTimeslot.begin(), TimeSlots[s2].InvigilatorsInTimeslot.end(),
	//												std::back_inserter(intersection));
	//			int inter = intersection.size();
	//			while(examDemandSlots[s2].size()>0){
	//				int largest = examDemandSlots[s2].top();
	//				examDemandSlots[s2].pop();
	//				if(inter > largest){
	//					inter -= largest;
	//				} else {
	//					std::cout << s2 << ": " << (largest-inter)*(largest-inter-1)/2 << " - " << inter*(largest-inter)/2 << std::endl;
	//					augment += (largest-inter)*(largest-inter-1)/2;
	//					augment += inter*(largest-inter)/2;
	//					inter = 0;
	//				}
	//			}
	//		}
	//		std::cout << "Augmented: " << boundMins[s1] << " + " <<  augment << " = " << boundMins[s1] + augment << std::endl;
	//}
	//	
	//std::vector<int> examDemands(Exams.size(),0);
	//for(auto &e : Exams){
	//	examDemands[e.Number-1] = e.DemandRooms[0];
	//}
	//std::sort(examDemands.begin(), examDemands.end(), std::greater<int>());
	//// Determine workloads
	//std::vector<int> workLoads(Invigilators.size(),0);
	//for(auto &i: Invigilators){
	//	workLoads[i.Number-1] = i.MaximumWorkload;
	//}
	//std::sort(workLoads.begin(), workLoads.end(), std::greater<int>());
	//int boundMin = 0;
	//while(examDemands.size() > 0){
	//	boundMin += examDemands[0]*(examDemands[0]-1)/2;
	//	int totCap = 0;
	//	for(int i=0; i < examDemands[0]; ++i){
	//		totCap += workLoads[0];
	//		workLoads.erase(workLoads.begin());
	//	}
	//	while (totCap > 0 && examDemands.size() > 0){
	//		if(totCap < examDemands[0]){
	//			examDemands.push_back(examDemands[0] - totCap);
	//			std::cout << "Extend " << examDemands[0] - totCap << std::endl;
	//			std::sort(examDemands.begin(), examDemands.end(), std::greater<int>());
	//		}
	//		totCap -= examDemands[0];
	//		examDemands.erase(examDemands.begin());
	//	}
	//	std::cout << "Tot cap left: " << totCap << std::endl;
	//}
	//std::cout << "Bound min 2: " << boundMin << std::endl;
	//std::cin.get();
}



void releaseVars(std::list<GRBVar*> &fixedVars){
        // Set all lb's back to 0
        // Assumes 0/1 binaries!
        for(auto &v : fixedVars){
                v->set(GRB_DoubleAttr_LB, 0);
                v->set(GRB_DoubleAttr_UB, 1);
        }
        return;
}
// Returns the total number of contacts, fixes vector contacts between invigilators and number of supervisions per inv
int computeContacts(std::vector<std::vector<std::vector<GRBVar>>> &xVars, std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, data_class &Data, std::vector<std::vector<int>> &contacts, std::vector<int> &noSupervisions, const int ModelNumber){
	// Reset contacts
	for (size_t i = 0; i < Invigilators.size(); i++)
	{
		for (size_t j = i + 1; j < Invigilators.size(); j++)
		{
			if (Data.PossibleContact[i][j])
			{
				contacts[i][j] = 0;
			}
		}
	}
	// Reset supervisions
	for(auto &cell : noSupervisions){
		cell = 0;
	}
	// Compute objective, supervisions, and contacts
	int obj = 0;
	for (size_t e = 0; e < Exams.size(); e++)
	{
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
		{
			for (size_t i : Exams[e].PossibleInvigilators)
			{
				if(xVars[i][e][r].get(GRB_DoubleAttr_X) == 0) continue;
				// i Assigned to e
				noSupervisions[i]++;
				for (size_t j : Exams[e].PossibleInvigilators)
				{
					if (i < j && xVars[j][e][r].get(GRB_DoubleAttr_X)> EPS)
					{
						// Only a contact in max if diff departments
						if(ModelNumber == 2 || Invigilators[i].Group.compare(Invigilators[j].Group) != 0){
							// j also assigned to e
							if(contacts[i][j] == 0) obj++;
							contacts[i][j]++;
						}
					}
				}
			}
		}
	}
	return obj;	
		
}

// Iteratively improve upon a starting solution
// Idea: pick a time slot and fix all but ivigilator from an incumbent solution for each exam in that time slot
// Reoptimize using MCNFP
// Captures a swap between any two invigilators released, even considering kicks etc.
// Even allows to introduce new invigilators that still have capacity left
void swap(std::vector<std::vector<std::vector<GRBVar>>> &xVars, std::vector<time_slot_class> TimeSlots, std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, data_class &Data, GRBModel& Model, int ModelNumber){
	int noImp = 0;
	std::vector<std::vector<int>> contacts(Invigilators.size(), std::vector<int>(Invigilators.size(), 0));
	std::vector<int> noSupervisions(Invigilators.size());
	int initialObj = computeContacts(xVars, Exams, Invigilators, Data, contacts, noSupervisions, ModelNumber);
	int optimizedObj = initialObj;
	int iter = 0;
	std::cout << "Objective before improvement phase: " << initialObj << std::endl;
	while(noImp < 50){
		initialObj = optimizedObj;
		// Randomly pick a time slot
		int slot;
		do {
			// Empty slots without any exam
			slot = rand() % TimeSlots.size();
		} while (TimeSlots[slot].ExamsInTimeslot.size() <= 0);
	       
		// Fix all assignments not in slot
		std::list<GRBVar*> fixedVars;
		for(auto &s : TimeSlots){
			if(s.Number != slot){
				for(auto &e: s.ExamsInTimeslot){
					for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++){
						for(auto &i: Exams[e].PossibleInvigilators){
							if(xVars[i][e][r].get(GRB_DoubleAttr_X) >= EPS){
								xVars[i][e][0].set(GRB_DoubleAttr_LB, 1);	
							} else {
								xVars[i][e][0].set(GRB_DoubleAttr_UB, 0);	
							}
							fixedVars.push_back(&xVars[i][e][0]);
						}
					}
				}
			}
		}
		// For each exam in slot, fix all but one invigilators
		GRBLinExpr obj = 0;
		int correction = 0;
		for(auto &e: TimeSlots[slot].ExamsInTimeslot){
			// Determine the invigilators currently assigned
			std::vector<int> assigned;
			for(auto &i: Exams[e].PossibleInvigilators){
				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++){
					if(xVars[i][e][r].get(GRB_DoubleAttr_X) > EPS){
						assigned.push_back(i);
					}
				}
			}

			// Randomly remove one of the invigilators currently assigned
			// At least one demand per exam
			assert(Exams[e].DemandRooms[0] > 0);
			int index = rand() % assigned.size();
			int removed = assigned[index];
			assigned.erase(assigned.begin() + index);
			for(auto &j : assigned){

				// If maximization, skip same departments
				if(ModelNumber == 2 || Invigilators[removed].Group.compare(Invigilators[j].Group) != 0){
					if(removed < j){
						contacts[removed][j]--;
						if(contacts[removed][j] == 0) correction++;
					} else {
						contacts[j][removed]--;
						if(contacts[j][removed] == 0) correction++;
					}
				}
			}
			// Update contacts
			// Fix the remaining assigned invigilators
			for(auto &i : assigned){
				xVars[i][e][0].set(GRB_DoubleAttr_LB, 1);	
				fixedVars.push_back(&xVars[i][e][0]);
			}
			// Set the objective
			// Min and max workload will already be dealt with
			for(auto &i: Exams[e].PossibleInvigilators){
				if(std::find(assigned.begin(), assigned.end(), i) != assigned.end()) continue;
				int coeff = 0;
				for(auto &j : assigned){
					if(ModelNumber == 2 || Invigilators[i].Group.compare(Invigilators[j].Group) != 0){
						if(i<j){
							if(contacts[i][j] == 0){
								// A new contact will be introduced
								coeff++;
							}
						} else if(contacts[j][i] == 0){
							coeff++;
						}
					}
				}
				obj += coeff*xVars[i][e][0];
			}
		}
		// Optimize
		Model.setObjective(obj, (ModelNumber == 2) ? GRB_MINIMIZE : GRB_MAXIMIZE);
		Model.optimize();

		optimizedObj = initialObj - correction + Model.get(GRB_DoubleAttr_ObjVal);

		// Check the objective and recompute the contacts for the next iteration
		if(optimizedObj != computeContacts(xVars, Exams, Invigilators, Data, contacts, noSupervisions, ModelNumber)){
				std::cout << "Optim: " << optimizedObj << std::endl;
				std::cout << "Compute cont: " << computeContacts(xVars, Exams, Invigilators, Data, contacts, noSupervisions, ModelNumber) << std::endl;
				std::cout << "Model: " << ModelNumber << std::endl;
				std::cout << "OptimizeObj != Delta computations. Result not expected..." << std::endl;
				std::abort();
		}

		if(optimizedObj == initialObj){
			noImp++;
		} else {
			noImp = 0;
		}

		std::cout << ++iter << "\t" << optimizedObj << std::endl;
		// Remove all fixed assignments
		releaseVars(fixedVars);
	}	

	std::cout << "\n\nObjective after improvement phase: " << optimizedObj << std::endl;
}

// Return a list with all the fixed variables
std::list<GRBVar*> fixVarsInvigilators(std::vector<std::vector<std::vector<GRBVar>>> &xVars, std::vector<invigilator_class>& Invigilators, std::vector<std::vector<std::vector<int>>> &sol, const int NumberRelaxedInv){
	// Randomly select a number of exams

	// Randomly select NumberRelaxedInv
	std::list<GRBVar*> fixedVars;
	std::vector<int> invIds(Invigilators.size());
	std::iota(invIds.begin(), invIds.end(), 0);
	std::random_shuffle(invIds.begin(), invIds.end());
	std::set<int> selectedInv(invIds.begin(), invIds.begin() + NumberRelaxedInv);

	// Fix all invigilator assignments except for the ones selected
	const int noInv = Invigilators.size();
	for(int i=0; i < noInv; ++i){
		if(selectedInv.count(i)) continue;
		for (auto &e : Invigilators[i].SupervisibleExams) {
			if(sol[i][e][0]){
				xVars[i][e][0].set(GRB_DoubleAttr_LB, 1);	
			} else {
				xVars[i][e][0].set(GRB_DoubleAttr_UB, 0);	
			}
			fixedVars.push_back(&xVars[i][e][0]);
		}
	}	

	return fixedVars;

}


// Return a list with all the fixed variables
std::list<GRBVar*> fixVarsSlots(std::vector<std::vector<std::vector<GRBVar>>> &xVars, std::vector<time_slot_class> slots, std::vector<invigilator_class>& Invigilators, std::vector<std::vector<std::vector<int>>> &sol, const int NumberRelaxedSlots){
	// Randomly select NumberRelaxedSlots
	std::list<GRBVar*> fixedVars;
	std::vector<int> slotIds(slots.size());
	std::iota(slotIds.begin(), slotIds.end(), 0);
	std::random_shuffle(slotIds.begin(), slotIds.end());
	std::set<int> selectedSlots(slotIds.begin(), slotIds.begin() + NumberRelaxedSlots);

	// Fix all exam variables except for the ones in selected slots
	for (size_t t = 0; t < slots.size(); t++) {
		if(selectedSlots.count(t)) continue;
		for (size_t i : slots[t].InvigilatorsInTimeslot) {
			for (size_t e : slots[t].ExamsInTimeslotSupervisibleByInvigilator[i]) {
				if(sol[i][e][0]){
					xVars[i][e][0].set(GRB_DoubleAttr_LB, 1);	
				} else {
					xVars[i][e][0].set(GRB_DoubleAttr_UB, 0);	
				}
				fixedVars.push_back(&xVars[i][e][0]);
			}
		}
	}

	return fixedVars;

}

// Return a list with all the fixed variables
std::list<GRBVar*> fixVarsExam(std::vector<std::vector<std::vector<GRBVar>>> &xVars, std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<std::vector<std::vector<int>>> &sol, const int NumberRelaxedExams){
	// Randomly select NumberRelaxedExams
	std::list<GRBVar*> fixedVars;
	std::vector<int> examIds(Exams.size());
	std::iota(examIds.begin(), examIds.end(), 0);
	std::random_shuffle(examIds.begin(), examIds.end());
	std::set<int> selectedExams(examIds.begin(), examIds.begin() + NumberRelaxedExams);


	// Fix all exam variables except for the ones in selectedExams
	const int noInv = Invigilators.size();
	for(int i=0; i < noInv; ++i){
		for (auto &e : Invigilators[i].SupervisibleExams) {
			if(selectedExams.count(e)) continue;
			
			if(sol[i][e][0]){
				xVars[i][e][0].set(GRB_DoubleAttr_LB, 1);	
			} else {
				xVars[i][e][0].set(GRB_DoubleAttr_UB, 0);	
			}
			fixedVars.push_back(&xVars[i][e][0]);
		}
	}

	return fixedVars;
}

void saveSol(std::vector<std::vector<std::vector<GRBVar>>> &xVars, std::vector<invigilator_class>& Invigilators, std::vector<std::vector<std::vector<int>>> &sol){
	for(int i=0; i < Invigilators.size(); ++i){
		for (auto &e : Invigilators[i].SupervisibleExams) {
			if(xVars[i][e][0].get(GRB_DoubleAttr_X) <= EPS){
				sol[i][e][0] = 0;
			} else {
				sol[i][e][0] = 1;
			}
		}
	}
}

void createMCNFP(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& TimeSlots, data_class& Data, const int ModelNumber, bool useHeur, std::string solFile) {
	std::cout << "\n\n";
	std::cout << "--------------" << std::endl;
	std::cout << " CREATE MCNFP " << std::endl;
	std::cout << "--------------" << std::endl;
	std::cout << "\n\n";

	GRBEnv GurobiEnvironment = GRBEnv();//Create Gurobi environment
	GRBModel Model = GRBModel(GurobiEnvironment);//Create Gurobi model
						     //
	Model.set(GRB_DoubleParam_TimeLimit, 7200);
	Model.set(GRB_IntParam_Threads, 6);

	// X-variables
	// 1 iff invigilator i to exam e in room r
	std::vector<std::vector<std::vector<GRBVar>>> x(Invigilators.size(), std::vector<std::vector<GRBVar>>(Exams.size(), std::vector<GRBVar>(Data.MaxExamRooms)));
	for (size_t i = 0; i < Invigilators.size(); i++) {
		for (size_t e : Invigilators[i].SupervisibleExams) {
			for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
				std::stringstream vname;
				vname << "x_" << i << "_" << e << "_" << r << std::endl;
				if (ModelNumber == 1) {
					x[i][e][r] = Model.addVar(0, 1, 0, GRB_CONTINUOUS, vname.str());
				} else {
					x[i][e][r] = Model.addVar(0, 1, 0, GRB_BINARY, vname.str());
				}
			}
		}
	}

	// Y-variables
	// 1 if invigilator i supervises on day t
	std::vector<std::vector<GRBVar>> y(Invigilators.size(), std::vector<GRBVar>(TimeSlots.size()));
	for (size_t i = 0; i < Invigilators.size(); i++) {
		for (size_t t = 0; t < TimeSlots.size(); t++) {
			if (Invigilators[i].AvailabitiesTimeslots[t] > 0) {
				std::stringstream vname;
				y[i][t] = Model.addVar(0, 1, 0, GRB_CONTINUOUS, vname.str());
			}
		}
	}

	// Z-variables
	// Number of slots less than maximum workload that invigilator supervises
	std::vector<GRBVar> z(Invigilators.size());
	for (size_t i = 0; i < Invigilators.size(); i++) {
		std::stringstream vname;
		vname << "z_" << i << std::endl;
		z[i] = Model.addVar(0, (Invigilators[i].MaximumWorkload - Invigilators[i].MinimumWorkload), 0, GRB_CONTINUOUS, vname.str());
	}

	// U-variables
	// Understaffing for exam e in room r
	std::vector<std::vector<GRBVar>> u(Exams.size(), std::vector<GRBVar>(Data.MaxExamRooms));
	int totDemand = 0;
	for (size_t e = 0; e < Exams.size(); e++) {
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
			std::stringstream vname;
			vname << "u_" << e << "_" << r << std::endl;
			u[e][r] = Model.addVar(0, Exams[e].DemandRooms[r], 0, GRB_CONTINUOUS, vname.str());
			totDemand += Exams[e].DemandRooms[r];
		}
	}

	// V-variable
	// Non-used understaffing dummy variables
	GRBVar v = Model.addVar(0, totDemand, 0, GRB_CONTINUOUS, "v");

	// Conservation of flow at invigilator nodes
	for (size_t i = 0; i < Invigilators.size(); i++) {
		GRBLinExpr yVars = 0;
		for (size_t t = 0; t < TimeSlots.size(); t++) {
			if (Invigilators[i].AvailabitiesTimeslots[t] > 0) {
				yVars += y[i][t];
			}
		}
		std::stringstream cname;
		cname << "Link_y_z_" << i << std::endl;
		Model.addConstr(yVars + z[i] == Invigilators[i].MaximumWorkload, cname.str());
	}

	// Conservation of flow at day variables (i.e., link y and z)
	// Link y and z-variables
	for (size_t t = 0; t < TimeSlots.size(); t++) {
		for (size_t i : TimeSlots[t].InvigilatorsInTimeslot) {
			bool possible = false;
			GRBLinExpr xVars = 0;
			for (size_t e : TimeSlots[t].ExamsInTimeslotSupervisibleByInvigilator[i])
			{
				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
				{
				xVars += x[i][e][r];
					possible = true;
				}
			}
			std::stringstream cname;
			cname << "Link_x_y_" << i << "_" << t;

			if (possible) {
				Model.addConstr(y[i][t] == xVars, cname.str());
			}
		}
	}

	// Conservation of flow at exam nodes (i.e., enough supervisors)
	for (size_t e = 0; e < Exams.size(); e++) {
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
			GRBLinExpr xVars = 0;
			for (size_t i : Exams[e].PossibleInvigilators) {
				xVars += x[i][e][r];
			}
			std::stringstream cname;
			cname << "Enough_supervisors_" << e << "_" << r << std::endl;
			Model.addConstr(xVars + u[e][r] == Exams[e].DemandRooms[r], cname.str());
		}
	}

	// Conservation of flow at dummy supply node
	{
		GRBLinExpr lhs = 0;
		for (size_t e = 0; e < Exams.size(); e++) {
			for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
				lhs += u[e][r];
			}
		}
		lhs += v;
		Model.addConstr(lhs == totDemand);
	}

	// Conservation of flow at dummy demand
	GRBLinExpr lhs = 0;
	GRBLinExpr rhs = 0;
	for (size_t i = 0; i < Invigilators.size(); i++) {
		lhs += z[i];
		rhs += Invigilators[i].MaximumWorkload;
	}
	lhs += v;
	Model.addConstr(lhs == rhs);


	// Understaffing costs
	// TODO I assume a fixed understaffing cost
	for (size_t e = 0; e < Exams.size(); e++) {
		for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
			//obj += u[e][r] * Data.UnderstaffingCost[e][0];
			Model.addConstr(u[e][r] == 0);
		}
	}

	std::vector<std::vector<std::vector<int>>> bestSol(Invigilators.size(), std::vector<std::vector<int>>(Exams.size(), std::vector<int>(1)));
	// Time by when we are out of time
	auto start = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> elapsed;
	if(useHeur){
		std::cout << "\n\n";
		std::cout << "-------------" << std::endl;
		std::cout << " SWAP PHASE " << std::endl;
		std::cout << "-------------" << std::endl;
		std::cout << "\n\n";

		// Solve the model first without any objective
		std::cout << "\n\n";
		std::cout << "Computing warm start..." << std::endl;
		std::cout << "\n\n";

		// Preferences
		if (ModelNumber > 1)
		{
			GRBLinExpr objectivewarm = 0;
			for (size_t i = 0; i < Invigilators.size(); i++) {
				for (size_t e : Invigilators[i].SupervisibleExams) {
					for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
						objectivewarm += x[i][e][r] * Invigilators[i].AvailabitiesTimeslots[Exams[e].TimeSlots[0]];
					}
				}
			}
			Model.setObjective(objectivewarm, GRB_MINIMIZE);
		}
		Model.optimize();
		Model.set(GRB_IntParam_OutputFlag, 0);

		// Report time
		auto end = std::chrono::high_resolution_clock::now();
		elapsed = std::chrono::duration_cast<std::chrono::seconds>(end - start);
		std::cout << "MCNFP Time: " << elapsed.count() << std::endl;

		// Try to improve using swaps
		std::cout << "\n\n";
		std::cout << "---------------------------" << std::endl;
		std::cout << "SWAP PHASE " << std::endl;
		std::cout << "Iter.\t Obj" << std::endl;
		std::cout << "---------------------------" << std::endl;
		swap(x, TimeSlots, Exams, Invigilators, Data, Model, ModelNumber);
		//Model.set(GRB_IntParam_OutputFlag, 1);

		// Save the starting solution
		saveSol(x, Invigilators, bestSol);

		// Report time
		end = std::chrono::high_resolution_clock::now();
		elapsed = std::chrono::duration_cast<std::chrono::seconds>(end - start);
		std::cout << "Swap Time: " << elapsed.count() << std::endl;
	} else if(ModelNumber > 1) {
		// Warm start monolithic IP solvers
		std::cout << "\n\n";
		std::cout << "Computing warm start..." << std::endl;
		std::cout << "\n\n";
		Model.optimize();
		std::vector<std::vector<int>> contacts(Invigilators.size(), std::vector<int>(Invigilators.size(), 0));
		std::vector<int> noSupervisions(Invigilators.size());
		std::cout << "\n\n";
		std::cout << "Warm start: " << computeContacts(x, Exams, Invigilators, Data, contacts, noSupervisions, ModelNumber) << std::endl;
		std::cout << "\n\n";
	}

	std::cout << "\n\nAdding contact reducing/maximizing variables..." << std::endl;


	// c_ij-variables
	// 1 iff invigilator i and j assigned together
	std::vector<std::vector<GRBVar>> c(Invigilators.size(), std::vector<GRBVar>(Invigilators.size()));
	{
		int cntr = 0;
		if(ModelNumber == 2 || ModelNumber == 3){
			for (size_t i = 0; i < Invigilators.size(); i++) {
				for (size_t j = i+1; j < Invigilators.size(); j++) {
					if (Data.PossibleContact[i][j]){
						std::stringstream vname;
						vname << "c_" << i << "_" << j << std::endl;
						c[i][j] = Model.addVar(0, 1, 0, GRB_BINARY, vname.str());
						cntr++;
					}
				}
			}
		}
		std::cout << "C_ij vars done: " << cntr << std::endl;
	}

	std::vector<GRBLinExpr> constraints;
	if(ModelNumber == 2)
	{
		// Model c_ij
		for (size_t e = 0; e < Exams.size(); e++)
		{
			for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++)
			{
				for (size_t i : Exams[e].PossibleInvigilators)
				{
					for (size_t j : Exams[e].PossibleInvigilators)
					{
						if (i < j && Data.PossibleContact[i][j])
						{
							std::stringstream cname;
							cname << "Checking_whether_invigilators_" << i + 1 << "_and_" << j + 1 << "_supervise_exam_" << e + 1 << "_together_in_room_" << r + 1 << std::endl;
							Model.addConstr(x[i][e][r] + x[j][e][r] - c[i][j] <= 1, cname.str());
						}
					}
				}
			}
		}
		std::cout << "C_ij cons done" << std::endl;
	}

	std::vector<std::vector<std::vector<GRBVar>>> c_e(Invigilators.size(), std::vector<std::vector<GRBVar>>(Invigilators.size(), std::vector<GRBVar>(Exams.size())));
	if(ModelNumber == 3)
	{
		int cntr=0;
		for (size_t e = 0; e < Exams.size(); e++)
		{
			for (auto &i : Exams[e].PossibleInvigilators)
			{
				for (auto &j : Exams[e].PossibleInvigilators)
				{
					if (i < j && Data.PossibleContact[i][j])
					{
						std::string vname = "c_" + std::to_string(i) + " _" + std::to_string(j) +  "_" + std::to_string(e);
						c_e[i][j][e] = Model.addVar(0, 1, 0, GRB_BINARY, vname);
						cntr++;

						// See Trick, M. Barták, R. & Milano, M. (Eds.) Formulations and Reformulations in Integer Programming Integration of AI and OR Techniques in Constraint Programming for Combinatorial Optimization Problems, Springer, 2005, 366-379. Section 2.
						//std::stringstream cname;
						//cname << "C_" << i+1 << "_" << j+1 << "_" << e << "_" << r << "_I" << std::endl;
						//Model.addConstr(c_e[i][j][e] <= x[i][e][r], cname.str());
						//cname << "C_" << i+1 << "_" << j+1 << "_" << e << "_" << r << "_J" << std::endl;
						//Model.addConstr(c_e[i][j][e] <= x[j][e][r], cname.str());

						//std::stringstream cname; 
						std::string cname = "Checking_whether_invigilators_" + std::to_string(i + 1) + "_and_" + std::to_string(j + 1) + "_supervise_exam_" + std::to_string(e + 1) + "_together";
						Model.addConstr(x[i][e][0] + x[j][e][0] >= 2 * c_e[i][j][e], cname);
						cntr++;
					}
				}
			}
		}
		std::cout << "C_ije vars and cons done: " << cntr << std::endl;

		// Model c_ij
		cntr=0;
		for (size_t i = 0; i < Invigilators.size(); i++) {
			for (size_t j = i + 1; j < Invigilators.size(); j++)
			{
				if (Data.PossibleContact[i][j])
				{
					GRBLinExpr Sum = 0;
					for (size_t e : Invigilators[i].SupervisibleExams)
					{

						//if (std::count(Invigilators[j].SupervisibleExams.begin(), Invigilators[j].SupervisibleExams.end(), e)){
						// Faster: the exam is supervisable by j if j is available during the time slot of e
						if(Invigilators[j].AvailabitiesTimeslots[Exams[e].TimeSlots[0]]){
							//assert(Exams[e].TimeSlots.size() == 1);
							//assert(std::count(Invigilators[j].SupervisibleExams.begin(), Invigilators[j].SupervisibleExams.end(), e) == 1);
							Sum += c_e[i][j][e];
						}
					}
					std::string cname = "Checking_whether_invigilators_" + std::to_string(i + 1) + "_and_" + std::to_string(j + 1) +  "_supervise_exams_together";
					Model.addConstr(c[i][j] <= Sum, cname);
					cntr++;
				}
			}
		}
		std::cout << "C_ij cons done: " << cntr << std::endl;
	}


	// Set objective
	GRBLinExpr obj = 0;


	if(ModelNumber ==1){
		// Preferences
		for (size_t i = 0; i < Invigilators.size(); i++) {
			for (size_t e : Invigilators[i].SupervisibleExams) {
				for (size_t r = 0; r < Exams[e].DemandRooms.size(); r++) {
					obj += x[i][e][r] * Invigilators[i].AvailabilitiesExam[e];
				}
			}
		}
		Model.setObjective(obj, GRB_MINIMIZE);
	} else if (ModelNumber == 2){
		// Contact Min
		for (size_t i = 0; i < Invigilators.size(); i++) {
			for (size_t j = i+1; j < Invigilators.size(); j++) {
				if(Data.PossibleContact[i][j]){
					obj += c[i][j];
				}
			}
		}

		Model.setObjective(obj, GRB_MINIMIZE);
	} else if (ModelNumber == 3){
		// Contact Max
		for (size_t i = 0; i < Invigilators.size(); i++) {
			for (size_t j = i+1; j < Invigilators.size(); j++) {
				if(Data.PossibleContact[i][j]){
					obj += c[i][j];
				}
			}
		}
		
		Model.setObjective(obj, GRB_MAXIMIZE);
	} else {
		std::cout << "No valid model number: " << ModelNumber << std::endl;
		std::abort();
	}



	std::cout << "\t\t" << std::endl;
	auto end = std::chrono::high_resolution_clock::now();
	elapsed = std::chrono::duration_cast<std::chrono::seconds>(end - start);
	std::cout << "Model constructed time: " << elapsed.count() << std::endl;

	std::cout << "\t\t" << std::endl;

	//Model.write("MCNFP.lp");

	if(!useHeur){
		std::cout << "\n\n-------------" << std::endl;
		std::cout << " OPTIMIZE IP " << std::endl;
		std::cout << "-------------\n\n" << std::endl;
		std::cout << "Optimize" << std::endl;
		Model.optimize();
	} else {
		std::cout << "\n\n-----------------------------------------------------------" << std::endl;
		std::cout << "Fix-and-optimize" << std::endl;
		std::cout << "Time (s.)\tObj\t\tOper\t\tSize" << std::endl;
		std::cout << "-----------------------------------------------------------" << std::endl;

		// Overall time limit for the optimization process
		int timeLimitSeconds = 600;

		// Time per subproblem
		Model.set(GRB_DoubleParam_TimeLimit, 30);

		int bestObjValue = (ModelNumber == 2 ? INT_MAX : 0);
		std::vector<double> destrSizes = {0.05, 0.01, 0.05};
		do {
			std::list<GRBVar*> fixedVars;
			int op = rand()%3;
			int destr = -1;
			if(op == 0){
				destr = std::max(1,(int) std::round(destrSizes[0]*Exams.size()));
				fixedVars = fixVarsExam(x, Exams, Invigilators, bestSol, destr);
			} else if (op == 1) {
				destr = std::max(1,(int) std::round(destrSizes[1]*TimeSlots.size()));
				fixedVars = fixVarsSlots(x, TimeSlots, Invigilators, bestSol, destr);
			} else {
				destr = std::max(1,(int) std::round(destrSizes[2]*Invigilators.size()));
				fixedVars = fixVarsInvigilators(x, Invigilators, bestSol, destr);
			}
			
			Model.optimize();
			

			// Save new solution if better
			if((ModelNumber == 2 && Model.get(GRB_DoubleAttr_ObjVal) < bestObjValue - EPS) || (ModelNumber == 3 && Model.get(GRB_DoubleAttr_ObjVal) > bestObjValue + EPS)){
				saveSol(x, Invigilators, bestSol);
				bestObjValue = Model.get(GRB_DoubleAttr_ObjVal);
			}

			// Logging
			auto end = std::chrono::high_resolution_clock::now();
			elapsed = std::chrono::duration_cast<std::chrono::seconds>(end - start);
			std::cout << elapsed.count() << "\t\t" << bestObjValue << "\t\t" << (op == 0  ? "Exams" : op == 1 ? "Slots" : "Inv") << "\t\t" << destrSizes[op] << std::endl;

			// Adjust destruction size
			if (Model.get(GRB_IntAttr_Status) == GRB_OPTIMAL) {
				// Increase destrSize
				if(op == 0){
					destrSizes[op] = std::min(destrSizes[0]+0.01, 1.0);
				} else if (op == 1) {
					destrSizes[op] = std::min(destrSizes[1]+0.01, 1.0);
				} else {
					destrSizes[op] = std::min(destrSizes[2]+0.01, 1.0);
				}
				
			} else {
				// Decrease destrsize
				if(op == 0){
					destrSizes[op] = std::max(destrSizes[0]-0.01, 0.01);
				} else if (op == 1) {
					destrSizes[op] = std::max(destrSizes[1]-0.01, 0.01);
				} else {
					destrSizes[op] = std::max(destrSizes[2]-0.01, 0.01);
				}	
			}

			// Release
			releaseVars(fixedVars);
		} while (elapsed.count() < timeLimitSeconds);
	}

	if(Model.get(GRB_IntAttr_SolCount) > 0){
		std::cout << "Objective: " << Model.get(GRB_DoubleAttr_ObjVal) << std::endl;
		std::cout << "Bound: " << Model.get(GRB_DoubleAttr_ObjBound) << std::endl;
		auto end = std::chrono::high_resolution_clock::now();
		auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(end - start);
		std::cout << "Total Time: " << elapsed.count() << std::endl;

		// Save the solution
		writeResults(GurobiEnvironment, Model, ModelNumber, Exams, Invigilators, x, solFile);
	}


	return;
}



