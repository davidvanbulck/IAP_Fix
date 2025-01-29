#pragma once
#include <vector>

class data_class
{
public:
	bool LexicographicApproach = true;
	int MaxExamRooms = 0;
	int MaxExamDemand = 0;
	std::vector<std::vector<double>> UnderstaffingCost;
	std::vector<std::vector<double>> PossibleContact;
};
