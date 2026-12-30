#include <cmath>
#include <iostream>
#include "ImpedanceMatrix.hpp"

void ImpedanceMatrix(SimulationState& S)
{
    const Geometry& g = S.geom;

    // init real & imag Z parts
    S.zm.reset(g.N());

    buildZ( S);

     // AdditionOfLoads()

    S.zm.factorize();

    MatSolve( S);

    SourceData( S);



}
