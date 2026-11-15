#include "Station.h"
#include "Util.h"
#include <cmath>

using namespace std;

Station::Station(int id)
{
    stationID = id;
    stationName = "";
    allWorkshops = 0;
    workingWorkshops = 0;
    stationClass = 'a';
}


int Station::getID() const
{
    return stationID;
}

string Station::getName() const
{
    return stationName;
}

double Station::getUnusedWorkshops() const
{
    if (allWorkshops == 0)
        return 0;

    return 100.0 * (allWorkshops - workingWorkshops) / allWorkshops;
}

void Station::editTotalWorkingShops(double workshopPercentage)
{
    workingWorkshops = static_cast<int>(floor(allWorkshops * workshopPercentage / 100));
}

istream& operator>>(istream& in, Station& s)
{
    readName(s.stationName, "Enter station name: ");

    readNumber(s.allWorkshops, "Total workshops: ", 1);

    readNumber(s.workingWorkshops,"Working workshops: ", 0, s.allWorkshops);

    readNumber(s.stationClass,"Station class (a, b, c): ", 'a', 'c');

    return in;
}

ifstream& operator>>(ifstream& inF, Station& s)
{
    getline(inF, s.stationName);

    inF >> s.allWorkshops
        >> s.workingWorkshops
        >> s.stationClass;

    return inF;
}

ostream& operator<<(ostream& out, const Station& s)
{
    out << "Station ID: " << s.stationID << '\n'
        << "Name: " << s.stationName << '\n'
        << "Total workshops: " << s.allWorkshops << '\n'
        << "Working workshops: " << s.workingWorkshops << '\n'
        << "Class: " << s.stationClass << '\n'
        << "Unused workshops: "
        << s.getUnusedWorkshops() << "%\n";

    return out;
}

ofstream& operator<<(ofstream& outF, const Station& s)
{
   outF << s.stationID << '\n'
        << s.stationName << '\n'
        << s.allWorkshops << '\n'
        << s.workingWorkshops << '\n'
        << s.stationClass << '\n';

    return outF;
}
