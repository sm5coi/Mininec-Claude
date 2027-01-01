#include "MediaInput.hpp"
#include <iostream>
#include <sstream>

void MediaInput(SimulationState& S, const std::vector<Medium>& media)
{
    S.media = media;
    if (media.empty()) return;                  // 1388

    std::ostringstream out;     // egen ström, så att talformatet i cout inte ändras
    out << "NUMBER OF MEDIA: " << media.size() << "\n";                 // 1385
    for (const Medium& medium : media)          // 1396
        out << "RELATIVE DIELECTRIC CONSTANT, CONDUCTIVITY: "
            << medium.permittivity << " , " << medium.conductivity << "\n";    // 1398-1401
    std::cout << out.str();
}
