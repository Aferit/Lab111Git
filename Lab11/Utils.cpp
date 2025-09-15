// Utils.cpp — реализация вспомогательных функций для безопасного ввода
// Этот файл компилируется ОДИН РАЗ — предотвращает ошибку LNK2005

#include "Utils.hpp"
#include <iostream>
#include <string>
#include <limits> // для лимитов 
#include <cctype> // для проверки на типы данных

using namespace std;



int safeInputInt(const string& prompt, bool allowZero, bool allowNegative) 
{
    string input;
    int value;

    while (true) 
    {
        cout << prompt;
        getline(cin, input);

        if (input.empty()) 
        {
            cout << "Поле ввода не может быть пустым.\n";
            continue;
        }

        bool isValid = true;
        size_t startPos = 0; // size_t - нет риска отрицательных значений

        if (allowNegative && input[0] == '-') // & логическое И
        {
            if (input.length() == 1) 
            {
                isValid = false;
            }
            else {
                startPos = 1;
            }
        }

        for (size_t i = startPos; i < input.length(); ++i) 
        {
            if (!isdigit(input[i])) 
            {
                isValid = false;
                break;
            }
        }

        if (!isValid) 
        {
            cout << "Введите целое число >=0.\n";
            continue;
        }

        try 
        {
            size_t pos;
            value = stoi(input, &pos);
            if (pos != input.length()) 
            {
                throw invalid_argument("Завершающие символы");
            }
        }
        catch (...) 
        {
            cout << "Неверный формат числа.\n";
            continue;
        }

        if (!allowZero && value == 0) 
        {
            cout << "Значение не может быть равно нулю.\n";
            continue;
        }

        if (!allowNegative && value < 0) 
        {
            cout << "Значение не может быть отрицательным.\n";
            continue;
        }

        return value;
    }
}

string safeInputString(const string& prompt) 
{
    string input;
    while (true) 
    {
        cout << prompt;
        getline(cin, input);

        if (input.empty()) 
        {
            cout << "Поле ввода не может быть пустым.\n";
            continue;
        }

        bool onlySpaces = true;
        for (char c : input) 
        {
            if (!isspace(c)) 
            {
                onlySpaces = false;
                break;
            }
        }
        if (onlySpaces) 
        {
            cout << "Поле ввода не должно иметь пробелов.\n";
            continue;
        }

        return input;
    }
}

bool safeInputBool(const string& prompt) 
{
    string input;
    while (true) 
    {
        cout << prompt;
        getline(cin, input);

        if (input.empty()) 
        {
            cout << "Поле ввода не может быть пустым.\n";
            continue;
        }

        for (char& c : input) 
        {
            c = tolower(c);
        }

        if (input == "1" || input == "yes" || input == "y") 
        {
            return true;
        }
        else if (input == "0" || input == "no" || input == "n") 
        {
            return false;
        }
        else 
        {
            cout << "Только 1/0, yes/no, y/n.\n";
        }
    }
}