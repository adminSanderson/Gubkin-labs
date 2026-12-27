#pragma once

#include <string>
#include <unordered_map>

#include "pipe.h"
#include "compressorstation.h"

using namespace std; // мои хотелки :)

void showObjects(unordered_map<int, Pipe>& pipes,
                 unordered_map<int, CompressorStation>& stations);

// Общий поиск объектов

void searchObjects(unordered_map<int, Pipe>& pipes,
                   unordered_map<int, CompressorStation>& stations);

// Удаление объектов по ID

void deleteById(unordered_map<int, Pipe>& pipes,
                unordered_map<int, CompressorStation>& stations);

// Сохранение в файл

// Имя файла можно не указывать - тогда оно спрашивается у пользователя.
void saveToFile(unordered_map<int, Pipe>& pipes,
                unordered_map<int, CompressorStation>& stations,
                const string& filename = "");

// Загрузка из файла

void loadFromFile(unordered_map<int, Pipe>& pipes,
                  unordered_map<int, CompressorStation>& stations,
                  int& idPipe, int& idStation,
                  const string& filename = "");

void printMenu();
