#ifndef PULSEFLAGS_HPP
#define PULSEFLAGS_HPP

// Tecken och flaggor för ett element (I, J) i impedansmatrisen (BASIC rad 225-245)
struct PulseFlags {
    int F4 = 0;     // riktning för pulsens första halva, +1 eller -1
    int F5 = 0;     // riktning för pulsens andra halva, +1 eller -1
    int F6 = 0;     // tecken för z-delen av första halvan, 1 utom för jordpuls
    int F7 = 0;     // tecken för z-delen av andra halvan, 1 utom för jordpuls
    int F8 = 0;     // 0: räkna allt, 1: samma tråd, 2: samma puls (I = J)
};

#endif // PULSEFLAGS_HPP
