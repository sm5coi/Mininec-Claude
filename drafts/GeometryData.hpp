#ifndef GEOMETRYDATA_HPP
#define GEOMETRYDATA_HPP

#include <vector>
#include <array>
#include <cmath>

// ===================================================================
// Point3D - 3D coordinate structure
// ===================================================================
struct Point3D {
    double x, y, z;
    
    Point3D() : x(0), y(0), z(0) {}
    Point3D(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}
    
    bool operator==(const Point3D& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
    
    double length() const {
        return std::sqrt(x*x + y*y + z*z);
    }
    
    Point3D operator-(const Point3D& other) const {
        return Point3D(x - other.x, y - other.y, z - other.z);
    }
    
    Point3D operator+(const Point3D& other) const {
        return Point3D(x + other.x, y + other.y, z + other.z);
    }
    
    Point3D operator*(double scalar) const {
        return Point3D(x * scalar, y * scalar, z * scalar);
    }
};

// ===================================================================
// GeometryData - Antenna geometry storage
// ===================================================================
// This structure uses 1-based indexing for compatibility with BASIC.
// Index 0 is typically unused in most arrays.
// ===================================================================
struct GeometryData {
    // ===== Basic counts =====
    int NW = 0;  // Number of wires
    int N = 0;   // Number of pulses (segments)
    
    // ===== Per-wire data (1-based indexing) =====
    std::vector<double> A;                        // Wire radii: A[wireNum]
    std::vector<double> Sa;                       // Segment lengths: Sa[wireNum]
    std::vector<std::vector<double>> CABG;        // Direction cosines: CABG[wireNum][1=CA, 2=CB, 3=CG]
    std::vector<std::vector<double>> ELM;         // Wire endpoints: ELM[wireIdx][0..3]
    
    // ===== Per-pulse data (1-based indexing) =====
    std::vector<std::vector<int>> Cp;             // Pulse connections: Cp[pulse][1=end1, 2=end2]
    std::vector<int> Wp;                          // Wire index for pulse: Wp[pulse]
    std::vector<std::vector<int>> Na;             // Wire pulse range: Na[wireNum][1=first, 2=last]
    
    // ===== Break point coordinates (1-based indexing) =====
    std::vector<double> Xa;                       // X coordinates of break points
    std::vector<double> Ya;                       // Y coordinates
    std::vector<double> Za;                       // Z coordinates
    
    // ===== Junction data (1-based) =====
    std::vector<int> J1a;                         // Junction type: -1, 0, or 1
    std::vector<std::vector<int>> J2a;            // Junction connections
    
    // ===== Allocation helper =====
    void allocate(int MW, int MP, int MS) {
        // Allocate with +1 for 1-based indexing
        A.resize(MW + 1);
        Sa.resize(MW + 1);
        CABG.resize(MW + 1, std::vector<double>(4, 0.0));
        ELM.assign(MW + MP, std::vector<double>(4, 0.0));
        
        Cp.resize(MP + 1, std::vector<int>(3, 0));
        Wp.resize(MP + 1, 0);
        Na.resize(MW + 1, std::vector<int>(3, 0));
        
        Xa.resize(MS + 1);
        Ya.resize(MS + 1);
        Za.resize(MS + 1);
        
        J1a.resize(MW + 1);
        J2a.resize(MW + 1, std::vector<int>(3, 0));
    }
    
    void clear() {
        NW = 0;
        N = 0;
        A.clear();
        Sa.clear();
        CABG.clear();
        ELM.clear();
        Cp.clear();
        Wp.clear();
        Na.clear();
        Xa.clear();
        Ya.clear();
        Za.clear();
        J1a.clear();
        J2a.clear();
    }
    
    // ===== Helper accessors =====
    
    // Get vertex position as Point3D (for modern code)
    Point3D getVertex(int index) const {
        return Point3D(Xa[index], Ya[index], Za[index]);
    }
    
    // Set vertex position from Point3D
    void setVertex(int index, const Point3D& pt) {
        Xa[index] = pt.x;
        Ya[index] = pt.y;
        Za[index] = pt.z;
    }
    
    // Get direction cosine as Point3D
    Point3D getDirCosine(int wireNum) const {
        return Point3D(CABG[wireNum][1], CABG[wireNum][2], CABG[wireNum][3]);
    }
    
    // Set direction cosine from Point3D
    void setDirCosine(int wireNum, const Point3D& dc) {
        CABG[wireNum][1] = dc.x;
        CABG[wireNum][2] = dc.y;
        CABG[wireNum][3] = dc.z;
    }
    
    // Get midpoint of a pulse/segment
    Point3D getMidpoint(int pulseIndex) const {
        int wireNum = Wp[pulseIndex];
        int baseIdx = pulseIndex + 2 * (wireNum - 1);
        
        // Midpoint between two adjacent vertices
        Point3D p1 = getVertex(baseIdx);
        Point3D p2 = getVertex(baseIdx + 1);
        return Point3D((p1.x + p2.x) / 2.0, 
                      (p1.y + p2.y) / 2.0, 
                      (p1.z + p2.z) / 2.0);
    }
    
    // Get wire radius for a given pulse
    double getRadius(int pulseIndex) const {
        return A[Wp[pulseIndex]];
    }
    
    // Get segment length for a given pulse
    double getSegmentLength(int pulseIndex) const {
        return Sa[Wp[pulseIndex]];
    }
};

#endif // GEOMETRYDATA_HPP
