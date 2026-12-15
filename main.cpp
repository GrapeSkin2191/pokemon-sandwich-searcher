#include "calculator.h"
#include "data.h"
#include "json.hpp"
#include "utils.h"
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

using std::string, std::cout, std::endl, std::vector;
using json = nlohmann::json;
using namespace std::chrono;

uint8_t encodeResult(const Result &res) {
    if (res.star != 3 || res.count != 3)
        return 255;
    return res.types[0] * POWER_COUNT + res.powers[2];
}

vector<vector<Ingredient>> filling_comb, condiment_comb;
void init() {
    loadIngredientFromMap();
    std::ifstream fin;
    json data;
    fin.open("combinations/fillings.json");
    fin >> data;
    auto temp = data.get<vector<vector<int>>>();
    for (const auto &item : temp) {
        vector<Ingredient> ings;
        for (const auto &ing : item)
            ings.push_back(fillings[ing]);
        filling_comb.push_back(std::move(ings));
    }
    fin.close();
    fin.open("combinations/condiments.json");
    fin >> data;
    temp = data.get<vector<vector<int>>>();
    for (const auto &item : temp) {
        vector<Ingredient> ings;
        for (const auto &ing : item)
            ings.push_back(condiments[ing]);
        condiment_comb.push_back(std::move(ings));
    }
    fin.close();
    cout << "Initialization over!" << endl;
}
int main() {
    if (std::filesystem::exists("results.bin"))
        throw std::runtime_error("results.bin already exists");

    init();

    std::ofstream fout("results.bin", std::ios::binary);
    if (!fout)
        throw std::runtime_error("Cannot open results.bin");
    constexpr size_t BUFFER_SIZE = 64 * 1024 * 1024;
    vector<uint8_t> buffer;
    buffer.reserve(BUFFER_SIZE);

    int i = 0;
    uint64_t matched = 0;
    auto start = steady_clock::now();
    auto begin = start, end = start;
    for (const auto &fill : filling_comb) {
        for (const auto &cond : condiment_comb) {
            Result result = calculate_sandwich(fill, cond);
            auto code = encodeResult(result);
            if (code != 255)
                matched++;
            buffer.push_back(code);
        }
        if (buffer.size() + condiment_comb.size() > BUFFER_SIZE) {
            fout.write(reinterpret_cast<const char *>(buffer.data()), buffer.size());
            if (!fout)
                throw std::runtime_error("Write failed");
            buffer.clear();
        }

        i++;
        if (i % 10000 == 0) {
            end = steady_clock::now();
            double seconds = duration<double>(end - begin).count();
            double elapsed = duration<double>(end - start).count();
            double remaining = elapsed * (filling_comb.size() - i) / i;
            cout << std::fixed << std::setprecision(2)
                 << (double)i / filling_comb.size() * 100 << "%; "
                 << "Time: " << seconds << "s; "
                 << "Elapsed: " << elapsed << "s; "
                 << "Remaining: " << remaining << "s" << endl;
            begin = end;
        }
    }
    if (!buffer.empty())
        fout.write(reinterpret_cast<const char *>(buffer.data()), buffer.size());
    fout.close();
    if (!fout)
        throw std::runtime_error("Failed to finish writing results.bin");
    end = steady_clock::now();
    double elapsed = duration<double>(end - start).count();

    uint64_t expected_size = static_cast<uint64_t>(filling_comb.size()) * condiment_comb.size();
    uint64_t actual_size = std::filesystem::file_size("results.bin");
    cout << "Total Time: " << elapsed << "s" << endl;
    cout << "Total: " << expected_size << endl;
    cout << "Matched: " << matched << endl;
    cout << "File size: " << actual_size << endl;
    cout << "Difference: " << expected_size - matched << endl;
    return 0;
}