#ifndef AirportDataFile_h
#define AirportDataFile_h

#include<string>
#include<vector>
#include<unordered_map>
#include<map>
#include<set>

#include "Airport.h"

class AirportDataFile {

private: 
	std::vector<Airport> airports;

	std::unordered_map<std::string, int> iataIndex;
	std::map<std::string, std::vector<int>> countryIndex;
	std::set<std::string> types;
	std::multimap<std::string, int> muncipalityIndex;
	std::multiset<int> elevations;

	std::vector<std::string> ParseCsvLine(const std::string& line) const;
	std::string cleanString(const std::string& field)const;
	std::string jumpCsv(const std::string& field)const;

	void updateIataIndex(const Airport& i, int index);                //index updating for faster lookup
	void updateCountryIndex(const Airport& i, int index);
	void updateTypeSet(const Airport& i);	
	void updateMunicipalityIndex(const Airport& i, int index);
	void updateElevations(const Airport& i);


public:
	AirportDataFile();                            //default constructor
	explicit AirportDataFile(const std::string& filename);

	bool loadFromCsv(const std::string& filename);

	void addAirport(const Airport& i);

	const std::vector<int> getAirportByName(const std:: string& query) const;	
	const std::vector<Airport>getAllAirports() const;
	const Airport* getAirportByIata(const std::string& iata) const;
	std::vector<int> getAirportByCountry(const std::string& country)const;
	const std::set<std::string>& getTypes()const;

	bool SaveBackCsv(const std::string& filename);


};

#endif