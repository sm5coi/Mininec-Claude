#include <cmath>
#include <iostream>
#include "ImpedanceMatrix.hpp"

void ImpedanceMatrix(SimulationState& S)
{
    const Geometry& g = S.geom;

    // init real & imag Z parts
    S.zm.reset(g.N());

    std::cout << "Entry of buildZ" << std::endl;
    buildZ( S);

     // AdditionOfLoads()

    std::cout << "Entry of Factorization" << std::endl;
    S.zm.factorize();

    std::cout << "Entry of MatSolve" << std::endl;
    MatSolve( S);

    std::cout << "Entry of SourceData" << std::endl;
    SourceData( S);

    std::cout << "Size of S.CurrX: " << S.CurrX.size() << "\n";


}
