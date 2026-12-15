#include "calculator.h"
#include "data.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <vector>

using std::string, std::cout, std::endl, std::vector;
using json = nlohmann::json;

string flavors[FLAVOR_COUNT];
string powers[POWER_COUNT];
string types[TYPE_COUNT];
vector<Ingredient> fillings, condiments;

void loadMaps() {
    std::ifstream fin;
    json data;
    fin.open("data/flavors.json");
    fin >> data;
    for (int i = 0; i < FLAVOR_COUNT; i++)
        flavors[i] = data[i];
    fin.close();
    fin.open("data/powers.json");
    fin >> data;
    for (int i = 0; i < POWER_COUNT; i++)
        powers[i] = data[i];
    fin.close();
    fin.open("data/types.json");
    fin >> data;
    for (int i = 0; i < TYPE_COUNT; i++)
        types[i] = data[i];
    fin.close();
}
void printIngredient(Ingredient ing) {
    cout << "Ingredient: " << ing.name << '\n';
    cout << "Pieces: " << ing.pieces << '\n';
    cout << "Flavors: [";
    for (int i = 0; i < FLAVOR_COUNT; i++)
        if (ing.flavors[i] != 0)
            cout << flavors[i] << ": " << ing.flavors[i] << "; ";
    cout << "]\n";
    cout << "Powers: [";
    for (int i = 0; i < POWER_COUNT; i++)
        if (ing.powers[i] != 0)
            cout << powers[i] << ": " << ing.powers[i] << "; ";
    cout << "]\n";
    cout << "Types: [";
    for (int i = 0; i < TYPE_COUNT; i++)
        if (ing.types[i] != 0)
            cout << types[i] << ": " << ing.types[i] << "; ";
    cout << ']' << endl;
}
Ingredient findIngredient(string name) {
    for (const auto &ing : fillings)
        if (ing.name == name)
            return ing;
    for (const auto &ing : condiments)
        if (ing.name == name)
            return ing;
    return Ingredient();
}
int main() {
    fillings = loadIngredientFromMap("data/fillings-map.json");
    condiments = loadIngredientFromMap("data/condiments-map.json");
    loadFlavorInfo("data/taste-map.json", "data/taste-powers.json");
    loadTypeInfo("data/deliciousness-poketype-points.json");
    loadLevelThreshold("data/skill-level-point-table.json");
    loadMaps();

    vector<Ingredient> fill = {findIngredient("Ham")};
    vector<Ingredient> cond = {findIngredient("Bitter Herba Mystica"), findIngredient("Butter")};
    // for (const auto &ing : fill)
    //     printIngredient(ing);
    // for (const auto &ing : cond)
    //     printIngredient(ing);

    Result res = calculate_sandwich(fill, cond);

    cout << "Result:" << endl;
    cout << res.star << "-star sandwich" << endl;
    if (res.count) {
        for (int i = 0; i < res.count; i++) {
            cout << powers[res.powers[i]];
            if (res.powers[i] != 0)
                cout << ' ' << types[res.types[i]];
            cout << " Lv. " << res.levels[i] << endl;
        }
    } else
        cout << "Failure" << endl;
    return 0;
}