#ifndef SOURCEDATA_HPP
#define SOURCEDATA_HPP

#include "Currents.hpp"
#include "SimulationState.hpp"

// Skriver ut spänning, ström, impedans och effekt för varje källa
void SourceData(const SimulationState& S, const Currents& currents);

#endif // SOURCEDATA_HPP
