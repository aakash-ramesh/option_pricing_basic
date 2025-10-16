#include "Option_Price.h"
#include <cmath>
#include <algorithm>
#include <vector>

// Constructor
Option_Price::Option_Price(double strike, double spot, double rate, double time, double vol, char option_type)
    : Option(strike, spot, rate, time, vol), flag(option_type) {
}

// Destructor
Option_Price::~Option_Price() {
}

// Helper function: Cumulative Distribution Function for standard normal distribution
double Option_Price::normalCDF(double x) {
    return 0.5 * (1.0 + erf(x / sqrt(2.0)));
}

// Helper function: Probability Density Function for standard normal distribution
double Option_Price::normalPDF(double x) {
    return exp(-0.5 * x * x) / sqrt(2.0 * M_PI);
}

// Black-Scholes-Merton pricing implementation
std::pair<double, double> Option_Price::BSM_Pricer() {
    double S = getS();
    double K = getK();
    double r = getR();
    double T = getT();
    double sigma = getSigma();
    
    // Calculate d1 and d2
    double d1 = (log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * sqrt(T));
    double d2 = d1 - sigma * sqrt(T);
    
    double option_price, delta;
    
    if (flag == 'C' || flag == 'c') {  // Call option
        option_price = S * normalCDF(d1) - K * exp(-r * T) * normalCDF(d2);
        delta = normalCDF(d1);
    } else {  // Put option
        option_price = K * exp(-r * T) * normalCDF(-d2) - S * normalCDF(-d1);
        delta = normalCDF(d1) - 1.0;
    }
    
    return std::make_pair(option_price, delta);
}

// Binomial pricing implementation
std::pair<double, double> Option_Price::Binomial_Pricer() {
    double S = getS();
    double K = getK();
    double r = getR();
    double T = getT();
    double sigma = getSigma();
    
    int n = 100;  // Number of time steps
    double dt = T / n;
    
    // Calculate up and down factors
    double u = exp(sigma * sqrt(dt));
    double d = 1.0 / u;
    
    // Risk-neutral probability
    double p = (exp(r * dt) - d) / (u - d);
    
    // Initialize option values at maturity
    std::vector<double> option_values(n + 1);
    std::vector<double> stock_prices(n + 1);
    
    // Calculate stock prices at maturity
    for (int i = 0; i <= n; i++) {
        stock_prices[i] = S * pow(u, 2 * i - n);
        
        // Calculate option payoff at maturity
        if (flag == 'C' || flag == 'c') {  // Call option
            option_values[i] = std::max(0.0, stock_prices[i] - K);
        } else {  // Put option
            option_values[i] = std::max(0.0, K - stock_prices[i]);
        }
    }
    
    // Work backwards through the tree

    double option_up = 0.0, option_down = 0.0, delta = 0;

    for (int j = n - 1; j >= 0; j--) {
        for (int i = 0; i <= j; i++) {
            option_values[i] = exp(-r * dt) * (p * option_values[i + 1] + (1 - p) * option_values[i]);
        }
        if (j == 1) {                // capture the first-step children
            option_up = option_values[1];   // V_{1,0}  (stock Sd = S*d)
            option_down = option_values[0];   // V_{1,1}  (stock Su = S*u)
            delta = (option_up - option_down) / ((S * u) - (S * d));
        }
    }
    
    // Calculate delta (sensitivity to stock price)
    // double delta = (option_up - option_down) / ((S * u) - (S * d));
    
    return std::make_pair(option_values[0], delta);
}