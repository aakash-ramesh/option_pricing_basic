#include <iostream>
#include <iomanip>
#include <string>
#include "Option_Price.h"
#include "Option.h"
#include "Pricing_Method.h"
#include "test.h"

void getUserInput(double& S, double& K, double& r, double& T, double& sigma, char& flag) {
    std::cout << "\n=== Option Pricing System ===" << std::endl;
    std::cout << "Enter the following option parameters:" << std::endl;
    
    std::cout << "Current stock price (S): ";
    std::cin >> S;
    
    std::cout << "Strike price (K): ";
    std::cin >> K;
    
    std::cout << "Risk-free rate (r) [as decimal, e.g., 0.05 for 5%]: ";
    std::cin >> r;
    
    std::cout << "Time to maturity (T) [in years]: ";
    std::cin >> T;
    
    std::cout << "Volatility (sigma) [as decimal, e.g., 0.2 for 20%]: ";
    std::cin >> sigma;
    
    std::cout << "Option type (C/c for Call, P/p for Put): ";
    std::cin >> flag;
    
    // Validate option type
    if (flag != 'C' && flag != 'c' && flag != 'P' && flag != 'p') {
        std::cout << "Invalid option type! Defaulting to Call option." << std::endl;
        flag = 'C';
    }
}

void displayResults(const Option_Price& option, double S, double K, double r, double T, double sigma, char flag) {
    std::cout << std::fixed << std::setprecision(4);
    
    std::cout << "\n=== Option Parameters ===" << std::endl;
    std::cout << "Stock Price (S): $" << S << std::endl;
    std::cout << "Strike Price (K): $" << K << std::endl;
    std::cout << "Risk-free Rate (r): " << (r * 100) << "%" << std::endl;
    std::cout << "Time to Maturity (T): " << T << " years" << std::endl;
    std::cout << "Volatility (σ): " << (sigma * 100) << "%" << std::endl;
    std::cout << "Option Type: " << ((flag == 'C' || flag == 'c') ? "Call" : "Put") << std::endl;
    
    // Calculate prices using both methods
    auto bsm_result = const_cast<Option_Price&>(option).BSM_Pricer();
    auto binomial_result = const_cast<Option_Price&>(option).Binomial_Pricer();
    
    std::cout << "\n=== Pricing Results ===" << std::endl;
    std::cout << "Black-Scholes-Merton Model:" << std::endl;
    std::cout << "  Option Price: $" << bsm_result.first << std::endl;
    std::cout << "  Delta: " << bsm_result.second << std::endl;
    
    std::cout << "\nBinomial Lattice Model:" << std::endl;
    std::cout << "  Option Price: $" << binomial_result.first << std::endl;
    std::cout << "  Delta: " << binomial_result.second << std::endl;
    
    std::cout << "\n=== Model Comparison ===" << std::endl;
    double price_diff = std::abs(bsm_result.first - binomial_result.first);
    double delta_diff = std::abs(bsm_result.second - binomial_result.second);
    double price_error_pct = (price_diff / bsm_result.first) * 100;
    
    std::cout << "Price Difference: $" << price_diff << " (" << std::setprecision(2) << price_error_pct << "%)" << std::endl;
    std::cout << "Delta Difference: " << std::setprecision(4) << delta_diff << std::endl;
    
    if (price_diff < 0.5) {
        std::cout << "✓ The two pricing methods are CONSISTENT" << std::endl;
    } else {
        std::cout << "⚠ The two pricing methods show SIGNIFICANT DIFFERENCE" << std::endl;
    }
}

int main() {
    try {
        // Run unit tests first
        OptionTester::runTests();
        
        // User input section
        double S, K, r, T, sigma;
        char flag;
        
        getUserInput(S, K, r, T, sigma, flag);
        
        // Create option pricing object
        Option_Price option(K, S, r, T, sigma, flag);
        
        // Display results
        displayResults(option, S, K, r, T, sigma, flag);
        
        // Additional analysis
        std::cout << "\n=== Additional Information ===" << std::endl;
        std::cout << "Moneyness: ";
        if (flag == 'C' || flag == 'c') {
            if (S > K) std::cout << "In-the-Money (ITM)";
            else if (S < K) std::cout << "Out-of-the-Money (OTM)";
            else std::cout << "At-the-Money (ATM)";
        } else {
            if (S < K) std::cout << "In-the-Money (ITM)";
            else if (S > K) std::cout << "Out-of-the-Money (OTM)";
            else std::cout << "At-the-Money (ATM)";
        }
        std::cout << std::endl;
        
        std::cout << "Intrinsic Value: $";
        if (flag == 'C' || flag == 'c') {
            std::cout << std::max(0.0, S - K);
        } else {
            std::cout << std::max(0.0, K - S);
        }
        std::cout << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}