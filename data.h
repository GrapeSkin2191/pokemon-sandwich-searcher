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
inline const std::string flavor_names[FLAVOR_COUNT] = {"Sweet", "Salty", "Sour", "Bitter", "Hot"};
inline const std::string power_short_names[POWER_COUNT] = {"Egg", "Catch", "Exp", "Item", "Raid", "Sparkling", "Title", "Humungo", "Teensy", "Encounter"};
inline const std::string power_names[POWER_COUNT] = {"Egg Power", "Catching Power", "Exp. Point Power", "Item Drop Power", "Raid Power", "Sparkling Power", "Title Power", "Humungo Power", "Teensy Power", "Encounter Power"};
inline const std::string type_names[TYPE_COUNT] = {"Normal", "Fighting", "Flying", "Poison", "Ground", "Rock", "Bug", "Ghost", "Steel", "Fire", "Water", "Grass", "Electric", "Psychic", "Ice", "Dragon", "Dark", "Fairy"};

inline constexpr int flavor_bonus[FLAVOR_COUNT][FLAVOR_COUNT] = {
    // SWEET, SALTY, SOUR, BITTER, HOT
    {Egg, Egg, Catch, Egg, Raid},                      // SWEET
    {Encounter, Encounter, Encounter, Exp, Encounter}, // SALTY
    {Catch, Teensy, Teensy, Teensy, Teensy},           // SOUR
    {Item, Exp, Item, Item, Item},                     // BITTER
    {Raid, Humungo, Humungo, Humungo, Humungo}         // HOT
};
inline constexpr int delicious_mod[4] = {-500, 0, 20, 100};
inline constexpr int level_threshold[3] = {1, 200, 400};

inline constexpr int FILLING_COUNT = 35;
inline constexpr int CONDIMENT_COUNT = 23;
inline constexpr int MAX_INGREDIENT_ID = FILLING_COUNT + CONDIMENT_COUNT;

struct Ingredient {
    std::string name;
    int id;
    int pieces;
    int flavors[FLAVOR_COUNT];
    int powers[POWER_COUNT];
    int types[TYPE_COUNT];
    bool is_herba;
};
extern std::vector<Ingredient> fillings, condiments;
void loadIngredientFromMap();

struct Result {
    int star;
    int count;
    int powers[3];
    int types[3];
    int levels[3];
};