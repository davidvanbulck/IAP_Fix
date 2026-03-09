#pragma once
//Include external header files
#include "gurobi_c++.h"
#include "Model_functions.h"
//#include <algorithm>
#include <random>

void setGurobiParameters(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber, double& Time);

void FixAndOptimizeHeuristic(GRBEnv& GurobiEnvironment, int Model_Number, double ElapsedTime, std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, std::vector<time_slot_class>& Time_slots, data_class& Data, std::vector<std::vector<std::vector<int>>> IncumbentSolution);

std::vector<std::vector<int>> SelectReoptimization(int Iteration, int ModelNumber, std::vector<exam_class>& Exams, std::vector<time_slot_class>& TimeSlots, std::vector<std::vector<std::vector<int>>> IncumbentSolution);