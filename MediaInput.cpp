#include "MediaInput.hpp"
#include <iostream>
#include <sstream>

void MediaInput(SimulationState& S, const InputFile& input)
{
    const std::vector<Medium>& media = input.media();
    S.media = media;
    S.TB = input.boundary();
    S.NR = input.radialCount();
    S.RR = input.radialRadius();
    if (media.empty()) return;                  // 1388

    std::ostringstream out;     // egen ström, så att talformatet i cout inte ändras
    out << "NUMBER OF MEDIA: " << media.size() << "\n";                 // 1385
    if (media.size() > 1)
        out << "TYPE OF BOUNDARY (1-LINEAR, 2-CIRCULAR): " << S.TB << "\n";     // 1394
    for (size_t I = 0; I < media.size(); ++I)   // 1396
    {
        const Medium& medium = media[I];
        out << "MEDIA " << I + 1 << "\n"                                        // 1397
            << " RELATIVE DIELECTRIC CONSTANT, CONDUCTIVITY: "
            << medium.permittivity << " , " << medium.conductivity << "\n";    // 1398-1401
        if (I == 0 && S.NR > 0)
            out << " NUMBER OF RADIAL WIRES IN GROUND SCREEN: " << S.NR << "\n" // 1407
                << " RADIUS OF RADIAL WIRES: " << S.RR << "\n";                 // 1412
        if (I + 1 < media.size())
            out << " X OR R COORDINATE OF NEXT MEDIA INTERFACE: " << media[I + 1].start << "\n";    // 1421
        if (I > 0)
            out << " HEIGHT OF MEDIA: " << medium.height << "\n";               // 1426
    }
    std::cout << out.str();
}
