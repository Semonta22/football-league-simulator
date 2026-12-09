#include "simulation.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
double clamp_double(double value, double low, double high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
} // namespace

double expected_win_probability(double elo_a, double elo_b) {
    return 1.0 / (1.0 + std::pow(10.0, (elo_b - elo_a) / 400.0));
}

MatchResult simulate_match(const std::vector<Team>& teams,
                           int home_idx,
                           int away_idx,
                           std::mt19937& rng) {
    if (home_idx < 0 || home_idx >= static_cast<int>(teams.size()) ||
        away_idx < 0 || away_idx >= static_cast<int>(teams.size()) ||
        home_idx == away_idx) {
        throw std::invalid_argument("Invalid team indices in simulate_match");
    }

    const Team& home = teams[home_idx];
    const Team& away = teams[away_idx];

    const double effective_home_elo = home.elo + home.home_bonus;
    const double p_home_expected = expected_win_probability(effective_home_elo, away.elo);
    const double p_away_expected = 1.0 - p_home_expected;

    constexpr int intervals = 6;
    constexpr double base_goal_prob_per_interval = 0.22;

    const double home_goal_prob = clamp_double(base_goal_prob_per_interval * (2.0 * p_home_expected), 0.02, 0.65);
    const double away_goal_prob = clamp_double(base_goal_prob_per_interval * (2.0 * p_away_expected), 0.02, 0.65);

    std::uniform_real_distribution<double> dist(0.0, 1.0);

    int home_goals = 0;
    int away_goals = 0;

    for (int i = 0; i < intervals; ++i) {
        if (dist(rng) < home_goal_prob) {
            ++home_goals;
        }
        if (dist(rng) < away_goal_prob) {
            ++away_goals;
        }
    }

    return MatchResult{home_idx, away_idx, home_goals, away_goals};
}

std::vector<TeamStanding> simulate_season(const std::vector<Team>& teams,
                                          std::mt19937& rng) {
    const int n = static_cast<int>(teams.size());
    std::vector<TeamStanding> standings;
    standings.reserve(n);

    for (int i = 0; i < n; ++i) {
        standings.push_back(TeamStanding{i});
    }

    for (int home_idx = 0; home_idx < n; ++home_idx) {
        for (int away_idx = 0; away_idx < n; ++away_idx) {
            if (home_idx == away_idx) {
                continue;
            }
            MatchResult res = simulate_match(teams, home_idx, away_idx, rng);
            standings[home_idx].record_match(res.home_goals, res.away_goals);
            standings[away_idx].record_match(res.away_goals, res.home_goals);
        }
    }

    std::sort(standings.begin(), standings.end(),
              [](const TeamStanding& a, const TeamStanding& b) {
                  return a.goes_before(b);
              });

    return standings;
}