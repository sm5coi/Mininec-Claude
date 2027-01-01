#ifndef SIMULATIONSTATE_HPP
#define SIMULATIONSTATE_HPP

#include <vector>
#include <string>
#include <cmath>
#include "Frequency.hpp"
#include "Geometry.hpp"
#include "Load.hpp"
#include "Medium.hpp"
#include "Source.hpp"
#include "ZMatrix.hpp"

struct SimulationState
{
    // State variabled due to Common in MININEC3
    int G = 1;  // Freespace G = 1; Ground Plane G = -1
    int FLG = 0;
    double P0 = M_PI / 180.0;;
    double G0 = 29.979221;  // Intrinsic impedance of free space divided by 2*pi
    std::string BSd = "********************";
    char CSd = ' ';

    // Frekvensvärdena
    Frequency freq;

    // Spänningskällor
    std::vector<Source> sources;

    // Laster
    std::vector<Load> loads;

    // Markmedier, tom = perfekt ledande jord. Används bara i fjärrfältet.
    std::vector<Medium> media;
    int TB = 1;     // gränsen mellan medierna: 1 = rak (x), 2 = cirkulär (radie)
    int NR = 0;     // antal jordradialer, de når ut till slutet av medium 1
    double RR = 0;  // radialtrådens radie i meter

    Geometry geom;
    ZMatrix zm;
};

#endif // SIMULATIONSTATE_HPP

