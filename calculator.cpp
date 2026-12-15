#include "calculator.h"
#include "data.h"
#include <algorithm>
#include <unordered_map>
#include <vector>

using std::string, std::unordered_map;

struct Pair {
    int num;
    int value;
    bool operator<(const Pair &other) const {
        // default to sorting by descending order
        return value > other.value;
    }
};

Result calculate_sandwich(const std::vector<Ingredient> &fillings, const std::vector<Ingredient> &condiments, int players) {
    Result result;
    result.star = result.count = 0;
    for (int i = 0; i < 3; i++)
        result.powers[i] = result.types[i] = result.levels[i] = -1;

    Pair flavors[FLAVOR_COUNT];
    for (int i = 0; i < FLAVOR_COUNT; i++) {
        flavors[i].num = i;
        flavors[i].value = 0;
    }
    // sum the flavor values
    for (const auto &ing : fillings)
        for (int i = 0; i < FLAVOR_COUNT; i++)
            flavors[i].value += ing.flavors[i] * ing.pieces;
    for (const auto &ing : condiments)
        for (int i = 0; i < FLAVOR_COUNT; i++)
            flavors[i].value += ing.flavors[i];
    std::stable_sort(flavors, flavors + FLAVOR_COUNT);

    unordered_map<string, int> ing_count;
    for (const auto &ing : fillings)
        ing_count[ing.name] += ing.pieces;
    int ing_limit = 12;
    if (players == 3)
        ing_limit = 18;
    else if (players == 4)
        ing_limit = 24;
    int delicious = 1;
    for (const auto &[name, cnt] : ing_count)
        if (cnt > ing_limit) {
            delicious = 0;
            break;
        }
    if (delicious) {
        delicious = 3;
        // 4-star sandwich if every flavor is at least 100
        for (int i = 0; i < FLAVOR_COUNT; i++)
            if (flavors[i].value < 100) {
                delicious = 2;
                break;
            }
        // 3-star sandwich otherwise
        // TODO dropping some fillings can result in a 2-star sandwich
    }
    result.star = delicious + 1;

    Pair powers[POWER_COUNT];
    for (int i = 0; i < POWER_COUNT; i++) {
        powers[i].num = i;
        powers[i].value = 0;
    }
    // herba bonus
    int herba_count = 0;
    for (const auto &ing : condiments)
        herba_count += (ing.name.find("Herba Mystica") != string::npos);
    if (herba_count >= 1)
        powers[Powers::Title].value += 10000;
    if (herba_count >= 2)
        powers[Powers::Sparkling].value += 20000;
    // sum the power values
    for (const auto &ing : fillings)
        for (int i = 0; i < POWER_COUNT; i++)
            powers[i].value += ing.powers[i] * ing.pieces;
    for (const auto &ing : condiments)
        for (int i = 0; i < POWER_COUNT; i++)
            powers[i].value += ing.powers[i];
    // flavor combo match bonus
    for (const auto &item : flavor_powers) {
        int add_cnt = 1, taste_cnt = 1;
        for (int i = 0; i < (int)item["tastes"].size(); i++) {
            add_cnt *= primes[item["tastes"][i].get<int>()];
            taste_cnt *= primes[flavor_map[flavors[i].num]];
        }
        if (add_cnt == taste_cnt) {
            powers[item["skillType"].get<int>() - 1].value += item["power"].get<int>();
            break;
        }
    }
    std::stable_sort(powers, powers + POWER_COUNT);

    Pair types[TYPE_COUNT];
    for (int i = 0; i < TYPE_COUNT; i++) {
        types[i].num = i;
        types[i].value = 0;
    }
    // sum the type values
    for (const auto &ing : fillings)
        for (int i = 0; i < TYPE_COUNT; i++)
            types[i].value += ing.types[i] * ing.pieces;
    for (const auto &ing : condiments)
        for (int i = 0; i < TYPE_COUNT; i++)
            types[i].value += ing.types[i];
    // delicious modifier
    for (int i = 0; i < TYPE_COUNT; i++)
        types[i].value += delicious_mod[delicious];
    std::stable_sort(types, types + TYPE_COUNT);

    // decide final types
    auto addFinalType = [&](int x, Pair type) {
        result.types[x] = type.num;
        if (type.value >= level_threshold[2])
            result.levels[x] = 3;
        else if (type.value >= level_threshold[1])
            result.levels[x] = 2;
        else if (type.value >= level_threshold[0])
            result.levels[x] = 1;
        else
            result.levels[x] = 0;
    };
    if (delicious == 0) {
        for (int i = 0; i < 3; i++) {
            if (types[i].value <= 0)
                break;
            addFinalType(i, types[i]);
        }
    } else {
        int count = 0;
        if (types[0].value > 0)
            addFinalType(count++, types[0]);
        if (types[0].value > 300)
            addFinalType(count++, types[0]);
        if (types[0].value > 500)
            addFinalType(count++, types[0]);
        if (count < 3) {
            types[0].value = types[0].value / 3 - 20;
            types[1].value /= 2;
            std::stable_sort(types, types + 3);
            // add remaining types one by one
            if (types[0].value > 0)
                addFinalType(count++, types[0]);
            if (count < 3 && types[1].value > 0)
                addFinalType(count++, types[1]);
        }
    }

    for (int i = 0; i < 3; i++) {
        if (result.types[i] < 0 || powers[i].value <= 0)
            break;
        result.count = i + 1;
        result.powers[i] = powers[i].num;
    }

    return result;
}

#ifdef CALC
int main() {
    return 0;
}
#endif