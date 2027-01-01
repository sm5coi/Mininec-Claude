#ifndef MEDIUM_HPP
#define MEDIUM_HPP

#include <complex>

// Ett markmedium (verklig jord)
struct Medium
{
    double permittivity = 1.0;      // relativ dielektricitetskonstant, T(I) i BASIC
    double conductivity = 0.0;      // ledningsförmåga i S/m, V(I) i BASIC
    double start = 0.0;             // x eller radie i meter där mediet börjar, U(I-1) i BASIC
    double height = 0.0;            // höjd i meter, H(I) i BASIC. Medium 1 har alltid 0.

    // Ytimpedansen delad med fria rymdens impedans, Z1(I) + j*Z2(I) i BASIC. F i MHz.
    std::complex<double> impedance(double F) const;
};

#endif // MEDIUM_HPP
