#include "data.h"
#include "json.hpp"
#include <fstream>
#include <stdexcept>

using std::string;
using json = nlohmann::json;
using ordered_json = nlohmann::ordered_json;

const string flavors[FLAVOR_COUNT] = {"Sweet", "Salty", "Sour", "Bitter", "Hot"};
const string powers[POWER_COUNT] = {"Egg", "Catch", "Exp", "Item", "Raid", "Sparkling", "Title", "Humungo", "Teensy", "Encounter"};
const string types[TYPE_COUNT] = {"Normal", "Fighting", "Flying", "Poison", "Ground", "Rock", "Bug", "Ghost", "Steel", "Fire", "Water", "Grass", "Electric", "Psychic", "Ice", "Dragon", "Dark", "Fairy"};

std::vector<Ingredient> loadIngredientFromMap(const string &path) {
    static const json ingredient_ids = []() {
        std::ifstream fin("data/ingredient-to-id.json");
        if (!fin)
            throw std::runtime_error("Cannot open data/ingredient-to-id.json");
        json data;
        fin >> data;
        return data;
    }();
    std::ifstream fin(path);
    if (!fin)
        throw std::runtime_error("Cannot open " + path);
    ordered_json data;
    fin >> data;

    std::vector<Ingredient> ingredients(data.size());
    for (auto it = data.begin(); it != data.end(); it++) {
        Ingredient ing{};
        const ordered_json &item = it.value();

        ing.name = it.key();
        ing.id = ingredient_ids[ing.name];
        ing.pieces = item.value("pieces", 1);
        for (int i = 0; i < FLAVOR_COUNT; i++)
            ing.flavors[i] = item.value(flavors[i], 0);
        for (int i = 0; i < POWER_COUNT; i++)
            ing.powers[i] = item.value(powers[i], 0);
        for (int i = 0; i < TYPE_COUNT; i++)
            ing.types[i] = item.value(types[i], 0);
        ing.is_herba = (ing.name.find("Herba Mystica") != string::npos);

        ingredients.push_back(ing);
    }

    return ingredients;
}