#include "manager.h"
#include "logger.h"
#include "input.h"

#include <iostream>
#include <fstream>

void showObjects(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    cout << "\n===== PIPES =====" << endl;

    for (Pipe& pipe : pipes) {
        cout << "ID: " << pipe.id << endl;
        cout << "Name: " << pipe.name << endl;
        cout << "Length: " << pipe.length << endl;
        cout << "Diameter: " << pipe.diameter << endl;
        cout << "Under repair: " << (pipe.underRepair ? "Yes" : "No") << endl;

        if (pipe.isFree()) {
            cout << "Status: free" << endl;
        }
        else {
            cout << "Status: in network (KS " << pipe.inputStationId
                 << " -> KS " << pipe.outputStationId << ")" << endl;
        }

        cout << "------------------" << endl;
    }

    cout << "\n===== COMPRESSOR STATIONS =====" << endl;

    for (CompressorStation& station : stations) {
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

void searchObjects(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    int choice = readInt("Search Pipe - 0 or Station - 1: ");

    if (choice == 0) {
        vector<int> found = findPipes(pipes);

        if (found.empty()) {
            cout << "Nothing found!" << endl;
        }

        for (int i : found) {
            cout << "ID: " << pipes[i].id << endl;
            cout << "Name: " << pipes[i].name << endl;
            cout << "Length: " << pipes[i].length << endl;
            cout << "Diameter: " << pipes[i].diameter << endl;
            cout << "Under repair: "
                 << (pipes[i].underRepair ? "Yes" : "No") << endl;

            if (pipes[i].isFree()) {
                cout << "Status: free" << endl;
            }
            else {
                cout << "Status: in network (KS " << pipes[i].inputStationId
                     << " -> KS " << pipes[i].outputStationId << ")" << endl;
            }

            cout << "------------------" << endl;
        }

        logAction("Searched pipes");
    }
    else if (choice == 1) {
        findStations(stations);
    }
    else {
        cout << "WRONG!" << endl;
    }
}

// Удаление объектов по ID

void deleteById(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    int choice = readInt("Delete Pipe - 0 or Station - 1: ");

    if (choice == 0) {
        int idp = readInt("Enter pipe ID: ");

        for (auto it = pipes.begin(); it != pipes.end(); ++it) {
            if (it->id == idp) {
                pipes.erase(it);

                cout << "Pipe deleted!" << endl;
                logAction("Deleted pipe ID: " + to_string(idp));
                return;
            }
        }

        cout << "Pipe not found!" << endl;
    }
    else if (choice == 1) {
        int idp = readInt("Enter station ID: ");

        for (auto it = stations.begin(); it != stations.end(); ++it) {
            if (it->id == idp) {
                // Отвязываем трубы, подключённые к этой КС.
                // Сами трубы остаются и снова становятся свободными.

                int freed = 0;

                for (Pipe& pipe : pipes) {
                    if (!pipe.isFree() &&
                        (pipe.inputStationId == idp ||
                         pipe.outputStationId == idp)) {
                        pipe.inputStationId = 0;
                        pipe.outputStationId = 0;
                        freed++;
                    }
                }

                stations.erase(it);

                cout << "Station deleted!" << endl;

                if (freed > 0) {
                    cout << "Freed pipes: " << freed << endl;
                }

                logAction("Deleted station ID: " + to_string(idp));
                return;
            }
        }

        cout << "Station not found!" << endl;
    }
    else {
        cout << "WRONG!" << endl;
    }
}

// Сохранение в файл

void saveToFile(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    string filename = readWord("Enter filename: ");

    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Error opening file for writing!" << endl;
        logAction("Failed to save file: " + filename);
        return;
    }

    for (Pipe& pipe : pipes) {
        file << "P " << pipe.id << " " << pipe.name << " "
             << pipe.length << " " << pipe.diameter << " "
             << pipe.underRepair << endl;
    }

    for (CompressorStation& station : stations) {
        file << "S " << station.id << " " << station.name << " "
             << station.workshopecount << " "
             << station.workshopworkingcount << " "
             << station.stationClass << endl;
    }

    // Связи КС-труба-КС (C pipeId inputStationId outputStationId)

    for (Pipe& pipe : pipes) {
        if (!pipe.isFree()) {
            file << "C " << pipe.id << " "
                 << pipe.inputStationId << " "
                 << pipe.outputStationId << endl;
        }
    }

    file.close();

    cout << "Data saved to file!" << endl;
    logAction("Saved data to file: " + filename);
}

// Загрузка из файла

void loadFromFile(vector<Pipe>& pipes,
                  vector<CompressorStation>& stations,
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

    // Связи читаем отдельно и применяем после загрузки труб

    vector<int> connPipe;
    vector<int> connIn;
    vector<int> connOut;

    char type;

    while (file >> type) {
        if (type == 'P') {
            Pipe pipe;

            file >> pipe.id >> pipe.name >> pipe.length
                 >> pipe.diameter >> pipe.underRepair;

            if (file.fail()) break;

            pipes.push_back(pipe);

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

            stations.push_back(station);

            if (station.id >= idStation) {
                idStation = station.id + 1;
            }
        }
        else if (type == 'C') {
            int pipeId, inId, outId;

            file >> pipeId >> inId >> outId;

            if (file.fail()) break;

            connPipe.push_back(pipeId);
            connIn.push_back(inId);
            connOut.push_back(outId);
        }
        else {
            cout << "Unknown object type in file!" << endl;
            break;
        }
    }

    // Применяем связи к загруженным трубам

    for (int i = 0; i < (int)connPipe.size(); i++) {
        for (Pipe& pipe : pipes) {
            if (pipe.id == connPipe[i]) {
                pipe.inputStationId = connIn[i];
                pipe.outputStationId = connOut[i];
                break;
            }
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
    cout << "11 - Connect stations with a pipe" << endl;
    cout << "12 - Show gas transport network" << endl;
    cout << "13 - Topological sort" << endl;
    cout << "0 - Exit" << endl;
    cout << "================" << endl;
}
