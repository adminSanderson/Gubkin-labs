#pragma once

#include <vector>

#include "pipe.h"
#include "compressorstation.h"

using namespace std; // мои хотелки :)

// Газотранспортная сеть.
// Вершины графа - компрессорные станции, рёбра - трубы,
// соединяющие КС входа и КС выхода.

// Соединить две КС трубой.
// Пользователь указывает id КС входа, id КС выхода и диаметр трубы.
// Сначала ищется свободная труба нужного диаметра, если её нет - создаётся новая.

void connectStations(vector<Pipe>& pipes,
                     vector<CompressorStation>& stations,
                     int& idPipe);

// Показать газотранспортную сеть (рёбра и списки смежности)

void showNetwork(vector<Pipe>& pipes, vector<CompressorStation>& stations);

// Топологическая сортировка графа сети (алгоритм Кана)

void topologicalSort(vector<Pipe>& pipes, vector<CompressorStation>& stations);
