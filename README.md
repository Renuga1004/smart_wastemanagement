# smart_wastemanagement
♻️ Smart Waste Management System

An Intelligent Waste Collection Simulation Using C

📌 Project Overview

The Smart Waste Management System is a menu-driven C application designed to simulate an efficient waste collection and monitoring system.

The application manages multiple waste bins, monitors their filling levels through simulated sensor readings, identifies bins that require collection, and generates an optimized collection sequence based on waste levels and truck capacity.

The main objective is to reduce unnecessary waste collection trips and improve waste management efficiency.

🎯 Objectives

- Monitor waste bin filling levels.
- Identify bins that are nearly full.
- Simulate smart sensor readings.
- Prioritize waste collection based on bin filling percentage.
- Manage garbage collection truck capacity.
- Maintain collection records for individual bins.

✨ Features

1. View Waste Bins

Displays all registered waste bins with:

- Bin ID
- Location
- Bin capacity
- Current filling percentage
- Bin status

2. Simulate Sensor Readings

- Simulates ultrasonic sensor readings.
- Randomly increases waste filling levels.
- Prevents filling levels from exceeding 100%.

3. Smart Waste Collection

- Automatically identifies bins that are at least 80% full.
- Prioritizes bins with higher filling percentages.
- Calculates the waste quantity in litres.
- Manages truck capacity.
- Simulates unloading at the depot when the truck reaches its capacity.

4. Register New Bins

- Add new waste bins.
- Specify the bin location.
- Set the bin capacity.
- Supports a maximum of 50 bins.

5. Collection Report

Displays the total number of waste collections performed at each location.

🛠️ Technologies Used

- Programming Language: C
- Compiler: GCC
- Standard: C99
- Libraries:
  - "stdio.h"
  - "stdlib.h"
  - "time.h"

📚 C Concepts Implemented

This project demonstrates the practical implementation of:

- Structures ("struct")
- Arrays
- Pointers
- Functions
- Conditional statements
- Loops
- Dynamic input handling
- Random number generation
- Sorting using "qsort()"
- String handling
- Preprocessor directives

⚙️ System Configuration

Parameter| Value
Maximum bins| 50
Alert threshold| 80%
Maximum truck capacity| 500 Litres
Initial bins| 4
Language standard| C99

🚀 How to Run the Project

Step 1: Clone the Repository

git clone https://github.com/your-username/smart-waste-management.git

Step 2: Navigate to the Project Folder

cd smart-waste-management

Step 3: Compile the Program

gcc -std=c99 -Wall -Wextra smart_waste.c -o smart_waste

Step 4: Execute the Program

Windows:

smart_waste.exe

Linux / macOS:

./smart_waste

🖥️ Application Menu

====================================
     SMART WASTE MANAGEMENT SYSTEM
====================================

1. View bins
2. Read sensors
3. Collect
4. Add bin
5. Report
0. Exit

Choice:

📍 Default Waste Bin Locations

The application initially registers four waste bins:

Bin ID| Location| Capacity| Initial Fill
1| Market Road| 240 L| 60%
2| City Park| 120 L| 30%
3| Bus Station| 240 L| 85%
4| School Gate| 120 L| 45%

🔮 Future Enhancements

- Integration with real ultrasonic sensors.
- GPS-based waste collection tracking.
- Graphical user interface.
- Database integration for permanent records.
- Automatic collection route optimization.
- Real-time monitoring through IoT technology.

👨‍💻 Project Type

Mini Project – C Programming

📄 License

This project is created for educational purposes and can be modified and enhanced for further development.

---

♻️ Smart Waste Management – Building a Cleaner and Greener Future!
