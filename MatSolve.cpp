#include "ImpedanceMatrix.hpp"
#include "SimulationState.hpp"
#include "Geometry.hpp"
#include <vector>
#include <complex>

void MatSolve(SimulationState& S)
{
    const Geometry& g = S.geom;

    S.CR.resize(g.N() + 1);
    S.CI.resize(g.N() + 1);

    // 426 REM ********** SOLVE **********
    // 427 REM ----- COMPUTE RIGHT HAND SIDE
    for (int I = 1; I <= g.N(); ++I)    // 428 FOR I = 1 TO N
    {
        S.CR[I] = 0.0;      // 429 CR(I) = 0
        S.CI[I] = 0.0;      // 430 CI(I) = 0
    }  // 431 NEXT I

    for (const Source& source : S.sources)     // 432 FOR J = 1 TO NS
    {
        const int E = source.pulse();
        double F2 = 1 / S.M;            // 433 F2 = 1 / M
        //   434 IF C%(E(J), 1) = -C%(E(J), 2) THEN F2 = 2 / M
        if (g.Cp(E, 1) == -g.Cp(E, 2))  F2 = 2.0/S.M;
        S.CR[E] = -F2*source.imag();       // 435 CR(E(J)) = F2 * M(J)
        S.CI[E] = -F2*source.real();       //   436 CI(E(J)) = -F2 * L(J)
    }   //   437 NEXT J
    S.zm.solve(S.CR, S.CI);    // 438-474

    //std::vector<std::complex<double>> CurrX;
    S.CurrX.resize(g.N() + 1);

    // CurrX[1] = std::complex<double>(1.0, 2.0); // 1 + 2i

    // S.CurrX[0] =  std::complex<double>(0.0, 0.0);
    // S.CurrX[1] =  std::complex<double>(0.0010,  0.0015);
    // S.CurrX[2] =  std::complex<double>(0.0010, -0.0008);
    // S.CurrX[3] =  std::complex<double>(0.0009, -0.0022);
    // S.CurrX[4] =  std::complex<double>(0.0008, -0.0032);
    // S.CurrX[5] =  std::complex<double>(0.0006, -0.0039);
    // S.CurrX[6] =  std::complex<double>(0.0005, -0.0045);
    // S.CurrX[7] =  std::complex<double>(0.0004, -0.0045);
    // S.CurrX[8] =  std::complex<double>(0.0002, -0.0041);
    // S.CurrX[9] =  std::complex<double>(0.0001, -0.0032);
    // S.CurrX[10] = std::complex<double>(0.0000, -0.0019);

    for (int i = 1; i <= g.N(); ++i)
    {
        S.CurrX[i] = std::complex<double>(S.CR[i], S.CI[i]);
    }


    S.FLG = 2; //   475 FLG = 2
}
