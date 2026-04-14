#include "AirportDataFile.h"

#include<fstream>
#include<sstream>

using namespace std;

AirportDataFile::AirportDatabase() {}  //constructor

bool AirportDataFile::loadFromCSV(const string& airport.csv) {

	ifstream file(airport.csv);
	if (!file.is_open()) return false;

	airports.clear();
	iataIndex.clear();
	countryIndex.clear();
	types.clear();
	muncipality.clear();
	elevlation.clear();

	string line;
	getline(file, line);  //calling line before so it skips the header


	while (getline(file, line)) {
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
		catch (const exception&)


		double latitude = 0.0, longitude = 0.0;
			
		size_t comma_position = coordinates.find(",");
		try {
			latitude = stod(coordinates.substr(0, comma_position));
			longitude = stod(coordinates.substr(comma_postion + 1));
		}
		catch (const exeception&)
		




	} 





}

