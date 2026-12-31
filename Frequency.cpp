#include "Frequency.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>

Frequency::Frequency(double F)
    : m_F(F)
{
    m_lambda = 299.8 / F;               // 1137 W = 299.8 / F
    m_S0  = 0.001 * m_lambda;           // 1139 S0 = .001 * W
    m_M   = 4.77783352 * m_lambda;      // 1141 M = 4.77783352 * W
    m_SRM = 0.0001 * m_lambda;          // 1143 SRM = .0001 * W
    m_W  = 2.0 * M_PI / m_lambda;       // 1146 W = 2 * P / W
    m_W2 = m_W * m_W / 2.0;             // 1147 W2 = W * W / 2
}

void Frequency::printWaveLength() const
{
    // 1144 PRINT #3, "    WAVE LENGTH = "; W; " METERS"
    std::cout << "    WAVE LENGTH = "
              << std::fixed << std::setprecision(3)
              << m_lambda
              << " METERS\n";
}
