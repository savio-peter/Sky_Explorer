#ifndef Airport_h
#define Airport_h

#include<string>

class Airport{#

private:
	std::string name;
	std::string iata_code;
	std::string country;
	std::string type;
	std::string municipality;
	int elevation;
	double latitude, longitude;
};
