#ifndef LOADSINPUT_HPP
#define LOADSINPUT_HPP

#include <vector>
#include "SimulationState.hpp"
#include "InputFile.hpp"

// Sätter lasterna och skriver ut dem. Geometrin måste vara klar, eftersom pulsnumren kontrolleras.
void LoadsInput(SimulationState& S, const std::vector<LoadInput>& loads);

#endif // LOADSINPUT_HPP
