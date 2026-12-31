#include "SimulationState.hpp"
#include "ImpedanceMatrix.hpp"
#include <cmath>

void KernelEval(
    const SimulationState& S,
    const PsiArgs& psi,
    const PulseVectors& r,
    double T,
    double I6u,
    double& T3,
    double& T4
    )
{
    const Geometry& g = S.geom;

    const double A2 = g.A(psi.P4) * g.A(psi.P4);

    // 27 REM ********** KERNEL EVALUATION OF INTEGRALS I2 & I3 **********

    const Vec3 p = (psi.K >= 0)
                       ? r.u + (r.v - r.u) * T         // 29-31
                       : r.v + (r.u - r.v) * T;        // 33-35

    double D3 = p.x*p.x + p.y*p.y + p.z*p.z;  // 36

    double D;

    // 37 REM ----- MOD FOR SMALL RADIUS TO WAVELENGTH RATIO
    // small-radius condition
    if (g.A(psi.P4) <= S.freq.SRM())         // 38
    {
        D = std::sqrt(D3);  // 38
    }
    else
    {
        D = D3 + A2;                    // 39
        if (D > 0.0) D = std::sqrt(D);  // 40

        // 41 REM ----- CRITERIA FOR USING REDUCED KERNEL
        if (I6u != 0.0)                 // 42
        {
            // Exact kernel: Elliptic integral
            // 43 REM ----- EXACT KERNEL CALCULATION WITH ELLIPTIC INTEGRAL
            double B = D3 / (D3 + 4.0*A2);      // 44

            double V0 = EllipticIntegral(B);    // 45, 46, 47
            V0 *= std::sqrt(1.0 - B);           // part of 47

            T3 += (V0 + std::log(D3/(64.0*A2))/2.0) / (M_PI * g.A(psi.P4)) - 1.0/D; // 48
        }
    }

    const double B1 = D * S.freq.W();    // 49

    // exp(-j k r) / r
    // 50 REM ----- EXP(-J*K*R)/R
    T3 += std::cos(B1)/D;   // real part       // 51
    T4 -= std::sin(B1)/D;   // imaginary part  // 52
}
