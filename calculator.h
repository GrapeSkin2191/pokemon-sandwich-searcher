#pragma once

#include "data.h"
#include <vector>

Result calculate_sandwich(std::vector<Ingredient> fillings, std::vector<Ingredient> condiments, int players = 1);