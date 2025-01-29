#include <vector>

#include <sstream>

//Include my header files for objects
#include "Exams.h"
#include "Invigilators.h"
#include "TimeSlots.h"

//Include my header files for function outsourcing
#include "MCNFP.h"
#include "Validator.h"




int main(int argc,
	char* argv[])
{

	// PROGRAM PARAMETERS
	bool MCNFP = 1;
	int ModelNumber = 1;
  	std::string fileName = "Data/Input.csv";  // The combined file now contains both exam and invigilator data
	std::string solutionFile = "Data/solutionFile.csv"; // File with solution to be checked by invigilator
	std::cout << "To use as heuristic: --instance .. --mcnfp .. --model .. --heur .." << std::endl;
	std::cout << "To use as validator: --instance .. --solution .. --model [2=Min, 3=Max] --validator 1" << std::endl;
	std::cout << "--model: 1 = preferences, 2 = contact min, 3 = contact max"  << std::endl;
	int RunHeuristicsWithModel = 0;
	bool validator = 0;

	// INPUT PARAMS
	for (int i = 1; i < argc; ++i) {
		std::string arg = argv[i];
		if (arg == "--instance" && (i + 1) < argc) {
			fileName = argv[++i];
		} else if(arg == "--mcnfp" && (i + 1) < argc) {
			MCNFP = std::atoi(argv[++i]);
		} else if(arg == "--model" && (i + 1) < argc) {
			ModelNumber = std::atoi(argv[++i]);
		} else if(arg == "--heur" &&  (i + 1) < argc) {
			RunHeuristicsWithModel = std::atoi(argv[++i]);
		} else if(arg == "--solution" &&  (i + 1) < argc) {
			solutionFile = argv[++i];
		} else if(arg == "--validator" &&  (i + 1) < argc) {
			validator = argv[++i];
		} else {
			std::cerr << "Unknown argument: " << arg << std::endl;
			return 1;
		}
	}

	// INPUT CHECKS
	if(RunHeuristicsWithModel != 0){
		if(ModelNumber != 1 && !MCNFP){
			std::cout << "Heuristics require to warm start with model 1" << std::endl;
			std::abort();
		}
		if(RunHeuristicsWithModel != 2 && RunHeuristicsWithModel != 3 && !MCNFP){
			std::cout << "Heuristic only ment to be used wih model 2 or 3" << std::endl;
			std::abort();
		}
	}

	// READ INPUT
	std::vector<invigilator_class> Invigilators;
	std::vector<exam_class> Exams;
	std::vector<time_slot_class> TimeSlots;
	data_class Data;
	readInputFile(Exams, Invigilators, TimeSlots, fileName);
	
	// REDUNDANT DATA CLASSES	
	matchexamsandtimeslots(Exams, TimeSlots);
	matchinvigilatorsandtimeslots(Invigilators, TimeSlots);
	matchinvigilatorsandexams(Exams, Invigilators, TimeSlots);
	calculatedata(Exams, Data, Invigilators, TimeSlots, ModelNumber);

	// RUN PROGRAM
	if(validator){
		// VALIDATOR
		solutionValidator(Invigilators, Exams, Data, solutionFile, ModelNumber);
		return 0;
	} else {
		// ALGORITHM
		computeBound(Exams, Invigilators, TimeSlots, ModelNumber);
		if(MCNFP){
			if (ModelNumber > 1 && RunHeuristicsWithModel > 0)
			{
				adjustPreferences(Exams, Invigilators, TimeSlots, Data, ModelNumber, RunHeuristicsWithModel);
			}
			createMCNFP(Exams, Invigilators, TimeSlots, Data, ModelNumber, RunHeuristicsWithModel, solutionFile);
		}
	}

	// Ensure a return value for all paths
	return 0;
}
