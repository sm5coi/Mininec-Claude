#include "SimulationState.hpp"
#include <iostream>
#include "ExcitationInput.hpp"
#include "InputFile.hpp"

void ExcitationInput(SimulationState& S, int N, const SourceInput& source)
{
    const int EM = source.pulse;
    const double VM = source.magnitude;
    const double VP = source.phase;

    if (EM < 1 || EM > N) {
        std::cerr << "ERROR: Source pulse must be 1-" << N << "\n";
        std::exit(1);
    }

    S.sources.clear();
    S.sources.emplace_back(EM, VM, VP);

    if (S.FLG == 2) S.FLG = 1;
}
