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

// Sant om inget mer står på raden
bool atEnd(std::istream& in)
{
    std::string rest;
    return !(in >> rest);
}

// Läser ett heltal. Ett decimaltal som 5.5 ger false.
bool readInteger(std::istream& in, int& value)
{
    double number;
    if (!(in >> number) || number != std::floor(number) || std::abs(number) > 1e9) return false;
    value = static_cast<int>(number);
    return true;
}

// Läser graden och sedan täljarens och nämnarens koefficient för S^0, S^1, ...
bool readCoefficients(std::istream& in, LoadInput& load)
{
    int order;
    if (!readInteger(in, order) || order < 0) return false;
    for (int j = 0; j <= order; ++j) {
        double numerator, denominator;
        if (!(in >> numerator >> denominator)) return false;
        load.numerator.push_back(numerator);
        load.denominator.push_back(denominator);
    }
    return true;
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
            ok = (in >> m_frequency) && atEnd(in);
        } else if (key == "environment") {
            ok = readInteger(in, m_environment) && atEnd(in);
        } else if (key == "medium") {
            Medium medium;
            ok = (in >> medium.permittivity >> medium.conductivity)                     // 1400
                 && (m_media.empty() || (in >> medium.start >> medium.height))          // 1420, 1425
                 && atEnd(in);
            if (ok) m_media.push_back(medium);
        } else if (key == "radials") {
            ok = readInteger(in, m_radialCount) && (in >> m_radialRadius) && atEnd(in)  // 1406, 1411
                 && m_radialCount > 0 && m_radialRadius > 0;
        } else if (key == "boundary") {
            ok = readInteger(in, m_boundary) && atEnd(in) && (m_boundary == 1 || m_boundary == 2);  // 1393
        } else if (key == "source") {
            SourceInput source;
            ok = readInteger(in, source.pulse) && (in >> source.magnitude >> source.phase) && atEnd(in);
            if (ok) {
                for (const SourceInput& other : m_sources)    // kontrolleras inte i MININEC3
                    if (other.pulse == source.pulse)
                        fail("Pulse " + std::to_string(source.pulse) + " has more than one source");
                m_sources.push_back(source);
            }
        } else if (key == "load" || key == "sload") {
            LoadInput load;
            if (key == "load")
                ok = readInteger(in, load.pulse) && (in >> load.resistance >> load.reactance) && atEnd(in);
            else
                ok = readInteger(in, load.pulse) && readCoefficients(in, load) && atEnd(in);
            if (ok) {
                for (const LoadInput& other : m_loads)        // MININEC3 lägger ihop dem i serie
                    if (other.pulse == load.pulse)
                        fail("Pulse " + std::to_string(load.pulse) + " has more than one load");
                m_loads.push_back(load);
            }
        } else if (key == "farfield") {
            FarFieldInput f;
            std::string unit;
            ok = (in >> unit) && (unit == "D" || unit == "V");              // 638
            f.voltsPerMeter = (unit == "V");
            if (f.voltsPerMeter) ok = ok && (in >> f.power >> f.distance);  // 647, 653
            ok = ok && (in >> f.zenith >> f.zenithStep) && readInteger(in, f.zenithCount)        // 657
                 && (in >> f.azimuth >> f.azimuthStep) && readInteger(in, f.azimuthCount)     // 662
                 && atEnd(in) && f.zenithCount >= 0 && f.azimuthCount >= 0;
            if (f.distance < 0) f.distance = 0;                             // 654
            if (f.zenithCount == 0) f.zenithCount = 1;                      // 658
            if (f.azimuthCount == 0) f.azimuthCount = 1;                    // 663
            if (ok) m_farFields.push_back(f);
        } else {                                  // trådrad
            std::istringstream wire(line);
            double n, x1, y1, z1, x2, y2, z2, r;
            ok = (wire >> n >> x1 >> y1 >> z1 >> x2 >> y2 >> z2 >> r) && atEnd(wire);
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
    if (!m_media.empty() && m_environment != -1) fail("medium needs environment -1");   // 1376
    if (m_media.size() > 1 && m_boundary == 0) fail("More than one medium needs boundary 1 or 2");
    if (m_media.size() < 2 && m_boundary != 0) fail("boundary needs more than one medium");   // 1389
    if (m_radialCount > 0 && m_boundary != 2) fail("radials needs boundary 2");               // 1403
    for (size_t i = 1; i < m_media.size(); ++i)                     // kontrolleras inte i MININEC3
        if ((i > 1 && m_media[i].start <= m_media[i - 1].start) || (m_boundary == 2 && m_media[i].start <= 0))
            fail("Medium " + std::to_string(i + 1) + ": must start farther out than the medium before it");
    for (const Medium& medium : m_media)                            // kontrolleras inte i MININEC3
        if (medium.permittivity < 1 || medium.conductivity < 0)
            fail("medium: dielectric constant must be at least 1 and conductivity at least 0");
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