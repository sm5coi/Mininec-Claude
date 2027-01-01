#ifndef FARFIELD_HPP
#define FARFIELD_HPP

#include <complex>
#include "Currents.hpp"
#include "SimulationState.hpp"

// Fjärrfältet i en riktning, multiplicerat med avståndet (volt)
struct FarFieldValue
{
    std::complex<double> theta;     // E(theta), H1 + j*H2 i BASIC
    std::complex<double> phi;       // E(phi),   X3 + j*X4 i BASIC
};

// Beräknar fjärrfältet (BASIC rad 694-818) i fri rymd, över perfekt ledande jord
// eller över verklig jord.
// Vinklarna anges i grader, zenitvinkeln räknas från z-axeln.
FarFieldValue FarField(const SimulationState& S, const Currents& currents,
                       double zenith, double azimuth);

#endif // FARFIELD_HPP
