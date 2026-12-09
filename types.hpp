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

#endif
