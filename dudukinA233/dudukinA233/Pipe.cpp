#include "Pipe.h"
#include "Util.h"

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
        << (p.repair ? "yes" : "no") << '\n';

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

    readNumber(pipeLength, "Enter pipe length: ", 1.0);

    if (fixedDiameter == 0)
    {
        while (true)
        {
            readNumber(pipeDiameter,
                "Enter pipe diameter (500, 700, 1000, 1400): ",
                500, 1400);

            if (pipeDiameter == 500 || pipeDiameter == 700 ||pipeDiameter == 1000 || pipeDiameter == 1400)
                break;

            cout << "Wrong diameter\n";
        }
    }
    else
    {
        pipeDiameter = fixedDiameter;
    }

    readNumber(repair,"Under repair (0 - no, 1 - yes): ",false, true);
}
