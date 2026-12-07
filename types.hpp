#ifndef TYPES_HPP
#define TYPES_HPP

#include <string>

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
};

#endif