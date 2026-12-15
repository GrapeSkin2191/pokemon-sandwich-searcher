#include "data.h"
#include "json.hpp"
#include "utils.h"
#include <fstream>
#include <stdexcept>
#include <vector>

using std::string;
using json = nlohmann::json;
using ordered_json = nlohmann::ordered_json;

std::vector<Ingredient> fillings, condiments;

void loadFromMap(std::vector<Ingredient> &ingredients, const string &path) {
    std::ifstream fin(path);
    if (!fin)
        throw std::runtime_error("Cannot open " + path);
    ordered_json data;
    fin >> data;

    ingredients.clear();
    ingredients.reserve(data.size());
    for (auto it = data.begin(); it != data.end(); it++) {
        Ingredient ing{};
        const ordered_json &item = it.value();
        ing.name = it.key();
        ing.id = nameToId(ing.name);
        ing.pieces = item.value("pieces", 1);
        for (int i = 0; i < FLAVOR_COUNT; i++)
            ing.flavors[i] = item.value(flavor_names[i], 0);
        for (int i = 0; i < POWER_COUNT; i++)
            ing.powers[i] = item.value(power_short_names[i], 0);
        for (int i = 0; i < TYPE_COUNT; i++)
            ing.types[i] = item.value(type_names[i], 0);
        ing.is_herba = (ing.name.find("Herba Mystica") != string::npos);

        ingredients.push_back(ing);
    }
}
void loadIngredientFromMap() {
    loadFromMap(fillings, "data/fillings-map.json");
    loadFromMap(condiments, "data/condiments-map.json");
}