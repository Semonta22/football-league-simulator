#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include <random>
#include <vector>
#include "types.hpp"

// Computes the expected win probability of team A against team B using ELO ratings
double expected_win_probability(double elo_a, double elo_b);

// Simulates a single match between home_idx and away_idx (six 15-minute intervals, allows 0-0)
MatchResult simulate_match(const std::vector<Team>& teams,
                           int home_idx,
                           int away_idx,
                           std::mt19937& rng);

// Simulates a full double round-robin season and returns standings sorted from 1st to last
std::vector<TeamStanding> simulate_season(const std::vector<Team>& teams,
                                          std::mt19937& rng);

// Runs a Monte Carlo simulation of multiple seasons and aggregates position statistics
MonteCarloSummary run_monte_carlo(const std::vector<Team>& teams,
                                  int num_simulations,
                                  std::mt19937& rng);

#endif