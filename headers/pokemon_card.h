#ifndef POKEMONCARD_H
#define POKEMONCARD_H

#include <iostream>
#include <string>
#include <vector>

#include "card.h"

using namespace std;

struct Attack {
    int cost;
    string description;
    int damage;
};

class PokemonCard : public Card
{
    private:
        string pokemonType;
        string familyName;
        int evolutionLevel;
        int maxHP;
        int hp;
        int energyStorage;
        int numAttacks;
        Attack attacks[2];
    
    public:
        PokemonCard(
            const string& name,
            const string& type,
            const string& family,
            int evoLevel,
            int maxHp,
            int numAtt,
            const string &desc0,
            int dmg0,
            int cost1,
            const string &desc1,
            int dmg1
        ):

            Card(name),
            pokemonType(type),
            familyName(family),
            evolutionLevel(evoLevel),
            maxHP(maxHp),
            hp(maxHp),
            energyStorage(0),
            numAttacks(numAtt)

            {
                if (numAttacks > 0) {
                    attacks[0].cost = numAtt;
                    attacks[0].description = desc0;
                    attacks[0].damage = dmg0;
                }
                if (numAttacks > 1) {
                    attacks[1].cost = cost1;
                    attacks[1].description = desc1;
                    attacks[1].damage = dmg1;
                }
            }

        void addEnergy() { ++energyStorage; }
        int getEnergyStorage() const { return energyStorage; }

        int getHP() const { return hp; }
        int getMaxHP() const { return maxHP; }
        string getType() const { return pokemonType; }
        string getFamily() const { return familyName; }

        int getNumAttacks() const { return numAttacks; }

        const string &getAttackDescription(int index) const {
            return attacks[index].description;
        }

        int getAttackDamage(int index) const {
            return attacks[index].damage;
        }

        int getAttackCost(int index) const {
            return attacks[index].cost;
        }

        void receiveDamage(int dmg) {
            hp -= dmg;
            if (hp < 0) hp = 0;
        }

        void heal() { hp = maxHP; }
        
        void displayInfo() const override {
            cout << "Pokemon Card - Name: " << getName()
                  << ", Type: " << pokemonType
                  << ", Evolution Level: " << evolutionLevel
                  << " of the family \"" << familyName
                  << "\", HP: " << hp << endl;

            cout << "Attacks:" << endl;
            for (int i = 0; i < numAttacks; ++i) {
                cout << "Attack #" << i << ":" << endl;
                cout << "Attack cost: " << attacks[i].cost << endl;
                cout << "Attack current energy storage: " << energyStorage << endl;
                cout << "Attack description: " << attacks[i].description << endl;
                cout << "Attack damage: " << attacks[i].damage << endl;
        }        

    }

};

#endif