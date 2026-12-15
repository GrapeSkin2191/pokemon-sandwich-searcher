#pragma once

#include "data.h"
#include <vector>

Result calculate_sandwich(const std::vector<Ingredient> &fillings, const std::vector<Ingredient> &condiments, int players = 1);
