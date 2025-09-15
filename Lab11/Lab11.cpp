#include <iostream> // консоль
#include <fstream> // работа с файлами
#include <cstdlib>  // для system()
#include <locale.h> // для setlocale если консоль не поддерживает UTF-8
#include "Pipe.hpp" // подгрузка файла заголовка
#include "KS.hpp"
#include "Utils.hpp"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian"); // использовать русский для всех локализованных функций | линукс - ru_RU.UTF-8
    system("chcp 65001 > nul"); // Переключаем консоль на UTF-8 на всякий случай

    Pipe myPipe;
    KS myKS;

    cout << "Система управления трубопроводным транспортом\n";

    while (true) 
    {
        cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << endl;
        cout << "1. Добавить трубу" << endl;
        cout << "2. Добавить КС" << endl;
        cout << "3. Просмотр всех объектов" << endl;
        cout << "4. Редактировать трубу (статус ремонта)" << endl;
        cout << "5. Редактировать КС (запуск/остановка цеха)" << endl;
        cout << "6. Сохранить в файл" << endl;
        cout << "7. Загрузить из файла" << endl;
        cout << "0. Выход" << endl;
        cout << "====================" << endl;

        int choice = safeInputInt("Выбор (0-7): ", true, false);

        switch (choice) 
        {
        case 1:
            cout << "\n--- Добавление трубы ---" << endl;
            myPipe.input();
            cout << "Труба добавлена." << endl;
            break;

        case 2:
            cout << "\n--- Добавление КС ---" << endl;
            myKS.input();
            cout << "КС добавлена." << endl;
            break;

        case 3:
            cout << "\n--- Просмотр всех объектов ---" << endl;
            myPipe.output();
            myKS.output();
            break;

        case 4:
            cout << "\n--- Редактирование статуса ремонта трубы ---" << endl;
            myPipe.editRepairStatus();
            break;

        case 5:
        {
            cout << "\n--- Редактирование КС ---" << endl;
            int action = safeInputInt("Выберите действие: 1 - Запустить цех, 2 - Остановить цех: ", true, false);
            if (action == 1) 
            {
                myKS.startWorkshop();
            }
            else if (action == 2) 
            {
                myKS.stopWorkshop();
            }
            else {
                cout << "[ERROR] Неверное действие. Выберите 1 или 2." << endl;
            }
        }
        break;

        case 6:
        {
            cout << "\n--- Сохранение в файл ---" << endl;
            ofstream outFile("data.txt");
            if (outFile.is_open()) {
                myPipe.save(outFile);
                myKS.save(outFile);
                outFile.close();
                cout << "Данные сохранены в 'data.txt'." << endl;
            }
            else {
                cout << "Не удалось открыть файл для записи." << endl;
            }
        }
        break;

        case 7:
        {
            cout << "\n--- Загрузка из файла ---" << endl;
            ifstream inFile("data.txt");
            if (inFile.is_open()) {
                myPipe.load(inFile);
                myKS.load(inFile);
                inFile.close();
                cout << "Данные загружены из 'data.txt'." << endl;
            }
            else {
                cout << "Не удалось открыть файл для чтения. Файл может отсутствовать." << endl;
            }
        }
        break;

        case 0:
            cout << "Выход из программы." << endl;
            return 0;

        default:
            cout << "Неверный выбор. Выберите число от 0 до 7." << endl;
            break;
        }
    }

    return 0;
}