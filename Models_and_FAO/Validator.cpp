#include "Validator.h"

// Returns the total number of contacts, fixes vector contacts between invigilators and number of supervisions per inv
int computeContactsInput(std::vector<std::vector<int>>& xVars, std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, data_class& Data, std::vector<std::vector<int>>& contacts, std::vector<int>& noSupervisions, const int ModelNumber) {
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
	for (auto& cell : noSupervisions) {
		cell = 0;
	}
	// Compute objective, supervisions, and contacts
	int obj = 0;
	for (size_t e = 0; e < Exams.size(); e++)
	{
		for (size_t i : Exams[e].PossibleInvigilators)
		{
			if (xVars[i][e] == 0) continue;
			// i Assigned to e
			noSupervisions[i]++;
			for (size_t j : Exams[e].PossibleInvigilators)
			{
				if (i < j && xVars[j][e]> EPS)
				{
					if(ModelNumber == 2 || Invigilators[i].Group.compare(Invigilators[j].Group) != 0){
						// j also assigned to e
						if (contacts[i][j] == 0) obj++;
						contacts[i][j]++;
					}
				}
			}
		}	
	}
	return obj;

}

void solutionValidator(std::vector<invigilator_class>& Invigilators, std::vector<exam_class>& Exams, data_class& Data, const std::string solutionFile, const int ModelNumber) {
	//Read xVars from input
	// Construct the full file path
	std::string filePath = solutionFile;

	// Initialize xVars to zero
	std::vector<std::vector<int>> xVarsSol(Invigilators.size(), std::vector<int>(Exams.size(), 0));

	// Open the solution file
	std::ifstream file(filePath);
	if (!file.is_open()) {
		std::cerr << "Error: Could not open file " << filePath << std::endl;
		return;
	}

	//std::string line;
	//// Skip the header line
	//std::getline(file, line);

	//// Read each line of the file
	//while (std::getline(file, line)) {
	//	std::istringstream lineStream(line);
	//	std::string cell;

	//	// Read ExamID (first column)
	//	std::getline(lineStream, cell, '\t');
	//	int examIndex = std::stoi(cell) - 1; // Convert to zero-based index

	//	// Skip TimeSlot (second column)
	//	std::getline(lineStream, cell, '\t');

	//	// Process InvigilatorIDs
	//	while (std::getline(lineStream, cell, '\t')) {
	//		if (!cell.empty()) {
	//			int invigilatorID = std::stoi(cell);

	//			// Find the invigilator's index using std::find_if
	//			auto it = std::find_if(Invigilators.begin(), Invigilators.end(),
	//				[&invigilatorID](const invigilator_class& invigilator) {
	//					return invigilator.Number == invigilatorID;
	//				});

	//			if (it != Invigilators.end()) {
	//				int invigilatorIndex = std::distance(Invigilators.begin(), it);
	//				xVarsSol[invigilatorIndex][examIndex] = 1; // Assign invigilator to exam
	//			}
	//		}
	//	}
	//}

	//file.close();
	std::string line;

	// Skip the header line
	std::getline(file, line); // Assuming the first line is the header and should be skipped

	// Read each line of the file
	while (std::getline(file, line)) {
		if (line.empty()) continue; // Skip empty lines

		std::istringstream lineStream(line);
		std::string cell;

		try {
			// Read ExamID (first column)
			if (std::getline(lineStream, cell, ',')) {
				int examIndex = std::stoi(cell) - 1; // Convert to zero-based index

				// Skip TimeSlot (second column) 
				std::getline(lineStream, cell, ',');

				// Process InvigilatorIDs (remaining columns)
				while (std::getline(lineStream, cell, ',')) {
					if (!cell.empty()) {
						int invigilatorID = std::stoi(cell);

						// Find the invigilator's index using std::find_if
						auto it = std::find_if(Invigilators.begin(), Invigilators.end(),
							[&invigilatorID](const invigilator_class& invigilator) {
								return invigilator.Number == invigilatorID;
							});

						if (it != Invigilators.end()) {
							int invigilatorIndex = std::distance(Invigilators.begin(), it);
							xVarsSol[invigilatorIndex][examIndex] = 1; // Assign invigilator to exam
						}
						else {
							std::cerr << "Warning: Invigilator ID " << invigilatorID << " not found in line: " << line << std::endl;
						}
					}
				}
			}
			else {
				std::cerr << "Error: Missing ExamID column in line: " << line << std::endl;
			}
		}
		catch (const std::exception& e) {
			std::cerr << "Error processing line: " << line << ". Exception: " << e.what() << std::endl;
		}
	}

	// Check for duplicate invigilator names
	std::set<int> invigilatorNames;
	for (int i = 0; i < Invigilators.size(); i++) {
		if(invigilatorNames.count(Invigilators[i].Number)){
			std::cout << "WARNING: Invigilator " << Invigilators[i].Number << " present more than once" << std::endl;
		} else {
			invigilatorNames.insert(Invigilators[i].Number);
		}
	}

	// infValue should be 0 for the instance to be feasible
	int objValue = 0, infValue = 0;

	//Check C1: No overlapping exams
	for (int i = 0; i < Invigilators.size(); i++) {
		for (int e1 = 0; e1 < Exams.size(); e1++) {
			for (int e2 = e1+1; e2 < Exams.size(); e2++) {
				if (xVarsSol[i][e1] == 1 && xVarsSol[i][e2]==1) {
					if (Exams[e1].TimeSlots[0] == Exams[e2].TimeSlots[0]) {
						std::cout << "Violation of C1 (overlapping exams) for invigilator " <<i+1 << " (" << Invigilators[i].Number << ") in slot " << Exams[e1].TimeSlots[0] <<'\n';
						infValue++;
					}
				}
			}
		}
	}

	//Check C2: No exams during unavailable timeslots
	for (int i = 0; i < Invigilators.size(); i++) {
		for (int e = 0; e < Exams.size(); e++) {
			if (Invigilators[i].AvailabilitiesExam[e] < xVarsSol[i][e]) {
				std::cout << "Violation of C2 (availability) for invigilator " << i+1 << " (" << Invigilators[i].Number << ") and exam " << e+1 << '\n';
				infValue++;
			}
		}
	}

	//Check C3: Number of exams per invigilator should be between min and max limit
	for (int i = 0; i < Invigilators.size(); i++) {
		int count = 0;
		for (int e = 0; e < Exams.size(); e++) {
			count += xVarsSol[i][e];
		}
		if (count < Invigilators[i].MinimumWorkload) {
			std::cout << "Violation of C3 (" << count << " vs. minimum of " << Invigilators[i].MinimumWorkload << ") for invigilator " << i+1 << " (" << Invigilators[i].Number << ")" << '\n';
			infValue++;
		}
		else if(count> Invigilators[i].MaximumWorkload) {
			std::cout << "Violation of C3 (" << count << " vs. maximum of " << Invigilators[i].MinimumWorkload << ") for invigilator " << i+1 << " (" << Invigilators[i].Number << ")" << '\n';
			infValue++;
		}
	}

	//Check C5: Number invigilators per exam should be equal to d_e
	for (int e = 0; e < Exams.size(); e++){
		int count = 0;
		for (int i = 0; i < Invigilators.size(); i++) {
			count += xVarsSol[i][e];
		}
		if (count != Exams[e].Demand) {
			std::cout << "Violation of C5 (not enough or too much invigilators) for exam " << e+1 << '\n';
			infValue++;
		}
	}

	//Report contacts
	
	//Calculate contacts
	std::vector<int> noSupervisions(Invigilators.size());
	std::vector<std::vector<int>> contacts(Invigilators.size(), std::vector<int>(Invigilators.size(), 0));
	objValue = computeContactsInput(xVarsSol, Exams, Invigilators, Data, contacts, noSupervisions, ModelNumber);
	std::cout << "===================================" << std::endl;
	std::cout << (ModelNumber == 2 ? "MINIMIZATION" : "MAXIMIZATION") << std::endl;
	std::cout << "Infeasibility: " << infValue << std::endl;
	std::cout << "Objective: " << objValue << std::endl;
	std::cout << "===================================" << std::endl;
}
