#pragma once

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

constexpr int flavor_bonus[FLAVOR_COUNT][FLAVOR_COUNT] = {
    // SWEET, SALTY, SOUR, BITTER, HOT
    {Egg, Egg, Catch, Egg, Raid},                      // SWEET
    {Encounter, Encounter, Encounter, Exp, Encounter}, // SALTY
    {Catch, Teensy, Teensy, Teensy, Teensy},           // SOUR
    {Item, Exp, Item, Item, Item},                     // BITTER
    {Raid, Humungo, Humungo, Humungo, Humungo}         // HOT
};
constexpr int delicious_mod[4] = {-500, 0, 20, 100};
constexpr int level_threshold[3] = {1, 200, 400};
constexpr int MAX_INGREDIENT_ID = 58;

struct Ingredient {
    std::string name;
    int id;
    int pieces;
    int flavors[FLAVOR_COUNT];
    int powers[POWER_COUNT];
    int types[TYPE_COUNT];
    bool is_herba;
};

std::vector<Ingredient> loadIngredientFromMap(const std::string &path);

struct Result {
    int star;
    int count;
    int powers[3];
    int types[3];
    int levels[3];
};