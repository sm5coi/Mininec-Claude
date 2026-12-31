#include "ImpedanceMatrix.hpp"

void AdditionOfLoads(SimulationState& S)
{
    const Geometry& g = S.geom;

    // 342 REM ********** ADDITION OF LOADS **********
    for (const Load& load : S.loads)        // 345 FOR I = 1 TO NL
    {
        const std::complex<double> Z = load.impedance(S.freq.F());     // 346-367
        const double LR = Z.real();
        const double LI = Z.imag();
        const int J = load.pulse();             // 368 J = LP(I)

        double F2 = 1 / S.freq.M();             // 369 F2 = 1 / M
        // 370 IF C%(J, 1) <> -C%(J, 2) THEN 372
        // 371 IF K < 0 THEN F2 = 2 / M         (K är alltid negativ här, efter loopen i buildZ)
        if (g.Cp(J, 1) == -g.Cp(J, 2)) F2 = 2 / S.freq.M();

        // 372 ZR(J, J) = ZR(J, J) + F2 * LI
        // 373 ZI(J, J) = ZI(J, J) - F2 * LR
        S.zm.add(J, J, F2*LI, -F2*LR);
    }                                       // 374 NEXT I
}
