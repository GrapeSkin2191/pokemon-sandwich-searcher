#include "utils.h"
#include "data.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
using std::string, std::cout, std::endl;
using json = nlohmann::json;
void printIngredient(const Ingredient &ing) {
    cout << "Ingredient: " << ing.name << '\n';
    cout << "Pieces: " << ing.pieces << '\n';
    cout << "Flavors: [";
    for (int i = 0; i < FLAVOR_COUNT; i++)
        if (ing.flavors[i] != 0)
            cout << flavor_names[i] << ": " << ing.flavors[i] << "; ";
    cout << "]" << endl;
    cout << "Powers: [";
    for (int i = 0; i < POWER_COUNT; i++)
        if (ing.powers[i] != 0)
            cout << power_short_names[i] << ": " << ing.powers[i] << "; ";
    cout << "]" << endl;
    cout << "Types: [";
    for (int i = 0; i < TYPE_COUNT; i++)
        if (ing.types[i] != 0)
            cout << type_names[i] << ": " << ing.types[i] << "; ";
    cout << "]" << endl;
}
void printResult(const Result &result) {
    cout << "Result: ";
    cout << result.star << "-star sandwich" << endl;
    if (result.count) {
        for (int i = 0; i < result.count; i++) {
            cout << power_names[result.powers[i]];
            if (result.powers[i] != Powers::Egg)
                cout << " " << type_names[result.types[i]];
            cout << " Lv. " << result.levels[i] << endl;
        }
    } else
        cout << "Failure" << endl;
}
int nameToId(const string &name) {
    static const std::unordered_map<string, int> ingredient_ids = []() {
        std::ifstream fin("data/ingredient-to-id.json");
        if (!fin)
            throw std::runtime_error("Cannot open data/ingredient-to-id.json");
        json data;
        fin >> data;
        return data.get<std::unordered_map<string, int>>();
    }();
    return ingredient_ids.at(name);
}
const Ingredient &findIngredient(const string &name) {
    int id = nameToId(name);
    return id <= 35 ? fillings[id - 1] : condiments[id - FILLING_COUNT - 1];
}