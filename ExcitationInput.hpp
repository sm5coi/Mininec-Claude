#ifndef EXCITATIONINPUT_HPP
#define EXCITATIONINPUT_HPP

//#include <string>
#include "SimulationState.hpp"
#include "InputFile.hpp"

//void ExcitationInput(SimulationState& S, int N);
//void ExcitationInput(SimulationState& S, int N, const std::string& fileName);
void ExcitationInput(SimulationState& S, int N, const SourceInput& source);

#endif // EXCITATIONINPUT_HPP
