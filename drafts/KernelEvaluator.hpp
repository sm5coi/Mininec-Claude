#ifndef KERNELEVALUATOR_HPP
#define KERNELEVALUATOR_HPP

#include <complex>
#include <vector>
#include <cmath>

// Forward declaration
struct SimulationState;

// ===================================================================
// Point3D - Simple 3D coordinate structure
// ===================================================================
struct Point3D {
    double x, y, z;
    
    Point3D() : x(0), y(0), z(0) {}
    Point3D(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}
    
    double magnitudeSquared() const { return x*x + y*y + z*z; }
    double magnitude() const { return std::sqrt(magnitudeSquared()); }
    
    Point3D operator-(const Point3D& other) const {
        return Point3D(x - other.x, y - other.y, z - other.z);
    }
    
    Point3D operator+(const Point3D& other) const {
        return Point3D(x + other.x, y + other.y, z + other.z);
    }
    
    Point3D operator*(double scalar) const {
        return Point3D(x * scalar, y * scalar, z * scalar);
    }
    
    double dot(const Point3D& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

// ===================================================================
// KernelEvaluator - Computes PSI integrals for MoM impedance matrix
// ===================================================================
// This class consolidates all the GOSUB routines from the BASIC code:
//   - GOSUB 87  (line 87)  → computePsiScalar entry point
//   - GOSUB 102 (line 102) → computePsiVector entry point  
//   - GOSUB 113 (line 113) → coordinateSetup (shared code)
//   - GOSUB 135 (line 135) → gaussianQuadrature (integration driver)
//   - GOSUB 28  (line 28)  → evaluateIntegrand (inner kernel)
//
// PSI(P1, P2, P3) computes the integral:
//   ∫ exp(-jkR)/R dl  from point P2 to P3, observed at P1
// ===================================================================

class KernelEvaluator {
public:
    KernelEvaluator();
    
    // =================================================================
    // Main public interface - corresponds to GOSUB 87 and GOSUB 102
    // =================================================================
    
    // GOSUB 102 (lines 102-112): Vector potential formulation
    // S(M) observation point goes in (X1,Y1,Z1)
    // Returns: PSI = T1 + j*T2 (complex phasor)
    std::complex<double> computePsiVector(
        double P1,              // Observation segment parameter (can be fractional)
        double P2,              // Source start parameter
        double P3,              // Source end parameter  
        int P4,                 // Wire segment index (for radius lookup)
        const SimulationState& state,
        int imageFlag = 1       // K: +1 for direct, -1 for image
    );
    
    // GOSUB 87 (lines 87-99): Scalar potential formulation
    // S(M) observation point goes in (X1,Y1,Z1) - midpoint of segment
    // Returns: PSI = T1 + j*T2 (complex phasor)
    std::complex<double> computePsiScalar(
        double P1,              // Observation segment parameter (midpoint)
        double P2,              // Source start parameter
        double P3,              // Source end parameter
        int P4,                 // Wire segment index
        const SimulationState& state,
        int imageFlag = 1       // K: +1 for direct, -1 for image
    );
    
private:
    // =================================================================
    // Elliptic integral coefficients (lines 44-47)
    // Used for exact kernel when observation and source are close
    // =================================================================
    static constexpr double C0 = 1.0;
    static constexpr double C1 = 0.0;  // TODO: Fill in actual values
    static constexpr double C2 = 0.0;  // from EllipticIntegral.cpp
    static constexpr double C3 = 0.0;
    static constexpr double C4 = 0.0;
    static constexpr double C5 = 0.0;
    static constexpr double C6 = 0.0;
    static constexpr double C7 = 0.0;
    static constexpr double C8 = 0.0;
    static constexpr double C9 = 0.0;
    
    // Small radius to wavelength ratio threshold
    static constexpr double SRM = 0.001;  // Adjust as needed
    
    // Gaussian quadrature weights and abscissae
    // Q(L) array from BASIC - needs proper initialization
    std::vector<double> gaussWeights;
    std::vector<double> gaussAbscissae;
    
    // =================================================================
    // Private helper methods - internal structure of the algorithm
    // =================================================================
    
    // GOSUB 113 (lines 113-134): Coordinate setup
    // Sets up observation point (X1,Y1,Z1) and source vectors
    // (X2,Y2,Z2) and (V1,V2,V3) based on parameters P1, P2, P3
    void coordinateSetup(
        double P1, double P2, double P3, int P4,
        bool isVectorPotential,  // FVS flag from BASIC
        const SimulationState& state,
        int imageFlag,
        Point3D& observationPt,  // Output: X1, Y1, Z1
        Point3D& sourceStart,    // Output: X2, Y2, Z2  
        Point3D& sourceEnd,      // Output: V1, V2, V3
        double& D0,              // Output: |S(U) - S(M)|
        double& D3,              // Output: |S(V) - S(M)|
        double& S4,              // Output: |S(V) - S(U)|
        double& A2               // Output: radius squared
    );
    
    // GOSUB 135 (lines 135-181): Gaussian quadrature integration driver
    // Integrates the kernel from source point P2 to P3
    void gaussianQuadrature(
        const Point3D& observationPt,
        const Point3D& sourceStart,
        const Point3D& sourceEnd,
        double D0,               // Distance metric
        double D3,               // Distance metric
        double S4,               // Segment length
        double A2,               // Wire radius squared
        int P4,                  // Segment index
        double wavenumber,       // W from state
        int imageFlag,           // K: ±1
        double& T1,              // Output: Real part
        double& T2,              // Output: Imaginary part
        double I6 = 0.0          // Exact kernel correction term
    );
    
    // GOSUB 28 (lines 28-53): Kernel integrand evaluation
    // This is the innermost calculation: exp(-jkR)/R
    // Accumulates into T3 (real) and T4 (imaginary)
    void evaluateIntegrand(
        double t,                // Integration parameter [0,1]
        const Point3D& observationPt,
        const Point3D& sourceStart,
        const Point3D& sourceEnd,
        double A2,               // Wire radius squared
        double wavenumber,       // W
        int imageFlag,           // K
        int P4,                  // Segment index (for radius)
        double& T3,              // Accumulated real part
        double& T4,              // Accumulated imaginary part
        double I6,               // Exact kernel flag
        const SimulationState& state
    );
    
    // Lines 44-48: Exact kernel with elliptic integral
    // Used when observation and source are very close
    double computeExactKernel(double D3, double A2);
    
    // Lines 90-93 and 105-108: Special case for thin-wire self-impedance
    // Returns true if special case applies
    bool checkThinWireSelfTerm(
        double P1, double P2, double P3,
        int P4, int imageFlag,
        bool isVectorPotential,
        const SimulationState& state,
        double& T1, double& T2
    );
    
    // Helper to interpolate point on wire segment
    Point3D getPointOnSegment(double parameter, const SimulationState& state) const;
    
    // Helper to get midpoint between two vertices
    Point3D getMidpoint(int vertexIndex, const SimulationState& state) const;
};

#endif // KERNELEVALUATOR_HPP
