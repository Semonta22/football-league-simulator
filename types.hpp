#ifndef TYPES_HPP
#define TYPES_HPP

#include <algorithm>
#include <string>
#include <vector>

struct Team {
    std::string name{};
    double elo{};
    double home_bonus{};
};

struct MatchResult {
    int home_team_index{};
    int away_team_index{};
    int home_goals{};
    int away_goals{};
};

struct TeamStanding {
    int team_index{};
    int played{};
    int wins{};
    int draws{};
    int losses{};
    int goals_for{};
    int goals_against{};
    int points{};

    int goal_difference() const {
        return goals_for - goals_against;
    }

    void record_match(int scored, int conceded) {
        ++played;
        goals_for += scored;
        goals_against += conceded;

        if (scored > conceded) {
            ++wins;
            points += 3;
        } else if (scored == conceded) {
            ++draws;
            points += 1;
        } else {
            ++losses;
        }
    }

    bool goes_before(const TeamStanding& other) const {
        if (points != other.points) {
            return points > other.points;
        }
        if (goal_difference() != other.goal_difference()) {
            return goal_difference() > other.goal_difference();
        }
        return goals_for > other.goals_for;
    }
};

struct MonteCarloSummary {
    int num_simulations{};
    std::vector<std::vector<int>> position_counts{};
    std::vector<double> average_points{};
    std::vector<double> average_goal_difference{};
    std::vector<double> average_goals_for{};

    double position_probability(int team_idx, int pos) const {
        if (num_simulations <= 0 || team_idx < 0 ||
            team_idx >= static_cast<int>(position_counts.size()) ||
            pos < 0 ||
            pos >= static_cast<int>(position_counts[team_idx].size())) {
            return 0.0;
        }
        return 100.0 * static_cast<double>(position_counts[team_idx][pos]) /
               static_cast<double>(num_simulations);
    }

    double top_n_probability(int team_idx, int top_n) const {
        if (num_simulations <= 0 || team_idx < 0 ||
            team_idx >= static_cast<int>(position_counts.size()) ||
            top_n <= 0) {
            return 0.0;
        }
        const int n = static_cast<int>(position_counts[team_idx].size());
        const int limit = std::min(n, top_n);
        int total = 0;
        for (int pos = 0; pos < limit; ++pos) {
            total += position_counts[team_idx][pos];
        }
        return 100.0 * static_cast<double>(total) /
               static_cast<double>(num_simulations);
    }

    double title_probability(int team_idx) const {
        return top_n_probability(team_idx, 1);
    }

    double relegation_probability(int team_idx, int relegated_count = 3) const {
        if (num_simulations <= 0 || team_idx < 0 ||
            team_idx >= static_cast<int>(position_counts.size()) ||
            relegated_count <= 0) {
            return 0.0;
        }
        const int n = static_cast<int>(position_counts[team_idx].size());
        const int start_pos = std::max(0, n - relegated_count);
        int total = 0;
        for (int pos = start_pos; pos < n; ++pos) {
            total += position_counts[team_idx][pos];
        }
        return 100.0 * static_cast<double>(total) /
               static_cast<double>(num_simulations);
    }
};

#endif