#pragma once

#include "data.h"
#include <string>

void printIngredient(const Ingredient &ing);
void printResult(const Result &result);

int nameToId(const std::string &name);
const Ingredient &findIngredient(const std::string &name);