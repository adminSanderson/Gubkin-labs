#include "manager.h"
#include "logger.h"
#include "input.h"

#include <iostream>
#include <fstream>
#include <unordered_map>

void showObjects(unordered_map<int, Pipe>& pipes,
                 unordered_map<int, CompressorStation>& stations) {
    cout << "\n===== PIPES =====" << endl;

    for (const auto& [id, pipe] : pipes) {
        cout << "ID: " << pipe.id << endl;
        cout << "Name: " << pipe.name << endl;
        cout << "Length: " << pipe.length << endl;
        cout << "Diameter: " << pipe.diameter << endl;
        cout << "Under repair: " << (pipe.underRepair ? "Yes" : "No") << endl;
        cout << "------------------" << endl;
    }

    cout << "\n===== COMPRESSOR STATIONS =====" << endl;

    for (const auto& [id, station] : stations) {
        cout << "ID: " << station.id << endl;
        cout << "Name: " << station.name << endl;
        cout << "Workshops: " << station.workshopecount << endl;
        cout << "Working workshops: " << station.workshopworkingcount << endl;
        cout << "Station class: " << station.stationClass << endl;
        cout << "------------------" << endl;
    }

    logAction("Displayed all objects");
}

// Общий поиск объектов

void searchObjects(unordered_map<int, Pipe>& pipes,
                   unordered_map<int, CompressorStation>& stations) {
    int choice = readInt("Search Pipe - 0 or Station - 1: ");

    if (choice == 0) {
        unordered_map<int, Pipe> found = findPipes(pipes);

        if (found.empty()) {
            cout << "Nothing found!" << endl;
        }

        for (const auto& [id, pipe] : found) {
            cout << "ID: " << pipe.id << endl;
            cout << "Name: " << pipe.name << endl;
            cout << "Length: " << pipe.length << endl;
            cout << "Diameter: " << pipe.diameter << endl;
            cout << "Under repair: "
                 << (pipe.underRepair ? "Yes" : "No") << endl;
            cout << "------------------" << endl;
        }

        logAction("Searched pipes");
    }
    else if (choice == 1) {
        unordered_map<int, CompressorStation> found = findStations(stations);

        if (found.empty()) {
            cout << "Nothing found!" << endl;
        }

        for (const auto& [id, station] : found) {
            cout << "ID: " << station.id << endl;
            cout << "Name: " << station.name << endl;
            cout << "Workshops: " << station.workshopecount << endl;
            cout << "Working workshops: " << station.workshopworkingcount << endl;
            cout << "Station class: " << station.stationClass << endl;
            cout << "------------------" << endl;
        }
    }
    else {
        cout << "WRONG!" << endl;
    }
}

// Удаление объектов по ID

void deleteById(unordered_map<int, Pipe>& pipes,
                unordered_map<int, CompressorStation>& stations) {
    int choice = readInt("Delete Pipe - 0 or Station - 1: ");

    if (choice == 0) {
        int idp = readInt("Enter pipe ID: ");

        auto it = pipes.find(idp);

        if (it != pipes.end()) {
            pipes.erase(it);

            cout << "Pipe deleted!" << endl;
            logAction("Deleted pipe ID: " + to_string(idp));
            return;
        }

        cout << "Pipe not found!" << endl;
    }
    else if (choice == 1) {
        int idp = readInt("Enter station ID: ");

        auto it = stations.find(idp);

        if (it != stations.end()) {
            stations.erase(it);

            cout << "Station deleted!" << endl;
            logAction("Deleted station ID: " + to_string(idp));
            return;
        }

        cout << "Station not found!" << endl;
    }
    else {
        cout << "WRONG!" << endl;
    }
}

// Сохранение в файл

void saveToFile(unordered_map<int, Pipe>& pipes,
                unordered_map<int, CompressorStation>& stations) {
    string filename = readWord("Enter filename: ");

    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file for writing!" << endl;
        logAction("Failed to save file: " + filename);
        return;
    }

    for (const auto& [id, pipe] : pipes) {
        file << "P " << pipe.id << " " << pipe.name << " "
             << pipe.length << " " << pipe.diameter << " "
             << pipe.underRepair << endl;
    }

    for (const auto& [id, station] : stations) {
        file << "S " << station.id << " " << station.name << " "
             << station.workshopecount << " "
             << station.workshopworkingcount << " "
             << station.stationClass << endl;
    }

    file.close();

    cout << "Data saved to file!" << endl;
    logAction("Saved data to file: " + filename);
}

// Загрузка из файла

void loadFromFile(unordered_map<int, Pipe>& pipes,
                  unordered_map<int, CompressorStation>& stations,
                  int& idPipe, int& idStation) {

    string filename = readWord("Enter filename: ");

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file for reading!" << endl;
        logAction("Failed to load file: " + filename);
        return;
    }

    pipes.clear();
    stations.clear();

    idPipe = 1;
    idStation = 1;

    char type;

    while (file >> type) {
        if (type == 'P') {
            Pipe pipe;

            file >> pipe.id >> pipe.name >> pipe.length
                 >> pipe.diameter >> pipe.underRepair;

            if (file.fail()) break;

            pipes[pipe.id] = pipe;

            if (pipe.id >= idPipe) {
                idPipe = pipe.id + 1;
            }
        }
        else if (type == 'S') {
            CompressorStation station;

            file >> station.id >> station.name
                 >> station.workshopecount
                 >> station.workshopworkingcount
                 >> station.stationClass;

            if (file.fail()) break;

            stations[station.id] = station;

            if (station.id >= idStation) {
                idStation = station.id + 1;
            }
        }
        else {
            cout << "Unknown object type in file!" << endl;
            break;
        }
    }

    file.close();

    cout << "Data loaded from file!" << endl;
    logAction("Loaded data from file: " + filename);
}

void printMenu() {
    cout << "\n===== MENU =====" << endl;
    cout << "1 - Add pipe" << endl;
    cout << "2 - Add compressor station" << endl;
    cout << "3 - Show objects" << endl;
    cout << "4 - Edit pipe" << endl;
    cout << "5 - Edit compressor station" << endl;
    cout << "6 - Save to file" << endl;
    cout << "7 - Load from file" << endl;
    cout << "8 - Delete object" << endl;
    cout << "9 - Search objects" << endl;
    cout << "10 - Batch edit pipes" << endl;
    cout << "0 - Exit" << endl;
    cout << "================" << endl;
}
