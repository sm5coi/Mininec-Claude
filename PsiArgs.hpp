#ifndef PSIARGS_HPP
#define PSIARGS_HPP

// Argumenten till integralen psi (manualen ekv. 12 och 27).
// P1-P3 är index till brytpunkter, .5 betyder mitt på segmentet.
struct PsiArgs {
    int I = 0;          // observationspuls (rad i matrisen)
    int J = 0;          // källpuls (kolumn i matrisen)
    int K = 1;          // 1 = verklig tråd, -1 = spegelbild i jordplanet

    double P1 = 0.0;    // observationspunkten
    double P2 = 0.0;    // integrationens början
    double P3 = 0.0;    // integrationens slut
    int P4 = 0;         // tråden som integreras (radie och segmentlängd)
};

#endif // PSIARGS_HPP
