#include "compressorstation.h"
#include "logger.h"
#include "input.h"

#include <iostream>
#include <unordered_map>

void addCompressorStation(unordered_map<int, CompressorStation>& stations,
                          int& idStation) {
    CompressorStation station;
    station.id = idStation;

    station.name = readWord("Enter station name: ");
    station.workshopecount = readInt("Enter number of workshops: ");
    station.workshopworkingcount = readInt("Enter number of working workshops: ");
    station.stationClass = readInt("Enter station class: ");

    stations[idStation++] = station;

    logAction(LOG_ADD_STATION,
              to_string(station.id) + " " + station.name + " " +
              to_string(station.workshopecount) + " " +
              to_string(station.workshopworkingcount) + " " +
              to_string(station.stationClass));
}

void editStation(unordered_map<int, CompressorStation>& stations) {
    int idp = readInt("Write station's ID: ");

    auto it = stations.find(idp);

    if (it != stations.end()) {
        it->second.workshopworkingcount = 0;

        cout << "All workshops stopped!" << endl;

        logAction(LOG_EDIT_STATION, to_string(it->second.id));
        return;
    }

    cout << "WRONG!" << endl;
}

// Поиск КС по фильтру

unordered_map<int, CompressorStation> findStations(
    unordered_map<int, CompressorStation>& stations) {
    unordered_map<int, CompressorStation> found;

    cout << "Search stations by:" << endl;
    cout << "0 - Name" << endl;
    cout << "1 - Percentage of unused workshops" << endl;
    int choice = readInt("Your choice: ");

    if (choice == 0) {
        string name = readWord("Enter station name: ");

        for (const auto& [id, station] : stations) {
            if (station.name == name) {
                found[id] = station;
            }
        }
    }
    else if (choice == 1) {
        double percent = readDouble("Enter percentage of unused workshops: ");

        for (const auto& [id, station] : stations) {
            if (station.workshopecount > 0) {
                double unused = 100.0 *
                    (station.workshopecount - station.workshopworkingcount)
                    / station.workshopecount;

                if (unused == percent) {
                    found[id] = station;
                }
            }
        }
    }
    else {
        cout << "WRONG!" << endl;
    }

    return found;
}
