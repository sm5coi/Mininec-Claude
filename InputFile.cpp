#include "InputFile.hpp"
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

    int sources = 0;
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
            ok = static_cast<bool>(in >> m_source.pulse >> m_source.magnitude >> m_source.phase);
            ++sources;
        } else {                                  // trådrad
            std::istringstream wire(line);
            double n, x1, y1, z1, x2, y2, z2, r;
            ok = static_cast<bool>(wire >> n >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> r);
            if (ok)
                m_wires.push_back({static_cast<int>(n), {x1, y1, z1}, {x2, y2, z2}, r});
                //m_wires.push_back({static_cast<int>(n), {0.0, x1, y1, z1}, {0.0, x2, y2, z2}, r});
        }
        if (!ok) fail("Bad line: " + line);
    }

    if (m_frequency <= 0.0) fail("Missing or invalid frequency");
    if (m_environment != 1 && m_environment != -1) fail("environment must be 1 or -1");
    if (m_wires.empty()) fail("No wires");
    if (sources != 1) fail("Need exactly one source line");
}