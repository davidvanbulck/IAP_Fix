// Include external header files
#include "gurobi_c++.h"
#include <chrono>
#include <numeric>
#include <vector>
#include <queue>
#include <algorithm>
#include <list>
#include <set>
#include <sstream>
#include "limits.h"
#include "assert.h"
#include "math.h"

//Include my header files for objects
#include "Exams.h"
#include "Invigilators.h"
#include "TimeSlots.h"
#include "Data.h"
#include "Data_functions.h"

// A very small number (rounding errors: RC_EPS is considered as 0)
#define EPS 1.0e-6  

// Create separate models
void computeBound(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& Time_slots, const int ModelNumber);
void createMCNFP(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& Time_slots, data_class& Data, const int ModelNumber, bool useHeur, std::string solFile);


