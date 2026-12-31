#include <cmath>
#include <iostream>
#include "ImpedanceMatrix.hpp"

Currents ImpedanceMatrix(SimulationState& S)
{
    const Geometry& g = S.geom;

    // init real & imag Z parts
    S.zm.reset(g.N());

    buildZ( S);

     // AdditionOfLoads()

    S.zm.factorize();

    const Currents currents = MatSolve(S);

    SourceData(S, currents);

    return currents;
}
