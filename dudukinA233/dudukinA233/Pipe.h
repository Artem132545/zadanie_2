#pragma once
#include <iostream>
#include <fstream>
#include <string>

class Pipe
{
private:
    int pipeID;
    std::string pipeName;
    double pipeLength;
    int pipeDiameter;
    bool repair;

public:

    explicit Pipe(int id);

    int getDiameter() const;
    void Input(int fixedDiameter = 0);

    double getWeight() const;
    int getCapacity() const;

    int getID() const;
    std::string getName() const;
    bool getUnderRepair() const;

    void editUnderRepair();

    friend std::istream& operator>>(std::istream& in, Pipe& p);
    friend std::ifstream& operator>>(std::ifstream& inF, Pipe& p);

    friend std::ostream& operator<<(std::ostream& out, const Pipe& p);
    friend std::ofstream& operator<<(std::ofstream& outF, const Pipe& p);
};
