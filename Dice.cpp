#include <regex>
#include <string>
#include <vector>
#include <iostream>
#include <random>
#include <map>
#include <windows.h>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <cstdlib>

struct Dice { int count, size, modifier; };

std::vector<Dice> string_to_dice(const std::string& s) {
    static const std::regex re(
        R"((\d+)\s*[dD]\s*(\d+)(?:\s*([+-])\s*(\d+))?)"
    );
    std::vector<Dice> out;
    for (auto it = std::sregex_iterator(s.begin(), s.end(), re),
        end = std::sregex_iterator(); it != end; ++it)
    {
        const std::smatch& m = *it;
        Dice d;
        d.count = std::stoi(m[1].str());
        d.size = std::stoi(m[2].str());
        d.modifier = 0;
        if (m[3].matched) {
            int v = std::stoi(m[4].str());
            d.modifier = (m[3].str() == "-") ? -v : v;
        }
        out.push_back(d);
    }
    return out;
}

std::string dice_to_string(const Dice& d) {
    std::string s = std::to_string(d.count) + "d" + std::to_string(d.size);
    if (d.modifier > 0)      s += "+" + std::to_string(d.modifier);
    else if (d.modifier < 0) s += std::to_string(d.modifier);
    return s;
}

int roll(const Dice& d, std::mt19937& g) {
    std::uniform_int_distribution<int> dist(1, d.size);
    int total = d.modifier;
    for (int i = 0; i < d.count; ++i)
        total += dist(g);
    return total;
}


void simulate(const Dice& d, int trials, const std::string& filename, std::mt19937& g) {
    std::map<int, int> hist;
    for (int i = 0; i < trials; ++i)
        ++hist[roll(d, g)];

    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cout << "Ошибка: не удалось создать файл " << filename << "\n";
        return;
    }

    out << "value,count,probability\n";
    out << std::fixed << std::setprecision(8);
    for (auto& [v, c] : hist)
        out << v << "," << c << "," << double(c) / trials << "\n";

    std::cout << "Файл " << filename << " создан\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::mt19937 gen{ std::random_device{}() };


    const char* userProfile = std::getenv("USERPROFILE");
    std::string desktopPath = (userProfile != nullptr)
        ? std::string(userProfile) + "\\Desktop\\"
        : "";

    if (!desktopPath.empty()) {
        std::cout << "Сохранение в: " << desktopPath << "\n\n";
    }

    std::vector<Dice> configs = {
        {1, 6, 0}, {2, 6, 0}, {3, 6, 0},
        {1, 10, 0}, {2, 10, 0}, {3, 10, 0}
    };
    const int trials = 1000000;

    for (auto& d : configs) {
        std::string filename = "hist_" + dice_to_string(d) + ".csv";
        std::replace(filename.begin(), filename.end(), '+', 'p');

        std::string fullPath = desktopPath + filename;

        simulate(d, trials, fullPath, gen);
    }

    return 0;
}