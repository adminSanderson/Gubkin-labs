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

        // Связь с газотранспортной сетью.
        // 0 означает, что труба ещё свободна (не подключена ни к одной КС).

        int inputStationId = 0;
        int outputStationId = 0;

        // Свободна ли труба (не участвует в сети)

        bool isFree() const {
            return inputStationId == 0;
        }
};

// Допустимые диаметры труб (мм) - 500, 700, 1000, 1400

bool isAllowedDiameter(int diameter);

// Ввод диаметра с проверкой допустимых значений

int readDiameter(const string& prompt);

void addPipe(Pipe& pipe, int& idPipe);

void editPipe(vector<Pipe>& pipes);

// Поиск труб по фильтру

vector<int> findPipes(vector<Pipe>& pipes);

// Пакетное редактирование труб

void batchEditPipes(vector<Pipe>& pipes);
