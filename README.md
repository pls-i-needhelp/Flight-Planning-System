# Flight Planner System

This project is a simple C++ application that helps you find flight routes between cities based on different criteria. You can use it to determine the fewest flights, the cheapest trip, or the earliest arrival for a given journey.

## Features
- Find a route with the minimum number of flights between two cities (with earliest arrival as a tiebreaker).
- Find the cheapest route between two cities, regardless of the number of flights.
- Find the route with the fewest flights, and among those, the cheapest option.
- Reads input data from a text file and writes results to an output file.

## How to Use

1. **Prepare your input file**
   - Name your input file `input.txt` and place it in the same directory as the program.
   - The file format should be:
     - First line: Number of flights (N)
     - Next N lines: Each line describes a flight as:
       `flightNumber startCity endCity departureTime arrivalTime fare`
     - Last line: `startCity endCity earliestDeparture latestArrival`

   Example:
   ```
   3
   1 1 2 100 200 150.0
   2 2 3 220 300 100.0
   3 1 3 150 250 200.0
   1 3 0 300
   ```

2. **Build the program**
   - Use a C++ compiler (like g++) to compile the code:
     ```sh
     g++ -std=c++11 -I. Flight.cpp Planner.cpp main.cpp -o FlightPlanner
     ```

3. **Run the program**
   - Execute the program. It will read from `input.txt` and write the results to `output.txt`:
     ```sh
     ./FlightPlanner
     ```
     or on Windows:
     ```sh
     FlightPlanner.exe
     ```

4. **Check your results**
   - Open `output.txt` to see the computed routes and fares for your queries.

## File Overview
- `main.cpp` — Handles input/output and runs the route-finding queries.
- `Flight.h` / `Flight.cpp` — Defines the Flight class and its properties.
- `Planner.h` / `Planner.cpp` — Contains the logic for finding routes based on different criteria.
- `input.txt` — Your input data file (not included in version control by default).
- `output.txt` — The program's output file.

## Notes
- Make sure your input file does not contain any comments or extra text—just the numbers as described above.
- The program expects city numbers and flight numbers to be positive integers.
- Departure and arrival times are integers (e.g., minutes since midnight).

---
