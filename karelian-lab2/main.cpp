#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std; //мои хотелки :)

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

    pipe.underRepair = true;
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
}

void showObjects(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    cout << "Pipe:" << endl;
    for (Pipe& pipe : pipes) {
        cout << pipe.id << endl;
        cout << pipe.name << endl;
        cout << pipe.length << endl;
        cout << pipe.diameter << endl;
    }

    cout << "CompressorStation:" << endl;
    for (CompressorStation& station : stations) {
        cout << station.id << endl;
        cout << station.name << endl;
        cout << station.workshopecount << endl;
        cout << station.workshopworkingcount << endl;
    }
}

void editPipe(vector<Pipe>& pipes) {
    int idp;
    cout << "Write pipe's id: " << endl;
    cin >> idp;

    for (Pipe& pipe : pipes) {
        if (pipe.id == idp) {
            if (pipe.underRepair == true) {
                pipe.underRepair = false;
            } else {
                pipe.underRepair = true;
            }
            cout << "OK" << endl;
            return;
        }
    }

    cout << "WRONG!" << endl;
}

void editStation(vector<CompressorStation>& stations) {
    int idp;
    cout << "Write station's id: " << endl;
    cin >> idp;

    for (CompressorStation& station : stations) {
        if (station.id == idp) {
            station.workshopworkingcount = 0;
            cout << "OK" << endl;
            return;
        }
    }

    cout << "WRONG!" << endl;
}

void saveToFile(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    ofstream file("data.txt");
    if (!file.is_open()) {
        cout << "Error opening file for writing!" << endl;
        return;
    }

    for (Pipe& pipe : pipes) {
        file << pipe.id << " " << pipe.name << " " << pipe.length << " " << pipe.diameter << " " << pipe.underRepair << endl;
    }

    for (CompressorStation& station : stations) {
        file << station.id << " " << station.name << " " << station.workshopecount << " " << station.workshopworkingcount << " " << station.stationClass << endl;
    }

    file.close();
    cout << "Data saved to file." << endl;
}

void loadFromFile(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    ifstream file("data.txt");
    if (!file.is_open()) {
        cout << "Error opening file for reading!" << endl;
        return;
    }

    pipes.clear();
    stations.clear();

    while (!file.eof()) {
        Pipe pipe;
        CompressorStation station;

        file >> pipe.id >> pipe.name >> pipe.length >> pipe.diameter >> pipe.underRepair;
        if (file.fail()) break;
        pipes.push_back(pipe);

        file >> station.id >> station.name >> station.workshopecount >> station.workshopworkingcount >> station.stationClass;
        if (file.fail()) break;
        stations.push_back(station);
    }

    file.close();
    cout << "Data loaded from file." << endl;
}


void deleteById(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    int choice, idp;

    cout << "Write Pipe - 0 or Station - 1" << endl;
    cin >> choice;

    if (choice == 0) {
        cout << "Enter pipe ID: ";
        cin >> idp;

        for (auto it = pipes.begin(); it != pipes.end(); ++it) {
            if (it->id == idp) {
                pipes.erase(it);
                cout << "Pipe deleted!\n";
                return;
            }
        }

        cout << "Pipe not found!\n";
    }
    else if (choice == 1) {
        cout << "Enter station ID: ";
        cin >> idp;

        for (auto it = stations.begin(); it != stations.end(); ++it) {
            if (it->id == idp) {
                stations.erase(it);
                cout << "Station deleted!\n";
                return;
            }
        }

        cout << "Station not found!\n";
    }
    else {
        cout << "WRONG" << endl;
    }
}

void searchObjects(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    int choice, idp;

    cout << "Search Pipe - 0 or Station - 1" << endl;
    cin >> choice;

    if (choice == 0) {
        cout << "Enter pipe ID: ";
        cin >> idp;

        for (Pipe& pipe : pipes) {
            if (pipe.id == idp) {
                cout << "Pipe found:\n";
                cout << "ID: " << pipe.id << "\nName: " << pipe.name << "\nLength: " << pipe.length << "\nDiameter: " << pipe.diameter << "\nUnder Repair: " << (pipe.underRepair ? "Yes" : "No") << endl;
                return;
            }
        }

        cout << "Pipe not found!\n";
    }
    else if (choice == 1) {
        cout << "Enter station ID: ";
        cin >> idp;

        for (CompressorStation& station : stations) {
            if (station.id == idp) {
                cout << "Station found:\n";
                cout << "ID: " << station.id << "\nName: " << station.name << "\nWorkshops: " << station.workshopecount << "\nWorking Workshops: " << station.workshopworkingcount << "\nClass: " << station.stationClass << endl;
                return;
            }
        }

        cout << "Station not found!\n";
    }
    else {
        cout << "WRONG" << endl;
    }
}



void printMenu() {
    cout << "\n===== MENU =====\n";
    cout << "1 - Add pipe\n";
    cout << "2 - Add compressor station\n";
    cout << "3 - Show Pipe and Compressor objects\n";
    cout << "4 - Edit pipe (mark as under repair)\n";
    cout << "5 - Edit compressor station (stop all workshops)\n";
    cout << "6 - Save pipe and compressor station to file\n";
    cout << "7 - Load pipe and compressor station from file\n";
    cout << "0 - Exit\n";
    cout << "================\n";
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
                loadFromFile(pipes, stations);
                break;
            case 0:
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}