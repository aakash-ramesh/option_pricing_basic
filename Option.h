#ifndef OPTION_H
#define OPTION_H

class Option {
private:
    // Private method to initialize with default parameters
    void init();
    
    // Option parameters
    double K;       // Strike price
    double S;       // Current price of underlying
    double r;       // Risk-free rate
    double T;       // Time to maturity
    double sigma;   // Volatility

public:
    // Default constructor
    Option();
    
    // Parameterized constructor
    Option(double strike, double spot, double rate, double time, double vol);
    
    // Destructor
    ~Option();
    
    // Getter methods
    double getK() const;
    double getS() const;
    double getR() const;
    double getT() const;
    double getSigma() const;
};

#endif