# Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)

**Subject:** Object-Oriented Programming Using C++ (CIC-211)  
**Department:** Computer Science and Engineering  
**Language:** C++17

## 1. Aim
To design and implement a modular C++ application that manages emergency relief inventory, transport vehicles, dispatch priorities, route evaluation and persistent transit records after an earthquake.

## 2. Abstract
ERL-HUB is a console-based disaster relief logistics system. It maintains relief supplies at a distribution depot, allocates cargo to different vehicle types, evaluates routes, prioritizes urgent missions and stores dispatch records in a binary file. The program demonstrates the four units of the OOP Using C++ syllabus through classes, inheritance, polymorphism, operator overloading, templates, STL, exception handling and file handling.

## 3. Objectives
- Maintain stock of ration kits, medical kits and water supplies.
- Allocate supplies according to quantity and emergency priority.
- Represent aerial, ground, amphibious and hybrid rescue vehicles.
- Evaluate routes using runtime polymorphism.
- Prevent invalid cargo loads and handle damaged routes.
- Save and display dispatch history using binary file streams.

## 4. Main Modules
1. **Inventory module:** `ReliefCargo`, `DistributionDepot` and `IncidentCommander` manage depot stock and emergency restocking.
2. **Vehicle module:** `ReliefVehicle` is the abstract base class. `AerialTransport`, `GroundConvoy`, `AmphibiousCraft` and `HybridRescueUnit` provide vehicle-specific route calculations.
3. **Priority module:** `PriorityDispatchQueue<T>` and `UrgencyFunctor` manage urgent dispatch priorities.
4. **Persistence module:** `TransitLogger` stores and reads binary dispatch records in `erl_hub_transit.bin`.

## 5. OOP and Syllabus Concepts Demonstrated

| Unit | Concepts implemented |
|---|---|
| Unit I | `ReliefOps::Inventory` and `ReliefOps::Logistics` namespaces; inline distance and payload functions; overloaded `allocateSupply()`; reference-based object updates; reference-returning `+=` and `-=` operators; friend class `IncidentCommander`. |
| Unit II | Encapsulation and const member functions; static vehicle and tonnage counters; parameterized constructors; dynamic `TransportManifest`; deep copy constructor and destructor; overloaded `+=`, `-=`, `==`, `<<` and `>>`. |
| Unit III | Abstract `ReliefVehicle`; virtual functions; virtual inheritance in aerial and ground branches; `HybridRescueUnit` resolves the diamond; `GPSBeacon` and `EmergencyLifeSupportUnit` demonstrate containership; base-pointer vector enables runtime polymorphism and virtual destructor calls. |
| Unit IV | Custom exceptions; binary `fstream` persistence; `seekp()` rollback attempt on write failure and `seekg()` for reading; `vector`, `unordered_map`, `sort`, `max_element`; template priority queue; custom functor. |

## 6. Algorithm / Working
1. Start the application and create the central relief depot.
2. Insert initial stock and demonstrate restocking and cargo deduction.
3. Apply emergency supply authorization through the Incident Commander.
4. Create a dynamic transport manifest and copy it using a deep copy constructor.
5. Sort relief missions by urgency and insert priorities into the template dispatch queue.
6. Create the vehicle fleet using base-class pointers.
7. Load cargo, calculate route distance and call each vehicle's virtual route evaluator.
8. Catch exceptions for blocked routes or invalid cargo loads.
9. Save successful dispatch records to a binary file and display saved records.
10. Display fleet statistics, delete vehicles through base pointers and terminate.

## 7. How to Compile and Run
Using GCC / MinGW:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic ERL_HUB.cpp -o ERL_HUB
./ERL_HUB
```

On Windows Command Prompt:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic ERL_HUB.cpp -o ERL_HUB.exe
ERL_HUB.exe
```

The program creates `erl_hub_transit.bin` in the current working directory to store dispatch records.

## 8. Sample Output

```text
POST-EARTHQUAKE EMERGENCY RELIEF LOGISTICS HUB
ERL-HUB

Depot: Central Relief Depot
WaterBottles          1000        1000.00 kg
MedicalKits           180         270.00 kg
RationKits             600        1200.00 kg
Incident Commander approved emergency restock of 25 units of Blankets.
HIGH PRIORITY medical allocation approved: 10 units.
Dynamic manifest created; copied manifest first item code: 9001
Mission: Hospital evacuation | Priority: 10
Mission: Search and rescue | Priority: 9
Mission: Food distribution | Priority: 5
Next dispatch priority: 10
Aerial Transport HELI-01 route accepted. Estimated time: 0.80 hours.
HELI-01 dispatched with 500.00 kg cargo.
Ground Convoy TRUCK-07 route accepted. Estimated time: 2.40 hours.
TRUCK-07 dispatched with 650.00 kg cargo.
Dispatch warning: Route blocked: damaged corridor detected.
Hybrid Rescue Unit HYBRID-03 route accepted. Estimated time: 1.60 hours.
HYBRID-03 dispatched with 950.00 kg cargo.

Total log bytes: 240
Operational vehicles: 4
Total dispatched tonnage: 2.100 metric tonnes
Payload utilization example: 34.091%
Fleet released safely. Active vehicles: 0
ERL-HUB execution completed successfully.
```

## 9. Conclusion
The ERL-HUB project demonstrates how object-oriented programming can be used to model a practical emergency logistics workflow. It combines inventory management, vehicle hierarchy, runtime polymorphism, exception safety, STL-based prioritization and binary file persistence in one modular C++17 application.

## 10. Note
This is an academic demonstration. The route distance, travel speeds, vehicle capacities and dispatch data are sample values and are not intended for real disaster-response operations.
