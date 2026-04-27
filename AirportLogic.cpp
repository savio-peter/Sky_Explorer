#include "AirportLogic.h"

#include <cmath>
#include <limits>
#include<algorithm>

using namespace std;

AirportLogic::AirportLogic(AirportDataFile& AirportDataFile)
    : db(AirportDataFile){ }        // constructor


double AirportLogic::toRadians(double degrees) {
    return degrees * M_PI / 180.0;                     //converts degree into radian (helper funcition)
}
    
double AirportLogic::haversine(double lat1, double lon1,  //used wikipedia for figuring out formula
    double lat2, double lon2) {

    const double R = 6371.0;  //km            //radius of earth


    double Delta_lat = toRadians(lat2 - lat1);
    double Delta_lon = toRadians(lon2 - lon1);

    double a = sin(Delta_lat / 2) * sin(Delta_lat / 2) +
        cos(toRadians(lat1)) * cos(toRadians(lat2)) *
        sin(Delta_lon / 2) * sin(Delta_lon / 2)

        double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));   //central angle between the two points on the Earth’s surface.
                                                          // works out as atan2(x/y)
    return R * c;
}

string toLower(const string& s) {
    string out = s;
    transform(out.begin(), out.end(), out.begin(), ::tolower);   // helper to make searches lowercase
    return out;
}

vector<const Airport*>AirportLogic::searchByName(const string& query)const {   //enables partial search by name

    vector<const Airport*> results;

    string lowerQuery = toLower(query);

    for (const Airport& i : db.getAllAirports()) {
        string lowerName = toLower(i.getName());

        if (lowerName.find(lowerQuery) != string::npos)
            results.push_back(&i);
    }
    return results;
}

const Airport* AirportLogic::searchByIata(const string& iata)const {
    
    string upperIata = iata;
    transform(upperIata.begin(), upperIata.end(),   //makes upper for  easy search
        upperIata.begin(), ::toupper);

    return db.getAirportbyIata(upperIata);
}


vector<const Airport*>AirportLogic::searchByCountry(const string& country)const {

    vector<const Airport*> results;
    const vector<Airport>& airports = db.getAllAirports();

    string upperCountry = country;
    transform(upperCountry.begin(), upperCountry.end(),   //makes upper for  easy search
        upperCountry.begin(), ::toupper);

    for (int index : db.getAirportByCountry(upperCountry))
        results.push_back(&airports[index]);

    return results;
}

vector<const Airport*>AirportLogic::searchByMuncipality(const string& query)const {

    vector<const Airport*> results;

    string lowerQuery = toLower(query);

    for (const Airport& i : db.getAllAirports()) {
        string lowerMuncipality = toLower(i.getMuncipality());

        if (lowerMuncipality.find(lowerQuery) != string::npos)
            results.push_back(&i);
    }
    return results;
}


