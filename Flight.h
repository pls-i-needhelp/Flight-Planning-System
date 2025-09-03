#ifndef FLIGHT_H
#define FLIGHT_H
// #include<bits/stdc++.h>
#include <iostream>
#include <vector>
#include <vector>  
#include <limits>  


using namespace std;

class Flight {
public:
    Flight(int number, int startCity, int endCity, 
           int departureTime, int arrivalTime, float fare);
    
    // Getters
    int getNumber() const;
    int getStartCity() const;
    int getEndCity() const;
    int getDepartureTime() const;
    int getArrivalTime() const;
    float getFare() const;

    bool operator<(const Flight& other) const {
        // Compare based on flight number for simplicity
        return number < other.number;
    }

private:
    int number;
    int startCity;
    int endCity;
    int departureTime;
    int arrivalTime;
    float fare;
};

#endif // FLIGHT_H