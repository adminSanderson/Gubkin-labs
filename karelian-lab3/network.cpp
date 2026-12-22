#include "network.h"
#include "logger.h"
#include "input.h"

#include <iostream>
#include <queue>
#include <map>

// Существует ли КС с таким id

static bool stationExists(const vector<CompressorStation>& stations, int id) {
    for (const CompressorStation& station : stations) {
        if (station.id == id) {
            return true;
        }
    }

    return false;
}

// Ищем свободную (не подключённую к сети) трубу нужного диаметра.
// Возвращаем индекс в векторе pipes или -1, если такой трубы нет.

static int findFreePipe(const vector<Pipe>& pipes, int diameter) {
    for (int i = 0; i < (int)pipes.size(); i++) {
        if (pipes[i].isFree() && pipes[i].diameter == diameter) {
            return i;
        }
    }

    return -1;
}

void connectStations(vector<Pipe>& pipes,
                     vector<CompressorStation>& stations,
                     int& idPipe) {

    // if (stations.size() < 2) {
    //     cout << "Need at least two stations to build a network!" << endl;
    //     logAction("Failed to connect stations: not enough stations");
    //     return;
    // }

    int inputId = readInt("Enter input station ID: ");
    int outputId = readInt("Enter output station ID: ");

    if (!stationExists(stations, inputId)) {
        cout << "Input station not found!" << endl;
        logAction("Failed to connect: input station not found");
        return;
    }

    if (!stationExists(stations, outputId)) {
        cout << "Output station not found!" << endl;
        logAction("Failed to connect: output station not found");
        return;
    }

    if (inputId == outputId) {
        cout << "Input and output stations must be different!" << endl;
        logAction("Failed to connect: same station");
        return;
    }

    int diameter = readDiameter("Enter pipe diameter (500, 700, 1000, 1400): ");

    int index = findFreePipe(pipes, diameter);

    if (index != -1) {
        // Используем уже существующую свободную трубу

        pipes[index].inputStationId = inputId;
        pipes[index].outputStationId = outputId;

        cout << "Used existing free pipe ID: " << pipes[index].id << endl;
        logAction("Connected stations " + to_string(inputId) + " -> " +
                  to_string(outputId) + " with pipe ID: " +
                  to_string(pipes[index].id));
        return;
    }

    // Свободной трубы нет - создаём новую

    Pipe pipe;
    pipe.id = idPipe++;
    pipe.name = readWord("Enter pipe name: ");
    pipe.length = readInt("Enter pipe length: ");
    pipe.diameter = diameter;
    pipe.underRepair = false;

    pipe.inputStationId = inputId;
    pipe.outputStationId = outputId;

    pipes.push_back(pipe);

    cout << "Created new pipe ID: " << pipe.id << endl;
    logAction("Connected stations " + to_string(inputId) + " -> " +
              to_string(outputId) + " with new pipe ID: " +
              to_string(pipe.id));
}

void showNetwork(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    cout << "\n===== GAS TRANSPORT NETWORK =====" << endl;

    bool hasEdges = false;

    for (Pipe& pipe : pipes) {
        if (pipe.isFree()) {
            continue;
        }

        hasEdges = true;

        cout << "KS(" << pipe.inputStationId << ") --[pipe "
             << pipe.id << ", d=" << pipe.diameter << " mm]--> KS("
             << pipe.outputStationId << ")" << endl;
    }

    if (!hasEdges) {
        cout << "Network is empty. Connect stations first." << endl;
        logAction("Displayed empty network");
        return;
    }

    // Списки смежности

    cout << "\nAdjacency list:" << endl;

    for (CompressorStation& station : stations) {
        bool printed = false;

        for (Pipe& pipe : pipes) {
            if (!pipe.isFree() && pipe.inputStationId == station.id) {
                if (!printed) {
                    cout << "KS " << station.id << " -> ";
                    printed = true;
                }
                else {
                    cout << ", ";
                }

                cout << pipe.outputStationId;
            }
        }

        if (printed) {
            cout << endl;
        }
    }

    logAction("Displayed gas transport network");
}

void topologicalSort(vector<Pipe>& pipes,
                     vector<CompressorStation>& stations) {

    if (stations.empty()) {
        cout << "No stations to sort!" << endl;
        logAction("Failed topological sort: no stations");
        return;
    }

    map<int, vector<int>> adjacency;
    map<int, int> inDegree;

    for (CompressorStation& station : stations) {
        adjacency[station.id];
        inDegree[station.id] = 0;
    }

    // Строим граф только по подключённым трубам

    for (Pipe& pipe : pipes) {
        if (pipe.isFree()) {
            continue;
        }

        if (adjacency.find(pipe.inputStationId) == adjacency.end() ||
            adjacency.find(pipe.outputStationId) == adjacency.end()) {
            continue;
        }

        adjacency[pipe.inputStationId].push_back(pipe.outputStationId);
        inDegree[pipe.outputStationId]++;
    }

    queue<int> zeroIn;

    for (CompressorStation& station : stations) {
        if (inDegree[station.id] == 0) {
            zeroIn.push(station.id);
        }
    }

    vector<int> order;

    while (!zeroIn.empty()) {
        int current = zeroIn.front();
        zeroIn.pop();

        order.push_back(current);

        for (int next : adjacency[current]) {
            if (--inDegree[next] == 0) {
                zeroIn.push(next);
            }
        }
    }

    if ((int)order.size() != (int)stations.size()) {
        cout << "Cycle detected! Topological sort is impossible." << endl;
        logAction("Topological sort failed: cycle detected");
        return;
    }

    cout << "Topological order: ";

    for (int i = 0; i < (int)order.size(); i++) {
        if (i > 0) {
            cout << " -> ";
        }

        cout << order[i];
    }

    cout << endl;
    logAction("Performed topological sort");
}
