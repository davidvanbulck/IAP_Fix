#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <random>
#include <string>
#include <algorithm>
#include <ctime>
#include <map>


// Structs for Exams and Invigilators
struct Exam {
    int id;
    int timeSlot;
    int room;
    int requiredInvigilators;
};

struct Invigilator {
    std::string id;
    double fte;
    int min;
    int max;
    std::vector<int> preferences;  // Stores preferences for each timeslot
    int assignedExams = 0;         // Tracks how many exams the invigilator has been assigned to
    std::map<int, int> rankedPreferences;
};

// Read the input data file
void readInputFile(const std::string& filename, std::vector<Exam>& exams, std::vector<Invigilator>& invigilators, int& numTimeSlots) {
    std::ifstream infile(filename);
    std::string line;

    // Skip the header for exams section
    std::getline(infile, line);  // Skip header of exam section

    bool readingExams = true;
    while (std::getline(infile, line)) {
        // Check if we should switch to invigilator data
        if (line.find("Invigilator") != std::string::npos) {
            // Calculate the number of time slots by counting "TS" columns in the header row
            std::stringstream headerStream(line);
            std::string column;
            numTimeSlots = 0;
            while (std::getline(headerStream, column, ',')) {
                if (column.find("TS") != std::string::npos) {
                    numTimeSlots++;  // Count columns with "TS"
                }
            }
            // Skip the header line that contains column names for invigilators
            std::getline(infile, line);
            readingExams = false;  // Switch to reading invigilator data
        }

        if (readingExams) {
            // Read exam data
            std::stringstream ss(line);
            Exam exam;
            char comma;
            ss >> exam.id >> comma >> exam.timeSlot >> comma >> exam.room >> comma >> exam.requiredInvigilators;
            exams.push_back(exam);
        }
        else {
            // Read invigilator data
            std::stringstream ss(line);
            Invigilator invigilator;
            std::string field;

            // Read invigilator details: ID, FTE, Min, Max
            std::getline(ss, invigilator.id, ','); // Read invigilator ID
            std::getline(ss, field, ','); // Read FTE
            invigilator.fte = std::stod(field);  // Convert FTE from string to double
            std::getline(ss, field, ','); // Read Min
            invigilator.min = std::stoi(field);  // Convert Min from string to int
            std::getline(ss, field, ','); // Read Max
            invigilator.max = std::stoi(field);  // Convert Max from string to int

            // You can add additional parsing if there are more attributes

            invigilators.push_back(invigilator);  // Add invigilator to the list
        }

    }

    infile.close();
}

void generateFeasiblePreferences(std::vector<Exam>& exams, std::vector<Invigilator>& invigilators, int numTimeSlots) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, numTimeSlots);

    // Outer loop: Iterate over all exams
    for (int i = 0; i < exams.size(); i++) {
        Exam& exam = exams[i]; // Reference for simplicity
        int remainingInvigilators = exam.requiredInvigilators;

        // Lists of invigilators to manage assignment
        std::vector<int> invigilatorsNeedingExams;
        std::vector<int> invigilatorsWithCapacity;

        // Populate lists initially
        for (int j = 0; j < invigilators.size(); j++) {
            Invigilator& invigilator = invigilators[j]; // Reference for simplicity

            if (invigilator.assignedExams < invigilator.max) {
                if (invigilator.assignedExams < invigilator.min) {
                    invigilatorsNeedingExams.push_back(j); // Store index
                }
                else {
                    invigilatorsWithCapacity.push_back(j); // Store index
                }
            }
        }

        // Shuffle both lists for randomness
        std::shuffle(invigilatorsNeedingExams.begin(), invigilatorsNeedingExams.end(), gen);
        std::shuffle(invigilatorsWithCapacity.begin(), invigilatorsWithCapacity.end(), gen);

        // Try to assign invigilators until the required number is met
        while (remainingInvigilators > 0) {
            bool assigned = false;

            // First, assign from invigilators who need more exams
            for (int k = 0; k < invigilatorsNeedingExams.size() && remainingInvigilators > 0; k++) {
                int index = invigilatorsNeedingExams[k];
                Invigilator& invigilator = invigilators[index]; // Access by index

                // Check if invigilator is free at this exam's time slot
                if (std::find(invigilator.preferences.begin(), invigilator.preferences.end(), exam.timeSlot) == invigilator.preferences.end()) {
                    // Assign invigilator to this exam
                    invigilator.assignedExams++;
                    invigilator.preferences.push_back(exam.timeSlot);
                    remainingInvigilators--;
                    assigned = true;

                    // Update lists dynamically
                    invigilatorsNeedingExams.erase(invigilatorsNeedingExams.begin() + k);
                    k--; // Adjust index
                }
            }

            // If still needed, assign from invigilators with capacity
            for (int k = 0; k < invigilatorsWithCapacity.size() && remainingInvigilators > 0; k++) {
                int index = invigilatorsWithCapacity[k];
                Invigilator& invigilator = invigilators[index]; // Access by index

                // Check if invigilator is free at this exam's time slot
                if (std::find(invigilator.preferences.begin(), invigilator.preferences.end(), exam.timeSlot) == invigilator.preferences.end()) {
                    // Assign invigilator to this exam
                    invigilator.assignedExams++;
                    invigilator.preferences.push_back(exam.timeSlot);
                    remainingInvigilators--;
                    assigned = true;

                    // Update lists dynamically
                    invigilatorsWithCapacity.erase(invigilatorsWithCapacity.begin() + k);
                    k--; // Adjust index
                }
            }

            // If no assignment was possible, we cannot proceed
            if (!assigned) {
                std::cout << "Error: Not enough available invigilators for exam " << exam.id << std::endl;
                return;
            }
        }
    }

    // Print out the preferences of all invigilators
    std::cout << "Final invigilator assignments:\n";
    for (int i = 0; i < invigilators.size(); i++) {
        const Invigilator& invigilator = invigilators[i];
        std::cout << "Invigilator " << invigilator.id << ":";
        for (int j = 0; j < invigilator.preferences.size(); j++) {
            std::cout << " " << invigilator.preferences[j];
        }
        std::cout << " (Total: " << invigilator.assignedExams << ")\n";
    }
}




// Function to generate random preferences for invigilators after feasibility is ensured
void generateRandomPreferences(std::vector<Invigilator>& invigilators, int numTimeSlots) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, numTimeSlots-1);

    // Step 1: Find the invigilator with the most exams assigned
    int maxAssignedExams = 0;
    for (int i = 0; i < invigilators.size(); i++) {
        if (invigilators[i].assignedExams > maxAssignedExams) {
            maxAssignedExams = invigilators[i].assignedExams;
        }
    }

    // Step 2: Report and get user input
    std::cout << "The invigilator with the most exams assigned has " << maxAssignedExams << " preferences.\n";
    std::cout << "Enter the total number of preferences each invigilator should have: ";
    int userDefinedPreferences;
    std::cin >> userDefinedPreferences;

    // Step 3: Ensure preferences are filled up to the required number
    for (int i = 0; i < invigilators.size(); i++) {
        int currentPreferences = invigilators[i].preferences.size();
        int targetPreferences = std::max(userDefinedPreferences, maxAssignedExams);

        while (currentPreferences < targetPreferences) {
            int randomSlot = dist(gen);

            // Ensure no duplicate timeslots in preferences
            if (std::find(invigilators[i].preferences.begin(), invigilators[i].preferences.end(), randomSlot) == invigilators[i].preferences.end()) {
                invigilators[i].preferences.push_back(randomSlot);
                currentPreferences++;
            }
        }

        // Step 4: Randomly rank preferences
        std::shuffle(invigilators[i].preferences.begin(), invigilators[i].preferences.end(), gen);

        // Step 5: Assign ranks to preferences (1 = most preferred, etc.)
        for (int j = 0; j < invigilators[i].preferences.size(); j++) {
            invigilators[i].rankedPreferences[invigilators[i].preferences[j]] = j + 1;
        }
    }

    // Step 6: Print the preferences for verification
    for (int i = 0; i < invigilators.size(); i++) {
        std::cout << "Invigilator " << invigilators[i].id << " preferences:\n";
        for (auto& preference : invigilators[i].preferences) {
            std::cout << "  Timeslot: " << preference
                << ", Rank: " << invigilators[i].rankedPreferences[preference] << "\n";
        }
    }
}


void writePreferencesToFile(const std::string& filename, const std::vector<Invigilator>& invigilators, int numTimeSlots) {
    std::ofstream outfile(filename);
    outfile << "Invigilator,FTE,Min,Max";

    // Write column headers for time slots (TS 1, TS 2, ..., TS numTimeSlots)
    for (int i = 1; i <= numTimeSlots; ++i) {
        outfile << ",TS " << i;
    }
    outfile << "\n";

    // Iterate through each invigilator to write their preferences
    for (const auto& invigilator : invigilators) {
        outfile << invigilator.id << "," << invigilator.fte << "," << invigilator.min << "," << invigilator.max;

        // For each time slot (1 to numTimeSlots), check if the invigilator has a ranked preference
        for (int i = 0; i < numTimeSlots; i++) {
            // Convert to 1-based indexing when writing the output
            int adjustedTimeSlot = i + 1;  // Adjust from 0-based to 1-based index

            // Check if the invigilator has a rank for this timeslot
            if (invigilator.rankedPreferences.find(i) != invigilator.rankedPreferences.end()) {
                // If a rank exists, write the rank for this timeslot
                outfile << "," << invigilator.rankedPreferences.at(i);
            }
            else {
                // If no preference is found for this timeslot, write "0"
                outfile << ",0";
            }
        }
        outfile << std::endl;
    }

    outfile.close();
}



int main() {
    std::string inputFilename = "Input.csv";
    std::string outputFilename = "output.csv";
    std::vector<Exam> exams;
    std::vector<Invigilator> invigilators;
    int numTimeSlots = 0;

    readInputFile(inputFilename, exams, invigilators, numTimeSlots);
    generateFeasiblePreferences(exams, invigilators, numTimeSlots);
    generateRandomPreferences(invigilators, numTimeSlots);
    writePreferencesToFile(outputFilename, invigilators, numTimeSlots);

    std::cout << "Preferences have been generated and saved to " << outputFilename << std::endl;

    return 0;
}
