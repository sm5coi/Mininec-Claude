//#include "SimulationState.hpp"
#include "ImpedanceMatrix.hpp"
#include "Vec3.hpp"
#include <cmath>

namespace {
// Punkten vid index p. Heltal = brytpunkt, annars mitten av segmentet.
Vec3 pointAt(const GeometryData& g, double p)
{
    const int i = static_cast<int>(std::floor(p));
    const Vec3 a{g.Xa[i], g.Ya[i], g.Za[i]};
    if (i == p) return a;

    const Vec3 b{g.Xa[i + 1], g.Ya[i + 1], g.Za[i + 1]};
    return (a + b) * 0.5;
}
}

PulseVectors RelativeVectors(const SimulationState& S, const Vec3& sm)
{
    Vec3 su = pointAt(S.geom, S.P2);    // BASIC 113-122
    Vec3 sv = pointAt(S.geom, S.P3);    // BASIC 124-133

    su.z *= S.K;                        // spegling: endast z
    sv.z *= S.K;

    return {su - sm, sv - sm};
}

// void RelativeVectors(
//     SimulationState& S,
//     double X1, double Y1, double Z1,
//     double& X2, double& Y2, double& Z2,
//     double& V1, double& V2, double& V3
//     )
// {
//     const GeometryData& g = S.geom;
//     const Vec3 sm{X1, Y1, Z1};          // S(M)

//     Vec3 su = pointAt(g, S.P2);         // BASIC 113-122
//     Vec3 sv = pointAt(g, S.P3);         // BASIC 124-133

//     su.z *= S.K;                        // spegling: endast z
//     sv.z *= S.K;

//     const Vec3 r2 = su - sm;
//     const Vec3 r3 = sv - sm;

//     X2 = r2.x;  Y2 = r2.y;  Z2 = r2.z;
//     V1 = r3.x;  V2 = r3.y;  V3 = r3.z;
// }