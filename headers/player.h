#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include <vector>

#include "card.h"
#include "energy_card.h"
#include "trainer_card.h"
#include "pokemon_card.h"

using namespace std;

class Player
{
    private:
        string playerName;
        vector<Card*> benchCards;
        vector<PokemonCard*> actionCards;
    
    public:
        Player(const string& name)
            : playerName(name) {}

        const string &getName() const { return playerName; }

        void addCardToBench(Card* c) {
            benchCards.push_back(c);
        }

        void activatePokemonCard(int benchIndex) {
            if (benchIndex < 0 || benchIndex >= (int)benchCards.size())
                return;

            PokemonCard *p = dynamic_cast<PokemonCard *>(benchCards[benchIndex]);
            if (!p)
                return;

            cout << playerName << " is activating a Pokemon Card: "
                 << p->getName() << endl;

            actionCards.push_back(p);
            benchCards.erase(benchCards.begin() + benchIndex);
        }
        
        void attachEnergyCard(int benchIndex, int actionIndex) {
            if (benchIndex < 0 || benchIndex >= (int)benchCards.size())
                return;
            if (actionIndex < 0 || actionIndex >= (int)actionCards.size())
                return;

            EnergyCard *e = dynamic_cast<EnergyCard *>(benchCards[benchIndex]);
            if (!e)
                return;

            PokemonCard *p = actionCards[actionIndex];

            cout << playerName
                 << " is attaching Energy Card of type "
                 << e->getEnergyType()
                 << " to the Pokemon " << p->getName() << endl;

            p->addEnergy();

            benchCards.erase(benchCards.begin() + benchIndex);
            delete e;
        }

        void displayBench() const {
            cout << "Bench cards for Player " << playerName << ":" << endl;
            for (Card *c : benchCards) {
                c->displayInfo();
            }
        }

        void displayAction() const {
            cout << "Action cards for Player " << playerName << ":" << endl;
            for (PokemonCard *p : actionCards) {
                p->displayInfo();
            }
        }

        void attack(int attackerIndex, int attackIndex,
                    Player &opponent, int targetIndex) {

            if (attackerIndex < 0 || attackerIndex >= (int)actionCards.size())
                return;
            if (targetIndex < 0 || targetIndex >= (int)opponent.actionCards.size())
                return;

            PokemonCard *attacker = actionCards[attackerIndex];
            PokemonCard *target = opponent.actionCards[targetIndex];

            cout << "Only 2 attacks exist." << endl;

            if (attackIndex < 0 || attackIndex >= attacker->getNumAttacks())
                return;

            int damage = attacker->getAttackDamage(attackIndex);
            string attackDesc = attacker->getAttackDescription(attackIndex);

            cout << playerName << " is attacking "
                 << opponent.getName() << "'s Pokemon "
                 << target->getName()
                 << " with the Pokemon " << attacker->getName()
                 << " with its attack: " << attackDesc << endl;

            cout << "Reducing " << damage
                 << " from " << opponent.getName()
                 << "'s Pokemon's HP" << endl;

            target->receiveDamage(damage);

            if (target->getHP() > 0) {
                cout << "Pokemon " << target->getName()
                     << " is still alive" << endl;
            } else {
                cout << "Pokemon " << target->getName()
                     << " has fainted" << endl;
            }
        }

        void useTrainer(int benchIndex) {
            if (benchIndex < 0 || benchIndex >= (int)benchCards.size())
                return;

            TrainerCard *t = dynamic_cast<TrainerCard *>(benchCards[benchIndex]);
            if (!t)
                return;

            cout << playerName << " is using the Trainer Card to \""
                 << t->getEffect() << "\"" << endl;

            for (PokemonCard *p : actionCards) {
                p->heal();
            }
        }

        ~Player() {
            for (Card *c : benchCards)
                delete c;
            for (PokemonCard *p : actionCards)
                delete p;
        }
        
};

#endif