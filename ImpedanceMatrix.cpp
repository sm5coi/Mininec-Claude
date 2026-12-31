#include "ImpedanceMatrix.hpp"

Currents ImpedanceMatrix(SimulationState& S)
{
    const Geometry& g = S.geom;

    // init real & imag Z parts
    S.zm.reset(g.N());

    buildZ( S);

     // AdditionOfLoads()

    S.zm.factorize();

    return MatSolve(S);
}
