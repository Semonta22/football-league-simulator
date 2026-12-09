#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include <random>
#include <vector>
#include "types.hpp"

// Calcula la probabilidad esperada de victoria del equipo A frente al equipo B usando ELO
double expected_win_probability(double elo_a, double elo_b);

// Simula un partido entre home_idx y away_idx (bloques de 15 min, permite 0-0)
MatchResult simulate_match(const std::vector<Team>& teams,
                           int home_idx,
                           int away_idx,
                           std::mt19937& rng);

// Simula una temporada completa (todos contra todos a ida y vuelta)
// Devuelve la clasificación ordenada de mayor a menor posición
std::vector<TeamStanding> simulate_season(const std::vector<Team>& teams,
                                          std::mt19937& rng);

#endif