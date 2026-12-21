#include "compressorstation.h"
#include "logger.h"
#include "input.h"

#include <iostream>

void addCompressorStation(CompressorStation& station, int& idStation) {
    station.id = idStation++;

    station.name = readWord("Enter station name: ");
    station.workshopecount = readInt("Enter number of workshops: ");
    station.workshopworkingcount = readInt("Enter number of working workshops: ");
    station.stationClass = readInt("Enter station class: ");

    logAction("Added station ID: " + to_string(station.id));
}

void editStation(vector<CompressorStation>& stations) {
    int idp = readInt("Write station's ID: ");

    for (CompressorStation& station : stations) {
        if (station.id == idp) {
            station.workshopworkingcount = 0;

            cout << "All workshops stopped!" << endl;

            logAction("Edited station ID: " + to_string(station.id));
            return;
        }
    }

    cout << "WRONG!" << endl;
    logAction("Failed to edit station");
}

// Поиск КС по фильтру

void findStations(vector<CompressorStation>& stations) {
    cout << "Search stations by:" << endl;
    cout << "0 - Name" << endl;
    cout << "1 - Percentage of unused workshops" << endl;
    int choice = readInt("Your choice: ");

    if (choice == 0) {
        string name = readWord("Enter station name: ");

        for (CompressorStation& station : stations) {
            if (station.name == name) {
                cout << "ID: " << station.id << endl;
                cout << "Name: " << station.name << endl;
                cout << "Workshops: " << station.workshopecount << endl;
                cout << "Working workshops: " << station.workshopworkingcount << endl;
            }
        }
    }
    else if (choice == 1) {
        double percent = readDouble("Enter percentage of unused workshops: ");

        for (CompressorStation& station : stations) {
            if (station.workshopecount > 0) {
                double unused = 100.0 *
                    (station.workshopecount - station.workshopworkingcount)
                    / station.workshopecount;

                if (unused == percent) {
                    cout << "ID: " << station.id << endl;
                    cout << "Name: " << station.name << endl;
                    cout << "Unused workshops: " << unused << "%" << endl;
                }
            }
        }
    }
    else {
        cout << "WRONG!" << endl;
    }

    logAction("Searched compressor stations");
}
