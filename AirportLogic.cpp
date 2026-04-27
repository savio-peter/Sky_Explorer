#define _USE_MATH_DEFINES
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
        sin(Delta_lon / 2) * sin(Delta_lon / 2);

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

    return db.getAirportByIata(upperIata);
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


const Airport* AirportLogic::highestElevation() const {     //finds the highest elevation
    
        const Airport* highest = nullptr;
        int highestvalue = numeric_limits<int>::min();

        for (const Airport& i: db.getAllAirports()) {
            if (i.getElevation() > highestvalue) {
                highestvalue = i.getElevation();
                highest = &i;
            }
        }
        return highest;
    } 



const Airport* AirportLogic::lowestElevation() const {    //find the lowest elevation
    const Airport* lowest = nullptr;
    int lowestvalue = numeric_limits<int>::max();

    for (const Airport& i : db.getAllAirports()) {
        if (i.getElevation() < lowestvalue) {
            lowestvalue = i.getElevation();
            lowest = &i;
        }
    }
    return lowest;
}

int AirportLogic::countMissingIata() const {   //counts the missing iata
    int count = 0;
    for (const Airport& i : db.getAllAirports()) {
        if (i.getIataCode().empty()) {
            count++;
        }
    }
    return count;
}

vector<const Airport*> AirportLogic::airportsInElevationRange(int minElevation, int maxElevation) const{
    vector<const Airport*> results;
    for (const Airport& i : db.getAllAirports())
        if (i.getElevation() >= minElevation && i.getElevation() <= maxElevation)
            results.push_back(&i);
    return results;
}

bool AirportLogic::distanceBetween(const string& iata1, const string& iata2, double& dist) const
{
    const Airport* a = db.getAirportByIata(iata1);
    const Airport* b = db.getAirportByIata(iata2);

    if (!a || !b)
        return false;

    dist = haversine(a->getLatitude(), a->getLongitude(),
                     b->getLatitude(), b->getLongitude());
    return true;
}

