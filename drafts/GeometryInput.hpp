#ifndef GEOMETRYINPUT_HPP
#define GEOMETRYINPUT_HPP

#include <vector>
#include <string>
#include <array>

// Forward declaration
struct SimulationState;

// ===================================================================
// Point3D - Simple 3D coordinate structure
// ===================================================================
struct Point3D {
    double x, y, z;
    
    Point3D() : x(0), y(0), z(0) {}
    Point3D(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}
    
    bool operator==(const Point3D& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
    
    double length() const;
    Point3D operator-(const Point3D& other) const;
};

// ===================================================================
// WireDefinition - Single wire specification
// ===================================================================
struct WireDefinition {
    int wireNumber;
    int numSegments;        // S1 in BASIC
    Point3D end1;           // X1, Y1, Z1
    Point3D end2;           // X2, Y2, Z2
    double radius;          // A(I)
    
    // Connection information (computed)
    int end1Connection;     // I1: wire connected at end1 (0 = free, -I = ground)
    int end2Connection;     // I2: wire connected at end2
    
    // Pulse range for this wire
    int firstPulse;         // N(I,1)
    int lastPulse;          // N(I,2)
};

// ===================================================================
// GeometryData - Complete antenna geometry
// ===================================================================
struct GeometryData {
    int numWires;           // NW
    int numPulses;          // N (total segments)
    
    std::vector<WireDefinition> wires;
    
    // Per-wire properties
    std::vector<double> radii;              // A(I)
    std::vector<double> segmentLengths;     // S(I)
    std::vector<Point3D> directionCosines;  // CA(I), CB(I), CG(I)
    
    // Per-pulse (segment) properties
    std::vector<std::array<int, 2>> connections;  // C%(J, 1), C%(J, 2)
    std::vector<int> wireIndex;                    // W%(J) - which wire owns pulse J
    std::vector<std::array<int, 2>> pulseRange;   // N(I, 1), N(I, 2)
    
    // Vertex coordinates (break points)
    std::vector<double> X;  // X coordinates
    std::vector<double> Y;  // Y coordinates
    std::vector<double> Z;  // Z coordinates
    
    // Junction information
    std::vector<int> junctionType;              // J1(I): -1, 0, or 1
    std::vector<std::array<int, 2>> junctions;  // J2(I, 1), J2(I, 2)
    
    void clear();
    void allocate(int nwires, int npulses);
};

// ===================================================================
// GeometryInput - Handles antenna geometry input and computation
// ===================================================================
// Corresponds to BASIC lines 1150-1362
// ===================================================================
class GeometryInput {
public:
    GeometryInput();
    
    // Main entry point - corresponds to GOSUB 1150
    GeometryData inputGeometry(SimulationState& state);
    
    // Interactive input mode
    GeometryData inputInteractive(int groundPlane);
    
    // File input mode  
    GeometryData inputFromFile(const std::string& filename);
    
    // Single wire input
    WireDefinition inputWire(int wireNumber, int groundPlane,
                            const std::vector<WireDefinition>& existingWires);
    
private:
    // Lines 1299-1362: Determine connections between wires
    void computeConnections(WireDefinition& wire, int groundPlane,
                           const std::vector<WireDefinition>& existingWires);
    
    // Lines 1312-1322: Check for ground plane connection
    void checkGroundConnection(WireDefinition& wire, int groundPlane);
    
    // Lines 1324-1357: Check for wire-to-wire connections
    void checkWireConnections(WireDefinition& wire,
                             const std::vector<WireDefinition>& existingWires);
    
    // Lines 1190-1197: Compute direction cosines
    void computeDirectionCosines(GeometryData& geom, int wireIndex);
    
    // Lines 1198-1213: Compute connectivity data (pulse assignment)
    void computePulseData(GeometryData& geom, int wireIndex);
    
    // Lines 1216-1254: Compute coordinates of break points
    void computeBreakPoints(GeometryData& geom, int wireIndex);
    
    // Validation helpers
    bool validateWire(const WireDefinition& wire, int groundPlane, 
                     std::string& errorMsg);
    bool isZeroLength(const Point3D& end1, const Point3D& end2);
    
    // Display/output
    void displayGeometry(const GeometryData& geom);
    void displayWireConnections(const WireDefinition& wire);
};

// ===================================================================
// Helper functions
// ===================================================================

// Sign function: returns -1, 0, or 1
inline int sgn(int x) {
    return (x > 0) - (x < 0);
}

inline double sgn(double x) {
    if (x > 0) return 1.0;
    if (x < 0) return -1.0;
    return 0.0;
}

#endif // GEOMETRYINPUT_HPP
