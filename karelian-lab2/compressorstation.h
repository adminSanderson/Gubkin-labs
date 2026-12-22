#pragma once

#include <string>
#include <unordered_map>

using namespace std; // мои хотелки :)

class CompressorStation {
    public:
        int id;
        string name;
        int workshopecount;
        int workshopworkingcount;
        int stationClass;
};

void addCompressorStation(unordered_map<int, CompressorStation>& stations,
                          int& idStation);

void editStation(unordered_map<int, CompressorStation>& stations);

// Поиск КС по фильтру

unordered_map<int, CompressorStation> findStations(unordered_map<int, CompressorStation>& stations);
