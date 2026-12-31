#include "InputFile.hpp"
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
void fail(const std::string& message)
{
    std::cerr << "ERROR: " << message << "\n";
    std::exit(1);
}
}

InputFile::InputFile(const std::string& fileName)
{
    std::ifstream fid(fileName);
    if (!fid) fail("Cannot open " + fileName);

    std::string line;
    while (std::getline(fid, line)) {
        std::istringstream in(line);
        std::string key;
        if (!(in >> key)) continue;               // tom rad

        bool ok = false;
        if (key == "frequency") {
            ok = static_cast<bool>(in >> m_frequency);
        } else if (key == "environment") {
            ok = static_cast<bool>(in >> m_environment);
        } else if (key == "source") {
            SourceInput source;
            ok = static_cast<bool>(in >> source.pulse >> source.magnitude >> source.phase);
            if (ok) {
                for (const SourceInput& other : m_sources)    // kontrolleras inte i MININEC3
                    if (other.pulse == source.pulse)
                        fail("Pulse " + std::to_string(source.pulse) + " has more than one source");
                m_sources.push_back(source);
            }
        } else if (key == "load") {
            LoadInput load;
            ok = static_cast<bool>(in >> load.pulse >> load.resistance >> load.reactance);
            if (ok) {
                for (const LoadInput& other : m_loads)        // MININEC3 lägger ihop dem i serie
                    if (other.pulse == load.pulse)
                        fail("Pulse " + std::to_string(load.pulse) + " has more than one load");
                m_loads.push_back(load);
            }
        } else {                                  // trådrad
            std::istringstream wire(line);
            double n, x1, y1, z1, x2, y2, z2, r;
            ok = static_cast<bool>(wire >> n >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> r);
            if (ok) {
                if (n < 1 || n != std::floor(n))                   // 11680, här även negativa tal och decimaltal
                    fail("Wire " + std::to_string(m_wires.size() + 1)
                         + ": number of segments must be a whole number, at least 1");
                m_wires.push_back({static_cast<int>(n), {x1, y1, z1}, {x2, y2, z2}, r});
            }
                //m_wires.push_back({static_cast<int>(n), {0.0, x1, y1, z1}, {0.0, x2, y2, z2}, r});
        }
        if (!ok) fail("Bad line: " + line);
    }

    if (m_frequency <= 0.0) fail("Missing or invalid frequency");
    if (m_environment != 1 && m_environment != -1) fail("environment must be 1 or -1");
    if (m_wires.empty()) fail("No wires");
    if (m_sources.empty()) fail("No sources");

    // Samma kontroller av trådarna som i MININEC3
    for (size_t i = 0; i < m_wires.size(); ++i) {
        const WireInput& w = m_wires[i];
        const std::string wire = "Wire " + std::to_string(i + 1) + ": ";

        if (m_environment < 0 && (w.end1.z < 0 || w.end2.z < 0))   // 11720, 11760
            fail(wire + "Z cannot be negative");
        if (w.end1 == w.end2)                                      // 11770
            fail(wire + "zero length wire");
        if (w.radius <= 0)                                         // 11810
            fail(wire + "radius must be greater than zero");
    }
}