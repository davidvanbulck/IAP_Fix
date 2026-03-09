#pragma once

//Include my header files for objects
#include "Exams.h"
#include "Invigilators.h"
#include "TimeSlots.h"

#include "Data.h"
//Include external header files
#include <algorithm>
#include "gurobi_c++.h"

void readInputFile(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& TimeSlots, const std::string fileName);

//void readexamfile(std::vector<exam_class>& Exams);

void calculatedata(std::vector<exam_class>& Exams, data_class& Data, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& Time_slots, const int ModelNumber);

//void readinvigilatorfile(std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& Time_slots);

void writeInfeasibilityFile(GRBEnv& GurobiEnvironment, GRBModel& Model, int& Model_Number);

//void writeResults(GRBEnv& GurobiEnvironment, GRBModel& Model, int& Model_Number);

void writeResults(GRBEnv& GurobiEnvironment, GRBModel& Model, const int& ModelNumber,
    const std::vector<exam_class>& Exams,
    const std::vector<invigilator_class>& Invigilators,
    const std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
    const std::string fileName
    );

void initializetimeslots(std::vector<exam_class>& Exams, std::vector<time_slot_class>& Time_slots);

void matchexamsandtimeslots(std::vector<exam_class>& Exams, std::vector<time_slot_class>& Time_slots);

void matchinvigilatorsandtimeslots(std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& Time_slots);

void matchinvigilatorsandexams(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& Time_slots);

void adjustPreferences(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& TimeSlots, data_class& Data, int& ModelNumber, int& RunHeuristicsWithModel);
