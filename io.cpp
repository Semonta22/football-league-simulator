#include "io.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>

namespace {
std::vector<int> get_sorted_team_indices(const MonteCarloSummary& summary) {
    const int n = static_cast<int>(summary.average_points.size());
    std::vector<int> indices(n);
    std::iota(indices.begin(), indices.end(), 0);

    std::sort(indices.begin(), indices.end(), [&summary](int a, int b) {
        if (std::abs(summary.average_points[a] - summary.average_points[b]) > 1e-9) {
            return summary.average_points[a] > summary.average_points[b];
        }
        return summary.average_goal_difference[a] > summary.average_goal_difference[b];
    });

    return indices;
}
} // namespace

std::vector<Team> load_teams(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }

    std::vector<Team> teams;
    std::string line;
    bool is_first_line = true;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        // Skip header row "name,elo,home_bonus"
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

void print_monte_carlo_summary(const std::vector<Team>& teams,
                               const MonteCarloSummary& summary) {
    const std::vector<int> sorted_indices = get_sorted_team_indices(summary);

    std::cout << "\n=== LaLiga Monte Carlo Simulation ("
              << summary.num_simulations << " seasons) ===\n\n";

    std::cout << std::left
              << std::setw(5) << "Rank"
              << std::setw(24) << "Team"
              << std::right
              << std::setw(7) << "ELO"
              << std::setw(9) << "AvgPts"
              << std::setw(9) << "AvgGD"
              << std::setw(9) << "Title%"
              << std::setw(9) << "Top4%"
              << std::setw(9) << "Releg%"
              << '\n';

    std::cout << std::string(81, '-') << '\n';

    for (std::size_t rank = 0; rank < sorted_indices.size(); ++rank) {
        const int idx = sorted_indices[rank];
        const Team& team = teams[idx];

        std::cout << std::left
                  << std::setw(5) << (rank + 1)
                  << std::setw(24) << team.name
                  << std::right << std::fixed
                  << std::setw(7) << std::setprecision(0) << team.elo
                  << std::setw(9) << std::setprecision(2) << summary.average_points[idx]
                  << std::setw(9) << std::setprecision(2) << summary.average_goal_difference[idx]
                  << std::setw(8) << std::setprecision(2) << summary.title_probability(idx) << '%'
                  << std::setw(8) << std::setprecision(2) << summary.top_n_probability(idx, 4) << '%'
                  << std::setw(8) << std::setprecision(2) << summary.relegation_probability(idx, 3) << '%'
                  << '\n';
    }

    std::cout << std::string(81, '-') << '\n';
}

void export_position_matrix_csv(const std::string& filename,
                                const std::vector<Team>& teams,
                                const MonteCarloSummary& summary) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        throw std::runtime_error("Could not open output file: " + filename);
    }

    const int n = static_cast<int>(teams.size());
    const std::vector<int> sorted_indices = get_sorted_team_indices(summary);

    out << "Expected_Rank,Team,ELO,Avg_Points,Avg_GD,Title_Pct,Top4_Pct,Relegation_Pct";
    for (int pos = 1; pos <= n; ++pos) {
        out << ",Pos_" << pos;
    }
    out << '\n';

    out << std::fixed << std::setprecision(2);

    for (int rank = 0; rank < n; ++rank) {
        const int idx = sorted_indices[rank];
        const Team& team = teams[idx];

        out << (rank + 1) << ','
            << team.name << ','
            << team.elo << ','
            << summary.average_points[idx] << ','
            << summary.average_goal_difference[idx] << ','
            << summary.title_probability(idx) << ','
            << summary.top_n_probability(idx, 4) << ','
            << summary.relegation_probability(idx, 3);

        for (int pos = 0; pos < n; ++pos) {
            out << ',' << summary.position_probability(idx, pos);
        }
        out << '\n';
    }
}