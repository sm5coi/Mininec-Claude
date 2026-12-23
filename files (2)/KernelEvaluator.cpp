#include "KernelEvaluator.hpp"
#include "SimulationState.hpp"
#include <cmath>
#include <stdexcept>

// ===================================================================
// Constructor - Initialize Gaussian quadrature tables
// ===================================================================
KernelEvaluator::KernelEvaluator() {
    // TODO: Initialize Q(L) arrays from BASIC
    // These are the Gaussian quadrature weights and abscissae
    // for 1, 3, and 7-point integration
    
    // Placeholder - needs proper Gauss-Legendre values
    gaussWeights = {0.5, 0.5};  // 2-point for now
    gaussAbscissae = {-0.577350269, 0.577350269};
}

// ===================================================================
// GOSUB 102: Vector Potential Entry Point (lines 102-112)
// ===================================================================
std::complex<double> KernelEvaluator::computePsiVector(
    double P1, double P2, double P3, int P4,
    const SimulationState& state,
    int imageFlag
) {
    double T1 = 0.0, T2 = 0.0;
    
    // Line 105-108: Check for thin-wire self-term special case
    if (checkThinWireSelfTerm(P1, P2, P3, P4, imageFlag, 
                              false, state, T1, T2)) {
        return std::complex<double>(T1, T2);
    }
    
    // Line 109-111: Observation point is at vertex P1
    Point3D observationPt = getPointOnSegment(P1, state);
    
    // Continue to shared coordinate setup (line 113)
    Point3D sourceStart, sourceEnd;
    double D0, D3, S4, A2;
    
    coordinateSetup(P1, P2, P3, P4, false, state, imageFlag,
                   observationPt, sourceStart, sourceEnd,
                   D0, D3, S4, A2);
    
    // Line 135: Proceed to Gaussian quadrature
    gaussianQuadrature(observationPt, sourceStart, sourceEnd,
                      D0, D3, S4, A2, P4, 
                      state.W, imageFlag, T1, T2);
    
    return std::complex<double>(T1, T2);
}

// ===================================================================
// GOSUB 87: Scalar Potential Entry Point (lines 87-99)
// ===================================================================
std::complex<double> KernelEvaluator::computePsiScalar(
    double P1, double P2, double P3, int P4,
    const SimulationState& state,
    int imageFlag
) {
    double T1 = 0.0, T2 = 0.0;
    
    // Line 90-93: Check for thin-wire self-term special case
    if (checkThinWireSelfTerm(P1, P2, P3, P4, imageFlag,
                              true, state, T1, T2)) {
        return std::complex<double>(T1, T2);
    }
    
    // Line 94-98: Observation point is at segment midpoint
    int I4 = static_cast<int>(P1);
    int I5 = I4 + 1;
    Point3D observationPt = getMidpoint(I4, state);
    
    // Continue to shared coordinate setup (line 113)
    Point3D sourceStart, sourceEnd;
    double D0, D3, S4, A2;
    
    coordinateSetup(P1, P2, P3, P4, true, state, imageFlag,
                   observationPt, sourceStart, sourceEnd,
                   D0, D3, S4, A2);
    
    // Line 135: Proceed to Gaussian quadrature
    gaussianQuadrature(observationPt, sourceStart, sourceEnd,
                      D0, D3, S4, A2, P4,
                      state.W, imageFlag, T1, T2);
    
    return std::complex<double>(T1, T2);
}

// ===================================================================
// Lines 113-134: Coordinate Setup (shared by both entry points)
// ===================================================================
void KernelEvaluator::coordinateSetup(
    double P1, double P2, double P3, int P4,
    bool isVectorPotential,
    const SimulationState& state,
    int imageFlag,
    Point3D& observationPt,
    Point3D& sourceStart,
    Point3D& sourceEnd,
    double& D0, double& D3, double& S4, double& A2
) {
    // Line 113-123: Compute S(U) - S(M) → sourceStart
    int I4 = static_cast<int>(P2);
    if (I4 == P2) {
        // P2 is at a vertex (line 120-122)
        Point3D P2_point = getPointOnSegment(P2, state);
        sourceStart = P2_point - observationPt;
        sourceStart.z *= imageFlag;  // Apply K multiplier for ground plane
    } else {
        // P2 is at segment midpoint (line 115-118)
        int I5 = I4 + 1;
        Point3D midpoint = getMidpoint(I4, state);
        sourceStart = midpoint - observationPt;
        sourceStart.z *= imageFlag;
    }
    
    // Line 124-133: Compute S(V) - S(M) → sourceEnd
    I4 = static_cast<int>(P3);
    if (I4 == P3) {
        // P3 is at a vertex (line 131-133)
        Point3D P3_point = getPointOnSegment(P3, state);
        sourceEnd = P3_point - observationPt;
        sourceEnd.z *= imageFlag;
    } else {
        // P3 is at segment midpoint (line 126-129)
        int I5 = I4 + 1;
        Point3D midpoint = getMidpoint(I4, state);
        sourceEnd = midpoint - observationPt;
        sourceEnd.z *= imageFlag;
    }
    
    // Line 135: Magnitude of S(U) - S(M)
    D0 = sourceStart.magnitude();
    
    // Line 138: Magnitude of S(V) - S(M)
    D3 = sourceEnd.magnitude();
    
    // Line 141: Square of wire radius
    // TODO: Get actual radius from state.A(P4)
    double radius = 0.001;  // Placeholder
    A2 = radius * radius;
    
    // Line 143: Magnitude of S(V) - S(U) = segment length
    S4 = (P3 - P2) * radius;  // TODO: Get S(P4) from state
}

// ===================================================================
// Lines 135-181: Gaussian Quadrature Integration Driver
// ===================================================================
void KernelEvaluator::gaussianQuadrature(
    const Point3D& observationPt,
    const Point3D& sourceStart,
    const Point3D& sourceEnd,
    double D0, double D3, double S4, double A2,
    int P4, double wavenumber, int imageFlag,
    double& T1, double& T2, double I6
) {
    // Line 146-147: Initialize accumulators
    T1 = 0.0;
    T2 = 0.0;
    
    // Line 151: Distance ratio for integration order selection
    double T = (D0 + D3) / S4;
    
    // Line 165-166: Adaptive integration order
    int L = 7;  // 7-point Gauss by default
    if (T > 6.0) L = 3;   // 3-point for medium distance
    if (T > 10.0) L = 1;  // 1-point for far field
    
    // Lines 152-164: Check if exact kernel is needed
    // TODO: Implement exact kernel logic (lines 153-163)
    // For now, skip exact kernel
    
    // Line 167: Total number of quadrature points
    int I5 = L + L;  // Symmetric quadrature
    
    // Lines 168-178: Gaussian quadrature loop
    double T3 = 0.0, T4 = 0.0;
    double F2 = 1.0;  // TODO: Get from exact kernel logic
    
    for (int i = 0; i < I5; i += 2) {
        // Reset integrand accumulators
        T3 = 0.0;
        T4 = 0.0;
        
        // Line 170-171: Positive quadrature point
        double t = (gaussAbscissae[i] + 0.5) / F2;
        evaluateIntegrand(t, observationPt, sourceStart, sourceEnd,
                         A2, wavenumber, imageFlag, P4, T3, T4, I6, state);
        
        // Line 172-173: Negative quadrature point (symmetric)
        t = (0.5 - gaussAbscissae[i]) / F2;
        evaluateIntegrand(t, observationPt, sourceStart, sourceEnd,
                         A2, wavenumber, imageFlag, P4, T3, T4, I6, state);
        
        // Line 175-176: Accumulate weighted contribution
        double weight = gaussWeights[i];
        T1 += weight * T3;
        T2 += weight * T4;
    }
    
    // Line 179-180: Scale by segment length and add exact correction
    T1 = S4 * (T1 + I6);
    T2 = S4 * T2;
}

// ===================================================================
// Lines 28-53: Kernel Integrand Evaluation
// ===================================================================
void KernelEvaluator::evaluateIntegrand(
    double t,
    const Point3D& observationPt,
    const Point3D& sourceStart,
    const Point3D& sourceEnd,
    double A2, double wavenumber, int imageFlag, int P4,
    double& T3, double& T4, double I6,
    const SimulationState& state
) {
    // Line 28-35: Interpolate point on source segment
    Point3D X3;
    if (imageFlag >= 0) {
        // Line 29-31: Direct wave
        X3.x = sourceStart.x + t * (sourceEnd.x - sourceStart.x);
        X3.y = sourceStart.y + t * (sourceEnd.y - sourceStart.y);
        X3.z = sourceStart.z + t * (sourceEnd.z - sourceStart.z);
    } else {
        // Line 33-35: Image (ground plane reflection)
        X3.x = sourceEnd.x + t * (sourceStart.x - sourceEnd.x);
        X3.y = sourceEnd.y + t * (sourceStart.y - sourceEnd.y);
        X3.z = sourceEnd.z + t * (sourceStart.z - sourceEnd.z);
    }
    
    // Line 36: Distance squared
    double D3 = X3.magnitudeSquared();
    
    // Line 38-40: Compute distance with wire radius correction
    double D;
    double radius = std::sqrt(A2);
    
    // TODO: Get SRM from state
    if (radius <= SRM) {
        D = std::sqrt(D3);
    } else {
        D = D3 + A2;
        if (D > 0) D = std::sqrt(D);
    }
    
    // Lines 42-48: Exact kernel with elliptic integral (if needed)
    if (I6 != 0) {
        double correction = computeExactKernel(D3, A2);
        T3 += correction;
    }
    
    // Line 49: Phase = k*R
    double B1 = D * wavenumber;
    
    // Line 51-52: exp(-j*k*R)/R = cos(kR)/R - j*sin(kR)/R
    T3 += std::cos(B1) / D;
    T4 -= std::sin(B1) / D;
}

// ===================================================================
// Lines 44-48: Exact Kernel with Elliptic Integral
// ===================================================================
double KernelEvaluator::computeExactKernel(double D3, double A2) {
    // Line 44: B parameter for elliptic integral
    double B = D3 / (D3 + 4.0 * A2);
    
    // Line 45-46: Polynomial approximations for elliptic integrals
    double W0 = C0 + B * (C1 + B * (C2 + B * (C3 + B * C4)));
    double W1 = C5 + B * (C6 + B * (C7 + B * (C8 + B * C9)));
    
    // Line 47: Complete elliptic integral value
    double V0 = (W0 - W1 * std::log(B)) * std::sqrt(1.0 - B);
    
    // Line 48: Correction term (partial - needs P and A(P4))
    // TODO: Complete this calculation
    double correction = V0 + std::log(D3 / (64.0 * A2)) / 2.0;
    
    return correction;
}

// ===================================================================
// Lines 90-93 and 105-108: Thin-Wire Self-Term Special Case
// ===================================================================
bool KernelEvaluator::checkThinWireSelfTerm(
    double P1, double P2, double P3, int P4,
    int imageFlag, bool isScalarPotential,
    const SimulationState& state,
    double& T1, double& T2
) {
    // Only applies for direct wave (K >= 0)
    if (imageFlag < 0) return false;
    
    // TODO: Get actual radius and check against SRM
    double radius = 0.001;  // Placeholder
    if (radius > SRM) return false;
    
    // TODO: Get segment length S(P4)
    double segmentLength = 1.0;  // Placeholder
    
    if (isScalarPotential) {
        // Line 90: Scalar potential self-term
        if (P3 == P2 + 1 && P1 == (P2 + P3) / 2.0) {
            T1 = 2.0 * std::log(segmentLength / radius);
            T2 = -state.W * segmentLength;
            return true;
        }
    } else {
        // Line 105: Vector potential self-term
        // TODO: Need to check if I == J from calling context
        if (P3 == P2 + 0.5) {
            T1 = std::log(segmentLength / radius);
            T2 = -state.W * segmentLength / 2.0;
            return true;
        }
    }
    
    return false;
}

// ===================================================================
// Helper Methods
// ===================================================================

Point3D KernelEvaluator::getPointOnSegment(double parameter, 
                                           const SimulationState& state) const {
    // TODO: Implement based on state's X(), Y(), Z() arrays
    return Point3D(0, 0, 0);  // Placeholder
}

Point3D KernelEvaluator::getMidpoint(int vertexIndex, 
                                     const SimulationState& state) const {
    // TODO: Implement based on state's X(), Y(), Z() arrays
    // Returns (X(I4) + X(I5))/2, (Y(I4) + Y(I5))/2, (Z(I4) + Z(I5))/2
    return Point3D(0, 0, 0);  // Placeholder
}
