#pragma once
#ifdef __linux__
#define OS_Windows 0
#else
#define OS_Windows 1
#endif

#define BASEMODEL					1
#define CONTACTMINIMIZATIONMODEL	2
#define CONTACTMAXIMIZATIONMODEL	3
#define FAIRNESSMODELLOAD			4
#define FAIRNESSMODELPREFERENCES	5

// Include my header files for objects
#include "Exams.h"
#include "Invigilators.h"
#include "TimeSlots.h"
#include "Data.h"
#include "Algorithm_functions.h"



// Include external header files
#include "gurobi_c++.h"
#include <chrono>
#include <numeric>
#include "Data_functions.h"

// Running the model
int runModelNico(int ModelNumber, std::vector<invigilator_class> &Invigilators, std::vector<exam_class> &Exams, std::vector<time_slot_class> &TimeSlots, data_class &Data, int RunHeuristicsWithModel, std::string solFile);

// Naming
void setModelName(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber);

// Variables
void addAssignmentVariables(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addUnderstaffingVariables(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<GRBVar>>& Understaffing,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addContactVariablesMinimization(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<GRBVar>>& Contacts,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addContactVariablesMaximization(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<GRBVar>>& Contacts,
    std::vector<std::vector<std::vector<std::vector<GRBVar>>>>& ContactsExam,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);


void addFairnessVariables(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<GRBVar>>& FairnessOver, std::vector<std::vector<GRBVar>>& FairnessUnder,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

// Constraints
void addInvigilatorTimeConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addExamRoomDemandConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<GRBVar>>& Understaffing,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addExamDemandConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<GRBVar>>& Understaffing,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addInvigilatorWorkloadConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addInvigilatorContactConstraintsMinimization(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators,
    std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<GRBVar>>& Contacts,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addInvigilatorContactConstraintsMaximization(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators,
    std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<GRBVar>>& Contacts,
    std::vector<std::vector<std::vector<std::vector<GRBVar>>>>& ContactsExam,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);


void addInvigilatorLoadFairnessConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<GRBVar>>& FairnessOver,
    std::vector<std::vector<GRBVar>>& FairnessUnder,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

void addInvigilatorPreferenceFairnessConstraints(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators,
    std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<GRBVar>>& FairnessOver,
    std::vector<std::vector<GRBVar>>& FairnessUnder,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);

// Objectives
void setObjective(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber,
    std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams,
    std::vector<time_slot_class>& Time_slots, data_class& Data,
    std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    std::vector<std::vector<GRBVar>>& Understaffing,
    std::vector<std::vector<GRBVar>>& Contacts,
    std::vector<std::vector<GRBVar>>& FairnessOver,
    std::vector<std::vector<GRBVar>>& FairnessUnder,
    std::vector<std::vector<int>>& dummyreoptimize,
    std::vector<std::vector<std::vector<int>>>& IncumbentSolution);
