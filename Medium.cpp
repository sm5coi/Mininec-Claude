#include "Medium.hpp"
#include <cmath>

// 623 REM ----- TABULATE IMPEDANCE
std::complex<double> Medium::impedance(double F) const
{
    const double Z6 = permittivity;                                     // 626
    const double Z7 = -conductivity / (2 * M_PI * F * 8.85e-06);        // 627

    // 628 REM ----- FORM IMPEDANCE=1/SQR(DIELECTRIC CONSTANT)
    return 1.0 / std::sqrt(std::complex<double>(Z6, Z7));               // 629-632
}
