
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std; // мои хотелки :)

class Pipe {
    public:
        int id;
        string name;
        int length;
        int diameter;
        bool underRepair = false;
};

class CompressorStation {
    public:
        int id;
        string name;
        int workshopecount;
        int workshopworkingcount;
        int stationClass;
};

void logAction(const string& action) {
    ofstream logFile("log.txt", ios::app);

    if (logFile.is_open()) {
        logFile << action << endl;
        logFile.close();
    }
}

void addPipe(Pipe& pipe, int& idPipe) {
    pipe.id = idPipe++;

    cout << "Enter pipe name: ";
    cin >> pipe.name;

    cout << "Enter pipe length: ";
    cin >> pipe.length;

    cout << "Enter pipe diameter: ";
    cin >> pipe.diameter;

    int repair;
    cout << "Under repair? (1 - yes, 0 - no): ";
    cin >> repair;

    pipe.underRepair = (repair == 1);

    logAction("Added pipe ID: " + to_string(pipe.id));
}

void addCompressorStation(CompressorStation& station, int& idStation) {
    station.id = idStation++;

    cout << "Enter station name: ";
    cin >> station.name;

    cout << "Enter number of workshops: ";
    cin >> station.workshopecount;

    cout << "Enter number of working workshops: ";
    cin >> station.workshopworkingcount;

    cout << "Enter station class: ";
    cin >> station.stationClass;

    logAction("Added station ID: " + to_string(station.id));
}

void showObjects(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    cout << "\n===== PIPES =====" << endl;

    for (Pipe& pipe : pipes) {
        cout << "ID: " << pipe.id << endl;
        cout << "Name: " << pipe.name << endl;
        cout << "Length: " << pipe.length << endl;
        cout << "Diameter: " << pipe.diameter << endl;
        cout << "Under repair: " << (pipe.underRepair ? "Yes" : "No") << endl;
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

void editPipe(vector<Pipe>& pipes) {
    int idp;

    cout << "Write pipe's ID: ";
    cin >> idp;

    for (Pipe& pipe : pipes) {
        if (pipe.id == idp) {
            pipe.underRepair = !pipe.underRepair;

            cout << "Pipe edited!" << endl;

            logAction("Edited pipe ID: " + to_string(pipe.id));
            return;
        }
    }

    cout << "WRONG!" << endl;
    logAction("Failed to edit pipe");
}

void editStation(vector<CompressorStation>& stations) {
    int idp;

    cout << "Write station's ID: ";
    cin >> idp;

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

// Поиск труб по фильтру

vector<int> findPipes(vector<Pipe>& pipes) {
    vector<int> found;

    int choice;

    cout << "Search pipes by:" << endl;
    cout << "0 - Name" << endl;
    cout << "1 - Under repair" << endl;
    cin >> choice;

    if (choice == 0) {
        string name;

        cout << "Enter pipe name: ";
        cin >> name;

        for (int i = 0; i < pipes.size(); i++) {
            if (pipes[i].name == name) {
                found.push_back(i);
            }
        }
    }
    else if (choice == 1) {
        bool repair;

        cout << "Under repair? (1 - yes, 0 - no): ";
        cin >> repair;

        for (int i = 0; i < pipes.size(); i++) {
            if (pipes[i].underRepair == repair) {
                found.push_back(i);
            }
        }
    }
    else {
        cout << "WRONG!" << endl;
    }

    return found;
}

// Поиск КС по фильтру

void findStations(vector<CompressorStation>& stations) {
    int choice;

    cout << "Search stations by:" << endl;
    cout << "0 - Name" << endl;
    cout << "1 - Percentage of unused workshops" << endl;
    cin >> choice;

    if (choice == 0) {
        string name;

        cout << "Enter station name: ";
        cin >> name;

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
        double percent;

        cout << "Enter percentage of unused workshops: ";
        cin >> percent;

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

// Общий поиск объектов

void searchObjects(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    int choice;

    cout << "Search Pipe - 0 or Station - 1: ";
    cin >> choice;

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

// Пакетное редактирование труб

void batchEditPipes(vector<Pipe>& pipes) {
    vector<int> found = findPipes(pipes);

    if (found.empty()) {
        cout << "Nothing found!" << endl;
        logAction("Batch edit: nothing found");
        return;
    }

    cout << "\nFound pipes:" << endl;

    for (int i : found) {
        cout << "ID: " << pipes[i].id
             << " Name: " << pipes[i].name
             << " Under repair: " << pipes[i].underRepair << endl;
    }

    int choice;

    cout << "\nEdit all found pipes - 0" << endl;
    cout << "Choose pipes by ID - 1" << endl;
    cin >> choice;

    bool newRepair;

    cout << "Set under repair? (1 - yes, 0 - no): ";
    cin >> newRepair;

    if (choice == 0) {
        for (int i : found) {
            pipes[i].underRepair = newRepair;
        }

        cout << "All found pipes edited!" << endl;
        logAction("Batch edited all found pipes");
    }
    else if (choice == 1) {
        int idp;

        cout << "Enter pipe ID (0 to finish): ";
        cin >> idp;

        while (idp != 0) {
            bool isFound = false;

            for (int i : found) {
                if (pipes[i].id == idp) {
                    pipes[i].underRepair = newRepair;
                    cout << "Pipe edited!" << endl;
                    isFound = true;

                    logAction("Batch edited pipe ID: " + to_string(idp));
                    break;
                }
            }

            if (!isFound) {
                cout << "This pipe is not in search results!" << endl;
            }

            cout << "Enter next pipe ID (0 to finish): ";
            cin >> idp;
        }
    }
    else {
        cout << "WRONG!" << endl;
    }
}

// Удаление объектов по ID

void deleteById(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    int choice, idp;

    cout << "Delete Pipe - 0 or Station - 1: ";
    cin >> choice;

    if (choice == 0) {
        cout << "Enter pipe ID: ";
        cin >> idp;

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
        cout << "Enter station ID: ";
        cin >> idp;

        for (auto it = stations.begin(); it != stations.end(); ++it) {
            if (it->id == idp) {
                stations.erase(it);

                cout << "Station deleted!" << endl;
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
    string filename;

    cout << "Enter filename: ";
    cin >> filename;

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

    file.close();

    cout << "Data saved to file!" << endl;
    logAction("Saved data to file: " + filename);
}

// Загрузка из файла

void loadFromFile(vector<Pipe>& pipes,
                  vector<CompressorStation>& stations,
                  int& idPipe, int& idStation) {

    string filename;

    cout << "Enter filename: ";
    cin >> filename;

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
    cout << "Your choice: ";
}

int main() {
    vector<Pipe> pipes;
    vector<CompressorStation> stations;

    int idPipe = 1;
    int idStation = 1;

    while (true) {
        printMenu();

        int choice;
        cin >> choice;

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
