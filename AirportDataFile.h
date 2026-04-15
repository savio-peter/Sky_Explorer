#ifndef AirportDataFile_h
#define AirportDataFile_h

#include<string>
#include<vector>
#include<unordered_map>
#include<map>
#include<set>

#include "AirportDataFile.h"

class AirportDataFile {

private: 
	std::vector<Airport> airports;
	std::unordered_map<std::string, int> iataIndex;
	std::map<std::string, std::vector<int>> countryIndex;
	std::set<std::string>types;
	std::multimap<std::string, int>muncipalityIndex;
	std::multiset<int>elevations;

	std::vector<std::string> ParseCsvLine(cost std::string& line) const;
	std::string cleanString(const std::string&)



};