#pragma once

#include <vector>

#include "pipe.h"
#include "compressorstation.h"

using namespace std; // мои хотелки :)

void showObjects(vector<Pipe>& pipes, vector<CompressorStation>& stations);

// Общий поиск объектов

void searchObjects(vector<Pipe>& pipes, vector<CompressorStation>& stations);

// Удаление объектов по ID

void deleteById(vector<Pipe>& pipes, vector<CompressorStation>& stations);

// Сохранение в файл

void saveToFile(vector<Pipe>& pipes, vector<CompressorStation>& stations);

// Загрузка из файла

void loadFromFile(vector<Pipe>& pipes,
                  vector<CompressorStation>& stations,
                  int& idPipe, int& idStation);

void printMenu();
