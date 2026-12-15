#include "calculator.h"
#include "data.h"
#include "utils.h"
#include <iostream>
#include <vector>

using std::string, std::cout, std::endl, std::vector;

void init() {
    loadIngredientFromMap();
}
int main() {
    init();

    vector<Ingredient> fill = {findIngredient("Ham")};
    vector<Ingredient> cond = {findIngredient("Bitter Herba Mystica"), findIngredient("Butter")};

    Result res = calculate_sandwich(fill, cond);
    printResult(res);

    return 0;
}