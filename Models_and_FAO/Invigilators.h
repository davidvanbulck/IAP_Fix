#pragma once
#include <vector>
#include <string>

class invigilator_class 
{
public:
	int Number = 0;
	double FTE = 0;
	std::vector<int> AvailabitiesTimeslots;
	std::vector<int> AvailabilitiesExam;
	int MinimumWorkload = 0;
	int MaximumWorkload = 3;
	std::vector<int> SupervisibleExams;
	std::string Group;
};

