#ifndef ZMATRIX_HPP
#define ZMATRIX_HPP

#include <vector>

// Impedansmatrisen med index från 1, som i BASIC
class ZMatrix
{
public:
    void reset(int n);      // n x n, nollställd
    void factorize();       // LU-uppdelning med pivotering (BASIC rad 381-420)

    // Löser ekvationssystemet efter factorize() (BASIC rad 438-474).
    // In: högerledet (real- och imaginärdel). Ut: lösningen.
    void solve(std::vector<double>& CR, std::vector<double>& CI) const;

    std::vector<std::vector<double>> ZR;    // realdel
    std::vector<std::vector<double>> ZI;    // imaginärdel

private:
    int m_N = 0;
    std::vector<int> m_Pa;
};

#endif // ZMATRIX_HPP
