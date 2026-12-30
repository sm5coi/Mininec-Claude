#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <vector>
#include "Vec3.hpp"

struct SimulationState;
class InputFile;

class Geometry
{
public:
    Geometry() = default;                                       // tom geometri
    Geometry(SimulationState& S, const InputFile& input);       // byggs från indatafilen

    int N() const { return m_N; }      // antal pulser
    int NW() const { return m_NW; }    // antal trådar

    // Data för tråd nummer i
    const Vec3& CABG(int i) const { return m_CABG[i]; }  // riktningskosinus (enhetsvektor)
    double Sa(int i) const { return m_Sa[i]; }           // segmentlängd
    double A(int i) const { return m_A[i]; }             // radie
    int Na(int i, int k) const { return m_Na[i][k]; }    // k = 1: första pulsen, 2: sista

    // Data för puls nummer i
    int Cp(int i, int k) const { return m_Cp[i][k]; }    // anslutning, k = 1 eller 2
    int Wp(int i) const { return m_Wp[i]; }              // trådens nummer

    // Anslutningar för tråd nummer i
    int J1a(int i) const { return m_J1a[i]; }            // jordanslutning: -1, 0 eller 1
    int J2a(int i, int k) const { return m_J2a[i][k]; }  // k = 1: ände 1, 2: ände 2

    // Brytpunkt nummer i
    Vec3 point(int i) const { return m_points[i]; }

    // Heltal = brytpunkt, annars mitten av segmentet
    Vec3 pointAt(double p) const
    {
        const int i = static_cast<int>(p);
        return (i == p) ? point(i) : (point(i) + point(i + 1)) * 0.5;
    }
private:
    void completeConnections();

    int m_N = 0;
    int m_NW = 0;

    std::vector<Vec3> m_CABG;
    std::vector<double> m_Sa;
    std::vector<std::vector<int>> m_Na;
    std::vector<double> m_A;

    std::vector<std::vector<int>> m_Cp;
    std::vector<int> m_Wp;

    std::vector<Vec3> m_points;     // brytpunkter, index från 1
    std::vector<Vec3> m_ELM;        // trådändarnas koordinater
    std::vector<int> m_J1a;
    std::vector<std::vector<int>> m_J2a;
};

#endif // GEOMETRY_HPP
