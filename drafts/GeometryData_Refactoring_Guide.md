# GeometryData Structure - Current vs. Suggested Improvements

## Your Current GeometryData Structure

Based on your `GeometryInput.cpp`, your `GeometryData` currently has:

```cpp
struct GeometryData {
    int NW;                                  // Number of wires
    int N;                                   // Number of pulses
    
    std::vector<double> A;                   // Wire radii (1-based indexing)
    std::vector<double> Sa;                  // Segment lengths
    std::vector<std::vector<double>> CABG;   // Direction cosines [I][1,2,3]
    std::vector<std::vector<double>> ELM;    // Wire endpoints?
    
    std::vector<std::vector<int>> Cp;        // Pulse connections [J][1,2]
    std::vector<int> Wp;                     // Wire index for pulse J
    std::vector<std::vector<int>> Na;        // Pulse range per wire [I][1,2]
    
    std::vector<double> Xa, Ya, Za;          // Break point coordinates
    
    std::vector<int> J1a;                    // Junction type
    std::vector<std::vector<int>> J2a;       // Junction data
};
```

## Issues with Current Design

### 1. **1-Based Indexing in C++**
Your code uses 1-based indexing (BASIC style):
```cpp
g_.A.resize(S.MW+1);     // Index 0 is wasted
g_.A[I] = rad;           // I starts at 1
```

**Problem:** Wastes memory, prone to off-by-one errors

### 2. **Unclear Variable Names**
- `CABG` → What does this mean? (Direction cosines: CA, CB, CG)
- `Cp` → Connection... something?
- `Na` → ?
- `ELM` → Element? 

**Problem:** Hard to understand what data represents

### 3. **Nested Vectors with Magic Indices**
```cpp
CABG[I][1] = XYZ3[1]/D;  // Why [1]? What's [0]?
XYZ1 = {0.0, L[1], L[2], L[3]};  // Index 0 wasted again!
```

**Problem:** Index 0 is always wasted (BASIC compatibility), confusing

### 4. **Separate X, Y, Z Vectors**
```cpp
std::vector<double> Xa, Ya, Za;
```

**Problem:** Data that belongs together is scattered, can get out of sync

## Suggested Improvements

### Option 1: Keep BASIC Compatibility (Minimal Changes)

If you want to keep close to BASIC structure but improve clarity:

```cpp
// GeometryData.hpp
#ifndef GEOMETRYDATA_HPP
#define GEOMETRYDATA_HPP

#include <vector>
#include <array>

struct Point3D {
    double x, y, z;
    Point3D() : x(0), y(0), z(0) {}
    Point3D(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}
};

struct GeometryData {
    int NW;  // Number of wires
    int N;   // Number of pulses (segments)
    
    // Per-wire data (1-based indexing for BASIC compatibility)
    std::vector<double> A;           // Wire radii: A[wireNum]
    std::vector<double> S;           // Segment lengths: S[wireNum]
    std::vector<Point3D> dirCosines; // Direction cosines (CA, CB, CG)
    
    // Per-pulse data (1-based)
    std::vector<std::array<int, 2>> C;  // Connections: C[pulse][0=end1, 1=end2]
    std::vector<int> W;                  // Wire index: W[pulse]
    
    // Wire pulse ranges (1-based)
    std::vector<std::array<int, 2>> pulseRange;  // pulseRange[wire][0=first, 1=last]
    
    // Break points (1-based)
    std::vector<Point3D> vertices;  // Combined X, Y, Z
    
    // Junction data (1-based)
    std::vector<int> J1;                    // Junction type
    std::vector<std::array<int, 2>> J2;     // Junction connections
    
    // Helper methods
    void allocate(int numWires, int numPulses);
    void clear();
    
    // BASIC-style accessors (1-based)
    double& radius(int wireNum) { return A[wireNum]; }
    double& segmentLength(int wireNum) { return S[wireNum]; }
    Point3D& directionCosine(int wireNum) { return dirCosines[wireNum]; }
};

#endif
```

### Option 2: Modern C++ (Recommended for New Code)

If you're willing to shift to 0-based indexing:

```cpp
struct GeometryData {
    int numWires;
    int numPulses;
    
    // Per-wire data (0-based indexing)
    std::vector<double> wireRadii;
    std::vector<double> segmentLengths;
    std::vector<Point3D> directionCosines;
    std::vector<std::pair<int, int>> wirePulseRange;  // {firstPulse, lastPulse}
    
    // Per-pulse data (0-based)
    std::vector<std::pair<int, int>> connections;  // {end1Conn, end2Conn}
    std::vector<int> pulseWireIndex;                // Which wire owns this pulse
    
    // Break points (0-based)
    std::vector<Point3D> vertices;
    
    // Methods
    Point3D getVertex(int pulseIndex) const;
    Point3D getMidpoint(int pulseIndex) const;
    double getRadius(int pulseIndex) const;
};
```

## Migration Strategy

### Step 1: Add GeometryData.hpp (your missing file)

Create this file to centralize the definition:

```cpp
// GeometryData.hpp
#ifndef GEOMETRYDATA_HPP
#define GEOMETRYDATA_HPP

#include <vector>
#include <array>

struct Point3D {
    double x = 0.0, y = 0.0, z = 0.0;
};

struct GeometryData {
    int NW = 0;  // Number of wires
    int N = 0;   // Number of pulses
    
    // Per-wire arrays (1-based for BASIC compatibility)
    std::vector<double> A;              // Wire radii
    std::vector<double> Sa;             // Segment lengths
    std::vector<Point3D> dirCosines;    // Direction cosines (was CABG)
    
    // Per-pulse arrays (1-based)
    std::vector<std::array<int, 2>> Cp; // Pulse connections
    std::vector<int> Wp;                 // Wire for each pulse
    std::vector<std::array<int, 2>> Na; // Wire pulse range
    
    // Break points (1-based)
    std::vector<Point3D> vertices;      // Replaces Xa, Ya, Za
    
    // Junction data
    std::vector<int> J1a;
    std::vector<std::array<int, 2>> J2a;
    
    // Legacy storage (keep temporarily during migration)
    std::vector<double> Xa, Ya, Za;
    std::vector<std::vector<double>> CABG;
    std::vector<std::vector<double>> ELM;
    
    void allocate(int MW, int MP, int MS);
    void syncToLegacy();    // Copy Point3D data to Xa/Ya/Za
    void syncFromLegacy();  // Copy Xa/Ya/Za to Point3D
};

#endif
```

### Step 2: Update Your GeometryInput.cpp

Small, incremental changes:

```cpp
// Instead of:
g_.Xa[I1idx] = XYZ1[1];
g_.Ya[I1idx] = XYZ1[2];
g_.Za[I1idx] = XYZ1[3];

// Use:
g_.vertices[I1idx].x = XYZ1[1];
g_.vertices[I1idx].y = XYZ1[2];
g_.vertices[I1idx].z = XYZ1[3];

// Or even better:
g_.vertices[I1idx] = Point3D{XYZ1[1], XYZ1[2], XYZ1[3]};
```

```cpp
// Instead of:
g_.CABG[I][1] = XYZ3[1]/D;
g_.CABG[I][2] = XYZ3[2]/D;
g_.CABG[I][3] = XYZ3[3]/D;

// Use:
g_.dirCosines[I] = Point3D{XYZ3[1]/D, XYZ3[2]/D, XYZ3[3]/D};
```

### Step 3: Update SimulationState.hpp

```cpp
// Current:
#include "GeometryData.hpp"

struct SimulationState {
    // ... existing members ...
    GeometryData geom;
};
```

Make sure `GeometryData.hpp` exists and is properly included.

## Immediate Action Items

1. **Create GeometryData.hpp** - Put your structure definition there
2. **Replace CABG with dirCosines** - Use Point3D instead of vector<vector<double>>
3. **Combine Xa, Ya, Za into vertices** - Use vector<Point3D>
4. **Rename unclear variables:**
   - `Cp` → `connections`
   - `Wp` → `wireIndex`
   - `Na` → `wirePulseRange`
   - `Sa` → `segmentLengths`

5. **Add helper methods:**
   ```cpp
   Point3D GeometryData::getVertex(int index) {
       return vertices[index];
   }
   
   Point3D GeometryData::getMidpoint(int pulseIndex) {
       // Calculate from vertices
   }
   ```

## What to Keep from Your Code

Your implementation is actually quite good! Keep these parts:

✅ **Correct BASIC translation** - Lines match exactly
✅ **Connection logic** - Works correctly
✅ **Break point calculation** - Accurate
✅ **1-based indexing handling** - Consistent with BASIC

## What to Improve

🔧 **Add GeometryData.hpp** - Missing file
🔧 **Use Point3D struct** - Instead of separate X, Y, Z
🔧 **Better variable names** - Self-documenting code
🔧 **Add validation** - Check array bounds
🔧 **Add comments** - Map back to BASIC line numbers

Would you like me to create a complete `GeometryData.hpp` file that matches your current usage?
