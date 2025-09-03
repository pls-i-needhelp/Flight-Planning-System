#include <iostream>
#include <vector>
#include "Flight.h"
#include "Planner.h"
#include <fstream>
using namespace std;

// Function to print a route in a readable format
void printRoute(const vector<Flight>& route, const string& title, std::ostream& out) {
    out << "\n" << title << ":\n";
    if (route.empty()) {
        out << "No route found!\n";
        return;
    }
    
    float totalFare = 0;
    for (size_t i = 0; i < route.size(); ++i) {
        const Flight& flight = route[i];
        out << "Flight " << flight.getNumber() 
             << ": City " << flight.getStartCity() 
             << " -> City " << flight.getEndCity()
             << " (Dep: " << flight.getDepartureTime() 
             << ", Arr: " << flight.getArrivalTime() 
             << ", Fare: $" << flight.getFare() << ")\n";
        totalFare += flight.getFare();
    }
    out << "Total fare: $" << totalFare << "\n";
}

int main() {
    vector<Flight> flights;
    int numFlights;
    int startCity, endCity, t1, t2;

    ifstream fin("input.txt");
    if (!fin) {
        cerr << "Failed to open input.txt\n";
        return 1;
    }

    fin >> numFlights;
    for (int i = 0; i < numFlights; ++i) {
        int number, sCity, eCity, dep, arr;
        float fare;
        fin >> number >> sCity >> eCity >> dep >> arr >> fare;
        flights.emplace_back(number, sCity, eCity, dep, arr, fare);
    }
    fin >> startCity >> endCity >> t1 >> t2;
    fin.close();

    Planner planner(flights);

    ofstream fout("output.txt");
    if (!fout) {
        cerr << "Failed to open output.txt\n";
        return 1;
    }
    printRoute(planner.leastFlightsEarliestRoute(startCity, endCity, t1, t2),
              "Fewest Flights + Earliest Arrival", fout);
    printRoute(planner.cheapestRoute(startCity, endCity, t1, t2),
              "Cheapest Route", fout);
    printRoute(planner.leastFlightsCheapestRoute(startCity, endCity, t1, t2),
              "Fewest Flights + Cheapest", fout);
    fout.close();

    return 0;
}