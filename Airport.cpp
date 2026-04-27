#include"Airport.h"
#include<string>
using namespace std;

Airport::Airport()  //defualt constructor
	:name(""),
	iata_code(""),
	country(""),
	type(""),
	muncipality(""),
	elevation(0),
	latitude(0.0),
	longitude(0.0){}

Airport::Airport(const string& name,       
                 const string& IataCode,
                 const string& country,
	             const string& type,
	             const string& muncipality,
	             int  elevation,
	            double latitude,
	            double logitude)
	: name(name),
	iata_code(IataCode),
	country(country),
	type(type),
	muncipality(muncipality),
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

int Airport::getElevation()const {
	return elevation;
}

double Airport::getLatitude()const {
	return latitude;
}

double Airport::getLongitude()const {
	return longitude;
}