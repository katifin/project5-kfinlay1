#include "OpenAddressing.h"
#include "SeparateChaining.h"
#include "Pokemon.h"
using namespace std;

string getPokemonName(Pokemon p) {
    return p.getName();
}

string getPokemonNameAndNumber(Pokemon p) {
    return std::to_string(p.getNumber()) + ": " + p.getName();
}

int main() {
    vector<Pokemon> pokemon;

    if (getDataFromFile(pokemon)) {
        ofstream individualCollisionsOut;
        individualCollisionsOut.open("../data/individual_collisions.csv");
        individualCollisionsOut << "Provided Size,SC by Name,SC by Name and Num,QP by Name,QP by Name and Num" << endl;
        ofstream totalCollisionsOut;
        totalCollisionsOut.open("../data/total_collisions.csv");
        totalCollisionsOut << "Provided Size,SC by Name,SC by Name and Num,QP by Name,QP by Name and Num" << endl;

        for (unsigned long size = pokemon.size(); size < pokemon.size() * 3; size += (pokemon.size() * 2) / 5) {

            SeparateChaining<Pokemon> scByName = SeparateChaining<Pokemon>(size);
            SeparateChaining<Pokemon> scByNameAndNumber = SeparateChaining<Pokemon>(size);
            QuadraticProbing<Pokemon> qpByName = QuadraticProbing<Pokemon>(size);
            QuadraticProbing<Pokemon> qpByNameAndNum = QuadraticProbing<Pokemon>(size);

            int scCollisionsByNameTotal = 0;
            int scCollisionsByNameAndNumTotal = 0;
            int qpCollisionsByNameTotal = 0;
            int qpCollisionsByNameAndNumTotal = 0;

            for (Pokemon p : pokemon) {
                int scCollisionsByName = 0;
                int scCollisionsByNameAndNum = 0;
                int qpCollisionsByName = 0;
                int qpCollisionsByNameAndNum = 0;

                scByName.insert(getPokemonName(p), p, scCollisionsByName);
                scByNameAndNumber.insert(getPokemonNameAndNumber(p), p, scCollisionsByNameAndNum);
                qpByName.insert(getPokemonName(p), p, qpCollisionsByName);
                qpByNameAndNum.insert(getPokemonNameAndNumber(p), p, qpCollisionsByNameAndNum);

                individualCollisionsOut << size << "," << scCollisionsByName << "," << scCollisionsByNameAndNum << "," << qpCollisionsByName << "," << qpCollisionsByNameAndNum << endl;

                scCollisionsByNameTotal += scCollisionsByName;
                scCollisionsByNameAndNumTotal += scCollisionsByNameAndNum;
                qpCollisionsByNameTotal += qpCollisionsByName;
                qpCollisionsByNameAndNumTotal += qpCollisionsByNameAndNum;
                totalCollisionsOut << size << "," << scCollisionsByNameTotal << "," << scCollisionsByNameAndNumTotal << "," << qpCollisionsByNameTotal << "," << qpCollisionsByNameAndNumTotal << endl;
            }

            cout << "Name " << size << ":\t" << qpByName.getTableSize() << endl;
            cout << "Name and Num " << size << ":\t" << qpByName.getTableSize() << endl;
        }

        individualCollisionsOut.close();
        totalCollisionsOut.close();
    }
}
