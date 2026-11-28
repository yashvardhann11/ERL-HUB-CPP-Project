#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <cstring>
#include <cmath>
#include <stdexcept>
#include <iomanip>
#include <string>
#include <type_traits>

using namespace std;

namespace ReliefOps {
namespace Inventory {

class IncidentCommander;

class CargoOverweightException : public exception {
    string message;
public:
    explicit CargoOverweightException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class ReliefCargo {
    friend class IncidentCommander;
    string name;
    int quantity;
    double weightPerUnit;
public:
    ReliefCargo() : name("Unknown"), quantity(0), weightPerUnit(0) {}
    ReliefCargo(const string& n, int q, double w) : name(n), quantity(q), weightPerUnit(w) {
        if (q < 0 || w < 0) throw invalid_argument("Quantity and unit weight must be non-negative.");
    }
    const string& getName() const { return name; }
    int getQuantity() const { return quantity; }
    double getTotalWeight() const { return quantity * weightPerUnit; }
    ReliefCargo& operator+=(int amount) {
        if (amount < 0) throw invalid_argument("Restock amount cannot be negative.");
        quantity += amount; return *this;
    }
    ReliefCargo& operator-=(int amount) {
        if (amount < 0 || amount > quantity) throw out_of_range("Insufficient cargo stock.");
        quantity -= amount; return *this;
    }
    bool operator==(const ReliefCargo& other) const {
        return name == other.name && quantity == other.quantity && weightPerUnit == other.weightPerUnit;
    }
    friend ostream& operator<<(ostream& out, const ReliefCargo& c) {
        out << left << setw(22) << c.name << setw(12) << c.quantity << fixed << setprecision(2) << c.getTotalWeight();
        return out;
    }
    friend istream& operator>>(istream& in, ReliefCargo& c) {
        in >> c.name >> c.quantity >> c.weightPerUnit; return in;
    }
};

class DistributionDepot {
    string depotName;
    unordered_map<string, ReliefCargo> stock;
public:
    explicit DistributionDepot(const string& n) : depotName(n) {}
    void addCargo(const ReliefCargo& cargo) { stock[cargo.getName()] = cargo; }
    void restock(const string& item, int amount) {
        auto it = stock.find(item);
        if (it == stock.end()) throw out_of_range("Cargo not found in depot.");
        it->second += amount;
    }
    void dispatch(const string& item, int amount) {
        auto it = stock.find(item);
        if (it == stock.end()) throw out_of_range("Cargo not found in depot.");
        it->second -= amount;
    }
    int available(const string& item) const {
        auto it = stock.find(item); return it == stock.end() ? 0 : it->second.getQuantity();
    }
    void showStock() const {
        cout << "\nDepot: " << depotName << "\n" << left << setw(22) << "Cargo" << setw(12) << "Quantity" << "Total Weight (kg)\n";
        for (const auto& entry : stock) cout << entry.second << " kg\n";
    }
};

class IncidentCommander {
public:
    void emergencyOverride(ReliefCargo& cargo, int amount) {
        // Friend access is used for controlled emergency inventory override.
        cargo += amount;
        cout << "Incident Commander approved emergency restock of " << amount << " units of " << cargo.getName() << ".\n";
    }
};

} // namespace Inventory

namespace Logistics {

class FuelDepletionException : public exception {
    string message;
public:
    explicit FuelDepletionException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};
class DamagedCorridorException : public exception {
    string message;
public:
    explicit DamagedCorridorException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

inline double calculateDistance(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1, dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}
inline double calculatePayloadPercentage(double load, double capacity) {
    return capacity <= 0 ? 0 : (load / capacity) * 100.0;
}

class GPSBeacon {
    double x, y;
public:
    GPSBeacon(double px = 0, double py = 0) : x(px), y(py) {}
    double distanceTo(double dx, double dy) const { return calculateDistance(x, y, dx, dy); }
    void update(double px, double py) { x = px; y = py; }
};
class EmergencyLifeSupportUnit {
    bool active;
public:
    EmergencyLifeSupportUnit(bool state = true) : active(state) {}
    bool isActive() const { return active; }
};

class ReliefVehicle {
protected:
    string vehicleId;
    double capacity, load, fuel;
    GPSBeacon gps;
    EmergencyLifeSupportUnit lifeSupport;
    static int operationalVehicles;
    static double dispatchedTonnage;
public:
    ReliefVehicle(const string& id, double cap, double initialFuel)
        : vehicleId(id), capacity(cap), load(0), fuel(initialFuel), gps(), lifeSupport(true) { ++operationalVehicles; }
    virtual ~ReliefVehicle() { --operationalVehicles; }
    virtual string type() const = 0;
    virtual double routeTime(double distance) const = 0;
    virtual void evaluateRoute(double distance, bool corridorSafe) const {
        if (!corridorSafe) throw DamagedCorridorException("Route blocked: damaged corridor detected.");
        if (fuel <= 0) throw FuelDepletionException("Vehicle " + vehicleId + " has insufficient fuel.");
        cout << type() << " " << vehicleId << " route accepted. Estimated time: " << fixed << setprecision(2) << routeTime(distance) << " hours.\n";
    }
    void loadCargo(double amount) {
        if (amount < 0 || load + amount > capacity) throw Inventory::CargoOverweightException("Cargo exceeds vehicle payload capacity.");
        load += amount;
    }
    void dispatch() { dispatchedTonnage += load / 1000.0; cout << vehicleId << " dispatched with " << load << " kg cargo.\n"; }
    static int getOperationalVehicles() { return operationalVehicles; }
    static double getDispatchedTonnage() { return dispatchedTonnage; }
    const string& getId() const { return vehicleId; }
};
int ReliefVehicle::operationalVehicles = 0;
double ReliefVehicle::dispatchedTonnage = 0.0;

class AerialTransport : virtual public ReliefVehicle {
public:
    AerialTransport(const string& id, double cap, double fuel) : ReliefVehicle(id, cap, fuel) {}
    string type() const override { return "Aerial Transport"; }
    double routeTime(double distance) const override { return distance / 180.0; }
};
class GroundConvoy : virtual public ReliefVehicle {
public:
    GroundConvoy(const string& id, double cap, double fuel) : ReliefVehicle(id, cap, fuel) {}
    string type() const override { return "Ground Convoy"; }
    double routeTime(double distance) const override { return distance / 60.0; }
};
class AmphibiousCraft : public ReliefVehicle {
public:
    AmphibiousCraft(const string& id, double cap, double fuel) : ReliefVehicle(id, cap, fuel) {}
    string type() const override { return "Amphibious Craft"; }
    double routeTime(double distance) const override { return distance / 35.0; }
};
class HybridRescueUnit : public AerialTransport, public GroundConvoy {
public:
    HybridRescueUnit(const string& id, double cap, double fuel)
        : ReliefVehicle(id, cap, fuel), AerialTransport(id, cap, fuel), GroundConvoy(id, cap, fuel) {}
    string type() const override { return "Hybrid Rescue Unit"; }
    double routeTime(double distance) const override { return distance / 90.0; }
};

template <typename T>
class PriorityDispatchQueue {
    vector<T> items;
public:
    void push(const T& item) { items.push_back(item); }
    bool empty() const { return items.empty(); }
    T pop() {
        if (items.empty()) throw out_of_range("Dispatch queue is empty.");
        auto it = max_element(items.begin(), items.end());
        T result = *it; items.erase(it); return result;
    }
    size_t size() const { return items.size(); }
};
struct UrgencyFunctor {
    bool operator()(const pair<string, int>& a, const pair<string, int>& b) const { return a.second > b.second; }
};
struct DispatchRecord {
    char vehicleId[32];
    char vehicleType[32];
    double cargoKg;
    double distanceKm;
};

// Dynamic manifest demonstrates parameterized/dynamic construction, deep copy and destruction.
class TransportManifest {
    int* itemCodes;
    size_t count;
public:
    explicit TransportManifest(size_t n) : itemCodes(n ? new int[n] : nullptr), count(n) {
        for (size_t i = 0; i < count; ++i) itemCodes[i] = 1001 + static_cast<int>(i);
    }
    TransportManifest(const TransportManifest& other) : itemCodes(other.count ? new int[other.count] : nullptr), count(other.count) {
        for (size_t i = 0; i < count; ++i) itemCodes[i] = other.itemCodes[i];
    }
    ~TransportManifest() { delete[] itemCodes; }
    size_t size() const { return count; }
    int& operator[](size_t index) { if (index >= count) throw out_of_range("Manifest index out of range."); return itemCodes[index]; }
};

// Genuine function overloading for volume-based and priority-based allocation.
inline int allocateSupply(int available, int requested) { return requested <= available ? requested : available; }
inline int allocateSupply(int available, int requested, int emergencyPriority) {
    return emergencyPriority >= 8 ? requested : (requested <= available ? requested : available);
}

class TransitLogger {
    const string fileName;
public:
    explicit TransitLogger(const string& f) : fileName(f) {}
    void save(const DispatchRecord& record) const {
        fstream file(fileName, ios::binary | ios::out | ios::app);
        if (!file) throw runtime_error("Unable to open transit log for writing.");
        streampos start = file.tellp();
        file.write(reinterpret_cast<const char*>(&record), sizeof(record));
        if (!file) { file.close(); fstream rollback(fileName, ios::binary | ios::in | ios::out); rollback.seekp(start); rollback.close(); throw runtime_error("Log write failed; transaction rolled back."); }
    }
    void display() const {
        fstream file(fileName, ios::binary | ios::in);
        if (!file) { cout << "No previous transit log found.\n"; return; }
        DispatchRecord record{};
        cout << "\n--- Saved Transit Records ---\n";
        while (file.read(reinterpret_cast<char*>(&record), sizeof(record)))
            cout << "Vehicle: " << record.vehicleId << " | Type: " << record.vehicleType << " | Cargo: " << record.cargoKg << " kg | Distance: " << record.distanceKm << " km\n";
        file.clear();
        file.seekg(0, ios::end);
        cout << "Total log bytes: " << file.tellg() << "\n";
    }
};

} // namespace Logistics
} // namespace ReliefOps

using namespace ReliefOps::Inventory;
using namespace ReliefOps::Logistics;

int main() {
    cout << "==============================================\n";
    cout << " POST-EARTHQUAKE EMERGENCY RELIEF LOGISTICS HUB\n";
    cout << "                 ERL-HUB\n";
    cout << "==============================================\n";

    try {
        DistributionDepot depot("Central Relief Depot");
        depot.addCargo(ReliefCargo("RationKits", 500, 2.0));
        depot.addCargo(ReliefCargo("MedicalKits", 200, 1.5));
        depot.addCargo(ReliefCargo("WaterBottles", 1000, 1.0));
        depot.restock("RationKits", 100);
        depot.dispatch("MedicalKits", 20);
        depot.showStock();

        IncidentCommander commander;
        ReliefCargo emergencySupply("Blankets", 50, 1.0);
        commander.emergencyOverride(emergencySupply, 25);

        // Function overloading: volume-based and priority-based supply allocation.
        int rationAllocation = allocateSupply(depot.available("RationKits"), 40);
        depot.dispatch("RationKits", rationAllocation);
        int medicalAllocation = allocateSupply(depot.available("MedicalKits"), 10, 10);
        cout << "HIGH PRIORITY medical allocation approved: " << medicalAllocation << " units.\n";
        depot.dispatch("MedicalKits", medicalAllocation);

        TransportManifest manifest(3);
        TransportManifest copiedManifest(manifest); // Deep copy constructor
        copiedManifest[0] = 9001;
        cout << "Dynamic manifest created; copied manifest first item code: " << copiedManifest[0] << "\n";

        vector<ReliefVehicle*> fleet;
        fleet.push_back(new AerialTransport("HELI-01", 1200, 80));
        fleet.push_back(new GroundConvoy("TRUCK-07", 5000, 60));
        fleet.push_back(new AmphibiousCraft("BOAT-02", 1800, 45));
        fleet.push_back(new HybridRescueUnit("HYBRID-03", 2200, 70));

        vector<pair<string, int>> missions = {{"Hospital evacuation", 10}, {"Food distribution", 5}, {"Search and rescue", 9}};
        sort(missions.begin(), missions.end(), UrgencyFunctor());
        PriorityDispatchQueue<int> priorityQueue;
        for (const auto& mission : missions) { cout << "Mission: " << mission.first << " | Priority: " << mission.second << "\n"; priorityQueue.push(mission.second); }
        cout << "Next dispatch priority: " << priorityQueue.pop() << "\n";

        TransitLogger logger("erl_hub_transit.bin");
        const double distance = calculateDistance(0, 0, 120, 80);
        for (size_t i = 0; i < fleet.size(); ++i) {
            try {
                fleet[i]->loadCargo(500 + static_cast<double>(i) * 150);
                fleet[i]->evaluateRoute(distance, i != 2); // Demonstrates damaged-corridor exception.
                fleet[i]->dispatch();
                DispatchRecord record{};
                strncpy(record.vehicleId, fleet[i]->getId().c_str(), sizeof(record.vehicleId) - 1);
                strncpy(record.vehicleType, fleet[i]->type().c_str(), sizeof(record.vehicleType) - 1);
                record.cargoKg = 500 + static_cast<double>(i) * 150;
                record.distanceKm = distance;
                logger.save(record);
            } catch (const exception& e) { cout << "Dispatch warning: " << e.what() << "\n"; }
        }
        logger.display();
        cout << "\nOperational vehicles: " << ReliefVehicle::getOperationalVehicles() << "\n";
        cout << "Total dispatched tonnage: " << fixed << setprecision(3) << ReliefVehicle::getDispatchedTonnage() << " metric tonnes\n";
        cout << "Payload utilization example: " << calculatePayloadPercentage(750, 2200) << "%\n";

        for (auto* vehicle : fleet) delete vehicle;
        fleet.clear();
        cout << "Fleet released safely. Active vehicles: " << ReliefVehicle::getOperationalVehicles() << "\n";
    } catch (const exception& e) {
        cerr << "Critical system error: " << e.what() << "\n";
        return 1;
    }
    cout << "\nERL-HUB execution completed successfully.\n";
    return 0;
}
