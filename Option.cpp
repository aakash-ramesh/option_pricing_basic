#include "Option.h"

// Private method to initialize with default parameters
void Option::init() {
    K = 100.0;      // Default strike price
    S = 100.0;      // Default spot price
    r = 0.05;       // Default risk-free rate (5%)
    T = 1.0;        // Default time to maturity (1 year)
    sigma = 0.2;    // Default volatility (20%)
}

// Default constructor
Option::Option() {
    init();
}

// Parameterized constructor
Option::Option(double strike, double spot, double rate, double time, double vol) {
    K = strike;
    S = spot;
    r = rate;
    T = time;
    sigma = vol;
}

// Destructor
Option::~Option() {
    // No dynamic memory allocation, so nothing to clean up
}

// Getter methods
double Option::getK() const {
    return K;
}

double Option::getS() const {
    return S;
}

double Option::getR() const {
    return r;
}

double Option::getT() const {
    return T;
}

double Option::getSigma() const {
    return sigma;
}