#pragma once

#include <string>

using namespace std; // мои хотелки :)

// Устойчивый ввод с консоли.
// При некорректном вводе запрос повторяется, поток не ломается.

// Целое число (0, -5, 42, ...)
int readInt(const string& prompt);

// Вещественное число (10, 33.5, ...)
double readDouble(const string& prompt);

// Логическое значение: 1 - да (true), 0 - нет (false)
bool readBool(const string& prompt);

// Строка без пробелов
string readWord(const string& prompt);
