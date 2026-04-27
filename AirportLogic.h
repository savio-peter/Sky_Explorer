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

	string toLower(const std::string& s)
public:

	AirportLogic(AirportDataFile& db);


	std::vector<const Airport*> searchByName(const std::string& query)const;  //helps in partial name search 

	const Airport* searchByIata(const std::string& iata)const;                    //Iata lookups

	std::vector<const Airport*>searchByCountry(const std::string& country)const;    //searching by country name
	
	std::vector<const Airport*>searchByMuncipality(const std::string& query)const;  //partial search 



	                                                         //analysis
	const Airport* highestElevation() const;
	const Airport* lowestElevation() const;
	int countMissingIata() const;
	std::vector<const Airport*> airportsInElevationRange(int minFt, int maxFt) const;   //airports between elevation range


	bool distanceBetween(const std::string& iata1, const std::string& iata2,double& dist) const
};