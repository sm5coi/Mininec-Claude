#ifndef EXCITATIONINPUT_HPP
#define EXCITATIONINPUT_HPP

#include "SimulationState.hpp"
#include "InputFile.hpp"

// Sätter källan. Geometrin måste vara klar, eftersom pulsnumret kontrolleras.
void ExcitationInput(SimulationState& S, const SourceInput& source);

#endif // EXCITATIONINPUT_HPP
