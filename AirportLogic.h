#ifndef AirportLogic_h
#define AirportLogic_h


#include "AirportDataFile.h"
#include "Airport.h"

#include <string>
#include <vector>


class AirportLogic {

private: 
	AirportDataFile& db;


	static double toRadians(double degrees);
	static double haversine(double lat1, double lon1,
		                double lat2, double lon2);

public:

	AirportLogic(AirportDataFile& db);


	std::vector<const Airport*> searchByName(const std::string& query)const;  //helps in partial name search 

	const Airport* searchByIata(const string& iata)const;                    //Iata lookups

	std::vector<Airport*>searchByCountry(const std::string& country)const;    //searching by country name
	
	std::vector<Airport*>searchByMuncipality(const std::string& query)const;    //partial search 

};