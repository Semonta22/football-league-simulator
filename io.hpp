#ifndef IO_HPP
#define IO_HPP

#include <string>
#include <vector>
#include "types.hpp"

// Loads teams from a CSV file with format: name,elo,home_bonus
std::vector<Team> load_teams(const std::string& filename);

// Prints loaded teams and their ratings to standard output
void print_teams(const std::vector<Team>& teams);

// Prints a formatted summary table of the Monte Carlo simulation results
void print_monte_carlo_summary(const std::vector<Team>& teams,
                               const MonteCarloSummary& summary);

// Exports the full N x N position probability matrix and summary metrics to a CSV file
void export_position_matrix_csv(const std::string& filename,
                                const std::vector<Team>& teams,
                                const MonteCarloSummary& summary);

#endif