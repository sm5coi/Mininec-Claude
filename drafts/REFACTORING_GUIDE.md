# MININEC3 Refactoring Guide: Consolidating the Kernel Evaluation

## Overview
This guide explains how to consolidate your existing GOSUB-based files into a clean, 
object-oriented `KernelEvaluator` class.

## Current State → Target State

### Files to Consolidate
```
BEFORE (scattered GOSUB files):
├── Gosub87.cpp          → Part of KernelEvaluator::computePsiScalar()
├── Gosub102.cpp         → Part of KernelEvaluator::computePsiVector()
├── Gosub113.cpp         → Part of KernelEvaluator::coordinateSetup()
├── Gosub135.cpp         → Part of KernelEvaluator::gaussianQuadrature()
├── KernelEval.cpp       → Part of KernelEvaluator::evaluateIntegrand()
├── Beta_247_315.cpp     → Merge into ImpedanceMatrixBuilder
└── Sub_273_312.cpp      → Merge into ImpedanceMatrixBuilder

AFTER (unified structure):
├── KernelEvaluator.hpp  → Single class with all kernel logic
├── KernelEvaluator.cpp  → Implementation
└── ImpedanceMatrixBuilder.cpp → Uses KernelEvaluator
```

## Step-by-Step Migration Plan

### Phase 1: Create KernelEvaluator Class (use provided files)
1. Copy `KernelEvaluator.hpp` and `KernelEvaluator.cpp` to your project
2. Add them to CMakeLists.txt
3. Keep your old files temporarily (don't delete yet)

### Phase 2: Map Your Existing Code

#### Gosub102.cpp → computePsiVector()
Look at your Gosub102.cpp and find:
- The setup code (lines 102-112 in BASIC)
- Where it sets X1, Y1, Z1 (observation point)
- Where it calls the next subroutine

Copy that logic into `KernelEvaluator::computePsiVector()`

#### Gosub87.cpp → computePsiScalar()
Look at your Gosub87.cpp and find:
- The midpoint calculation (lines 94-98 in BASIC)
- The special case for thin wires (lines 90-93)
- Copy into `KernelEvaluator::computePsiScalar()`

#### Gosub113.cpp → coordinateSetup()
This is probably your most complex file. It sets up:
- sourceStart (X2, Y2, Z2) - lines 113-122
- sourceEnd (V1, V2, V3) - lines 124-133
- Distances D0, D3, S4 - lines 135-143

Map each section to the coordinateSetup() method.

#### Gosub135.cpp → gaussianQuadrature()
This should have:
- The integration order selection (lines 165-166)
- The loop over quadrature points (lines 168-178)
- The exact kernel check (lines 153-163)

Copy into `KernelEvaluator::gaussianQuadrature()`

#### KernelEval.cpp → evaluateIntegrand()
This is the innermost calculation:
- Point interpolation (lines 28-35)
- exp(-jkR)/R calculation (lines 49-52)
- Elliptic integral (lines 44-48 if exact kernel)

Copy into `KernelEvaluator::evaluateIntegrand()`

### Phase 3: Fill in TODOs

The skeleton code has several TODOs that need your data:

```cpp
// TODO 1: Gaussian quadrature weights
// In constructor, initialize from your BASIC Q() array
gaussWeights = {...};      // Q(2), Q(4), Q(6), etc.
gaussAbscissae = {...};    // Q(1), Q(3), Q(5), etc.

// TODO 2: Elliptic integral coefficients
// Lines 44-47, find C0-C9 values (might be in EllipticIntegral.cpp)
static constexpr double C0 = ...;
static constexpr double C1 = ...;
// ... etc

// TODO 3: Wire radius lookup
// In coordinateSetup(), get actual radius:
double radius = state.A[P4];  // or however you store radii

// TODO 4: Segment length lookup
// Get S(P4) from your geometry data:
double segmentLength = state.S[P4];  // or similar

// TODO 5: Coordinate helpers
// Implement getPointOnSegment() and getMidpoint()
// using your X(), Y(), Z() arrays from SimulationState
```

### Phase 4: Update ImpedanceMatrix.cpp

Your current ImpedanceMatrix.cpp probably looks like:
```cpp
// OLD CODE:
for (int i = 1; i <= N; i++) {
    for (int j = 1; j <= N; j++) {
        // ... setup ...
        Gosub102(...);  // External call
        // ... more work ...
        Gosub87(...);   // External call
    }
}
```

Change to:
```cpp
// NEW CODE:
KernelEvaluator kernel;

for (int i = 1; i <= N; i++) {
    for (int j = 1; j <= N; j++) {
        // ... setup ...
        auto psi1 = kernel.computePsiVector(P1, P2, P3, P4, state);
        // ... more work ...
        auto psi2 = kernel.computePsiScalar(P1, P2, P3, P4, state);
    }
}
```

### Phase 5: Testing Strategy

1. **Keep old code alongside new code initially**
   - Add `#define USE_OLD_CODE` in your build
   - Run both versions and compare results
   
2. **Test incrementally**
   - Start with simple test case (single wire segment)
   - Compare Z-matrix values element by element
   - Tolerance: 1e-6 for real/imaginary parts

3. **Unit test individual methods**
   ```cpp
   // Test self-impedance (diagonal elements)
   auto psi = kernel.computePsiVector(1.0, 0.5, 1.5, 0, state);
   // Should match old Gosub102 output
   ```

## Data Structure Needs

Your `SimulationState` class needs to expose:
```cpp
struct SimulationState {
    // Geometry
    std::vector<double> X, Y, Z;     // Vertex coordinates
    std::vector<double> S;            // Segment lengths
    std::vector<double> A;            // Wire radii
    std::vector<std::array<int,2>> C; // Connection table
    
    // Frequency
    double W;     // Angular frequency (omega)
    double lambda; // Wavelength
    
    // Environment
    int G;        // Ground plane flag
    
    // Wire mapping
    std::vector<int> W_;  // Wire index for each segment
};
```

## Common Pitfalls

### 1. Array Indexing
BASIC uses 1-based indexing, C++ uses 0-based:
```cpp
// BASIC: ZR(I, J) where I, J start at 1
// C++:   zr[i-1][j-1] or use Eigen with offset

// Better: create a helper
double& Z(int i, int j) {
    return zr[i-1][j-1];
}
```

### 2. Integer Division
BASIC: `P1 = (P2 + P3) / 2` might give fractional result
C++: Watch out for integer division!
```cpp
// If P2, P3 are ints:
int P1 = (P2 + P3) / 2;     // Integer division - WRONG
double P1 = (P2 + P3) / 2.0; // Float division - CORRECT
```

### 3. Sign Function
BASIC: `SGN(x)` returns -1, 0, or 1
C++: Create helper
```cpp
int sgn(int x) {
    return (x > 0) - (x < 0);
}
```

### 4. Complex Numbers
BASIC uses separate real/imaginary arrays: `ZR(I,J)` and `ZI(I,J)`
C++: Use `std::complex<double>`
```cpp
// Old:
// ZR(I,J) = ZR(I,J) + K * (D1 + U1);
// ZI(I,J) = ZI(I,J) + K * (D2 + U2);

// New:
Z(i,j) += K * std::complex<double>(D1 + U1, D2 + U2);
```

## CMakeLists.txt Updates

```cmake
# Remove old files:
# Gosub87.cpp Gosub102.cpp Gosub113.cpp Gosub135.cpp
# Beta_247_315.cpp Sub_273_312.cpp

# Add new files:
add_executable(Mininec3_object_test
    KernelEvaluator.cpp
    KernelEvaluator.hpp
    ImpedanceMatrixBuilder.cpp
    ImpedanceMatrixBuilder.hpp
    # ... other files ...
    main.cpp
)
```

## Validation Checklist

- [ ] KernelEvaluator compiles without errors
- [ ] Gaussian weights initialized correctly
- [ ] Elliptic integral coefficients match BASIC values
- [ ] Wire radius/length lookups working
- [ ] Self-impedance matches old code (diagonal elements)
- [ ] Mutual impedance matches old code (off-diagonal)
- [ ] Ground plane image calculation correct
- [ ] Thin-wire approximation triggers properly
- [ ] Full matrix matches within tolerance (1e-6)

## Next Steps After KernelEvaluator

Once KernelEvaluator is working, tackle:
1. ImpedanceMatrixBuilder class (lines 195-336)
2. SourceData and excitation (pulse/voltage sources)
3. Matrix solver (LU factorization, back-substitution)
4. Current computation and display
5. Far-field pattern calculation

Good luck! Take it one step at a time. 🚀
