#pragma once

#include <string>
#include <vector>

using namespace std; // мои хотелки :)

class CompressorStation {
    public:
        int id;
        string name;
        int workshopecount;
        int workshopworkingcount;
        int stationClass;
};

void addCompressorStation(CompressorStation& station, int& idStation);

void editStation(vector<CompressorStation>& stations);

// Поиск КС по фильтру

void findStations(vector<CompressorStation>& stations);
