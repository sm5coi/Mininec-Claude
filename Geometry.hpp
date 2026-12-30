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

    std::vector<Vec3> CABG;     // riktningskosinus (enhetsvektor) per tråd
    std::vector<double> Sa;
    std::vector<std::vector<int>> Na;
    std::vector<std::vector<int>> Cp;
    std::vector<double> A;
    std::vector<int> Wp;
    std::vector<Vec3> points;       // brytpunkter, index från 1
    std::vector<Vec3> ELM;
    std::vector<int> J1a;
    std::vector<std::vector<int>> J2a;

    // Brytpunkt nummer i
    Vec3 point(int i) const { return points[i]; }

    // Heltal = brytpunkt, annars mitten av segmentet
    Vec3 pointAt(double p) const
    {
        const int i = static_cast<int>(p);
        return (i == p) ? point(i) : (point(i) + point(i + 1)) * 0.5;
    }
private:
    int m_N = 0;
    int m_NW = 0;
};

#endif // GEOMETRY_HPP
