#include "Planner.h"
#include <algorithm> // For sorting and max
#include <limits>    // For numeric_limits
#include <tuple>
#include <unordered_map>
#include <queue>
#include <vector>

using namespace std;

// Helper struct for cheapest route: stores fare, city, and arrival time
struct CheapestNode {
    float fare;
    int city;
    int time; // Arrival time at this city
    bool operator>(const CheapestNode& other) const {
        return fare > other.fare;
    }
};

// Helper struct for fewest flights + earliest arrival
struct LFE_Node {
    int flightCount;
    int arrivalTime;
    int city;
    bool operator>(const LFE_Node& other) const {
        if (flightCount != other.flightCount) {
            return flightCount > other.flightCount;
        }
        return arrivalTime > other.arrivalTime;
    }
};

// Helper struct for fewest flights + cheapest
struct LFC_Node {
    int flightCount;
    float fare;
    int city;
    bool operator>(const LFC_Node& other) const {
        if (flightCount != other.flightCount) {
            return flightCount > other.flightCount;
        }
        return fare > other.fare;
    }
};

Planner::Planner(const vector<Flight>& flights) : flights(flights) {
    buildAdjacencyList();
}

void Planner::buildAdjacencyList() {
    int maxCity = 0;
    // Find the highest city number and build a map from flight number to index
    for (size_t i = 0; i < flights.size(); ++i) {
        maxCity = max(maxCity, flights[i].getStartCity());
        maxCity = max(maxCity, flights[i].getEndCity());
        flightNoToIndex[flights[i].getNumber()] = i; 
    }
    // Prepare adjacency list for each city
    adjacencyList.resize(maxCity + 1);
    for (const auto& flight : flights) {
        adjacencyList[flight.getStartCity()].push_back(flight);
    }
    // Sort outgoing flights by departure time for each city
    for (auto& cityFlights : adjacencyList) {
        sort(cityFlights.begin(), cityFlights.end(), [](const Flight& a, const Flight& b) {
            return a.getDepartureTime() < b.getDepartureTime();
        });
    }
}

// Reconstructs the path from startCity to endCity using the parent vector
vector<Flight> Planner::reconstructPath(int startCity, int endCity, 
                                        const vector<pair<int, int>>& cameFromFlightIndex) const {
    vector<Flight> path;
    int current = endCity;
    // If endCity was never reached, return empty path
    if (cameFromFlightIndex[endCity].first == -1 && current != startCity) { 
        return {}; 
    }
    // Trace back from endCity to startCity
    while (current != startCity) {
        int flightIdx = cameFromFlightIndex[current].second;
        if (flightIdx == -1) { 
            return {}; 
        }
        path.push_back(flights[flightIdx]);
        current = cameFromFlightIndex[current].first;
        if (current == -1 && path.back().getStartCity() != startCity) {
             return {}; 
        }
    }
    reverse(path.begin(), path.end());
    return path;
}


vector<Flight> Planner::leastFlightsEarliestRoute(int startCity, int endCity, int t1, int t2) const {
    if (startCity == endCity) return {};

    // Determine max city ID to correctly size vectors
    int maxCityVal = 0;
    for(const auto& f : flights) {
        maxCityVal = max(maxCityVal, f.getStartCity());
        maxCityVal = max(maxCityVal, f.getEndCity());
    }

    // dist[city] = {min_flights, min_arrival_time_for_that_flight_count}
    vector<pair<int, int>> dist(maxCityVal + 1, {numeric_limits<int>::max(), numeric_limits<int>::max()});
    // cameFromFlightIndex[city] = {previous_city, index_of_flight_from_previous_to_current_city}
    vector<pair<int, int>> cameFromFlightIndex(maxCityVal + 1, {-1, -1}); 

    // Priority queue to implement a variation of Dijkstra/BFS for multiple criteria
    // States: {flightCount, arrivalTime, city}
    priority_queue<LFE_Node, vector<LFE_Node>, greater<LFE_Node>> pq;

    // Initial state: Start at startCity, 0 flights, effective arrival time t1 (for subsequent departures)
    dist[startCity] = {0, t1}; 
    pq.push({0, t1, startCity});

    while (!pq.empty()) {
        LFE_Node current_node = pq.top();
        pq.pop();

        int currentCity = current_node.city;
        int currentFlightCount = current_node.flightCount;
        int currentTime = current_node.arrivalTime; // This is the arrival time at currentCity or t1

        // If we found a better path to currentCity previously, skip this older one
        // This is crucial for efficiency and correctness with priority queue
        if (currentFlightCount > dist[currentCity].first || 
            (currentFlightCount == dist[currentCity].first && currentTime > dist[currentCity].second)) {
            continue;
        }

        // Optimization: If we already found the target with fewer flights than current path
        // or same flights but earlier, we can potentially prune.
        // For BFS-like, this is often checked when expanding.
        // If current path already has more flights than the best found for endCity, skip.
        // This is safe because PQ ensures we process shortest flight counts first.
        if (currentFlightCount > dist[endCity].first && dist[endCity].first != numeric_limits<int>::max()) {
            continue;
        }

        for (const auto& flight : adjacencyList[currentCity]) {
            // Check departure time vs. current city's arrival time + layover
            // Also check if flight arrival is within t2
            // For the first flight from startCity, departure must be >= t1
            int requiredDepartureTime = (currentCity == startCity) ? t1 : currentTime + 20;

            if (flight.getDepartureTime() >= requiredDepartureTime && 
                flight.getArrivalTime() <= t2) {

                int nextCity = flight.getEndCity();
                int newFlightCount = currentFlightCount + 1;
                int newArrivalTime = flight.getArrivalTime();

                bool updated = false;

                if (newFlightCount < dist[nextCity].first) {
                    // Found a path with fewer flights
                    updated = true;
                } else if (newFlightCount == dist[nextCity].first) {
                    // Found a path with same flights, check arrival time for tie-breaking
                    if (newArrivalTime < dist[nextCity].second) {
                        updated = true;
                    }
                }
                
                if (updated) {
                    dist[nextCity] = {newFlightCount, newArrivalTime};
                    // Store the index of the flight in the global 'flights' vector
                    // Use getNumber() to get the flight's unique ID for lookup
                    cameFromFlightIndex[nextCity] = {currentCity, flightNoToIndex.at(flight.getNumber())};
                    pq.push({newFlightCount, newArrivalTime, nextCity});
                }
            }
        }
    }

    // After BFS, check if endCity was reachable and valid
    if (dist[endCity].first != numeric_limits<int>::max() && dist[endCity].second <= t2) {
        return reconstructPath(startCity, endCity, cameFromFlightIndex);
    }
    
    return {}; // No route found
}


vector<Flight> Planner::cheapestRoute(int startCity, int endCity, int t1, int t2) const {
    if (startCity == endCity) return {};

    // Determine max city ID to correctly size vectors
    int maxCityVal = 0;
    for(const auto& f : flights) {
        maxCityVal = max(maxCityVal, f.getStartCity());
        maxCityVal = max(maxCityVal, f.getEndCity());
    }

    // dist[city] = {min_fare, min_arrival_time_for_that_fare}
    // Initialize with very large fare and arrival time
    vector<pair<float, int>> dist(maxCityVal + 1, {numeric_limits<float>::max(), numeric_limits<int>::max()});
    // cameFromFlightIndex[city] = {previous_city, index_of_flight_from_previous_to_current_city}
    vector<pair<int, int>> cameFromFlightIndex(maxCityVal + 1, {-1, -1}); 

    // Priority queue for Dijkstra's
    // States: {fare, city, time_at_city}
    priority_queue<CheapestNode, vector<CheapestNode>, greater<CheapestNode>> pq;
    
    // Initial state: startCity, 0 fare, effective arrival time t1 (for subsequent departures)
    dist[startCity] = {0.0f, t1};
    pq.push({0.0f, startCity, t1});
    
    while (!pq.empty()) {
        CheapestNode current_node = pq.top();
        pq.pop();
        
        float totalFare = current_node.fare;
        int currentCity = current_node.city;
        int currentTime = current_node.time; // This is the arrival time at currentCity (or t1 for startCity)
        
        // If we found a cheaper path to currentCity previously, skip this one
        // Also, if same fare but arrived later, it's not optimal for connections
        if (totalFare > dist[currentCity].first || 
            (totalFare == dist[currentCity].first && currentTime > dist[currentCity].second)) { 
            continue;
        }

        // Optimization: if current totalFare already exceeds the best known fare to endCity AND that path is valid
        // This is safe because Dijkstra explores in increasing order of cost.
        if (currentCity != endCity && totalFare > dist[endCity].first && dist[endCity].first != numeric_limits<float>::max()) {
            continue;
        }
        
        for (const auto& flight : adjacencyList[currentCity]) {
            // Check departure time vs. current city's arrival time + layover
            // Also check if flight arrival is within t2
            // For the first flight from startCity, departure must be >= t1
            int requiredDepartureTime = (currentCity == startCity) ? t1 : currentTime + 20;

            if (flight.getDepartureTime() >= requiredDepartureTime && 
                flight.getArrivalTime() <= t2) { // Arrival of *this* flight must be <= t2

                int nextCity = flight.getEndCity();
                float newFare = totalFare + flight.getFare();
                int newArrivalTime = flight.getArrivalTime();

                // If new path is cheaper
                // OR (if new path has same fare AND arrives earlier -> better for future connections)
                if (newFare < dist[nextCity].first || 
                    (newFare == dist[nextCity].first && newArrivalTime < dist[nextCity].second)) {
                    
                    dist[nextCity] = {newFare, newArrivalTime};
                    cameFromFlightIndex[nextCity] = {currentCity, flightNoToIndex.at(flight.getNumber())};
                    pq.push({newFare, nextCity, newArrivalTime});
                }
            }
        }
    }
    
    // After Dijkstra, check if endCity was reachable and valid
    if (dist[endCity].first != numeric_limits<float>::max() && dist[endCity].second <= t2) {
        return reconstructPath(startCity, endCity, cameFromFlightIndex);
    }
    
    return {}; // No route found
}


vector<Flight> Planner::leastFlightsCheapestRoute(int startCity, int endCity, int t1, int t2) const {
    if (startCity == endCity) return {};
    
    // Determine max city ID to correctly size vectors
    int maxCityVal = 0;
    for(const auto& f : flights) {
        maxCityVal = max(maxCityVal, f.getStartCity());
        maxCityVal = max(maxCityVal, f.getEndCity());
    }

    // dist[city] = {min_flights, min_fare_for_min_flights_to_that_city, min_arrival_time_for_those_flights_and_fare}
    // arrival_time is crucial for subsequent connections, but not a primary optimization criterion here.
    vector<tuple<int, float, int>> dist(maxCityVal + 1, 
                                        {numeric_limits<int>::max(), numeric_limits<float>::max(), numeric_limits<int>::max()});
    // cameFromFlightIndex[city] = {previous_city, index_of_flight_from_previous_to_current_city}
    vector<pair<int, int>> cameFromFlightIndex(maxCityVal + 1, {-1, -1}); 

    // Priority queue for multi-criteria shortest path
    // States: {flightCount, fare, city} (arrivalTime not for sorting, but needed for next step)
    priority_queue<LFC_Node, vector<LFC_Node>, greater<LFC_Node>> pq;
    
    // Initial state: Start at startCity, 0 flights, 0 fare, effective arrival time t1
    dist[startCity] = {0, 0.0f, t1}; // Store initial "arrival" time as t1 for first flight consideration
    pq.push({0, 0.0f, startCity}); // PQ state doesn't need actual arrival time of *this* city

    while (!pq.empty()) {
        LFC_Node current_node = pq.top();
        pq.pop();
        
        int currentCity = current_node.city;
        int currentFlightCount = current_node.flightCount;
        float currentTotalFare = current_node.fare;
        // Retrieve the arrival time at currentCity for this best (flightCount, fare) state
        int currentTime = get<2>(dist[currentCity]); 

        // If we found a better path to currentCity previously, skip this one
        // This is essential for priority queue based algorithms
        if (currentFlightCount > get<0>(dist[currentCity]) ||
            (currentFlightCount == get<0>(dist[currentCity]) && currentTotalFare > get<1>(dist[currentCity]))) {
            continue;
        }

        // Optimization: If current path's flight count already exceeds the best known for endCity
        // or is equal but more expensive, it won't lead to a better overall solution.
        if (currentFlightCount > get<0>(dist[endCity]) && get<0>(dist[endCity]) != numeric_limits<int>::max()) {
             continue;
        }
        if (currentFlightCount == get<0>(dist[endCity]) && currentTotalFare > get<1>(dist[endCity]) && get<0>(dist[endCity]) != numeric_limits<int>::max()) {
            continue;
        }
        
        for (const auto& flight : adjacencyList[currentCity]) {
            // Check departure time vs. current city's arrival time + layover
            // Also check if flight arrival is within t2
            // For the first flight from startCity, departure must be >= t1
            int requiredDepartureTime = (currentCity == startCity) ? t1 : currentTime + 20;

            if (flight.getDepartureTime() >= requiredDepartureTime && 
                flight.getArrivalTime() <= t2) {

                int nextCity = flight.getEndCity();
                int newFlightCount = currentFlightCount + 1;
                float newFare = currentTotalFare + flight.getFare();
                int newArrivalTime = flight.getArrivalTime(); // Arrival time at nextCity

                bool updated = false;
                if (newFlightCount < get<0>(dist[nextCity])) {
                    // Fewer flights found
                    updated = true;
                } else if (newFlightCount == get<0>(dist[nextCity])) {
                    // Same number of flights, check fare for tie-breaking
                    if (newFare < get<1>(dist[nextCity])) {
                        updated = true;
                    } else if (newFare == get<1>(dist[nextCity]) && newArrivalTime < get<2>(dist[nextCity])) {
                        // Same flights, same fare, but earlier arrival (better for subsequent connections)
                        updated = true;
                    }
                }
                
                if (updated) {
                    get<0>(dist[nextCity]) = newFlightCount;
                    get<1>(dist[nextCity]) = newFare;
                    get<2>(dist[nextCity]) = newArrivalTime; // Store the new arrival time
                    cameFromFlightIndex[nextCity] = {currentCity, flightNoToIndex.at(flight.getNumber())};
                    pq.push({newFlightCount, newFare, nextCity});
                }
            }
        }
    }
    
    // After the search, if endCity was reachable with a valid path
    if (get<0>(dist[endCity]) != numeric_limits<int>::max() && get<2>(dist[endCity]) <= t2) {
        return reconstructPath(startCity, endCity, cameFromFlightIndex);
    }
    
    return {}; // No route found
}