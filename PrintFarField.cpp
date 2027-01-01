#include "PrintFarField.hpp"
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include "FarField.hpp"

// 833 REM ----- CALCULATE VALUES IN DB
static double decibel(double T)
{
    return T > 1e-30 ? 4.343 * std::log(T) : -999.0;    // 827-829, 834-836
}

void PrintFarField(const SimulationState& S, const Currents& currents, double PWR,
                   const std::vector<FarFieldInput>& patterns)
{
    if (patterns.empty()) return;

    if (!(PWR > 0.0)) {         // kontrolleras inte i MININEC3
        std::cerr << "ERROR: Far field needs a total power greater than zero\n";
        std::exit(1);
    }

    std::ostringstream out;     // egen ström, så att talformatet i cout inte ändras
    out << std::fixed;

    const double K9 = 0.016678 / PWR;           // 677

    for (const FarFieldInput& p : patterns)
    {
        // 678 REM ----- PATTERN HEADER
        out << "\n" << S.BSd << "    PATTERN DATA    " << S.BSd << "\n";         // 679
        out << "    ZENITH   AZIMUTH      VERTICAL    HORIZONTAL         TOTAL\n"; // 681
        out << "     ANGLE     ANGLE  PATTERN (DB)  PATTERN (DB)  PATTERN (DB)\n"; // 682, 683

        double Q1 = p.azimuth;                          // 692
        for (int I1 = 1; I1 <= p.azimuthCount; ++I1)    // 693
        {
            double Q2 = p.zenith;                       // 698
            for (int I2 = 1; I2 <= p.zenithCount; ++I2) // 699
            {
                const FarFieldValue E = FarField(S, currents, Q2, Q1);
                const double T1 = K9 * std::norm(E.theta);      // 830
                const double T2 = K9 * std::norm(E.phi);        // 831
                const double T3 = T1 + T2;                      // 832

                out << std::setprecision(2)
                    << std::setw(10) << Q2 << std::setw(10) << Q1
                    << std::setprecision(4)
                    << std::setw(14) << decibel(T1)
                    << std::setw(14) << decibel(T2)
                    << std::setw(14) << decibel(T3) << "\n";   // 837
                Q2 += p.zenithStep;                     // 866
            }                                           // 867 NEXT I2
            Q1 += p.azimuthStep;                        // 869
        }                                               // 870 NEXT I1
    }
    std::cout << out.str();
}
