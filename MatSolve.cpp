#include "ImpedanceMatrix.hpp"
#include "SimulationState.hpp"
#include "Geometry.hpp"
#include <vector>

Currents MatSolve(SimulationState& S)
{
    const Geometry& g = S.geom;

    std::vector<double> CR(g.N() + 1);
    std::vector<double> CI(g.N() + 1);

    // 426 REM ********** SOLVE **********
    // 427 REM ----- COMPUTE RIGHT HAND SIDE
    for (int I = 1; I <= g.N(); ++I)    // 428 FOR I = 1 TO N
    {
        CR[I] = 0.0;      // 429 CR(I) = 0
        CI[I] = 0.0;      // 430 CI(I) = 0
    }  // 431 NEXT I

    for (const Source& source : S.sources)     // 432 FOR J = 1 TO NS
    {
        const int E = source.pulse();
        double F2 = 1 / S.freq.M();            // 433 F2 = 1 / M
        //   434 IF C%(E(J), 1) = -C%(E(J), 2) THEN F2 = 2 / M
        if (g.Cp(E, 1) == -g.Cp(E, 2))  F2 = 2.0/S.freq.M();
        CR[E] = F2*source.imag();        // 435 CR(E(J)) = F2 * M(J)
        CI[E] = -F2*source.real();       //   436 CI(E(J)) = -F2 * L(J)
    }   //   437 NEXT J
    S.zm.solve(CR, CI);    // 438-474

    S.FLG = 2; //   475 FLG = 2

    return Currents(CR, CI);
}
