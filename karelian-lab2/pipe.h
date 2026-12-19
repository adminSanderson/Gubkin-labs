#pragma once

#include <string>
#include <vector>

using namespace std; // мои хотелки :)

class Pipe {
    public:
        int id;
        string name;
        int length;
        int diameter;
        bool underRepair = false;
};

void addPipe(Pipe& pipe, int& idPipe);

void editPipe(vector<Pipe>& pipes);

// Поиск труб по фильтру

vector<int> findPipes(vector<Pipe>& pipes);

// Пакетное редактирование труб

void batchEditPipes(vector<Pipe>& pipes);
