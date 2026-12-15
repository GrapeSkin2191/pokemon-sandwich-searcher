#pragma once

#include "json.hpp"
#include <string>
#include <vector>

enum Flavors {
    SWEET,
    SALTY,
    SOUR,
    BITTER,
    HOT,
    FLAVOR_COUNT
};
enum Powers {
    Egg,
    Catch,
    Exp,
    Item,
    Raid,
    Sparkling,
    Title,
    Humungo,
    Teensy,
    Encounter,
    POWER_COUNT
};
enum Types {
    Normal,
    Fighting,
    Flying,
    Poison,
    Ground,
    Rock,
    Bug,
    Ghost,
    Steel,
    Fire,
    Water,
    Grass,
    Electric,
    Psychic,
    Ice,
    Dragon,
    Dark,
    Fairy,
    TYPE_COUNT
};

extern const int primes[5];
extern int flavor_map[FLAVOR_COUNT];
extern nlohmann::json flavor_powers;
void loadFlavorInfo(const std::string &map_path, const std::string &powers_path);

extern int delicious_mod[4];
void loadTypeInfo(const std::string &path);

extern int level_threshold[3];
void loadLevelThreshold(const std::string &path);

struct Ingredient {
    std::string name;
    int id;
    int pieces;
    int flavors[FLAVOR_COUNT];
    int powers[POWER_COUNT];
    int types[TYPE_COUNT];
};

std::vector<Ingredient> loadIngredientFromMap(const std::string &path);

struct Result {
    int star;
    int count;
    int powers[3];
    int types[3];
    int levels[3];
};