#ifndef CARD_H
#define CARD_H

#include <iostream>
#include <string>

using namespace std;

class Card
{
    private:
        string cardName;
    
    public:
        Card(const string& name) : cardName(name) {}

        virtual ~ Card() {};

        virtual void displayInfo() const = 0;
        
        string getName() const {
            return cardName;
        }
};

#endif