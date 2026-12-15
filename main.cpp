#include <chrono>
#include <cstdlib>
#include <exception>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#include "io.hpp"
#include "simulation.hpp"
#include "types.hpp"

namespace {
void print_usage(const std::string& program_name) {
    std::cout << "Usage: " << program_name
              << " [teams_file] [num_simulations] [output_csv] [seed]\n\n"
              << "Defaults:\n"
              << "  teams_file      : teams.txt\n"
              << "  num_simulations : 100000\n"
              << "  output_csv      : results.csv\n"
              << "  seed            : random (std::random_device)\n";
}
} // namespace

int main(int argc, char* argv[]) {
    std::string input_file = "teams.txt";
    int num_simulations = 100000;
    std::string output_file = "results.csv";
    bool use_fixed_seed = false;
    unsigned int fixed_seed = 0;

    try {
        if (argc >= 2) {
            const std::string first_arg = argv[1];
            if (first_arg == "-h" || first_arg == "--help") {
                print_usage(argv[0]);
                return EXIT_SUCCESS;
            }
            input_file = first_arg;
        }
        if (argc >= 3) {
            num_simulations = std::stoi(argv[2]);
            if (num_simulations <= 0) {
                throw std::invalid_argument("Number of simulations must be a positive integer.");
            }
        }
        if (argc >= 4) {
            output_file = argv[3];
        }
        if (argc >= 5) {
            const long long parsed_seed = std::stoll(argv[4]);
            if (parsed_seed < 0) {
                throw std::invalid_argument("Seed must be a non-negative integer.");
            }
            fixed_seed = static_cast<unsigned int>(parsed_seed);
            use_fixed_seed = true;
        }

        const std::vector<Team> teams = load_teams(input_file);
        if (teams.size() < 2) {
            throw std::runtime_error("Input file must contain at least 2 teams.");
        }

        std::mt19937 rng = use_fixed_seed
                               ? std::mt19937(fixed_seed)
                               : std::mt19937(std::random_device{}());

        std::cout << "Loaded " << teams.size() << " teams from '" << input_file << "'.\n";
        std::cout << "Running " << num_simulations << " Monte Carlo season simulations...\n";

        const auto start_time = std::chrono::steady_clock::now();
        const MonteCarloSummary summary = run_monte_carlo(teams, num_simulations, rng);
        const auto end_time = std::chrono::steady_clock::now();

        const double elapsed_seconds =
            std::chrono::duration<double>(end_time - start_time).count();

        print_monte_carlo_summary(teams, summary);
        export_position_matrix_csv(output_file, teams, summary);

        std::cout << std::fixed << std::setprecision(2)
                  << "\nSimulation completed in " << elapsed_seconds << " s.\n"
                  << "Full " << teams.size() << "x" << teams.size()
                  << " position probability matrix exported to '" << output_file << "'.\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}