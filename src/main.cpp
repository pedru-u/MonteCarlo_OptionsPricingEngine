#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <chrono>
#include <random>
#include <string>
#include <sstream>




int getInteger(){
    std::string input;
    int value;
    char extra;
    if(!std::getline(std::cin >> std::ws,input)){
        throw std::invalid_argument("Could not read input");
    }

    std::istringstream stream(input);

    if(!(stream >> value) || (stream >> extra)){
        throw std::invalid_argument("Input must be an integer");
    }
    return value;
}

double discount_rate(double annual_rate, double average_payoff, double T){
    return (average_payoff * (exp(-1 * annual_rate * T )));
}

double drawPrice(double a,double b,double S0, double Z){
    const double ST = S0*exp(a + b*Z);
    return ST;
}


int getNumberOfSimulations(){
    std::cout << "Enter number of simulations: ";
    int nOfSims = getInteger();

    if(nOfSims <= 1){
        throw std::invalid_argument("Number of simulations must be greater than 1");
    }
    return nOfSims;
}

std::string getSeed(){
    std::string seedStr;
    std::cout << "Enter seed: ";
    std::getline(std::cin >> std::ws, seedStr);
    return seedStr;
}

double getT(int days_to_expiry){
    return days_to_expiry/365.0;
}
int getNumberOfDays(){
    std::cout << "Enter number of days until expiry: ";
    int nOfDays = getInteger();

    if(nOfDays < 0){
        throw std::invalid_argument("Number of days cannot be negative");
    }
    return nOfDays;
}

enum class InputType {
    rate,
    strike,
    price,
    vol
};

double getDoubleValue(InputType inputType){
    double DoubleReturn;
    switch(inputType){
        case InputType::rate:
            std::cout << "Enter the annual rate: ";
            break;
        case InputType::strike:
            std::cout << "Enter the strike price: ";
            break;
        case InputType::price:
            std::cout << "Enter today's share price: ";
            break;
        case InputType::vol:
            std::cout << "Enter the annual volatility: ";
    }
    if(!(std::cin >> DoubleReturn)){
        throw std::invalid_argument("Input is invalid/Cannot be read");
    }else if(DoubleReturn < 0 && inputType != InputType::rate){
        throw std::invalid_argument("Parameter cannot be negative");
    }else if (DoubleReturn == 0 && (inputType == InputType::strike || inputType == InputType::price)){
        throw std::invalid_argument("Parameter cannot be 0");
    }
    return DoubleReturn;
}

double getA(double r, double vol, double T){
    return (r- (vol*vol*0.5))*T;
}

double getB(double vol, double T){
    return vol*(sqrt(T));
}

struct RunningStats { 
    int count = 0;
    double mean = 0.0;
    double M2 = 0.0;

    void add (double x) {
        count++;
        double delta = x - mean;
        mean = mean + (delta/count);
        M2 = M2 + delta * (x - mean);
    }

    double variance() const {
        return M2/(count-1);
    }
    double standardDeviation() const {
        return sqrt(variance());
    }
    double standardError() const {
        return standardDeviation()/sqrt(count);
    }
};

int main(){
    try {
    const double annual_rate = getDoubleValue(InputType::rate);
    const double strike_price = getDoubleValue(InputType::strike);
    const int days_to_expiry = getNumberOfDays();
    const double T = getT(days_to_expiry); 
    const std::string seedString = getSeed();
    const int numberOfSims = getNumberOfSimulations();
    const double priceToday = getDoubleValue(InputType::price);
    const double volatility = getDoubleValue(InputType::vol);
    RunningStats stats;
    std::seed_seq seed (seedString.begin(),seedString.end());
    std::mt19937 generator (seed);
    std::normal_distribution<double> distribution(0,1);
    const double a = getA(annual_rate, volatility, T);
    const double b = getB(volatility, T);
    //Simulation runs:
    for(int i = 0; i<numberOfSims;i++){
        double Z = distribution(generator);
        double generatedPayoff = std::max((drawPrice(a,b,priceToday,Z))-strike_price,0.0);
        stats.add(generatedPayoff);
    }

    const double discountFactor = std::exp(-annual_rate * T);

    const double marginOfError = 1.96 * stats.standardError() * discountFactor;
    const double discountedStandardError = discountFactor * stats.standardError();
    const double average_payoff = stats.mean;
    const double discounted_payoff = average_payoff * discountFactor;
    const double discountedStandardDeviation = stats.standardDeviation() * discountFactor;
    std::cout << "Scenarios: " << numberOfSims << '\n';
    std::cout << "Average call payoff per share: GBP " << average_payoff << '\n';
    std::cout << "Estimated call price today per share: GBP " << discounted_payoff << '\n';
    std::cout << "For sample size " << numberOfSims << " a standard deviation of " << discountedStandardDeviation << " was found, leaving a standard error of " << discountedStandardError << " and 95% confidence interval of [" << (discounted_payoff - marginOfError) << ", " << (discounted_payoff + marginOfError)<< "]\n";
    return 0;
    }
    catch(const std::exception& error){
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
