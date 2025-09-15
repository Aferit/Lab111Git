// Pipe.cpp — реализация методов класса Pipe

#include "Pipe.hpp"
#include "Utils.hpp" 

using namespace std;



Pipe::Pipe() 
{
    namepoint = 0;
    length = 0;
    diameter = 0;
    in_repair = false;
}

Pipe::Pipe(int p_namepoint, int p_length, int p_diameter, bool p_in_repair) 
{
    namepoint = p_namepoint;
    length = p_length;
    diameter = p_diameter;
    in_repair = p_in_repair;
}

void Pipe::input() 
{
    namepoint = safeInputInt("Километровая метка: ", true, false);
    length = safeInputInt("Длина в км: ", false, false);
    diameter = safeInputInt("Диаметр в мм: ", false, false);
    in_repair = safeInputBool("Труба в ремонте? (1/yes/y или 0/no/n): ");
}

void Pipe::output() const 
{
    cout << "\n=== ТРУБА ИНФО ===" << endl;
    cout << "Километровая метка: " << namepoint << endl;
    cout << "Длина: " << length << " км" << endl;
    cout << "Диаметр: " << diameter << " мм" << endl;
    cout << "Статус: " << (in_repair ? "Нуждается в ремонте" : "В рабочем сосстоянии") << endl; // ? - проверка на true/false
    cout << "=================" << endl;
}

void Pipe::editRepairStatus() 
{
    cout << "Текущий статус: " << (in_repair ? "Нуждается в ремонте" : "В рабочем состоянии") << endl;
    in_repair = safeInputBool("Новый статус (1/yes = Нуждается в ремонте, 0/no = В рабочем состоянии): ");
    cout << "Статус установлен." << endl;
}

void Pipe::save(ofstream& file) const 
{
    if (file.is_open()) 
    {
        file << namepoint << '\n';
        file << length << '\n';
        file << diameter << '\n';
        file << in_repair << '\n'; // true запишется как 1, false как 0
    }
}

void Pipe::load(ifstream& file) 
{
    if (file.is_open()) 
    {
        file >> namepoint;
        file >> length;
        file >> diameter;
        file >> in_repair;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}