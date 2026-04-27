#include "AirportDataFile.h"

#include<fstream>
#include<sstream>
#include<algorithm>


using namespace std;

AirportDataFile::AirportDataFile() {}          //constructor
AirportDataFile::AirportDataFile(const std::string& filename) {
	loadFromCsv(filename);
}


vector<string> AirportDataFile::ParseCsvLine(const string& line)const {    //manages quotes without splitting into-
	vector<string> result;                                            //seperate fields
	string field;
	bool InsideQuotes = false;

	for (char c : line) {
		if (c == '"') {
			InsideQuotes = !InsideQuotes;
		}
		else if (c == ',' &&  !InsideQuotes) {
			result.push_back(field);
			field.clear();
		}
		else {
			field += c;
		}
	}

	result.push_back(field);
	return result;

}

string AirportDataFile::cleanString(const string& field) const{

	string result = field;
	if (!result.empty() && (result.front() == '"' || result.front() == ' ')) {   //delete the Quotes and spaces at the start and end of a string
		result.erase(0, 1);
	}
	if (!result.empty() && (result.back() == '"' || result.back() == ' ')) {
		result.pop_back();
	}

	return field;
}

string AirportDataFile::jumpCsv(const string& field)const {             // In saving backcsv this funtion deals quotes and comma inside fields.
	                                                  
	bool needsQuotes = field.find(',') != string::npos ||
		                 field.find('"') != string::npos;

	if (!needsQuotes) return field;

	
		string jumped;
		for (char c : field) {
			if (c == '"') 
				jumped += '"';                 // jumps the quote by doubling them
			jumped += c;
		}
	
	return '"' + jumped + '"';            //wrapping the whole field in quotes
		
}




void AirportDataFile::updateIataIndex(const Airport& i, int index) {     // index updating functions for faster lookups.

	if (!i.getIataCode().empty()) {
		iataIndex[i.getIataCode()] = index;
	}
}
void AirportDataFile::updateCountryIndex(const Airport& i, int index) {

	countryIndex[i.getCountry()].push_back(index);
}
void AirportDataFile::updateTypeSet(const Airport& i) {

	if (!i.getType().empty()) {
		types.insert(i.getType());
	}
}
void AirportDataFile::updateElevations(const Airport& i) {

	elevations.insert(i.getElevation());
}
void AirportDataFile::updateMuncipalityIndex(const Airport& i,int index) {
	
	muncipalityIndex.insert({ i.getMuncipality(),index });
}






bool AirportDataFile::loadFromCsv(const string& filename) {   

	ifstream file(filename);
	if (!file.is_open()) return false;

	
	string line;
	getline(file, line);  //calling line before so it skips the header


	while (getline(file, line)) {

		vector<string> fields = ParseCsvLine(line);

		if (fields.size() < 13) continue;

		string type = cleanString(fields[1]);
		string name = cleanString(fields[2]);
		string elevation_String = cleanString(fields[3]);
		string iso_country = cleanString(fields[5]);
		string municipality = cleanString(fields[7]);
		string iata_code = cleanString(fields[9]);
		string coordinates = cleanString(fields[12]);


		int elevation = 0;
		try {
			elevation = stoi(elevation_String);
		}
		catch (const exception&) {}


		double latitude = 0.0, longitude = 0.0;

		size_t comma_position = coordinates.find(',');
		try {
			latitude = stod(coordinates.substr(0, comma_position));
			longitude = stod(coordinates.substr(comma_position + 1));
		}
		catch (const exception&) {}




		Airport i(name, iata_code, iso_country, type, municipality, elevation, latitude, longitude);
	

	    addAirport(i);
    }
	return true;
}
 

void AirportDataFile::addAirport(const Airport& i){


	int index = (int)airports.size();
	airports.push_back(i);

	updateIataIndex(i, index);
	updateCountryIndex(i, index);
	updateTypeSet(i);
	updateElevations(i);
	updateMuncipalityIndex(i, index);

	}

bool AirportDataFile::SaveBackCsv(const string& filename) {

	ofstream file(filename);

	if (!file.is_open()) return false;

	file << "ident,type,name,elevation_ft,continent,iso_country,iso_region,municipality,icao_code,iata_code,gps_code,local_code,coordinates\n";


	for (const Airport& i : airports) {
		file << ","
			<< jumpCsv(i.getType()) << ","
			<< jumpCsv(i.getName()) << ","
			<< i.getElevation() << ","
			<< ","
			<< jumpCsv(i.getCountry()) << ","
			<< ","
			<< jumpCsv(i.getMuncipality()) << ","
			<< ","
			<< jumpCsv(i.getIataCode()) << ","
			<< ","
			<< ","
			<< '"' << i.getLatitude() << "," << i.getLongitude() << '"'
			<< "\n";


	}
	return true;

}

                                                                        //getter for lookups 
const vector<Airport>& AirportDataFile::getAllAirports()const {
	
	return airports;
}

const Airport* AirportDataFile::getAirportByIata(const string& iata) const {

	auto iterator = iataIndex.find(iata);             //found auto through w3schools 
	if (iterator == iataIndex.end()) return nullptr;
	return &airports[iterator->second];     //returns the index the value

}
vector<int> AirportDataFile::getAirportByCountry(const string& country)const {

	auto iterator = countryIndex.find(country);
	if (iterator == countryIndex.end()) return {};
	return iterator->second;               //returns the indicies of countries
}

const set<std::string>& AirportDataFile::getTypes()const {
	return types;
}
