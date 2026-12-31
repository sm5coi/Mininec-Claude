#ifndef FREQUENCY_HPP
#define FREQUENCY_HPP

// Frekvensen och de värden som beräknas ur den (BASIC rad 1137-1147)
class Frequency
{
public:
    Frequency() = default;
    explicit Frequency(double F);       // F i MHz

    void printWaveLength() const;

    double F() const { return m_F; }        // MHz
    double waveLength() const { return m_lambda; }  // meter
    double S0() const { return m_S0; }      // används inte ännu
    double M() const { return m_M; }
    double SRM() const { return m_SRM; }    // gräns för tunn tråd
    double W() const { return m_W; }        // vågtalet 2*pi/lambda
    double W2() const { return m_W2; }      // W*W/2

private:
    double m_F = 0.0;
    double m_lambda = 0.0;
    double m_S0 = 0.0;
    double m_M = 0.0;
    double m_SRM = 0.0;
    double m_W = 0.0;
    double m_W2 = 0.0;
};

#endif // FREQUENCY_HPP
