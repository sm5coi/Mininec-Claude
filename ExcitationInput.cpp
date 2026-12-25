#include "SimulationState.hpp"
#include <cmath>
//#include <fstream>
#include <iostream>
//#include <sstream>
//#include <string>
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

    S.Ea.resize(2);
    S.La.resize(2);
    S.Ma.resize(2);

    S.NS = 1;
    S.Ea[1] = EM;
    S.La[1] = VM * std::cos(VP * S.P0);
    S.Ma[1] = VM * std::sin(VP * S.P0);

    if (S.FLG == 2) S.FLG = 1;
}
