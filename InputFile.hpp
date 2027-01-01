#ifndef INPUTFILE_HPP
#define INPUTFILE_HPP

#include <string>
#include <vector>
#include "Medium.hpp"
#include "Vec3.hpp"

struct WireInput {
    int segments;
    Vec3 end1, end2;
    double radius;
};

struct SourceInput {
    int pulse = 0;
    double magnitude = 0.0;
    double phase = 0.0;               // grader
};

struct LoadInput {
    int pulse = 0;
    double resistance = 0.0;          // ohm
    double reactance = 0.0;           // ohm
    std::vector<double> numerator;    // bara för S-parameterlast, annars tom
    std::vector<double> denominator;
};

struct FarFieldInput {                // vinklar i grader
    bool voltsPerMeter = false;       // P$ = "V" i BASIC, annars dBi
    double power = 0.0;               // watt, 0 = antennens egen effekt. Bara för V.
    double distance = 0.0;            // meter, 0 = fältet gånger avståndet. Bara för V.
    double zenith = 0.0;
    double zenithStep = 0.0;
    int zenithCount = 1;
    double azimuth = 0.0;
    double azimuthStep = 0.0;
    int azimuthCount = 1;
};

class InputFile
{
public:
    explicit InputFile(const std::string& fileName);

    double frequency() const { return m_frequency; }
    int environment() const { return m_environment; }
    const std::vector<WireInput>& wires() const { return m_wires; }
    const std::vector<SourceInput>& sources() const { return m_sources; }
    const std::vector<LoadInput>& loads() const { return m_loads; }
    const std::vector<Medium>& media() const { return m_media; }
    int boundary() const { return m_boundary == 0 ? 1 : m_boundary; }   // 1387
    int radialCount() const { return m_radialCount; }
    double radialRadius() const { return m_radialRadius; }
    const std::vector<FarFieldInput>& farFields() const { return m_farFields; }

private:
    double m_frequency = 0.0;
    int m_environment = 0;
    std::vector<WireInput> m_wires;
    std::vector<SourceInput> m_sources;
    std::vector<LoadInput> m_loads;
    std::vector<Medium> m_media;
    int m_boundary = 0;               // 0 = raden saknas
    int m_radialCount = 0;
    double m_radialRadius = 0.0;
    std::vector<FarFieldInput> m_farFields;
};

#endif