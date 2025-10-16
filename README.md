# Option Pricing

This project implements and compares two methods for pricing financial options:  
1. The **Closed-form Black–Scholes formula**  
2. The **Binomial Tree method**

## Project Structure

- **main.cpp**  
  Entry point of the program. Handles user inputs (if any), calls the pricing methods, and prints the results.

- **Option_Price.cpp / Option_Price.h**  
  Contains the implementation of the **Binomial Tree Pricer** and other option pricing functions.  
  Defines the logic to build the tree, compute payoffs at maturity, and roll back to the initial option price.

- **Option.cpp / Option.h**  
  Defines the `Option` class structure (e.g., spot price, strike, maturity, volatility, risk-free rate, and option type).  
  Also may include basic utility functions related to an option contract.

- **Pricing_Method.h**  
  Declares pricing method interfaces. This allows different methods (e.g., Black–Scholes vs. Binomial) to be interchangeable.

- **test.h**  
  Provides testing utilities or simple test cases to validate correctness of the pricing methods.

- **main**  
  Compiled executable (created after building `main.cpp`).

## How to Compile and Run

```bash
g++ -Wall -pedantic -std=c++11 Option.cpp main.cpp Option_Price.cpp -o main
./main
