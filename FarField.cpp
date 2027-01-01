#include "FarField.hpp"
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <vector>

// Reflektionskoefficienterna för verklig jord
struct Reflection
{
    std::complex<double> V;     // vertikal, V8 + j*V9 i BASIC
    std::complex<double> H;     // horisontell minus vertikal, H8 + j*H9 i BASIC
};

// Z45 är jordens impedans, Z4 + j*Z5 i BASIC
static Reflection reflection(std::complex<double> Z45, double R3, double T3)
{
    // 775 REM ----- FORM SQR(1-Z^2*SIN^2)
    const std::complex<double> W67 = std::sqrt(1.0 - Z45 * Z45 * T3 * T3);      // 776-778

    Reflection r;
    // 779 REM ----- VERTICAL REFLECTION COEFFICIENT
    r.V = (R3 - W67 * Z45) / (R3 + W67 * Z45);              // 780-786
    // 787 REM ----- HORIZONTAL REFLECTION COEFFICIENT
    r.H = (W67 - R3 * Z45) / (W67 + R3 * Z45) - r.V;        // 788-794
    return r;
}

// 746 REM ----- BEGIN BY FINDING SPECULAR DISTANCE
// Avståndet till speglingspunkten för en punkt P: x vid rak gräns, annars radien. B9 i BASIC.
static double specularDistance(const Vec3& P, int TB, double R3, double T3, double V1, double V2)
{
    double T4 = 100000;                         // 747
    if (R3 != 0) T4 = -P.z * T3 / R3;           // 748, 749
    const double B9 = T4 * V2 + P.x;            // 750
    if (TB == 1) return B9;                     // 751
    return std::hypot(B9, P.y - T4 * V1);       // 752, 753
}

// 754 REM ----- SEARCH FOR THE CORRESPONDING MEDIUM
static std::size_t findMedium(const std::vector<Medium>& media, double B9)
{
    std::size_t J2 = 0;                         // 755-759, här sökt inifrån och ut
    while (J2 + 1 < media.size() && B9 > media[J2 + 1].start) ++J2;
    return J2;
}

// 763 REM ----- IF PRESENT INCLUDE GROUND SCREEN IMPEDANCE IN PARALLEL
// Z45 är jordens impedans och B9 avståndet till speglingspunkten.
static std::complex<double> withGroundScreen(std::complex<double> Z45, double B9, int NR, double RR, double W)
{
    const double R = B9 + NR * RR;                                              // 766
    const std::complex<double> Z8(0.0, W * R * std::log(R / (NR * RR)) / NR);   // 767
    return Z45 * Z8 / (Z45 + Z8);                                               // 768-774
}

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

    const bool realGround = !S.media.empty();   // NM <> 0 i BASIC
    std::vector<std::complex<double>> impedance;
    for (const Medium& medium : S.media)        // 625
        impedance.push_back(medium.impedance(S.freq.F()));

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

            // Verklig jord: mediet i speglingspunkten bestämmer reflektion och höjd.
            // Samma för pulsens båda halvor.
            Reflection r;
            double H = 0;
            if (K < 0 && realGround)            // 725, 726
            {
                const double B9 = specularDistance(P, S.TB, R3, T3, V1, V2);
                const std::size_t J2 = findMedium(S.media, B9);
                std::complex<double> Z45 = impedance[J2];       // 761, 762
                if (S.NR > 0 && J2 == 0)                        // 764, 765
                    Z45 = withGroundScreen(Z45, B9, S.NR, S.RR, W);
                r = reflection(Z45, R3, T3);
                H = S.media[J2].height;
            }

            // 719 REM ----- FOR EACH END OF PULSE COMPUTE A CONTRIBUTION TO E-FIELD
            for (int F5 = 1; F5 <= 2; ++F5)     // 720
            {
                const int L = std::abs(g.Cp(I, F5));            // 721
                const int sign = g.Cp(I, F5) < 0 ? -1 : 1;
                const double F3 = sign * W * g.Sa(L) / 2;       // 722
                if (grounded && F3 < 0) continue;               // 723, 724

                // 727 REM ----- STANDARD CASE
                const double S2 = W * (P.x * R1 + P.y * R2 + (P.z * K + 2 * H) * R3);   // 728, 796
                const std::complex<double> B1 = F3 * std::polar(1.0, S2) * currents[I];   // 729-732, 797-800
                const Vec3& CABG = g.CABG(L);

                if (grounded)                   // 733
                {
                    // 741 REM ----- GROUNDED ENDS
                    Z += 2.0 * B1 * CABG.z;     // 742, 743
                    continue;                   // 744
                }
                if (K < 0 && realGround)        // 725, 726
                {
                    // 795 REM ----- COMPUTE CONTRIBUTION TO SUM
                    const std::complex<double> W67 = B1 * r.V;              // 801, 802
                    const double D = CABG.x * V1 + CABG.y * V2;             // 803
                    const std::complex<double> Z67 = D * B1 * r.H;          // 804, 805
                    X -= CABG.x * W67 + V1 * Z67;                           // 806, 807
                    Y -= CABG.y * W67 + V2 * Z67;                           // 808, 809
                    Z += CABG.z * W67;                                      // 810, 811
                    continue;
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
