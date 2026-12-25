//#include "VectorPotentialPsi.hpp"
//#include "RelativeVectors.hpp"
//#include "IntegratePsi.hpp"
#include "ImpedanceMatrix.hpp"
#include <cmath>

void VectorPotentialPsi( SimulationState& S, double& T1, double& T2)
{
    const GeometryData& g = S.geom;

    // 100 REM ----- S(M) GOES IN (X1,Y1,Z1) FOR VECTOR POTENTIAL
    // 101 REM ----- MOD FOR SMALL RADIUS TO WAVE LENGTH RATIO

    int FVS = 0;                                        // 102

    if (S.K >= 1)                                       // 103
    {
        if (g.A[S.P4] < S.SRM)                          // 104
        {
            if ((S.I == S.J) && (S.P3 == (S.P2 + 0.5))) // 105
            {
                T1 = std::log(g.Sa[S.P4] / g.A[S.P4]);  // 106
                T2 = -S.W * g.Sa[S.P4] / 2.0;           // 107
                return;
            }
        }
    }

    const int i = static_cast<int>(S.P1);
    const Vec3 sm{g.Xa[i], g.Ya[i], g.Za[i]};      // 109-111

    const PulseVectors r = RelativeVectors(S, sm);

    IntegratePsi(S, r, FVS, T1, T2);

    // IntegratePsi(S,
    //              r.u.x, r.u.y, r.u.z,
    //              r.v.x, r.v.y, r.v.z,
    //              FVS, T1, T2);
}

//     double X1 = g.Xa[(int)S.P1];    // 109
//     double Y1 = g.Ya[(int)S.P1];    // 110
//     double Z1 = g.Za[(int)S.P1];    // 111

//     double X2, Y2, Z2;
//     double V1, V2, V3;


//     // 112 REM ----- S(U)-S(M) GOES IN (X2,Y2,Z2)
//     RelativeVectors(
//         S,
//         X1, Y1, Z1,
//         X2, Y2, Z2,
//         V1, V2, V3
//         );

//     IntegratePsi(
//         S,
//         X2, Y2, Z2,
//         V1, V2, V3,
//         FVS,
//         T1, T2
//         );
// }
