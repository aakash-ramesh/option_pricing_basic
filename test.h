#ifndef TEST_H
#define TEST_H

#include "Option_Price.h"
#include <iostream>
#include <iomanip>
#include <cmath>

class OptionTester {
public:
    static void runTests() {
        std::cout << "\n=== Running Unit Tests ===" << std::endl;
        std::cout << std::fixed << std::setprecision(4);
        
        // Test 1: Basic call option test
        testBasicCall();
        
        // Test 2: Basic put option test
        testBasicPut();
        
        // Test 3: At-the-money option test
        testATMOption();
        
        // Test 4: Deep in-the-money call
        testDeepITMCall();
        
        // Test 5: Deep out-of-the-money put
        testDeepOTMPut();
        
        std::cout << "\n=== Unit Tests Completed ===" << std::endl;
    }

private:
    static void testBasicCall() {
        std::cout << "\nTest 1: Basic Call Option" << std::endl;
        std::cout << "S=100, K=100, r=0.05, T=1.0, σ=0.2" << std::endl;
        
        Option_Price call_option(100.0, 100.0, 0.05, 1.0, 0.2, 'C');
        
        auto bsm_result = call_option.BSM_Pricer();
        auto binomial_result = call_option.Binomial_Pricer();
        
        std::cout << "BSM Price: " << bsm_result.first << ", Delta: " << bsm_result.second << std::endl;
        std::cout << "Binomial Price: " << binomial_result.first << ", Delta: " << binomial_result.second << std::endl;
        
        double price_diff = std::abs(bsm_result.first - binomial_result.first);
        std::cout << "Price Difference: " << price_diff << std::endl;
        
        if (price_diff < 0.5) {
            std::cout << "✓ PASS: Prices are consistent" << std::endl;
        } else {
            std::cout << "✗ FAIL: Prices differ significantly" << std::endl;
        }
    }
    
    static void testBasicPut() {
        std::cout << "\nTest 2: Basic Put Option" << std::endl;
        std::cout << "S=100, K=100, r=0.05, T=1.0, σ=0.2" << std::endl;
        
        Option_Price put_option(100.0, 100.0, 0.05, 1.0, 0.2, 'P');
        
        auto bsm_result = put_option.BSM_Pricer();
        auto binomial_result = put_option.Binomial_Pricer();
        
        std::cout << "BSM Price: " << bsm_result.first << ", Delta: " << bsm_result.second << std::endl;
        std::cout << "Binomial Price: " << binomial_result.first << ", Delta: " << binomial_result.second << std::endl;
        
        double price_diff = std::abs(bsm_result.first - binomial_result.first);
        std::cout << "Price Difference: " << price_diff << std::endl;
        
        if (price_diff < 0.5) {
            std::cout << "✓ PASS: Prices are consistent" << std::endl;
        } else {
            std::cout << "✗ FAIL: Prices differ significantly" << std::endl;
        }
    }
    
    static void testATMOption() {
        std::cout << "\nTest 3: At-The-Money Call Option" << std::endl;
        std::cout << "S=105, K=100, r=0.03, T=0.5, σ=0.25" << std::endl;
        
        Option_Price atm_call(100.0, 105.0, 0.03, 0.5, 0.25, 'C');
        
        auto bsm_result = atm_call.BSM_Pricer();
        auto binomial_result = atm_call.Binomial_Pricer();
        
        std::cout << "BSM Price: " << bsm_result.first << ", Delta: " << bsm_result.second << std::endl;
        std::cout << "Binomial Price: " << binomial_result.first << ", Delta: " << binomial_result.second << std::endl;
        
        double price_diff = std::abs(bsm_result.first - binomial_result.first);
        std::cout << "Price Difference: " << price_diff << std::endl;
        
        if (price_diff < 0.5) {
            std::cout << "✓ PASS: Prices are consistent" << std::endl;
        } else {
            std::cout << "✗ FAIL: Prices differ significantly" << std::endl;
        }
    }
    
    static void testDeepITMCall() {
        std::cout << "\nTest 4: Deep In-The-Money Call" << std::endl;
        std::cout << "S=150, K=100, r=0.05, T=0.25, σ=0.3" << std::endl;
        
        Option_Price itm_call(100.0, 150.0, 0.05, 0.25, 0.3, 'C');
        
        auto bsm_result = itm_call.BSM_Pricer();
        auto binomial_result = itm_call.Binomial_Pricer();
        
        std::cout << "BSM Price: " << bsm_result.first << ", Delta: " << bsm_result.second << std::endl;
        std::cout << "Binomial Price: " << binomial_result.first << ", Delta: " << binomial_result.second << std::endl;
        
        double price_diff = std::abs(bsm_result.first - binomial_result.first);
        std::cout << "Price Difference: " << price_diff << std::endl;
        
        if (price_diff < 1.0) {
            std::cout << "✓ PASS: Prices are consistent" << std::endl;
        } else {
            std::cout << "✗ FAIL: Prices differ significantly" << std::endl;
        }
    }
    
    static void testDeepOTMPut() {
        std::cout << "\nTest 5: Deep Out-Of-The-Money Put" << std::endl;
        std::cout << "S=120, K=100, r=0.05, T=0.5, σ=0.15" << std::endl;
        
        Option_Price otm_put(100.0, 120.0, 0.05, 0.5, 0.15, 'P');
        
        auto bsm_result = otm_put.BSM_Pricer();
        auto binomial_result = otm_put.Binomial_Pricer();
        
        std::cout << "BSM Price: " << bsm_result.first << ", Delta: " << bsm_result.second << std::endl;
        std::cout << "Binomial Price: " << binomial_result.first << ", Delta: " << binomial_result.second << std::endl;
        
        double price_diff = std::abs(bsm_result.first - binomial_result.first);
        std::cout << "Price Difference: " << price_diff << std::endl;
        
        if (price_diff < 0.3) {
            std::cout << "✓ PASS: Prices are consistent" << std::endl;
        } else {
            std::cout << "✗ FAIL: Prices differ significantly" << std::endl;
        }
    }
};

#endif