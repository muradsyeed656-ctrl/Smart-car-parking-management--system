# Smart Car Parking Management System

### 2nd Semester OOP Project - C++

A console-based Smart Car Parking Management System developed in C++ using Object-Oriented Programming concepts. This system manages vehicle parking, slot availability, ticket generation, fee calculation and payment processing automatically.

## Project Overview
In manual parking systems, time is wasted in searching slots and calculating fee manually. This project solves these problems by providing a smart digital system for parking management.

## Main Features
1. View Slot Availability
2. Park a Vehicle - Register and assign slot
3. Exit a Vehicle - Calculate fee and payment
4. Search Vehicle by License Plate Number
5. Generate Admin Report
6. Entry and Exit Ticket Generation
7. Payment Receipt Generation

## OOP Concepts Used

| Concept | Implementation |
|---|---|
| Encapsulation | Vehicle, ParkingSlot, Ticket, Payment, ParkingLot classes |
| Inheritance | Car, Bike, Truck classes from Vehicle class |
| Polymorphism | calcFee() function for each vehicle type |
| Abstraction | Pure virtual functions in Vehicle class |
| Composition | ParkingLot class owns ParkingSlot objects |
| Association | Ticket and Payment classes linked with Vehicle and Slot |

## Parking Rates

| Vehicle Type | Rate Per Hour |
|---|---|
| Car | PKR 50 / hour |
| Bike | PKR 20 / hour |
| Truck | PKR 100 / hour |

## System Setup
Total 10 slots are created in the system:
- 5 Slots for Car
- 3 Slots for Bike
- 2 Slots for Truck

## How to Run
1. Download this repository
2. Open terminal / command prompt in the project folder
3. Compile the code:
   g++ main.cpp -o parking
4. Run the program:
   parking.exe

## Menu Options
1. View Slot Availability
2. Park a Vehicle
3. Exit a Vehicle
4. Search Vehicle by License Plate
5. Generate Admin Report
6. Exit Program

## Technologies Used
- Language: C++
- Paradigm: Object-Oriented Programming
- Header Used: iostream only

## Future Work
- File handling for saving records permanently
- Online slot booking
- QR code based entry system
- Graphical User Interface (GUI)

## Conclusion
This project demonstrates the practical use of OOP concepts in a real-life problem. It makes parking management faster, easier and more organized.

