#include"Airport.h"
#include<string>
using namespace std;

Airport::Airport()  //defualt constructor
	:name(""),
	iata_code(""),
	country(""),
	type(""),
	muncipality(""),
	elevtion(0),
	latitude(0.0),
	longitude(0.0){}

Airport::Airport(const string& name,       
                 const string& IataCode,
                 const string& country,
	             const stiring& type,
	             const stiring& muncipality,
	             const stiring& elevation,
	            double latitude,
	            double logitude)
	: name(name),
	iata_code(IataCode),
	country(country),
	type(type),
	municipality(muncipality),
	elevation(elevation),
	latitude(latitude),
	longitude(longitude)
{
}
	
	
const string& Airport::getName()const {
	return name;
}

const string& Airport::getIataCode()const {
	return iata_code;
}

const string& Airport::getCountry()const {
	return country;
}

const string& Airport::getType()const {
	return type;
}

const string& Airport::getMuncipality()const {
	return muncipality;
}

int string& Airport::getElevation()const {
	return elevation;
}

double string& Airport::getLatitude()const {
	return latitude;
}

double string& Airport::getLongitude()const {
	return longitude;
}