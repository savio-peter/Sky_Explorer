#ifndef Airport_h
#define Airport_h

#include<string>

class Airport{

private:
	std::string name;
	std::string iata_code;
	std::string country;
	std::string type;
	std::string municipality;
	int elevation;
	double latitude, longitude;


public:
	
	Airport();                                //constructor

	Airport(const std::string& name,
		const std::string& IataCode,
		const std::string& country,
		const std::string& type,
		const std::string& muncipality,
		int elevation,
		double latitude, longitude);

		
		
		
	const std::string& getName() const;       //Getters
	const std::string& getIataCode() const;
	const std::string& getCountry() const;
	const std::string& getType() const;
	const std::string& getMuncipality() const;
	int getElevation() const;
	double getLatitude() const;
	double getLongitude()const;




		
		
		
		





};
