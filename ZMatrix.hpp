#ifndef ZMATRIX_HPP
#define ZMATRIX_HPP

#include <vector>

// Impedansmatrisen med index från 1, som i BASIC
class ZMatrix
{
public:
    void reset(int n);      // n x n, nollställd
    void factorize();       // LU-uppdelning med pivotering (BASIC rad 381-420)

    // Element (i, j) medan matrisen fylls
    double real(int i, int j) const { return m_ZR[i][j]; }
    void add(int i, int j, double re, double im)
    {
        m_ZR[i][j] += re;
        m_ZI[i][j] += im;
    }
    void copy(int fromI, int fromJ, int toI, int toJ)
    {
        m_ZR[toI][toJ] = m_ZR[fromI][fromJ];
        m_ZI[toI][toJ] = m_ZI[fromI][fromJ];
    }

    // Löser ekvationssystemet efter factorize() (BASIC rad 438-474).
    // In: högerledet (real- och imaginärdel). Ut: lösningen.
    void solve(std::vector<double>& CR, std::vector<double>& CI) const;

private:
    int m_N = 0;
    std::vector<std::vector<double>> m_ZR;    // realdel
    std::vector<std::vector<double>> m_ZI;    // imaginärdel
    std::vector<int> m_Pa;
};

#endif // ZMATRIX_HPP
