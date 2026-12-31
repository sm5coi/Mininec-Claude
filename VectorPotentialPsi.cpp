#include <cmath>
#include "ImpedanceMatrix.hpp"

void VectorPotentialPsi( SimulationState& S, double& T1, double& T2)
{
    const Geometry& g = S.geom;

    // 100 REM ----- S(M) GOES IN (X1,Y1,Z1) FOR VECTOR POTENTIAL
    // 101 REM ----- MOD FOR SMALL RADIUS TO WAVE LENGTH RATIO

    int FVS = 0;                                        // 102

    if (S.K >= 1)                                       // 103
    {
        if (g.A(S.P4) < S.freq.SRM())                          // 104
        {
            if ((S.I == S.J) && (S.P3 == (S.P2 + 0.5))) // 105
            {
                T1 = std::log(g.Sa(S.P4) / g.A(S.P4));  // 106
                T2 = -S.freq.W() * g.Sa(S.P4) / 2.0;           // 107
                return;
            }
        }
    }

    const int i = static_cast<int>(S.P1);
    //const Vec3 sm{g.Xa[i], g.Ya[i], g.Za[i]};      // 109-111

    const Vec3 sm = g.point(i);                          // 109-111

    const PulseVectors r = RelativeVectors(S, sm);

    IntegratePsi(S, r, FVS, T1, T2);
}
