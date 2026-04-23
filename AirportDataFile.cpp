#include "AirportDataFile.h"

#include<fstream>
#include<sstream>

using namespace std;

AirportDataFile::AirportDataFile() {}          //constructor
       


vector<string> AirportDataFile::ParseCsvLine(const string& line) {    //manages quotes without splitting into-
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

string AirportDataFile::cleanString(string field) {

	if (!field.empty() && (field.front() == '"' || field.front() == ' ')) {   //delete the Quotes and spaces at the start and end of a string
		field.erase(0, 1);
	}
	if (!field.empty() && (field.back() == '"' || field.back() == ' ')) {
		field.pop_back();
	}

	return field;
}




void AirportDataFile::updateIataIndex(const Airport& i, int index) {     // index updating functions for faster lookups.

	if (!i.getIataCode().empty()) {
		iataIndex[i.getIataCode()] = index;
	}
}
void AirportDataFile::upadateCountryIndex(const Airport& i, int index) {

	countryIndex[i.getCountry()].push_back(index);
}

void AirportDataFile::updateTypeSet(const Airport& i) {

	if (!i.getType().empty()) {
		types.insert(i.getType());
	}
}

void AirportDatafile::updateElevations(const Airport& i) {

	elevations.insert(i.getElevation());
}

void AirportDataFile::updateMuncipalityIndex(const Airport& i) {
	
	muncipalityIndex.insert({ i.getMunicipality(),index });
}





bool AirportDataFile::loadFromCSV(const string& filename) {   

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


	int index = airports.size();
	airports.push_back(i);

	updateIataIndex(i, index);
	updateCountryIndex(i, index);
	updateTypeSet(i);
	updateElevations(i);



	})
