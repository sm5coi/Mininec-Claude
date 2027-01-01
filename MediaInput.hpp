#ifndef MEDIAINPUT_HPP
#define MEDIAINPUT_HPP

#include "InputFile.hpp"
#include "SimulationState.hpp"

// Sätter markmedierna och skriver ut dem. Utan medier är jorden perfekt ledande.
void MediaInput(SimulationState& S, const InputFile& input);

#endif // MEDIAINPUT_HPP
