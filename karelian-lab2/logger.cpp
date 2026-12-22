#include "logger.h"

#include <fstream>

void logAction(const string& action) {
    ofstream logFile("log.txt", ios::app);
    
    if (logFile.is_open()) {
        logFile << action << endl;
        logFile.close();
    }
}
