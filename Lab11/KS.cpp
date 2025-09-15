// KS.cpp — реализация методов класса KS

#include "KS.hpp"
#include "Utils.hpp"

using namespace std;



KS::KS() // объявляем класс и работаем с ним
{
    name = "Unknown";
    total_workshops = 0;
    active_workshops = 0;
    station_class = 1;
}

KS::KS(string p_name, int p_total, int p_active, int p_class) 
{
    name = p_name;
    total_workshops = p_total;
    active_workshops = p_active;
    station_class = p_class;
}

void KS::input() 
{
    name = safeInputString("Название станции: "); // для имени (не пустое, не только пробелы)
    total_workshops = safeInputInt("Общее кол-во цехов: ", true, false); // для обозначения кол-ва цехов

    // active_workshops должно быть от 0 до total_workshops — делаем цикл проверки
    while (true) 
    {
        active_workshops = safeInputInt("Кол-во активных цехов (от 0 до " + to_string(total_workshops) + "): ", true, false);
        if (active_workshops <= total_workshops) 
        {
            break; // всё хорошо — выходим из цикла
        }
        else 
        {
            cout << "Ошибка: кол-во активных цехов не может превышать общее кол-во цехов.\n";
        }
    }

    station_class = safeInputInt("Класс станции: ", false, false);
}

void KS::output() const
{
    cout << "\n=== КС ИНФО ===" << endl; // endl - вставляет \n (переводит курсор на следующую сроку) и выводит в консоль сразу | вызывает flush()
    cout << "Название: " << name << endl;
    cout << "Общее кол-во цехов: " << total_workshops << endl;
    cout << "Активные цехи: " << active_workshops << endl;
    cout << "Класс станции: " << station_class << endl;
    cout << "================" << endl;
}

void KS::startWorkshop()
{
    if (active_workshops < total_workshops)
    {
        active_workshops++; // плюсует 1
        cout << "Цех заработал. Активных: " << active_workshops << endl;
    }
    else 
    {
        cout << "Всех цеха в работе." << endl;
    }
}

void KS::stopWorkshop() 
{
    if (active_workshops > 0) 
    {
        active_workshops--; // отнимает 1
        cout << "Цех остановлен. Активных: " << active_workshops << endl;
    }
    else {
        cout << "Нет активных цехов." << endl;
    }
}

void KS::save(ofstream& file) const 
{
    if (file.is_open()) 
    {
        file << name << '\n'; // сохраняет каждое поле на отдельной строке
        file << total_workshops << '\n';
        file << active_workshops << '\n';
        file << station_class << '\n';
    }
}

void KS::load(ifstream& file) 
{
    if (file.is_open()) 
    {
        getline(file, name); // имя может содержать пробелы — используем getline
        file >> total_workshops;
        file >> active_workshops;
        file >> station_class;
        file.ignore(numeric_limits<streamsize>::max(), '\n'); // очищаем буфер | ignore() - игнорируем остаток строки чтобы избежать сбоев при ручном редактировании файла
    }
}