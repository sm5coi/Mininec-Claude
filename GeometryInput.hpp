#ifndef GEOMETRY_INPUT_HPP
#define GEOMETRY_INPUT_HPP

//#include <string>
#include "SimulationState.hpp"
#include "InputFile.hpp"


//GeometryData GeometryInput( SimulationState& S);
//GeometryData GeometryInput(SimulationState& S, const std::string& fileName);
GeometryData GeometryInput(SimulationState& S, const InputFile& input);

#endif // GEOMETRYINPUT_HPP
