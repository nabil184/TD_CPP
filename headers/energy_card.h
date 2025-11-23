#ifndef ENERGYCARD_H
#define ENERGYCARD_H

#include <iostream>
#include <string>

#include "card.h"

using namespace std;

class EnergyCard : public Card
{
    private:
        string energyType;
    
    public:
        EnergyCard(const string& type)
            : Card("Energy"), energyType(type) {}

        string getEnergyType() const { return energyType; }
        
        void displayInfo() const override {
            cout << "Energy Card - Type: " << energyType << endl;
        }

};

#endif