#pragma once
#include <vector>

class exam_class
{
public:
	int Number = 0;
	int Demand = 0;
	std::vector<int> DemandRooms;
	std::vector<int> TimeSlots;
	std::vector<int> PossibleInvigilators;
};

