#include <cstdlib>
#include <exception>
#include <iostream>
#include <random>
#include <vector>
#include "io.hpp"
#include "simulation.hpp"
#include "types.hpp"

int main() {
    // 1. Prueba Team y TeamStanding
    Team sample_team{"Real Madrid", 1950.0, 70.0};
    TeamStanding standing{0};

    standing.record_match(2, 1);
    standing.record_match(1, 1);

    std::cout << "=== Standing test ===\n";
    std::cout << sample_team.name
              << " | Pts: " << standing.points
              << " | GD: " << standing.goal_difference() << "\n\n";

    // 2. Carga de equipos desde teams.txt
    std::cout << "=== Teams file & simulation test ===\n";
    try {
        std::vector<Team> teams = load_teams("teams.txt");
        std::cout << "Loaded " << teams.size() << " teams.\n\n";

        if (teams.size() >= 2) {
            std::mt19937 rng(42); // Semilla fija para pruebas reproducibles

            // Test de un partido individual (equipo 0 en casa vs equipo 1 fuera)
            MatchResult match = simulate_match(teams, 0, 1, rng);
            std::cout << "Single match test: "
                      << teams[match.home_team_index].name << " "
                      << match.home_goals << " - "
                      << match.away_goals << " "
                      << teams[match.away_team_index].name << "\n\n";

            // Test de una temporada completa
            std::vector<TeamStanding> table = simulate_season(teams, rng);
            std::cout << "Top 5 after 1 simulated season:\n";
            for (std::size_t pos = 0; pos < table.size() && pos < 5; ++pos) {
                const auto& row = table[pos];
                std::cout << (pos + 1) << ". " << teams[row.team_index].name
                          << " | Pts: " << row.points
                          << " | GD: " << row.goal_difference()
                          << " | GF: " << row.goals_for << '\n';
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
