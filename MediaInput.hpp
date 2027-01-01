#ifndef MEDIAINPUT_HPP
#define MEDIAINPUT_HPP

#include <vector>
#include "Medium.hpp"
#include "SimulationState.hpp"

// Sätter markmedierna och skriver ut dem. Utan medier är jorden perfekt ledande.
void MediaInput(SimulationState& S, const std::vector<Medium>& media);

#endif // MEDIAINPUT_HPP
