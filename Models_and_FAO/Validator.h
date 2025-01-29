#pragma once
#ifdef __linux__
#define OS_Windows 0
#else
#define OS_Windows 1
#endif

// Include my header files for objects
#include "Exams.h"
#include "MCNFP.h"
#include "Invigilators.h"
#include "TimeSlots.h"
#include "Data.h"
#include "Algorithm_functions.h"
#include <vector>
#include <fstream>

// Validator
void solutionValidator(std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, data_class& Data, const std::string solutionFile, const int ModelNumber);
int computeContactsInput(std::vector<std::vector<int>>& xVars, std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, data_class& Data, std::vector<std::vector<int>>& contacts, std::vector<int>& noSupervisions, const int ModelNumber);
