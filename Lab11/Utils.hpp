// Utils.hpp — вспомогательные функции для безопасного ввода

#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>

using namespace std;



int safeInputInt(const string& prompt, bool allowZero = true, bool allowNegative = false); // безопасный ввод целого числа | Текст, проверка на ноль, проверка на отрицательное
string safeInputString(const string& prompt); // безопасный ввод строки | Текст
bool safeInputBool(const string& prompt); // безопасный ввод логического значения | Текст

#endif // UTILS_HPP