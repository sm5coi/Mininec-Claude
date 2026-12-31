#include "LoadsInput.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>

void LoadsInput(SimulationState& S, const std::vector<LoadInput>& loads)
{
    const int N = S.geom.N();

    S.loads.clear();
    if (loads.empty()) return;                  // 1461

    std::ostringstream out;     // egen ström, så att talformatet i cout inte ändras
    out << "\nNUMBER OF LOADS " << loads.size() << "\n";       // 1460

    for (const LoadInput& load : loads)         // 1466 FOR I = 1 TO NL
    {
        if (load.pulse < 1 || load.pulse > N) { // 1472
            std::cerr << "ERROR: Load pulse must be 1-" << N << "\n";
            std::exit(1);
        }

        S.loads.emplace_back(load.pulse, load.resistance, load.reactance);     // 1471
        out << "PULSE NO.,RESISTANCE,REACTANCE: " << load.pulse << " , "
            << load.resistance << " , " << load.reactance << "\n";             // 1473
    }                                           // 1491 NEXT I

    std::cout << out.str();
    S.FLG = 0;                                  // 1492
}
