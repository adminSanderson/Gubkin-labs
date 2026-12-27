#pragma once

#include <string>
#include <unordered_map>

#include "pipe.h"
#include "compressorstation.h"

using namespace std; // мои хотелки :)

// Двухзначные коды команд (совпадают с пунктами меню).
enum LogCode {
    LOG_EXIT         = 0,   // 00 - выход
    LOG_ADD_PIPE     = 1,   // 01 - создать трубу
    LOG_ADD_STATION  = 2,   // 02 - создать КС
    LOG_SHOW         = 3,   // 03 - показать объекты
    LOG_EDIT_PIPE    = 4,   // 04 - редактировать трубу
    LOG_EDIT_STATION = 5,   // 05 - редактировать КС
    LOG_SAVE         = 6,   // 06 - сохранить в файл
    LOG_LOAD         = 7,   // 07 - загрузить из файла
    LOG_DELETE       = 8,   // 08 - удалить объект
    LOG_SEARCH       = 9,   // 09 - поиск объектов
    LOG_BATCH_EDIT   = 10   // 10 - пакетное редактирование
};

// Записать в log.txt код команды (двухзначный) и, если есть, данные.
void logAction(int code, const string& data = "");

// Прочитать лог-файл и повторить все записанные команды.
// Действия применяются поверх текущих данных (pipes/stations из main).
void logdebbuging(const string& namefile,
                  unordered_map<int, Pipe>& pipes,
                  unordered_map<int, CompressorStation>& stations,
                  int& idPipe,
                  int& idStation);
