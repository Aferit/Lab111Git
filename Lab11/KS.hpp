// KS.hpp — описание класса Компрессорная станция
// определяет структуру и интерфейс

#ifndef KS_HPP
#define KS_HPP

#include <iostream>
#include <fstream>
#include <string>

using namespace std;



class KS 
{
private:
    string name; // название станции
    int total_workshops; // количество цехов
    int active_workshops; // цехов в работе
    int station_class; // класс станции

public:
    KS();
    KS(string p_name, int p_total, int p_active, int p_class);

    void input();
    void output() const;
    void startWorkshop(); // запуск одного цеха (если есть неактивные)
    void stopWorkshop(); // остановка одного цеха (если есть активные)
    void save(ofstream& file) const;
    void load(ifstream& file);
};
#endif // KS_HPP