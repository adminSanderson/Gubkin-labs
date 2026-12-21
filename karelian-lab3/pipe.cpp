#include "pipe.h"
#include "logger.h"
#include "input.h"

#include <iostream>

// Допустимые диаметры труб (мм)

bool isAllowedDiameter(int diameter) {
    return diameter == 500 || diameter == 700 ||
           diameter == 1000 || diameter == 1400;
}

// Ввод диаметра с проверкой допустимых значений

int readDiameter(const string& prompt) {
    while (true) {
        int diameter = readInt(prompt);

        if (isAllowedDiameter(diameter)) {
            return diameter;
        }

        cout << "Allowed diameters: 500, 700, 1000, 1400." << endl;
    }
}

void addPipe(Pipe& pipe, int& idPipe) {
    pipe.id = idPipe++;

    pipe.name = readWord("Enter pipe name: ");
    pipe.length = readInt("Enter pipe length: ");
    pipe.diameter = readDiameter("Enter pipe diameter (500, 700, 1000, 1400): ");
    pipe.underRepair = readBool("Under repair? (1 - yes, 0 - no): ");

    logAction("Added pipe ID: " + to_string(pipe.id));
}

void editPipe(vector<Pipe>& pipes) {
    int idp = readInt("Write pipe's ID: ");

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

// Поиск труб по фильтру

vector<int> findPipes(vector<Pipe>& pipes) {
    vector<int> found;

    cout << "Search pipes by:" << endl;
    cout << "0 - Name" << endl;
    cout << "1 - Under repair" << endl;
    int choice = readInt("Your choice: ");

    if (choice == 0) {
        string name = readWord("Enter pipe name: ");

        for (int i = 0; i < (int)pipes.size(); i++) {
            if (pipes[i].name == name) {
                found.push_back(i);
            }
        }
    }
    else if (choice == 1) {
        bool repair = readBool("Under repair? (1 - yes, 0 - no): ");

        for (int i = 0; i < (int)pipes.size(); i++) {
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

    cout << "\nEdit all found pipes - 0" << endl;
    cout << "Choose pipes by ID - 1" << endl;
    int choice = readInt("Your choice: ");

    bool newRepair = readBool("Set under repair? (1 - yes, 0 - no): ");

    if (choice == 0) {
        for (int i : found) {
            pipes[i].underRepair = newRepair;
        }

        cout << "All found pipes edited!" << endl;
        logAction("Batch edited all found pipes");
    }
    else if (choice == 1) {
        int idp = readInt("Enter pipe ID (0 to finish): ");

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

            idp = readInt("Enter next pipe ID (0 to finish): ");
        }
    }
    else {
        cout << "WRONG!" << endl;
    }
}
