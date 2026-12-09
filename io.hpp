#ifndef IO_HPP
#define IO_HPP

#include <string>
#include <vector>
#include "types.hpp"

std::vector<Team> load_teams(const std::string& filename);
void print_teams(const std::vector<Team>& teams);

#endif