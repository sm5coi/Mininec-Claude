#ifndef INPUTFILE_HPP
#define INPUTFILE_HPP

#include <string>
#include <vector>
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

class InputFile
{
public:
    explicit InputFile(const std::string& fileName);

    double frequency() const { return m_frequency; }
    int environment() const { return m_environment; }
    const std::vector<WireInput>& wires() const { return m_wires; }
    const std::vector<SourceInput>& sources() const { return m_sources; }
    const std::vector<LoadInput>& loads() const { return m_loads; }

private:
    double m_frequency = 0.0;
    int m_environment = 0;
    std::vector<WireInput> m_wires;
    std::vector<SourceInput> m_sources;
    std::vector<LoadInput> m_loads;
};

#endif