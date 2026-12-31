#ifndef CURRENTS_HPP
#define CURRENTS_HPP

#include <complex>
#include <cstddef>
#include <vector>

// Strömmen i varje puls, med index från 1 som i BASIC
class Currents
{
public:
    // CR och CI är lösningen från ZMatrix::solve(), element 0 används inte
    Currents(const std::vector<double>& CR, const std::vector<double>& CI)
        : m_I(CR.size())
    {
        for (std::size_t i = 1; i < CR.size(); ++i)
            m_I[i] = std::complex<double>(CR[i], CI[i]);
    }

    // CR(I) + j*CI(I) i BASIC
    std::complex<double> operator[](int pulse) const { return m_I[pulse]; }

private:
    std::vector<std::complex<double>> m_I;
};

#endif // CURRENTS_HPP
