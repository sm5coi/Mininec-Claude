#include "PrintFarField.hpp"
#include <cmath>
#include <complex>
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

// 841 REM ----- MAGNITUDE AND PHASE, här fasen i grader
static double phase(std::complex<double> E, double P0)
{
    if (E.real() == 0.0) return 0.0;                        // 845, 846
    double S2 = std::atan(E.imag() / E.real()) / P0;        // 848
    if (E.real() < 0.0)                                     // 849
        S2 += E.imag() > 0.0 ? 180.0 : (E.imag() < 0.0 ? -180.0 : 0.0);
    return S2;
}

// En rad i dBi
static void printDecibel(std::ostream& out, const FarFieldValue& E, double K9)
{
    const double T1 = K9 * std::norm(E.theta);      // 830
    const double T2 = K9 * std::norm(E.phi);        // 831
    const double T3 = T1 + T2;                      // 832

    out << std::fixed << std::setprecision(4)
        << std::setw(14) << decibel(T1)
        << std::setw(14) << decibel(T2)
        << std::setw(14) << decibel(T3) << "\n";    // 837
}

// En rad i volt/meter. F1 skalar till önskad effekt, RD är avståndet.
static void printVolts(std::ostream& out, FarFieldValue E, double F1, double RD, double P0)
{
    if (RD != 0.0)                                  // 820
    {
        E.theta /= RD;                              // 821, 822
        E.phi /= RD;                                // 823, 824
    }
    for (const std::complex<double>& component : {E.theta, E.phi})
        out << std::scientific << std::setprecision(4)
            << std::setw(14) << std::abs(component) * F1            // 844, 853, 860, 862
            << std::fixed << std::setprecision(2)
            << std::setw(12) << phase(component, P0);               // 861, 863
    out << "\n";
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

    const double K9 = 0.016678 / PWR;           // 677

    for (const FarFieldInput& p : patterns)
    {
        const double O2 = p.power > 0.0 ? p.power : PWR;    // 622, 650
        const double F1 = std::sqrt(O2 / PWR);              // 651

        // 678 REM ----- PATTERN HEADER
        out << "\n" << S.BSd << "    PATTERN DATA    " << S.BSd << "\n";         // 679
        if (p.voltsPerMeter)                                // 680
        {
            out << std::fixed << std::setprecision(3);
            if (p.distance > 0.0)
                out << "    RADIAL DISTANCE = " << p.distance << " METERS\n";     // 685
            out << std::setprecision(8)
                << "    POWER LEVEL = " << PWR * F1 * F1 << " WATTS\n";           // 686
            out << "    ZENITH   AZIMUTH          E(THETA)                    E(PHI)\n";      // 687
            out << "     ANGLE     ANGLE      MAG(V/M)  PHASE(DEG)      MAG(V/M)  PHASE(DEG)\n"; // 688, 689
        }
        else
        {
            out << "    ZENITH   AZIMUTH      VERTICAL    HORIZONTAL         TOTAL\n"; // 681
            out << "     ANGLE     ANGLE  PATTERN (DB)  PATTERN (DB)  PATTERN (DB)\n"; // 682, 683
        }

        double Q1 = p.azimuth;                          // 692
        for (int I1 = 1; I1 <= p.azimuthCount; ++I1)    // 693
        {
            double Q2 = p.zenith;                       // 698
            for (int I2 = 1; I2 <= p.zenithCount; ++I2) // 699
            {
                const FarFieldValue E = FarField(S, currents, Q2, Q1);
                out << std::fixed << std::setprecision(2)
                    << std::setw(10) << Q2 << std::setw(10) << Q1;
                if (p.voltsPerMeter)                    // 819
                    printVolts(out, E, F1, p.distance, S.P0);
                else
                    printDecibel(out, E, K9);
                Q2 += p.zenithStep;                     // 866
            }                                           // 867 NEXT I2
            Q1 += p.azimuthStep;                        // 869
        }                                               // 870 NEXT I1
    }
    std::cout << out.str();
}
