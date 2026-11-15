#pragma once
#include <iostream>
#include <fstream>
#include <string>

class Station
{
private:
    int stationID;
    std::string stationName;
    int allWorkshops;
    int workingWorkshops;
    char stationClass;

public:
    explicit Station(int id);

    int getID() const;
    std::string getName() const;
    double getUnusedWorkshops() const;

    void editTotalWorkingShops(double workshopPercentage);

    friend std::istream& operator>>(std::istream& in, Station& s);
    friend std::ifstream& operator>>(std::ifstream& inF, Station& s);

    friend std::ostream& operator<<(std::ostream& out, const Station& s);
    friend std::ofstream& operator<<(std::ofstream& outF, const Station& s);
};
