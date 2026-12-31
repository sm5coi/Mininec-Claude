#include "SimulationState.hpp"
#include <cstdlib>
#include <iostream>
#include "ExcitationInput.hpp"
#include "InputFile.hpp"

void ExcitationInput(SimulationState& S, const std::vector<SourceInput>& sources)
{
    const int N = S.geom.N();

    S.sources.clear();
    for (const SourceInput& source : sources)   // 1439 FOR I = 1 TO NS
    {
        const int EM = source.pulse;
        const double VM = source.magnitude;
        const double VP = source.phase;

        if (EM < 1 || EM > N) {                 // 1445
            std::cerr << "ERROR: Source pulse must be 1-" << N << "\n";
            std::exit(1);
        }

        S.sources.emplace_back(EM, VM, VP);     // 1449, 1450
    }                                           // 1451 NEXT I

    if (S.FLG == 2) S.FLG = 1;              // 1452
}
