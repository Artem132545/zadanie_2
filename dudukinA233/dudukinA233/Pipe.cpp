#include "Pipe.h"
#include "Util.h"
#include <cmath>
#include <limits>

using namespace std;


Pipe::Pipe(int id)
{
    pipeID = id;
    pipeName = "";
    pipeLength = 0;
    pipeDiameter = 0;
    repair = false;
}


int Pipe::getID() const
{
    return pipeID;
}

string Pipe::getName() const
{
    return pipeName;
}

bool Pipe::getUnderRepair() const
{
    return repair;
}

int Pipe::getDiameter() const
{
    return pipeDiameter;
}

double Pipe::getWeight() const
{
    if (repair || !std::isfinite(pipeLength) || pipeLength < 1.0)
        return numeric_limits<double>::infinity();

    return pipeLength;
}

int Pipe::getCapacity() const
{
    if (repair || !std::isfinite(pipeLength) ||
        pipeLength < 1.0 || !isValidDiameter(pipeDiameter))
        return 0;

    const double K = 1000000.0;

    double d = pipeDiameter / 1000.0;
    double l = pipeLength * 1000.0;

    double capacity = K * sqrt(pow(d, 5) / l);

    return static_cast<int>(round(capacity));
}

void Pipe::editUnderRepair()
{
    repair = !repair;
}

istream& operator>>(istream& in, Pipe& p)
{
    p.Input();
    return in;
}

ifstream& operator>>(ifstream& inF, Pipe& p)
{
    getline(inF, p.pipeName);

    inF >> p.pipeLength
        >> p.pipeDiameter
        >> p.repair;

    return inF;
}

ostream& operator<<(ostream& out, const Pipe& p)
{
    out << "Pipe ID: " << p.pipeID << '\n'
        << "Name: " << p.pipeName << '\n'
        << "Length: " << p.pipeLength << '\n'
        << "Diameter: " << p.pipeDiameter << '\n'
        << "Under repair: "
        << (p.repair ? "yes" : "no") << '\n'
        << "Capacity: " << p.getCapacity() << '\n'
        << "Weight: " << p.getWeight() << '\n';

    return out;
}

ofstream& operator<<(ofstream& outF, const Pipe& p)
{
    outF << p.pipeID << '\n'
        << p.pipeName << '\n'
        << p.pipeLength << '\n'
        << p.pipeDiameter << '\n'
        << p.repair << '\n';

    return outF;
}

void Pipe::Input(int fixedDiameter)
{
    readName(pipeName, "Enter pipe name: ");

    readNumber(pipeLength, "Enter pipe length (km): ", 1.0);

    if (fixedDiameter == 0)
    {
        readDiameter(pipeDiameter);
    }
    else
    {
        pipeDiameter = fixedDiameter;
    }

    readNumber(repair,
        "Under repair (0 - no, 1 - yes): ",
        false, true);
}