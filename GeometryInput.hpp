#ifndef GEOMETRY_INPUT_HPP
#define GEOMETRY_INPUT_HPP

#include <string>
#include "SimulationState.hpp"

//GeometryData GeometryInput( SimulationState& S);
GeometryData GeometryInput(SimulationState& S, const std::string& fileName);

#endif // GEOMETRYINPUT_HPP
