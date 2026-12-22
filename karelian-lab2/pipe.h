#pragma once

#include <string>
#include <unordered_map>

using namespace std; // мои хотелки :)

class Pipe {
    public:
        int id;
        string name;
        int length;
        int diameter;
        bool underRepair = false;
};

void addPipe(unordered_map<int, Pipe>& pipes, int& idPipe);

void editPipe(unordered_map<int, Pipe>& pipes);

unordered_map<int, Pipe> findPipes(unordered_map<int, Pipe>& pipes);

void batchEditPipes(unordered_map<int, Pipe>& pipes);