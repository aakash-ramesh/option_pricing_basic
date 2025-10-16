#ifndef OPTION_PRICE_H
#define OPTION_PRICE_H

#include "Option.h"
#include "Pricing_Method.h"
#include <utility>

class Option_Price : public Option, public Pricing_Method {
private:
    // Helper functions for calculations
    double normalCDF(double x);
    double normalPDF(double x);
    
public:
    char flag;  // 'C' for call, 'P' for put
    
    // Constructor
    Option_Price(double strike, double spot, double rate, double time, double vol, char option_type);
    
    // Implementation of pure virtual functions
    std::pair<double, double> BSM_Pricer() override;
    std::pair<double, double> Binomial_Pricer() override;
    
    // Destructor
    ~Option_Price();
};

#endif