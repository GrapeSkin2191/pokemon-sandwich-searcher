#include "calculator.h"
#include "data.h"
#include <algorithm>
#include <climits>
#include <vector>

using std::string;

struct Pair {
    int num;
    int value;
    bool operator<(const Pair &other) const {
        // default to sorting by descending order
        return value > other.value;
    }
};
template <int K, int N>
void getTopK(const Pair (&arr)[N], Pair (&top)[K]) {
    for (int i = 0; i < K; i++)
        top[i] = {-1, INT_MIN};
    for (int i = 0; i < N; i++) {
        if (arr[i].value <= top[K - 1].value)
            continue;
        int j = K - 1;
        for (; j > 0 && arr[i].value > top[j - 1].value; j--)
            top[j] = top[j - 1];
        top[j] = arr[i];
    }
}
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
    // std::stable_sort(flavors, flavors + FLAVOR_COUNT);
    Pair top_flavors[2];
    getTopK(flavors, top_flavors);

    int ing_count[MAX_INGREDIENT_ID + 1] = {};
    int ing_limit = players <= 2 ? 12 : players * 6;
    int delicious = 3;
    for (const auto &ing : fillings) {
        ing_count[ing.id] += ing.pieces;
        if (ing_count[ing.id] > ing_limit) {
            delicious = 0;
            break;
        }
    }
    if (delicious) {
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
        herba_count += ing.is_herba;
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
    powers[flavor_bonus[top_flavors[0].num][top_flavors[1].num]].value += 100;
    // std::stable_sort(powers, powers + POWER_COUNT);
    Pair top_powers[3];
    getTopK(powers, top_powers);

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
    // std::stable_sort(types, types + TYPE_COUNT);
    Pair top_types[3];
    getTopK(types, top_types);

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
            if (top_types[i].value <= 0)
                break;
            addFinalType(i, top_types[i]);
        }
    } else {
        int count = 0;
        if (top_types[0].value > 0)
            addFinalType(count++, top_types[0]);
        if (top_types[0].value > 300)
            addFinalType(count++, top_types[0]);
        if (top_types[0].value > 500)
            addFinalType(count++, top_types[0]);
        if (count < 3) {
            top_types[0].value = top_types[0].value / 3 - 20;
            top_types[1].value /= 2;
            std::stable_sort(top_types, top_types + 3);
            // add remaining types one by one
            if (top_types[0].value > 0)
                addFinalType(count++, top_types[0]);
            if (count < 3 && top_types[1].value > 0)
                addFinalType(count++, top_types[1]);
        }
    }

    for (int i = 0; i < 3; i++) {
        if (result.types[i] < 0 || top_powers[i].value <= 0)
            break;
        result.count = i + 1;
        result.powers[i] = top_powers[i].num;
        if (result.powers[i] == Powers::Egg)
            result.types[i] = -1;
    }

    return result;
}

#ifdef CALC
int main() {
    return 0;
}
#endif