#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include "FrequencyInput.hpp"
#include "SimulationState.hpp"
#include <iostream>
#include <iomanip>
#include <cmath>

//void FrequencyInput(SimulationState& S, const std::string& fileName)
void FrequencyInput(SimulationState& S, double F)
{
    // std::ifstream fid(fileName);
    // std::string line, key;
    // double F = 0.0;                 // MHz

    // while (std::getline(fid, line)) {
    //     std::istringstream in(line);
    //     if (in >> key && key == "frequency" && in >> F) break;
    // }

    // if (F <= 0.0) {
    //     std::cerr << "ERROR: Need a line 'frequency <MHz>'\n";
    //     std::exit(1);
    // }

    double lambda = 299.8 / F;      // wavelength in meters?

    S.S0  = 0.001 * lambda;
    S.M   = 4.77783352 * lambda;
    S.SRM = 0.0001 * lambda;

    std::cout << "    WAVE LENGTH = "
              << std::fixed << std::setprecision(3)
              << lambda
              << " METERS\n";

    S.W  = 2.0 * M_PI / lambda;
    S.W2 = S.W * S.W / 2.0;
}
