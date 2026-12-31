#include <cmath>
#include "ImpedanceMatrix.hpp"
#include "Vec3.hpp"

// namespace {
// // Punkten vid index p. Heltal = brytpunkt, annars mitten av segmentet.
// Vec3 pointAt(const Geometry& g, double p)
// {
//     const int i = static_cast<int>(std::floor(p));
//     const Vec3 a{g.Xa[i], g.Ya[i], g.Za[i]};
//     if (i == p) return a;

//     const Vec3 b{g.Xa[i + 1], g.Ya[i + 1], g.Za[i + 1]};
//     return (a + b) * 0.5;
// }
// }

PulseVectors RelativeVectors(const SimulationState& S, const PsiArgs& psi, const Vec3& sm)
{
    Vec3 su = S.geom.pointAt(psi.P2);     // 113-122
    Vec3 sv = S.geom.pointAt(psi.P3);     // 124-133

    su.z *= psi.K;                        // spegling: endast z
    sv.z *= psi.K;

    return {su - sm, sv - sm};
}
