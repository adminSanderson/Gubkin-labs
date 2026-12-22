#include "pipe.h"
#include "logger.h"
#include "input.h"

#include <iostream>

void addPipe(unordered_map<int, Pipe>& pipes, int& idPipe) {
    Pipe pipe;
    pipe.id = idPipe;

    pipe.name = readWord("Enter pipe name: ");
    pipe.length = readInt("Enter pipe length: ");
    pipe.diameter = readInt("Enter pipe diameter: ");
    pipe.underRepair = readBool("Under repair? (1 - yes, 0 - no): ");

    pipes[idPipe++] = pipe;

    logAction("Added pipe ID: " + to_string(pipe.id));
}

void editPipe(unordered_map<int, Pipe>& pipes) {
    int idp = readInt("Write pipe's ID: ");

    auto it = pipes.find(idp);

    if (it != pipes.end()) {
        it->second.underRepair = !it->second.underRepair;

        cout << "Pipe edited!" << endl;

        logAction("Edited pipe ID: " + to_string(it->second.id));
        return;
    }

    cout << "WRONG!" << endl;
    logAction("Failed to edit pipe");
}

// Поиск труб по фильтру

unordered_map<int, Pipe> findPipes(unordered_map<int, Pipe>& pipes) {
    unordered_map<int, Pipe> found;

    cout << "Search pipes by:" << endl;
    cout << "0 - Name" << endl;
    cout << "1 - Under repair" << endl;
    int choice = readInt("Your choice: ");

    if (choice == 0) {
        string name = readWord("Enter pipe name: ");

        for (auto& [id, pipe] : pipes) {
            if (pipe.name == name) {
                found[id] = pipe;
            }
        }
    }
    else if (choice == 1) {
        bool repair = readBool("Under repair? (1 - yes, 0 - no): ");

        for (auto& [id, pipe] : pipes) {
            if (pipe.underRepair == repair) {
                found[id] = pipe;
            }
        }
    }
    else {
        cout << "WRONG!" << endl;
    }

    return found;
}

// Пакетное редактирование труб

void batchEditPipes(unordered_map<int, Pipe>& pipes) {
    unordered_map<int, Pipe> found = findPipes(pipes);

    if (found.empty()) {
        cout << "Nothing found!" << endl;
        logAction("Batch edit: nothing found");
        return;
    }
    
    cout << "\nFound pipes:" << endl;

    for (const auto& [id, pipe] : found) {
        cout << "ID: " << pipe.id
             << " Name: " << pipe.name
             << " Under repair: " << pipe.underRepair << endl;
    }

    cout << "\nEdit all found pipes - 0" << endl;
    cout << "Choose pipes by ID - 1" << endl;
    int choice = readInt("Your choice: ");

    bool newRepair = readBool("Set under repair? (1 - yes, 0 - no): ");

    if (choice == 0) {
        for (const auto& [id, pipe] : found) {
            pipes[id].underRepair = newRepair;
        }

        cout << "All found pipes edited!" << endl;
        logAction("Batch edited all found pipes");
    }
    else if (choice == 1) {
        int idp = readInt("Enter pipe ID (0 to finish): ");

        while (idp != 0) {
            bool isFound = false;

            for (const auto& [id, pipe] : found) {
                if (id == idp) {
                    pipes[id].underRepair = newRepair;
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
