#ifndef TRAINERCARD_H
#define TRAINERCARD_H

#include <iostream>
#include <string>

#include "card.h"

using namespace std;

class TrainerCard : public Card
{
    private:
        string effect;
    
    public:
        TrainerCard(const string& name, const string& eff)
            : Card(name), effect(eff) {}

        string getEffect() const { return effect; }
        
        void displayInfo() const override {
            cout << "Trainer Card - Name: " << getName()
                 << ", Effect: " << effect << endl;
        }

};

#endif