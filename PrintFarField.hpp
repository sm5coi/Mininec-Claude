#ifndef PRINTFARFIELD_HPP
#define PRINTFARFIELD_HPP

#include <vector>
#include "Currents.hpp"
#include "InputFile.hpp"
#include "SimulationState.hpp"

// Skriver ut fjärrfältet i dBi eller volt/meter. PWR är den totala effekten från SourceData.
void PrintFarField(const SimulationState& S, const Currents& currents, double PWR,
                   const std::vector<FarFieldInput>& patterns);

#endif // PRINTFARFIELD_HPP
