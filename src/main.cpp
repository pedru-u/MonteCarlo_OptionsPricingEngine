#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <chrono>
#include <random>
#include <vector>


double payoff_call(const double final_share_price, const double strike_price){
    return std::max(final_share_price - strike_price, 0.0);
}

double mean_payoff_call(const std::vector<double>& final_share_prices, double strike_price)
{
    if(final_share_prices.empty()){
        throw std::invalid_argument("At least one final share price is required.");
    }
    double total_payoff = 0;
    for(double share_price : final_share_prices){
        total_payoff += payoff_call(share_price,strike_price);
    }
    
    return total_payoff/final_share_prices.size();
}

double getT(auto expiry_date){
    const auto today = 
        std::chrono::floor<std::chrono::days>(
            std::chrono::system_clock::now()
        );

    const auto expiryDays = 
        (std::chrono::sys_days{expiry_date}-today).count();
    if(expiryDays< 0){
        throw std::invalid_argument("Date is before current date");
    }
    return expiryDays /365.0;
}

double discount_rate(double annual_rate, double average_payoff, double T){
    return (average_payoff * (exp(-1 * annual_rate * T )));
}

double drawPrice(double S0, double annual_rate, double volatility, double T, std::mt19937& generator){
    std::normal_distribution<double> distribution(0,1);
    double Z = distribution(generator);
    const double ST = S0*exp(((annual_rate-(pow(volatility,2)/2))*T)+(volatility*sqrt(T)*Z));
    return ST;
}

std::chrono::year_month_day getExpiryDate(){
    std::string expiryString;

    std::cout << "Enter expiry date (YYYY-MM-DD): ";

    if(!(std::cin >> expiryString)) {
        throw std::invalid_argument("Could not read the expiry date.");
    }else if(expiryString.size() != 10 || expiryString[4] != '-' || expiryString[7] != '-'){
        throw std::invalid_argument("Incorrect format");
    } else{
        for(std::size_t i = 0; i<expiryString.size(); i++){
            char digit = expiryString[i];
            if(!(i == 4 || i == 7)){
                if(!isdigit(digit)){
                    throw std::invalid_argument("Incorrect format");
                }
            }
        }
    }
    const int expiry_year = std::stoi(expiryString.substr(0, 4));
    const unsigned expiry_month = std::stoi(expiryString.substr(5,2));
    const unsigned expiry_day = std::stoi(expiryString.substr(8,2));

    

    std::chrono::year_month_day expiry_date{
        std::chrono::year{expiry_year},
        std::chrono::month{expiry_month},
        std::chrono::day{expiry_day}
    };
    if(!expiry_date.ok()){
        throw std::invalid_argument("Invalid calendar date.");
    }
    return expiry_date;
}

int getNumberOfSimulations(){
    int nOfSims;
    std::cout << "Enter number of simulations: ";
    if(!(std::cin >> nOfSims)){
        throw std::invalid_argument("Could not read input");
    }else if(nOfSims<=0){
        throw std::invalid_argument("Simulation count must be positive");
    }
    return nOfSims;
}

std::string getSeed(){
    std::string seedStr;
    std::cout << "Enter seed: ";
    std::getline(std::cin >> std::ws, seedStr);
    return seedStr;
}

double getDoubleValue(int inputType){
    //Different input types result in different values being returned
    /*
    Case 0 -> annual_rate
    Case 1 -> strike_price
    Case 2 -> Today's price
    Case 3 -> Volatility
    */
    double DoubleReturn;
    switch(inputType){
        case 0:
            std::cout << "Enter the annual rate: ";
            break;
        case 1:
            std::cout << "Enter the strike price: ";
            break;
        case 2:
            std::cout << "Enter today's share price: ";
            break;
        case 3:
            std::cout << "Enter the annual volatility: ";
    }
    if(!(std::cin >> DoubleReturn)){
        throw std::invalid_argument("Input is incorrect/Cannot be read");
    }
    return DoubleReturn;
}

int main()
{
    std::vector<double> final_share_prices;
    const double annual_rate = getDoubleValue(0);
    const double strike_price = getDoubleValue(1);
    const auto expiry_date = getExpiryDate();
    const double T = getT(expiry_date); 
    const std::string seedString = getSeed();
    const int numberOfSims = getNumberOfSimulations();
    const double priceToday = getDoubleValue(2);
    const double volatility = getDoubleValue(3);
    std::seed_seq seed (seedString.begin(),seedString.end());
    std::mt19937 generator (seed);
    //Simulation runs:
    for(int i = 0; i<numberOfSims;i++){
        final_share_prices.push_back(drawPrice(priceToday,annual_rate,volatility,T,generator));
    }
    const double average_payoff = mean_payoff_call(final_share_prices, strike_price);
    const double discounted_payoff = discount_rate(annual_rate, average_payoff, T);
    std::cout << "Scenarios: " << final_share_prices.size() << '\n';
    std::cout << "Average call payoff per share at expiry: GBP " << average_payoff << '\n';
    std::cout << "Discounted payoff per share at expiry: GBP " << discounted_payoff << '\n';
    return 0;
}
