#include <iostream>
#include "types.hpp"

int main() {
    Team sample_team{"Real Madrid", 1950.0, 70.0};
    std::cout << "LaLiga Simulation initialized. Test team: "
              << sample_team.name << " (ELO: " << sample_team.elo << ")\n";
    return EXIT_SUCCESS;
}