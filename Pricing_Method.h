#ifndef PRICING_METHOD_H
#define PRICING_METHOD_H

#include <utility>

class Pricing_Method {
public:
    // Pure virtual functions for Black-Scholes-Merton pricing
    // Returns pair<option_price, delta>
    virtual std::pair<double, double> BSM_Pricer() = 0;
    
    // Pure virtual functions for Binomial pricing
    // Returns pair<option_price, delta>
    virtual std::pair<double, double> Binomial_Pricer() = 0;
    
    // Virtual destructor for proper cleanup
    virtual ~Pricing_Method() {}
};

#endif