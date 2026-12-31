#ifndef EXCITATIONINPUT_HPP
#define EXCITATIONINPUT_HPP

#include <vector>
#include "SimulationState.hpp"
#include "InputFile.hpp"

// Sätter källorna. Geometrin måste vara klar, eftersom pulsnumren kontrolleras.
void ExcitationInput(SimulationState& S, const std::vector<SourceInput>& sources);

#endif // EXCITATIONINPUT_HPP
