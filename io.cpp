#include "io.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::vector<Team> load_teams(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::vector<Team> teams;
    std::string line;
    bool is_first_line = true;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        // Saltar la cabecera "name,elo,home_bonus"
        if (is_first_line) {
            is_first_line = false;
            if (line.rfind("name,", 0) == 0) {
                continue;
            }
        }

        std::stringstream ss(line);
        std::string name_str;
        std::string elo_str;
        std::string bonus_str;

        if (std::getline(ss, name_str, ',') &&
            std::getline(ss, elo_str, ',') &&
            std::getline(ss, bonus_str)) {
            Team team{};
            team.name = name_str;
            team.elo = std::stod(elo_str);
            team.home_bonus = std::stod(bonus_str);
            teams.push_back(team);
        }
    }

    return teams;
}

void print_teams(const std::vector<Team>& teams) {
    std::cout << "Loaded " << teams.size() << " teams:\n";
    for (const auto& team : teams) {
        std::cout << " - " << team.name
                  << " | ELO: " << team.elo
                  << " | Home bonus: " << team.home_bonus << '\n';
    }
}