#include <cstdio>
#include <iostream>
#include <sstream>
#include <fstream>


//Include my header files for objects
#include "Exams.h"
#include "Invigilators.h"
#include "TimeSlots.h"

//Include my header files for function outsourcing
#include "Data_functions.h"

//Include external header files
#include "gurobi_c++.h"

//void readexamfile(std::vector<exam_class>& Exams)
//{
//    //std::cout << "Hello, the read file function has been called." << std::endl;
//
//    ////EXAM DATA
//    std::string lineexam;
//
//    std::ifstream selectedexamfile;
//    std::stringstream directoryexam;
//    //directoryexam << "Data/" << "Exams_Inv" << nInv << "Ex" << nEx << "TS" << nTS << "METS" << METS << "MR" << MR << "NP" << nPr << "_" << Dataset << ".csv";
//    //directoryexam << "Data/" << "ITC2007/Exam_Data_ITC2007_set1.csv";
//    directoryexam << "Data/Exam_Data.csv";
//    selectedexamfile.open(directoryexam.str());
//    if (!selectedexamfile)
//    {
//        std::cout << "Could not find exam file" << std::endl;
//        return;
//    }
//    else
//    {
//        //Jump description line
//        getline(selectedexamfile, lineexam, '\n');
//        while (getline(selectedexamfile, lineexam, ','))
//        {
//            int examnumber = stoi(lineexam);
//            std::cout << "Read exam " << examnumber << std::endl;
//            if (Exams.size() > 0 && examnumber == Exams[Exams.size() - 1].Number) // If exam already exists, add room
//            {
//                getline(selectedexamfile, lineexam, ','); // Fetch first time slot
//                getline(selectedexamfile, lineexam, ','); // Fetch second time slot
//                getline(selectedexamfile, lineexam, ','); // Fetch third time slot
//
//                getline(selectedexamfile, lineexam, ','); // Fetch room
//                getline(selectedexamfile, lineexam, '\n'); // Fetch number supervisors
//                Exams[Exams.size() - 1].DemandRooms.push_back(stoi(lineexam));
//                Exams[Exams.size() - 1].Demand += stoi(lineexam);
//            }
//            else // If exam does not yet exist, add exam
//            {
//                exam_class newexam;
//                Exams.push_back(newexam);
//                Exams[Exams.size() - 1].Number = examnumber;
//                getline(selectedexamfile, lineexam, ','); // Fetch first time slot
//                Exams[Exams.size() - 1].TimeSlots.push_back(stoi(lineexam) - 1);
//                getline(selectedexamfile, lineexam, ','); // Fetch second time slot
//                if (lineexam.size() > 0)
//                {
//                    Exams[Exams.size() - 1].TimeSlots.push_back(stoi(lineexam) - 1);
//                }
//                getline(selectedexamfile, lineexam, ','); // Fetch third time slot
//                if (lineexam.size() > 0)
//                {
//                    Exams[Exams.size() - 1].TimeSlots.push_back(stoi(lineexam) - 1);
//                }
//
//                getline(selectedexamfile, lineexam, ','); // Fetch room
//                getline(selectedexamfile, lineexam, '\n'); // Fetch number supervisors
//                Exams[Exams.size() - 1].DemandRooms.push_back(stoi(lineexam));
//                Exams[Exams.size() - 1].Demand += stoi(lineexam);
//            }
//        }
//    }
//}

//void readexamfile(std::vector<exam_class>& Exams)
//{
//    std::string lineexam;
//
//    std::ifstream selectedexamfile;
//    std::stringstream directoryexam;
//    directoryexam << "Data/" << "Exam_Data.csv";
//    selectedexamfile.open(directoryexam.str());
//
//    if (!selectedexamfile)
//    {
//        std::cout << "Could not find exam file" << std::endl;
//        return;
//    }
//    else
//    {
//        // Jump description line (header)
//        getline(selectedexamfile, lineexam, '\n');
//
//        while (getline(selectedexamfile, lineexam, ','))
//        {
//            int examnumber = stoi(lineexam); // Fetch Exam Number
//
//            // Skip the Department column
//            getline(selectedexamfile, lineexam, ',');
//
//            if ((Exams).size() > 0 && examnumber == (Exams)[(Exams).size() - 1].Number) // If exam already exists, add room
//            {
//                getline(selectedexamfile, lineexam, ','); // Fetch first time slot
//                getline(selectedexamfile, lineexam, ','); // Fetch second time slot
//                getline(selectedexamfile, lineexam, ','); // Fetch third time slot
//
//                getline(selectedexamfile, lineexam, ','); // Fetch Room ID
//                int roomId = stoi(lineexam);
//
//                getline(selectedexamfile, lineexam, '\n'); // Fetch Invigilators Required
//                int invigilatorsRequired = stoi(lineexam);
//
//                // Add Room ID and Invigilators Required
//                (Exams)[(Exams).size() - 1].DemandRooms.push_back(roomId);
//                (Exams)[(Exams).size() - 1].Demand += invigilatorsRequired;
//
//            }
//            else // If exam does not yet exist, add exam
//            {
//                exam_class newexam;
//                newexam.Number = examnumber;
//                (Exams).push_back(newexam);
//
//                getline(selectedexamfile, lineexam, ','); // Fetch first time slot
//                (Exams)[(Exams).size() - 1].TimeSlots.push_back(stoi(lineexam) - 1);
//
//                getline(selectedexamfile, lineexam, ','); // Fetch second time slot
//                if (lineexam.size() > 0)
//                {
//                    (Exams)[(Exams).size() - 1].TimeSlots.push_back(stoi(lineexam) - 1);
//                }
//
//                getline(selectedexamfile, lineexam, ','); // Fetch third time slot
//                if (lineexam.size() > 0)
//                {
//                    (Exams)[(Exams).size() - 1].TimeSlots.push_back(stoi(lineexam) - 1);
//                }
//
//                getline(selectedexamfile, lineexam, ','); // Fetch Room ID
//                int roomId = stoi(lineexam);
//                (Exams)[(Exams).size() - 1].DemandRooms.push_back(roomId);
//
//                getline(selectedexamfile, lineexam, '\n'); // Fetch Invigilators Required
//                int invigilatorsRequired = stoi(lineexam);
//                (Exams)[(Exams).size() - 1].Demand += invigilatorsRequired;
//            }
//        }
//    }
//}



void readInputFile(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& TimeSlots, const std::string fileName)
{
    std::ifstream selectedinputfile;
    std::stringstream directoryexam;
    directoryexam << fileName;  // The combined file now contains both exam and invigilator data
    selectedinputfile.open(directoryexam.str());

    if (!selectedinputfile)
    {
        std::cout << "Could not find input file" << std::endl;
	std::abort();
        return;
    }

    std::string line;
    bool readingExams = true;  // Flag to determine if we're reading exam data or invigilator data

    // Skip the header line of the exam data
    getline(selectedinputfile, line, '\n');

    // Read the file line by line
    while (getline(selectedinputfile, line))
    {
        // Check if we should switch to invigilator data at the start of each line
        if (line.find("Invigilator") != std::string::npos)
        {
            // Skip this line containing "Invigilator" and read invigilator data from the next line
            getline(selectedinputfile, line);  // Read the next line to start processing invigilators

            // Call initializeTimeSlots after reading all the exam data
            initializetimeslots(Exams, TimeSlots);  // Initialize time slots after reading exam data

            readingExams = false;  // Switch to reading invigilator data
            // Do not continue here, as we need to process the current line (the first invigilator)
        }

        // If we are reading exams
        if (readingExams)
        {
            std::stringstream ss(line);
            std::string cell;

            int examnumber;
            getline(ss, cell, ',');
            examnumber = std::stoi(cell);  // Read Exam number

            // Check if the exam already exists in the Exams vector
            if (Exams.size() > 0 && examnumber == Exams[Exams.size() - 1].Number)
            {
                // Skip Time Slot and Room columns
                getline(ss, cell, ','); // Skip Time Slot
                getline(ss, cell, ','); // Skip Room
                getline(ss, cell, '\n'); // Read Invigilators Required

                // Add invigilator demand
                Exams[Exams.size() - 1].DemandRooms.push_back(std::stoi(cell)); // Store invigilator demand
                Exams[Exams.size() - 1].Demand += std::stoi(cell); // Update total demand
            }
            else
            {
                // Create a new exam entry
                exam_class newexam;
                newexam.Number = examnumber;

                // Read the Time Slot (assuming only one time slot now)
                getline(ss, cell, ',');
                newexam.TimeSlots.push_back(std::stoi(cell)); 

                // Skip the Room column
                getline(ss, cell, ',');

                // Read Invigilators Required
                getline(ss, cell, '\n');
                newexam.DemandRooms.push_back(std::stoi(cell)); // Store invigilator demand
                newexam.Demand += std::stoi(cell); // Update total demand

                // Add the new exam to the Exams vector
                Exams.push_back(newexam);
            }
        }
        // If we are reading invigilator data
        else
        {
            invigilator_class newinvigilator;

            // Read Invigilator number
            std::stringstream ss(line);
            std::string cell;
            getline(ss, cell, ',');
            newinvigilator.Number = std::stoi(cell);

            // Read invigilator group
            getline(ss, cell, ',');
            newinvigilator.Group = cell;

            // Skip the FTE column (second column)
            getline(ss, cell, ',');

            // Read Min and Max, and store them in MinimumWorkload and MaximumWorkload
            getline(ss, cell, ',');
            newinvigilator.MinimumWorkload = std::stoi(cell);  // Save the Min value to MinimumWorkload
            getline(ss, cell, ',');
            newinvigilator.MaximumWorkload = std::stoi(cell);  // Save the Max value to MaximumWorkload

            // Read preferences for TimeSlots (TS columns)
            //std::cout << "Time Slot Preferences: ";
            //while (getline(ss, cell, ','))
            //{
            //    // Handle empty cells or 'x' (unavailable)
            //    if (cell == "0" || cell.empty() || cell == "x" || cell == "X")
            //    {
            //        newinvigilator.AvailabitiesTimeslots.push_back(0);  // Unavailable TimeSlot
            //    }
            //    else
            //    {
            //        int preference = std::stoi(cell);  // Store the preference directly without modification
            //        newinvigilator.AvailabitiesTimeslots.push_back(preference);
            //    }

            //    // Print the saved preference for debugging
            //    std::cout << newinvigilator.AvailabitiesTimeslots.back() << " ";
            //}
            //std::cout << std::endl;  // End of preference list printout

            //// Add the new invigilator to the list
            //Invigilators.push_back(newinvigilator);

            //// Print the saved invigilator data after adding
            //std::cout << "Saved Invigilator ID: " << newinvigilator.Number << std::endl;
            //std::cout << "Saved Preferences: ";
            //for (const auto& preference : newinvigilator.AvailabitiesTimeslots)
            //{
            //    std::cout << preference << " ";
            //}
            //std::cout << std::endl;
            // Assume `numColumns` is provided from another part of the code
            int numColumns = TimeSlots.size();

            //std::cout << "Time Slot Preferences: ";
            int columnIndex = 0;
            while (getline(ss, cell, ',') && columnIndex < numColumns)
            {
                // Handle empty cells or 'x' (unavailable)
                if (cell == "0" || cell.empty() || cell == "x" || cell == "X")
                {
                    newinvigilator.AvailabitiesTimeslots.push_back(0);  // Unavailable TimeSlot
                }
                else
                {
                    int preference = std::stoi(cell);  // Store the preference directly without modification
                    newinvigilator.AvailabitiesTimeslots.push_back(preference);
                }

                // Print the saved preference for debugging
                //std::cout << newinvigilator.AvailabitiesTimeslots.back() << " ";
                columnIndex++;
            }

            // Handle remaining columns if the input had fewer than `numColumns`
            while (columnIndex < numColumns)
            {
                newinvigilator.AvailabitiesTimeslots.push_back(0);  // Default value for missing columns
                //std::cout << 0 << " ";
                columnIndex++;
            }


            //std::cout << std::endl;  // End of preference list printout

            // Add the new invigilator to the list
            Invigilators.push_back(newinvigilator);

//            // Print the saved invigilator data after adding
//            std::cout << "Saved Invigilator ID: " << newinvigilator.Number << std::endl;
//            std::cout << "Saved Preferences: ";
//            for (const auto& preference : newinvigilator.AvailabitiesTimeslots)
//            {
//                std::cout << preference << " ";
//            }
//            std::cout << std::endl;

        }
    }

    selectedinputfile.close();  // Close the file
}



void initializetimeslots(std::vector<exam_class>& Exams, std::vector<time_slot_class>& Time_slots)
{
    int numbertimeslots = 0;
    for (size_t e = 0; e < Exams.size(); e++)
    {
        for (size_t t = 0; t < Exams[e].TimeSlots.size(); t++)
        {
            if (Exams[e].TimeSlots[t] + 1 > numbertimeslots)
            {
                numbertimeslots = Exams[e].TimeSlots[t];
            }
        }
    }
    for (size_t t = 0; t <= numbertimeslots; t++)
    {
        time_slot_class newtimeslots;
        Time_slots.push_back(newtimeslots);
        Time_slots[t].Number = t;
        //std::cout << "Initialize time slots" << t << std::endl;
    }
    return;
}

void matchexamsandtimeslots(std::vector<exam_class>& Exams, std::vector<time_slot_class>& Time_slots)
{
    for (size_t e = 0; e < Exams.size(); e++)
    {
        //std::cout << "looking at exam " << e + 1 << std::endl;
        for (size_t t = 0; t < Exams[e].TimeSlots.size(); t++)
        {
            //std::cout << "time slot " << t << " of this exam" << std::endl;
            //std::cout << "which corresponds to time slot " << Exams[e].TimeSlots[t]+1 << std::endl;
            Time_slots[Exams[e].TimeSlots[t]].ExamsInTimeslot.push_back(e);
        }
    }
    return;
}

void matchinvigilatorsandtimeslots(std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& Time_slots)
{
    for (size_t i = 0; i < Invigilators.size(); i++)
    {
        for (size_t t = 0; t < Invigilators[i].AvailabitiesTimeslots.size(); t++)
        {
            if (Invigilators[i].AvailabitiesTimeslots[t] > 0)
            {
                Time_slots[t].InvigilatorsInTimeslot.push_back(i);
            }
        }
    }
    return;
}

void matchinvigilatorsandexams(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& Time_slots)
{
    for (size_t t = 0; t < Time_slots.size(); t++)
    {
        for (size_t i = 0; i < Invigilators.size(); i++)
        {
            std::vector<int> newvector;
            Time_slots[t].ExamsInTimeslotSupervisibleByInvigilator.push_back(newvector);
        }
    }

    for (size_t e = 0; e < Exams.size(); e++)
    {
        for (size_t i = 0; i < Invigilators.size(); i++)
        {
            bool available = true;
            double pref = 0.0;
            for (size_t t = 0; t < Exams[e].TimeSlots.size(); t++)
            {

		    // TODO TODO TODO
		    if (i < 0 || i >= Invigilators.size()) {
		    	std::cout << "Error on " << i << " vs. " << Invigilators.size() << std::endl;
			    std::abort();
		    }

		    if(e < 0 || e >= Exams.size()){
			    std::cout << "Error on " << e << " vs. " << Exams.size() << std::endl;
			    std::abort();
		    }

		    if(t < 0 || t >=  Exams[e].TimeSlots.size()){
			    std::cout << "Error on " << t << " vs. " << Exams[e].TimeSlots.size() << std::endl;
			    std::abort();
		    }
		    
		    if( Exams[e].TimeSlots[t] >= Invigilators[i].AvailabitiesTimeslots.size()){
			    std::cout << "Error: " << e << " - " << t << " - " << Exams[e].TimeSlots[t] << " - " << Invigilators[i].AvailabitiesTimeslots.size() << std::endl;
			    std::abort();
		    }

                if (Invigilators[i].AvailabitiesTimeslots[Exams[e].TimeSlots[t]] == 0)
                {
                    available = false;
                }
                else
                {
                    pref += Invigilators[i].AvailabitiesTimeslots[Exams[e].TimeSlots[t]];
                }
            }
            if (available)
            {
                Exams[e].PossibleInvigilators.push_back(i);
                Invigilators[i].SupervisibleExams.push_back(e);
                for (size_t t = 0; t < Exams[e].TimeSlots.size(); t++)
                {
                    Time_slots[Exams[e].TimeSlots[t]].ExamsInTimeslotSupervisibleByInvigilator[i].push_back(e);
                }
            }
            Invigilators[i].AvailabilitiesExam.push_back(pref / Exams[e].TimeSlots.size());
        }
    }
    return;
}

void writeInfeasibilityFile(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber)
{
    std::cout << "No feasible solution can be found" << std::endl;
    Model.computeIIS();
    std::stringstream InfeasibilityFileName;
    switch (ModelNumber)
    {
    case 1:
        InfeasibilityFileName << "Infeasibility_model_invigilator_preferences_(1).ilp" << std::endl;
        break;
    case 2:
        InfeasibilityFileName << "Infeasibility_model_invigilator_contact_reduction_(2).ilp" << std::endl;
        break;
    case 3:
        InfeasibilityFileName << "Infeasibility_model_invigilator_contact_maximization_(3).ilp" << std::endl;
        break;
    case 4:
        InfeasibilityFileName << "Infeasibility_model_fairness_preferences_(4).ilp" << std::endl;
        break;
    case 5:
        InfeasibilityFileName << "Infeasibility_model_fairness_preferences_(5).ilp" << std::endl;
        break;
    default:
        std::cout << "No valid model number has been selected. Please check the parameter ModelNumber" << std::endl;
        Model.write("IIS.ilp");
        break;
    }
    Model.write("IIS.ilp");
    //Model.write(InfeasibilityFileName.str());
    return;
}

//void writeResults(GRBEnv& GurobiEnvironment, GRBModel& Model, int& ModelNumber)
//{
//    ////Write contact to file
//    //std::ofstream Contactfile;
//    //std::stringstream Contactfilename;
//    //Contactfilename << "Results/Contacts_Baseline_" << MIPTime << "_" << NumberRelaxedTimeSlots << "_" << NumberRelaxedExamSlots << ".csv";
//    ////Create new file if none exists, otherwise write into existing file
//    //Contactfile.open(Contactfilename.str());
//    //Contactfile << "Names-Names, ";
//    //for (int i = 0; i < nInvigilators - 1; i++)
//    //{
//    //    Contactfile << InvigilatorName[i] << ",";
//    //}
//    //Contactfile << nInvigilators << "\n";
//    //for (int i = 0; i < nInvigilators; i++)
//    //{
//    //    Contactfile << InvigilatorName[i];
//    //    for (int j = 0; j < nInvigilators; j++)
//    //    {
//    //        Contactfile << ", " << CalculatedContacts[i][j];
//    //    }
//    //    Contactfile << "\n";
//    //}
//    //Contactfile.close();
//
//
//    ////Write exam-inv file
//    //std::ofstream ExamInvigilatorfile;
//    //std::stringstream ExamInvigilatorfilename;
//    //ExamInvigilatorfilename << "Results/Output_Exam_Invigilators.csv";
//    ////Create new file if none exists, otherwise write into existing file
//    //ExamInvigilatorfile.open(ExamInvigilatorfilename.str());
//    //ExamInvigilatorfile << "Day, Date, Starting time, Ending time, Course Name, Examinator, Teacher present at exam, Exam type, Department, Department slack, Room (and instructions), BST, Number supervisors,  ";
//    //double max = *std::max_element(DemandExam.begin(), DemandExam.end());
//    //for (int i = 0; i < max - 1; i++)
//    //{
//    //    ExamInvigilatorfile << "Invigilator " << i + 1 << ",";
//    //}
//    //ExamInvigilatorfile << "Invigilator " << max << "\n";
//    //for (int e = 0; e < nExams; e++)
//    //{
//    //    //ExamInvigilatorfile << "New exam\n";
//    //    for (int r = 0; r < ExamRooms[e].size(); r++)
//    //    {
//    //        ExamInvigilatorfile << ExamWeekday[e] << "," << ExamDate[e] << "," << ExamStartingTime[e] << "," << ExamEndingTime[e] << "," << CourseName[e] << "," << AllCourseTeacherNames[e] << "," << CourseTeacherName[e] << "," << ExamType[e] << "," << ExamDepartment[e] << "," << DepartmentSlack[e][r].get(GRB_DoubleAttr_X) << "," << ExamRoomNames[e][r] << "," << ExamRoomsBST[e][r] << "," << DemandExamRoom[e][r] << ",";
//    //        for (int i : InvigilatorsAvailableForExam[e])
//    //        {
//    //            if (Assignment[i][e][r].get(GRB_DoubleAttr_X) > .9)
//    //            {
//    //                ExamInvigilatorfile << InvigilatorName[i] << ",";
//    //            }
//    //        }
//    //        ExamInvigilatorfile << "Backup: ";
//    //        for (int i : InvigilatorsAvailableForExam[e])
//    //        {
//    //            if (Backup[i][e].get(GRB_DoubleAttr_X) > .9)
//    //            {
//    //                ExamInvigilatorfile << InvigilatorName[i];
//    //            }
//    //        }
//    //        ExamInvigilatorfile << "\n";
//    //    }
//    //}
//    //ExamInvigilatorfile.close();
//    return;
//}

void writeResults(GRBEnv& GurobiEnvironment, GRBModel& Model, const int& ModelNumber,
    const std::vector<exam_class>& Exams,
    const std::vector<invigilator_class>& Invigilators,
    const std::vector<std::vector<std::vector<GRBVar>>>& Assignment,
     const std::string fileName)
{
    // Open the output CSV file
    std::ofstream outputFile(fileName);

    // Write the header line
    outputFile << "ExamID,TimeSlot,InvigilatorIDs" << std::endl;

    // Iterate over all exams
    for (size_t examIndex = 0; examIndex < Exams.size(); ++examIndex)
    {
        // Get the exam number and timeslot
        int examNumber = Exams[examIndex].Number;
        int timeSlot = Exams[examIndex].TimeSlots[0];  // Assuming each exam has a single timeslot

        // Start building the row for this exam
        std::stringstream row;
        row << examNumber << "," << timeSlot <<",";  // Ensure the timeslot and exam ID are separated correctly

        // Initialize a flag to track if any invigilators are assigned
        bool firstInvigilator = true;

        // Find invigilators assigned to this exam (across all rooms)
        for (size_t invigilatorIndex = 0; invigilatorIndex < Invigilators.size(); ++invigilatorIndex)
        {
            bool invigilatorAssigned = false;

            // Check if the invigilator is assigned to the current exam (in any room)
            for (int room = 0; room < Assignment[invigilatorIndex][examIndex].size(); ++room)
            {
                try
                {
                    // Attempt to get the value of the assignment variable
                    double assignmentValue = Assignment[invigilatorIndex][examIndex][room].get(GRB_DoubleAttr_X);

                    // If the assignment value is greater than 0.5, consider the invigilator assigned
                    if (assignmentValue > 0.5)
                    {
                        if (!firstInvigilator)
                        {
                            row << ",";  // Separate invigilators by commas
                        }
                        row << Invigilators[invigilatorIndex].Number;
                        firstInvigilator = false;
                        invigilatorAssigned = true;
                        break;  // Stop checking rooms for this invigilator since they are already assigned to this exam
                    }
                }
                catch (GRBException& e)
                {
                    // Handle the case where the GRBVar is not accessible or uninitialized
                    // Optionally log or print the exception message
                    continue;  // Skip this room if there's an error accessing the variable
                }
            }

            // If the invigilator is not assigned and the variable is uninitialized, continue to the next invigilator
            if (!invigilatorAssigned)
            {
                continue;  // Skip to next invigilator if this one is unavailable for the exam
            }
        }

        // Write the row for this exam to the CSV file
        outputFile << row.str() << std::endl;
    }

    // Close the file
    outputFile.close();
}






void calculatedata(std::vector<exam_class>& Exams, data_class& Data, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& TimeSlots, const int ModelNumber)
{
    // Calculate possibility of meeting
    for (size_t i = 0; i < Invigilators.size(); i++)
    {
        std::vector<double> newves;
        Data.PossibleContact.push_back(newves);
        for (size_t j = 0; j < Invigilators.size(); j++)
        {
            bool possible = false;
            for (size_t t = 0; t < TimeSlots.size(); t++)
            {
                if (std::count(Invigilators[i].AvailabitiesTimeslots.begin(), Invigilators[i].AvailabitiesTimeslots.end(), t) && std::count(Invigilators[j].AvailabitiesTimeslots.begin(), Invigilators[j].AvailabitiesTimeslots.end(), t))
                {
                    possible = true;
                    t = TimeSlots.size();
                }
            }

	    // If maximization, we only want contacts between different groups/Departments!
	    if(ModelNumber == 3 && Invigilators[i].Group.compare(Invigilators[j].Group) == 0){
	            possible = false;
	    }

            if (possible)
            {
                Data.PossibleContact[i].push_back(1);
            }
            else
            {
                Data.PossibleContact[i].push_back(0);
            }
        }
    }

    for (size_t e = 0; e < Exams.size(); e++)
    {
        if (Data.MaxExamRooms < Exams[e].DemandRooms.size())
        {
            Data.MaxExamRooms = Exams[e].DemandRooms.size();
        }
        if (Exams[e].Demand > Data.MaxExamDemand)
        {
            Data.MaxExamDemand = Exams[e].Demand;
        }
    }

    if (Data.LexicographicApproach)
    {
        for (size_t e = 0; e < Exams.size(); e++)
        {
            std::vector<double> newpenalty;
            Data.UnderstaffingCost.push_back(newpenalty);
            for (size_t u = 0; u < Data.MaxExamDemand; u++)
            {
                Data.UnderstaffingCost[e].push_back(10000 * (u + 1));
            }
        }
    }
    else
    {
        for (size_t e = 0; e < Exams.size(); e++)
        {
            std::vector<double> newpenalty;
            Data.UnderstaffingCost.push_back(newpenalty);
            for (size_t u = 0; u < Data.MaxExamDemand; u++)
            {
                Data.UnderstaffingCost[e].push_back(100 * (u + 1));
            }
        }
    }
}


void adjustPreferences(std::vector<exam_class>& Exams, std::vector<invigilator_class>& Invigilators, std::vector<time_slot_class>& TimeSlots, data_class& Data, int& ModelNumber, int& RunHeuristicsWithModel) {
	//For any pair of invigilators, find the number of time slots in common
	std::vector<std::vector<int>> commontimeslots(Invigilators.size(), std::vector<int>(Invigilators.size(),0));
	for (int i1 = 0; i1 < Invigilators.size(); i1++)
	{
		for (int i2 = 0; i2 < Invigilators.size(); i2++)
		{
			if (i1 != i2)
			{
				for (int t = 0; t < TimeSlots.size(); t++)
				{
					if (Invigilators[i1].AvailabitiesTimeslots[t] > 0 && Invigilators[i2].AvailabitiesTimeslots[t] > 0)
					{
						commontimeslots[i1][i2]++;
					}
				}
			}
			//std::cout << "Invigilators " << Invigilators[i1].Number << " and invigilator " << Invigilators[i2].Number << " have " << commontimeslots << " time slots in common\n";
		}
	}

	//For each invigilator, check each time slot to count how many other invigilators are available for this time slot that also have another availability in common
	std::vector<std::vector<int>> promisinginvigilatorsincommonfortimeslot(Invigilators.size(), std::vector<int>(TimeSlots.size(), 0));
	for (int i1 = 0; i1 < Invigilators.size(); i1++)
	{
		for (int t = 0; t < TimeSlots.size(); t++)
		{
			for (int i2 = 0; i2 < Invigilators.size(); i2++)
			{
				if (i1 != i2)
				{
					if (Invigilators[i1].AvailabitiesTimeslots[t] > 0 && Invigilators[i2].AvailabitiesTimeslots[t] > 0 && commontimeslots[i1][i2]>1)
					{
						promisinginvigilatorsincommonfortimeslot[i1][t]++;
					}
				}
			}
			//std::cout << "Invigilators " << Invigilators[i1].Number << " and invigilator " << Invigilators[i2].Number << " have " << commontimeslots << " time slots in common\n";
		}
	}

	////update preferences
	if (ModelNumber == 2)
	{
		for (int i1 = 0; i1 < Invigilators.size(); i1++)
		{
			int maxvalue = 0;
			for (int t = 0; t < TimeSlots.size(); t++)
			{
				if (promisinginvigilatorsincommonfortimeslot[i1][t] > maxvalue)
				{
					maxvalue = promisinginvigilatorsincommonfortimeslot[i1][t];
				}
			}
			for (int t = 0; t < TimeSlots.size(); t++)
			{
				if (Invigilators[i1].AvailabitiesTimeslots[t] > 0)
				{
					if (!promisinginvigilatorsincommonfortimeslot[i1][t])
					{
						Invigilators[i1].AvailabitiesTimeslots[t] = 1;
					}
					else
					{
						Invigilators[i1].AvailabitiesTimeslots[t] = 1 + maxvalue - promisinginvigilatorsincommonfortimeslot[i1][t];
					}
				}
			}
		}
	}
	else if (ModelNumber == 3)
	{
		for (int i1 = 0; i1 < Invigilators.size(); i1++)
		{
			int maxvalue = 0;
			for (int t = 0; t < TimeSlots.size(); t++)
			{
				if (promisinginvigilatorsincommonfortimeslot[i1][t] > maxvalue)
				{
					maxvalue = promisinginvigilatorsincommonfortimeslot[i1][t];
				}
			}
			for (int t = 0; t < TimeSlots.size(); t++)
			{
				if (Invigilators[i1].AvailabitiesTimeslots[t] > 0)
				{
					// + 1 to keep one available with 0 preferences in common
					// Just adds a constant to the optim
					Invigilators[i1].AvailabitiesTimeslots[t] = promisinginvigilatorsincommonfortimeslot[i1][t] + 1;
				}
			}
		}
	}

	//for (int i1 = 0; i1 < Invigilators.size(); i1++)
	//{
	//	for (int t = 0; t < TimeSlots.size(); t++)
	//	{
	//		if (std::count(Invigilators[i1].AvailabitiesTimeslots.begin(), Invigilators[i1].AvailabitiesTimeslots.end(), Invigilators[i1].AvailabitiesTimeslots[t]) > 1 && Invigilators[i1].AvailabitiesTimeslots[t] > 0)
	//		{
	//			std::cout << "Invigilator " << i1 << " adjusted preference of "<< Invigilators[i1].AvailabitiesTimeslots[t]<< " occurs multiple times, namely "<< std::count(Invigilators[i1].AvailabitiesTimeslots.begin(), Invigilators[i1].AvailabitiesTimeslots.end(), Invigilators[i1].AvailabitiesTimeslots[t]) << std::endl;
	//		}

	//	}
	//}
    return;
}
