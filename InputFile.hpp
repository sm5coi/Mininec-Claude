#ifndef INPUTFILE_HPP
#define INPUTFILE_HPP

#include <string>
#include <vector>

struct WireInput {
    int segments;
    std::vector<double> end1, end2;   // index 1..3
    double radius;
};

struct SourceInput {
    int pulse = 0;
    double magnitude = 0.0;
    double phase = 0.0;               // grader
};

class InputFile
{
public:
    explicit InputFile(const std::string& fileName);

    double frequency() const { return m_frequency; }
    int environment() const { return m_environment; }
    const std::vector<WireInput>& wires() const { return m_wires; }
    const SourceInput& source() const { return m_source; }

private:
    double m_frequency = 0.0;
    int m_environment = 0;
    std::vector<WireInput> m_wires;
    SourceInput m_source;
};

#endif