#include <cmath>
#include "ImpedanceMatrix.hpp"

void VectorPotentialPsi(const SimulationState& S, const PsiArgs& psi, double& T1, double& T2)
{
    const Geometry& g = S.geom;

    // 100 REM ----- S(M) GOES IN (X1,Y1,Z1) FOR VECTOR POTENTIAL
    // 101 REM ----- MOD FOR SMALL RADIUS TO WAVE LENGTH RATIO

    int FVS = 0;                                        // 102

    if (psi.K >= 1)                                       // 103
    {
        if (g.A(psi.P4) < S.freq.SRM())                          // 104
        {
            if ((psi.I == psi.J) && (psi.P3 == (psi.P2 + 0.5))) // 105
            {
                T1 = std::log(g.Sa(psi.P4) / g.A(psi.P4));  // 106
                T2 = -S.freq.W() * g.Sa(psi.P4) / 2.0;           // 107
                return;
            }
        }
    }

    const int i = static_cast<int>(psi.P1);
    //const Vec3 sm{g.Xa[i], g.Ya[i], g.Za[i]};      // 109-111

    const Vec3 sm = g.point(i);                          // 109-111

    const PulseVectors r = RelativeVectors(S, psi, sm);

    IntegratePsi(S, psi, r, FVS, T1, T2);
}
