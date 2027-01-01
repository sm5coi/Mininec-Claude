#ifndef MEDIUM_HPP
#define MEDIUM_HPP

#include <complex>

// Ett markmedium (verklig jord)
struct Medium
{
    double permittivity = 1.0;      // relativ dielektricitetskonstant, T(I) i BASIC
    double conductivity = 0.0;      // ledningsförmåga i S/m, V(I) i BASIC

    // Ytimpedansen delad med fria rymdens impedans, Z1(I) + j*Z2(I) i BASIC. F i MHz.
    std::complex<double> impedance(double F) const;
};

#endif // MEDIUM_HPP
