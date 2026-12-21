// g++ *.cpp -o app
#include <iostream>
#include <vector>

#include "pipe.h"
#include "compressorstation.h"
#include "manager.h"
#include "logger.h"
#include "input.h"
#include "network.h"

using namespace std; // мои хотелки :)

int main() {
    vector<Pipe> pipes;
    vector<CompressorStation> stations;

    int idPipe = 1;
    int idStation = 1;

    while (true) {
        printMenu();

        int choice = readInt("Your choice: ");

        switch (choice) {
        case 1: {
            Pipe pipe;

            addPipe(pipe, idPipe);
            pipes.push_back(pipe);

            break;
        }

        case 2: {
            CompressorStation station;

            addCompressorStation(station, idStation);
            stations.push_back(station);

            break;
        }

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
            connectStations(pipes, stations, idPipe);
            break;

        case 12:
            showNetwork(pipes, stations);
            break;

        case 13:
            topologicalSort(pipes, stations);
            break;

        case 0:
            logAction("Program closed");
            return 0;

        default:
            cout << "Invalid choice. Please try again." << endl;
            logAction("Invalid menu choice");
        }
    }

    return 0;
}
