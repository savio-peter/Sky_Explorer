#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>
#include "AirportDataFile.h"
#include "AirportLogic.h"

using namespace std;

void printAirport(const Airport* a) {
    if (!a) { cout << "  Not found.\n"; return; }
    cout << "  Name:        " << a->getName() << "\n"
        << "  IATA:        " << a->getIataCode() << "\n"
        << "  Country:     " << a->getCountry() << "\n"
        << "  Type:        " << a->getType() << "\n"
        << "  Municipality:" << a->getMuncipality() << "\n"
        << "  Elevation:   " << a->getElevation() << " ft\n"
        << "  Lat/Lon:     " << a->getLatitude() << ", " << a->getLongitude() << "\n";
}

int main() {

    AirportDataFile db;
    if (!db.loadFromCsv("airports.csv")) {
        cerr << "Failed to load airports.csv\n";
        return 1;
    }
    cout << "Loaded " << db.getAllAirports().size() << " airports.\n\n";

    AirportLogic logic(db);

    int choice;
    do {
        cout << "=== Airport Search Menu ===\n"
            << "1.  Search by name\n"
            << "2.  Search by IATA code\n"
            << "3.  Search by country\n"
            << "4.  Search by municipality\n"
            << "5.  Highest elevation airport\n"
            << "6.  Lowest elevation airport\n"
            << "7.  Count airports missing IATA\n"
            << "8.  Airports in elevation range\n"
            << "9.  Distance between two airports\n"
            << "10. Add new airport\n" 
            << "11. Save to CSV\n"
            << "0.  Exit\n"
            << "Choice: ";
        cin >> choice;
        cin.ignore();
        cout << "\n";

        if (choice == 1) {
            string query;
            cout << "Enter name (partial ok): ";
            getline(cin, query);
            auto results = logic.searchByName(query);
            cout << results.size() << " results:\n";
            for (const Airport* a : results) printAirport(a);

        }
        else if (choice == 2) {
            string iata;
            cout << "Enter IATA code: ";
            getline(cin, iata);
            printAirport(logic.searchByIata(iata));

        }
        else if (choice == 3) {
            string country;
            cout << "Enter country code (e.g. GB, US): ";
            getline(cin, country);
            auto results = logic.searchByCountry(country);
            cout << results.size() << " results:\n";
            for (const Airport* a : results) printAirport(a);

        }
        else if (choice == 4) {
            string query;
            cout << "Enter municipality (partial ok): ";
            getline(cin, query);
            auto results = logic.searchByMuncipality(query);
            cout << results.size() << " result:\n";
            for (const Airport* a : results) printAirport(a);

        }
        else if (choice == 5) {
            cout << "Highest elevation airport:\n";
            printAirport(logic.highestElevation());

        }
        else if (choice == 6) {
            cout << "Lowest elevation airport:\n";
            printAirport(logic.lowestElevation());

        }
        else if (choice == 7) {
            cout << "Airports missing IATA code: "
                << logic.countMissingIata() << "\n";

        }
        else if (choice == 8) {
            int minElevation, maxElevation;
            cout << "Enter min elevationft: "; cin >> minElevation;
            cout << "Enter max elevationft: "; cin >> maxElevation;
            cin.ignore();
            auto results = logic.airportsInElevationRange(minElevation, maxElevation);
            cout << results.size() << " results:\n";
            for (const Airport* a : results) printAirport(a);

        }
        else if (choice == 9) {
            string iata1, iata2;
            cout << "Enter first IATA code:  ";
                getline(cin, iata1);
            cout << "Enter second IATA code: ";
                getline(cin, iata2);
            double dist;
            if (logic.distanceBetween(iata1, iata2, dist))
                cout << "Distance: " << dist << " km\n";
            else
                cout << "One or both IATA codes not found.\n";

        }
        else if (choice == 10) {
            string name, iata, country, type, municipality;
            int elevation;
            double latitude, longitude;

            cout << "Name: ";         getline(cin, name);
            cout << "IATA code: ";    getline(cin, iata);
            cout << "Country: ";      getline(cin, country);
            cout << "Type: ";         getline(cin, type);
            cout << "Municipality: "; getline(cin, municipality);
            cout << "Elevation (ft): "; cin >> elevation;
            cout << "Latitude: ";     cin >> latitude;
            cout << "Longitude: ";    cin >> longitude;
            cin.ignore();

            Airport newAirport(name, iata, country, type, municipality, elevation, latitude, longitude);
            db.addAirport(newAirport);
            cout << "Airport added successfully.\n";

        }
        else if (choice == 11) {
            if (db.SaveBackCsv("airports.csv"))
                cout << "Saved successfully.\n";
            else
                cout << "Failed to save.\n";

        }
        else if (choice != 0) {   
            cout << "Invalid choice.\n";
        }

        cout << "\n";

    } while (choice != 0);   

    cout << "Goodbye, thank you, see you soon.\n";
    return 0;
}