#include "Load.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>

Load::Load(int pulse, double resistance, double reactance)
    : m_pulse(pulse), m_fixed(resistance, reactance)
{
}

Load::Load(int pulse, const std::vector<double>& numerator, const std::vector<double>& denominator)
    : m_pulse(pulse), m_numerator(numerator), m_denominator(denominator)
{
}

std::complex<double> Load::impedance(double F) const
{
    if (m_numerator.empty()) return m_fixed;        // 346, 366, 367

    // 347 REM ----- S-PARAMETER LOADS
    const double F5 = 2 * M_PI * F;                 // 344 F5 = 2 * P * F
    const int LS = static_cast<int>(m_numerator.size()) - 1;    // polynomens grad

    double U1 = 0.0;        // 348 U1 = 0      täljarens realdel
    double U2 = 0.0;        // 349 U2 = 0      täljarens imaginärdel
    double D1 = 0.0;        // 350 D1 = 0      nämnarens realdel
    double D2 = 0.0;        // 351 D2 = 0      nämnarens imaginärdel
    double S = 1.0;         // 352 S = 1
    for (int J = 0; J <= LS; J += 2)                // 353 FOR J = 0 TO LS(I) STEP 2
    {
        U1 = U1 + m_numerator[J] * S * std::pow(F5, J);         // 354
        D1 = D1 + m_denominator[J] * S * std::pow(F5, J);       // 355
        const int L = J + 1;                        // 356 L = J + 1
        if (L <= LS)                                // i BASIC är koefficienten 0 när L > LS(I)
        {
            U2 = U2 + m_numerator[L] * S * std::pow(F5, L);     // 357
            D2 = D2 + m_denominator[L] * S * std::pow(F5, L);   // 358
        }
        S = -S;                                     // 359 S = -S
    }                                               // 360 NEXT J

    const double D = D1 * D1 + D2 * D2;             // 362 D = D1 * D1 + D2 * D2
    if (D == 0.0) {                                 // division med noll i BASIC
        std::cerr << "ERROR: Load on pulse " << m_pulse << " has infinite impedance\n";
        std::exit(1);
    }
    const double LI = (U2 * D1 - D2 * U1) / D;      // 363 LI = (U2 * D1 - D2 * U1) / D
    const double LR = (U1 * D1 + U2 * D2) / D;      // 364 LR = (U1 * D1 + U2 * D2) / D
    return {LR, LI};
}
