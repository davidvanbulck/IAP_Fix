#pragma once
#include <vector>

class time_slot_class
{
public:
	int Number = 0;
	std::vector<int> ExamsInTimeslot;
	std::vector<int> InvigilatorsInTimeslot;
	std::vector<std::vector<int>> ExamsInTimeslotSupervisibleByInvigilator;
};

