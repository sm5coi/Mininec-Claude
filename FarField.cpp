#include "FarField.hpp"
#include <cmath>
#include <cstdlib>

FarFieldValue FarField(const SimulationState& S, const Currents& currents,
                       double zenith, double azimuth)
{
    const Geometry& g = S.geom;
    const double W = S.freq.W();

    const double U3 = azimuth * S.P0;           // 694
    const double V1 = -std::sin(U3);            // 695
    const double V2 = std::cos(U3);             // 696
    const double U4 = zenith * S.P0;            // 700
    const double R3 = std::cos(U4);             // 701
    const double T3 = -std::sin(U4);            // 702
    const double T1 = R3 * V2;                  // 703
    const double T2 = -R3 * V1;                 // 704
    const double R1 = -T3 * V2;                 // 705
    const double R2 = T3 * V1;                  // 706

    // X1 + j*X2, Y1 + j*Y2 och Z1 + j*Z2 i BASIC
    std::complex<double> X, Y, Z;               // 707-712

    // 713 REM ----- IMAGE LOOP
    for (int K = 1; K >= S.G; K -= 2)           // 714
    {
        for (int I = 1; I <= g.N(); ++I)        // 715
        {
            const bool grounded = g.Cp(I, 1) == -g.Cp(I, 2);
            if (K < 0 && grounded) continue;    // 716, 717

            const Vec3 P = g.point(2 * g.Wp(I) - 1 + I);        // 718

            // 719 REM ----- FOR EACH END OF PULSE COMPUTE A CONTRIBUTION TO E-FIELD
            for (int F5 = 1; F5 <= 2; ++F5)     // 720
            {
                const int L = std::abs(g.Cp(I, F5));            // 721
                const int sign = g.Cp(I, F5) < 0 ? -1 : 1;
                const double F3 = sign * W * g.Sa(L) / 2;       // 722
                if (grounded && F3 < 0) continue;               // 723, 724

                // 727 REM ----- STANDARD CASE
                const double S2 = W * (P.x * R1 + P.y * R2 + P.z * K * R3);     // 728
                const std::complex<double> B1 = F3 * std::polar(1.0, S2) * currents[I];   // 729-732
                const Vec3& CABG = g.CABG(L);

                if (grounded)                   // 733
                {
                    // 741 REM ----- GROUNDED ENDS
                    Z += 2.0 * B1 * CABG.z;     // 742, 743
                    continue;                   // 744
                }
                X += double(K) * B1 * CABG.x;   // 734, 735
                Y += double(K) * B1 * CABG.y;   // 736, 737
                Z += B1 * CABG.z;               // 738, 739
            }                                   // 812 NEXT F5
        }                                       // 813 NEXT I
    }                                           // 814 NEXT K

    const std::complex<double> minusJ(0.0, -1.0);
    FarFieldValue E;
    E.theta = minusJ * (X * T1 + Y * T2 + Z * T3) * S.G0;       // 815, 816
    E.phi   = minusJ * (X * V1 + Y * V2) * S.G0;                // 817, 818
    return E;
}
