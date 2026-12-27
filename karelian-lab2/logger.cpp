#include "logger.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "manager.h"

using namespace std;

// переменная остановы для нового логгированияъ
static bool replaying = false;

void logAction(int code, const string& data) {
    if (replaying) return;

    ofstream file("log.txt", ios::app);
    if (!file.is_open()) return;

    file << setw(2) << setfill('0') << code;
    if (!data.empty()) file << ' ' << data;
    file << '\n';
}

void logdebbuging(const string& namefile,
                  unordered_map<int, Pipe>& pipes,
                  unordered_map<int, CompressorStation>& stations,
                  int& idPipe,
                  int& idStation) {

    ifstream fs(namefile);
    if (!fs.is_open()) {
        cout << "Cannot open log file: " << namefile << '\n';
        return;
    }

    replaying = true;
    string line;

    while (getline(fs, line)) {
        istringstream iss(line);
        int code;

        if (!(iss >> code)) continue;

        switch (code) {
            case LOG_ADD_PIPE: {
                Pipe p;
                iss >> p.id >> p.name >> p.length
                    >> p.diameter >> p.underRepair;

                pipes[p.id] = p;
                idPipe = max(idPipe, p.id + 1);

                cout << "Replayed 01: added pipe ID " << p.id << '\n';
                break;
            }

            case LOG_ADD_STATION: {
                CompressorStation s;
                iss >> s.id >> s.name >> s.workshopecount
                    >> s.workshopworkingcount >> s.stationClass;

                stations[s.id] = s;
                idStation = max(idStation, s.id + 1);

                cout << "Replayed 02: added station ID " << s.id << '\n';
                break;
            }

            case LOG_SHOW:
                showObjects(pipes, stations);
                break;

            case LOG_EDIT_PIPE: {
                int id;
                if (iss >> id && pipes.count(id)) {
                    pipes[id].underRepair = !pipes[id].underRepair;
                    cout << "Replayed 04: edited pipe ID " << id << '\n';
                }
                break;
            }

            case LOG_EDIT_STATION: {
                int id;
                if (iss >> id && stations.count(id)) {
                    stations[id].workshopworkingcount = 0;
                    cout << "Replayed 05: edited station ID " << id << '\n';
                }
                break;
            }

            case LOG_SAVE: {
                string filename;
                if (iss >> filename)
                    saveToFile(pipes, stations, filename);
                break;
            }

            case LOG_LOAD: {
                string filename;
                if (iss >> filename)
                    loadFromFile(pipes, stations, idPipe, idStation, filename);
                break;
            }

            case LOG_DELETE: {
                char type;
                int id;

                if (!(iss >> type >> id)) break;

                if (type == 'P') pipes.erase(id);
                if (type == 'S') stations.erase(id);

                cout << "Replayed 08: deleted " << type << " ID " << id << '\n';
                break;
            }

            case LOG_SEARCH:
                cout << "Replayed 09: search (read-only, no changes)\n";
                break;

            case LOG_BATCH_EDIT: {
                int id, repair;

                if (iss >> id >> repair && pipes.count(id)) {
                    pipes[id].underRepair = repair;
                    cout << "Replayed 10: batch edited pipe ID " << id << '\n';
                }
                break;
            }

            case LOG_EXIT:
                cout << "Replayed 00: exit\n";
                break;

            default:
                cout << "Unknown log code: " << code << '\n';
        }
    }

    replaying = false;
}