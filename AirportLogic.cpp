#include "AirportLogic.h"

#include <cmath>
#include <limits>
#include<algorithm>

using namespace std;

AirportLogic::AirportLogic(AirportDataFile& database)
    : db(database){ }        // constructor


double AirportLogic::toRadians(double degrees) {
    return degrees * M_PI / 180.0;                     //converts degree into radian (helper funcition)
}
    
double AirportLogic::haversine(double lat1, double lon1,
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



