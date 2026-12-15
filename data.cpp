#include "data.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

using std::string;
using json = nlohmann::json;
using ordered_json = nlohmann::ordered_json;

const string flavors[FLAVOR_COUNT] = {"Sweet", "Salty", "Sour", "Bitter", "Hot"};
const string powers[POWER_COUNT] = {"Egg", "Catch", "Exp", "Item", "Raid", "Sparkling", "Title", "Humungo", "Teensy", "Encounter"};
const string types[TYPE_COUNT] = {"Normal", "Fighting", "Flying", "Poison", "Ground", "Rock", "Bug", "Ghost", "Steel", "Fire", "Water", "Grass", "Electric", "Psychic", "Ice", "Dragon", "Dark", "Fairy"};

const int primes[5] = {2, 3, 5, 7, 11};
int flavor_map[FLAVOR_COUNT];
json flavor_powers;
void loadFlavorInfo(const string &map_path, const string &powers_path) {
    std::ifstream fin;
    fin.open(map_path);
    if (!fin)
        throw std::runtime_error("Cannot open " + map_path);
    json data;
    fin >> data;
    for (int i = 0; i < FLAVOR_COUNT; i++)
        flavor_map[i] = data.at(flavors[i]).get<int>();
    fin.close();
    fin.open(powers_path);
    if (!fin)
        throw std::runtime_error("Cannot open " + powers_path);
    fin >> flavor_powers;
    fin.close();
}

int delicious_mod[4];
void loadTypeInfo(const string &path) {
    std::ifstream fin(path);
    if (!fin)
        throw std::runtime_error("Cannot open " + path);
    json data;
    fin >> data;
    for (int i = 0; i < 4; i++)
        delicious_mod[i] = data[i];
}

int level_threshold[3];
void loadLevelThreshold(const string &path) {
    std::ifstream fin(path);
    if (!fin)
        throw std::runtime_error("Cannot open " + path);
    json data;
    fin >> data;
    for (int i = 0; i < 3; i++)
        level_threshold[i] = data[i];
}

std::vector<Ingredient> loadIngredientFromMap(const string &path) {
    std::ifstream fin(path);
    if (!fin)
        throw std::runtime_error("Cannot open " + path);
    ordered_json data;
    fin >> data;

    std::vector<Ingredient> ingredients;
    for (auto it = data.begin(); it != data.end(); it++) {
        Ingredient ing{};
        const ordered_json &item = it.value();

        ing.name = it.key();
        ing.pieces = item.value("pieces", 1);
        for (int i = 0; i < FLAVOR_COUNT; i++)
            ing.flavors[i] = item.value(flavors[i], 0);
        for (int i = 0; i < POWER_COUNT; i++)
            ing.powers[i] = item.value(powers[i], 0);
        for (int i = 0; i < TYPE_COUNT; i++)
            ing.types[i] = item.value(types[i], 0);

        ingredients.push_back(ing);
    }

    return ingredients;
}