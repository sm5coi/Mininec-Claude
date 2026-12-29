#include <cmath>
#include "ImpedanceMatrix.hpp"
#include "Vec3.hpp"

// namespace {
// // Punkten vid index p. Heltal = brytpunkt, annars mitten av segmentet.
// Vec3 pointAt(const GeometryData& g, double p)
// {
//     const int i = static_cast<int>(std::floor(p));
//     const Vec3 a{g.Xa[i], g.Ya[i], g.Za[i]};
//     if (i == p) return a;

//     const Vec3 b{g.Xa[i + 1], g.Ya[i + 1], g.Za[i + 1]};
//     return (a + b) * 0.5;
// }
// }

PulseVectors RelativeVectors(const SimulationState& S, const Vec3& sm)
{
    Vec3 su = S.geom.pointAt(S.P2);
    Vec3 sv = S.geom.pointAt(S.P3);

    // Vec3 su = pointAt(S.geom, S.P2);    // BASIC 113-122
    // Vec3 sv = pointAt(S.geom, S.P3);    // BASIC 124-133

    su.z *= S.K;                        // spegling: endast z
    sv.z *= S.K;

    return {su - sm, sv - sm};
}
