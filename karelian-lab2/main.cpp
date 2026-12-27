#include <iostream>
#include <vector>
#include <unordered_map>

#include "pipe.h"
#include "compressorstation.h"
#include "manager.h"
#include "logger.h"
#include "input.h"

using namespace std; // мои хотелки :)
// id in static pole

int main() {
    // vector<Pipe> pipes;
    // vector<CompressorStation> stations;
    unordered_map<int, Pipe> pipes;
    unordered_map<int, CompressorStation> stations;

    int idPipe = 1;
    int idStation = 1;

    while (true) {
        printMenu();

        int choice = readInt("Your choice: ");

        switch (choice) {
        case 1:
            addPipe(pipes, idPipe);
            break;

        case 2:
            addCompressorStation(stations, idStation);
            break;

        case 3:
            showObjects(pipes, stations);
            break;

        case 4:
            editPipe(pipes);
            break;

        case 5:
            editStation(stations);
            break;

        case 6:
            saveToFile(pipes, stations);
            break;

        case 7:
            loadFromFile(pipes, stations, idPipe, idStation);
            break;

        case 8:
            deleteById(pipes, stations);
            break;

        case 9:
            searchObjects(pipes, stations);
            break;

        case 10:
            batchEditPipes(pipes);
            break;

        case 11:
            logdebbuging("log.txt", pipes, stations, idPipe, idStation);
            break;

        case 0:
            logAction(LOG_EXIT);
            return 0;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}
