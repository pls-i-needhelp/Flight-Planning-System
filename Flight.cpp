#include "Flight.h"

Flight::Flight(int number, int startCity, int endCity, 
               int departureTime, int arrivalTime, float fare)
    : number(number), startCity(startCity), endCity(endCity),
      departureTime(departureTime), arrivalTime(arrivalTime), fare(fare) {}

int Flight::getNumber() const { return number; }
int Flight::getStartCity() const { return startCity; }
int Flight::getEndCity() const { return endCity; }
int Flight::getDepartureTime() const { return departureTime; }
int Flight::getArrivalTime() const { return arrivalTime; }
float Flight::getFare() const { return fare; }