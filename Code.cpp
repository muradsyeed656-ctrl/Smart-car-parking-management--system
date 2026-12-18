#include <iostream>
using namespace std;

//  Project proposal
//  SMART CAR PARKING SYSTEM
//  Language  : C++ programming
//  Paradigm  : Object-Oriented Programming
//  Proposal  : All sections 2-10 implemented
//  Header    : <iostream> only
// 

// ================================================================
//  MODULE 0 – UTILITY FUNCTIONS  (no extra headers needed)
// ================================================================
void copyStr(char* dst, const char* src) {
    int i = 0;
    while (src[i]) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

bool strEq(const char* a, const char* b) {
    int i = 0;
    while (a[i] && b[i]) { if (a[i] != b[i]) return false; i++; }
    return (a[i] == '\0' && b[i] == '\0');
}

// Read a full line (replaces getline without <string>)
void readLine(char* buf, int maxLen) {
    int i = 0; char c;
    while (i < maxLen - 1) {
        cin.get(c);
        if (c == '\n') break;
        buf[i++] = c;
    }
    buf[i] = '\0';
}

// Print decimal number (replaces <iomanip> fixed/setprecision)
void printMoney(float f) {
    int whole = (int)f;
    int frac  = (int)((f - whole) * 100 + 0.5f);
    if (frac >= 100) { whole++; frac -= 100; }
    cout << whole << ".";
    if (frac < 10) cout << "0";
    cout << frac;
}

void printLine(char ch = '=', int len = 48) {
    for (int i = 0; i < len; i++) cout << ch;
    cout << "\n";
}

// ================================================================
//  MODULE 1 – VEHICLE  (Base + Subclasses)
//  OOP: Encapsulation, Inheritance, Polymorphism, Abstraction
// ================================================================
class Vehicle {
protected:
    char licensePlate[20];
    char vehicleType[10];
    char ownerName[30];
    char contactNo[15];

public:
    Vehicle(const char* plate, const char* type,
            const char* owner,  const char* contact) {
        copyStr(licensePlate, plate);
        copyStr(vehicleType,  type);
        copyStr(ownerName,    owner);
        copyStr(contactNo,    contact);
    }
    virtual ~Vehicle() {}

    // --- Getters (Encapsulation) ---
    const char* getPlate()   const { return licensePlate; }
    const char* getType()    const { return vehicleType;  }
    const char* getOwner()   const { return ownerName;    }
    const char* getContact() const { return contactNo;    }

    void display() const {
        cout << "  License Plate : " << licensePlate << endl
             << "  Vehicle Type  : " << vehicleType  << endl
             << "  Owner Name    : " << ownerName    << endl
             << "  Contact No    : " << contactNo    << endl;
    }

    // Pure virtual – forces every subclass to define its own rate
    // (Abstraction + Polymorphism)
    virtual float calcFee(int hours) const = 0;
    virtual int   getHourlyRate()    const = 0;
};

// --- Car : public Vehicle  (Inheritance) ---
class Car : public Vehicle {
public:
    Car(const char* p, const char* o, const char* c)
        : Vehicle(p, "Car", o, c) {}
    float calcFee(int h) const override { return h * 50.0f; }
    int   getHourlyRate()  const override { return 50; }
};

// --- Bike : public Vehicle  (Inheritance) ---
class Bike : public Vehicle {
public:
    Bike(const char* p, const char* o, const char* c)
        : Vehicle(p, "Bike", o, c) {}
    float calcFee(int h) const override { return h * 20.0f; }
    int   getHourlyRate()  const override { return 20; }
};

// --- Truck : public Vehicle  (Inheritance) ---
class Truck : public Vehicle {
public:
    Truck(const char* p, const char* o, const char* c)
        : Vehicle(p, "Truck", o, c) {}
    float calcFee(int h) const override { return h * 100.0f; }
    int   getHourlyRate()  const override { return 100; }
};

// ================================================================
//  MODULE 2 – PARKING SLOT  (Encapsulation)
// ================================================================
class ParkingSlot {
private:
    int      slotID;
    bool     isOccupied;
    char     slotType[10];
    Vehicle* parkedVehicle;

public:
    ParkingSlot(int id, const char* type)
        : slotID(id), isOccupied(false), parkedVehicle(nullptr) {
        copyStr(slotType, type);
    }

    // Getters
    int         getSlotID()  const { return slotID;        }
    bool        getStatus()  const { return isOccupied;    }
    const char* getType()    const { return slotType;      }
    Vehicle*    getVehicle() const { return parkedVehicle; }

    bool occupy(Vehicle* v) {
        if (isOccupied) return false;
        isOccupied    = true;
        parkedVehicle = v;
        return true;
    }

    void vacate() {
        isOccupied    = false;
        parkedVehicle = nullptr;
    }

    void display() const {
        cout << "  [" << slotID << "] "
             << slotType;
        // padding
        int len = 0; while (slotType[len]) len++;
        for (int i = len; i < 5; i++) cout << " ";
        cout << "  " << (isOccupied ? "OCCUPIED" : "FREE    ");
        if (isOccupied && parkedVehicle)
            cout << "  -> " << parkedVehicle->getPlate()
                 << " (" << parkedVehicle->getOwner() << ")";
        cout << "\n";
    }
};

// ================================================================
//  MODULE 3 – TICKET  (Association with Vehicle & ParkingSlot)
// ================================================================
class Ticket {
private:
    int      ticketID;
    char     entryTime[25];
    char     exitTime[25];
    int      slotID;
    Vehicle* vehicle;
    bool     closed;
    int      hoursParked;
    float    totalFee;

    static int counter;

public:
    Ticket(int sid, Vehicle* v, const char* etime)
        : slotID(sid), vehicle(v), closed(false),
          hoursParked(0), totalFee(0.0f) {
        ticketID = ++counter;
        copyStr(entryTime, etime);
        copyStr(exitTime,  "---");
    }

    int         getTicketID()  const { return ticketID;    }
    int         getSlotID()    const { return slotID;      }
    bool        isClosed()     const { return closed;      }
    Vehicle*    getVehicle()   const { return vehicle;     }
    float       getTotalFee()  const { return totalFee;    }
    const char* getEntryTime() const { return entryTime;   }

    void closeTicket(const char* etime, int hours) {
        copyStr(exitTime, etime);
        closed      = true;
        hoursParked = hours;
        totalFee    = vehicle ? vehicle->calcFee(hours) : 0;
    }

    // generateTicket – prints entry slip
    void generateTicket() const {
        cout << "\n";
        printLine('=');
        cout << "         SMART CAR PARKING SYSTEM"<<endl;
        cout << "              ENTRY TICKET\n";
        printLine('=');
        cout << "  Ticket ID    : " << ticketID  << endl;
        cout << "  Slot Number  : " << slotID    << endl;
        cout << "  Entry Time   : " << entryTime << endl;
        if (vehicle) {
            cout << "  Plate No     : " << vehicle->getPlate()   << endl;
            cout << "  Vehicle Type : " << vehicle->getType()    << endl;
            cout << "  Owner        : " << vehicle->getOwner()   << endl;
            cout << "  Contact      : " << vehicle->getContact() << endl;
            cout << "  Rate         : PKR " << vehicle->getHourlyRate() << "/hr"<<endl;
        }
        printLine('-');
        cout << "  Keep this ticket for exit"<<endl;
        printLine('=');
        cout << endl;
    }

    // printTicket – prints exit slip with fee
    void printTicket() const {
        cout << endl;
        printLine('=');
        cout << "         SMART CAR PARKING SYSTEM"<<endl;
        cout << "              EXIT TICKET"<<endl;
        printLine('=');
        cout << "  Ticket ID    : " << ticketID    << endl;
        cout << "  Slot Number  : " << slotID      << endl;
        cout << "  Entry Time   : " << entryTime   << endl;
        cout << "  Exit Time    : " << exitTime    << endl;
        cout << "  Hours Parked : " << hoursParked << endl;
        if (vehicle) {
            cout << "  Plate No     : " << vehicle->getPlate() << endl;
            cout << "  Vehicle Type : " << vehicle->getType()  << endl;
            cout << "  Owner        : " << vehicle->getOwner() << endl;
            cout << "  Rate         : PKR " << vehicle->getHourlyRate() << "/hr"<<endl;
        }
        printLine('-');
        cout << "  Total Fee    : PKR "; printMoney(totalFee); cout << endl;
        printLine('=');
        cout << endl;
    }
};
int Ticket::counter = 0;

// ================================================================
//  MODULE 4 – PAYMENT  (Association with Ticket)
// ================================================================
class Payment {
private:
    int   paymentID;
    int   ticketID;
    float amount;
    char  method[20];
    char  status[10];

    static int counter;

public:
    Payment(int tid, float amt, const char* m)
        : ticketID(tid), amount(amt) {
        paymentID = ++counter;
        copyStr(method, m);
        copyStr(status, "PENDING");
    }

    bool validate()       const { return amount > 0; }

    bool processPayment() {
        if (!validate()) { copyStr(status, "FAILED"); return false; }
        copyStr(status, "PAID");
        return true;
    }

    void getReceipt() const {
        cout << endl;
        printLine('=');
        cout << "         SMART CAR PARKING SYSTEM"<<endl;
        cout << "            PAYMENT RECEIPT\n";
        printLine('=');
        cout << "  Payment ID   : " << paymentID << endl;
        cout << "  Ticket ID    : " << ticketID  << endl;
        cout << "  Amount Paid  : PKR "; printMoney(amount); cout << endl;
        cout << "  Method       : " << method << endl;
        cout << "  Status       : " << status << endl;
        printLine('-');
        cout << "  Thank you! Drive safely."<<endl;
        printLine('=');
        cout << "\n";
    }

    const char* getStatus() const { return status; }
};
int Payment::counter = 0;

// ================================================================
//  MODULE 5 – PARKING LOT  (Composition with ParkingSlot)
// ================================================================
class ParkingLot {
private:
    int  lotID;
    char lotName[40];
    int  totalSlots;

    static const int MAX_SLOTS   = 20;
    static const int MAX_TICKETS = 100;

    ParkingSlot* slots[MAX_SLOTS];
    Ticket*      allTickets[MAX_TICKETS];
    int          slotCount;
    int          ticketCount;

    // Simple timer simulation: session counter as "time"
    int sessionTime;

    // Build a simple time string  "Session-N  Hour HH"
    void makeTimeStr(char* buf, int extraHours = 0) const {
        // format: "T=<sessionTime+extraHours>"
        char tmp[10];
        int val = sessionTime + extraHours;
        int i = 0;
        if (val == 0) { tmp[0]='0'; tmp[1]='\0'; }
        else {
            char rev[10]; int r=0;
            while(val>0){ rev[r++]='0'+(val%10); val/=10; }
            for(int j=0;j<r;j++) tmp[j]=rev[r-1-j];
            tmp[r]='\0';
        }
        copyStr(buf, "Session T=");
        int len=0; while(buf[len]) len++;
        for(i=0;tmp[i];i++) buf[len+i]=tmp[i];
        buf[len+i]='\0';
    }

public:
    ParkingLot(int id, const char* name)
        : lotID(id), totalSlots(0),
          slotCount(0), ticketCount(0), sessionTime(0) {
        copyStr(lotName, name);
        for (int i = 0; i < MAX_SLOTS;   i++) slots[i]      = nullptr;
        for (int i = 0; i < MAX_TICKETS; i++) allTickets[i] = nullptr;
    }

    ~ParkingLot() {
        for (int i = 0; i < slotCount;   i++) delete slots[i];
        for (int i = 0; i < ticketCount; i++) delete allTickets[i];
    }

    // ---- addSlot / removeSlot ----
    void addSlot(int id, const char* type) {
        if (slotCount >= MAX_SLOTS) {
            cout << "  Slot capacity full."<<endl; return;
        }
        slots[slotCount++] = new ParkingSlot(id, type);
        totalSlots++;
    }

    void removeSlot(int id) {
        for (int i = 0; i < slotCount; i++) {
            if (slots[i]->getSlotID() == id) {
                if (slots[i]->getStatus()) {
                    cout << "  Cannot remove — slot is occupied."<<endl; return;
                }
                delete slots[i];
                for (int j = i; j < slotCount-1; j++) slots[j] = slots[j+1];
                slots[--slotCount] = nullptr;
                totalSlots--;
                cout << "  Slot #" << id << " removed."<<endl;
                return;
            }
        }
        cout << "  Slot #" << id << " not found."<<endl;
    }

    // ---- getAvailability ----
    int getAvailability() const {
        int cnt = 0;
        for (int i = 0; i < slotCount; i++)
            if (!slots[i]->getStatus()) cnt++;
        return cnt;
    }

    // ---- findSlot ----
    ParkingSlot* findSlot(const char* type) {
        for (int i = 0; i < slotCount; i++)
            if (!slots[i]->getStatus() && strEq(slots[i]->getType(), type))
                return slots[i];
        return nullptr;
    }

    // ---- displayAll – Slot Availability Display (Feature 1) ----
    void displayAll() const {
        cout << "\n";
        printLine('=');
        cout << "  LOT   : " << lotName << endl;
        cout << "  TOTAL : " << totalSlots
             << "   AVAILABLE : " << getAvailability()
             << "   OCCUPIED  : " << (totalSlots - getAvailability()) << endl;
        printLine('-');
        cout << "  [ID]  TYPE    STATUS      PLATE (OWNER)"<<endl;
        printLine('-');
        for (int i = 0; i < slotCount; i++) slots[i]->display();
        printLine('=');
        cout << "\n";
    }

    // ---- parkVehicle – Park + generateTicket (Feature 2 & 3) ----
    Ticket* parkVehicle(Vehicle* v) {
        if (ticketCount >= MAX_TICKETS) {
            cout << "  Ticket limit reached."<<endl; return nullptr;
        }
        ParkingSlot* slot = findSlot(v->getType());
        if (!slot) {
            cout << "\n  Sorry! No available " << v->getType()
                 << " slot right now."<<endl<<endl;
            return nullptr;
        }
        slot->occupy(v);
        sessionTime++;
        char tstr[30]; makeTimeStr(tstr);
        Ticket* t = new Ticket(slot->getSlotID(), v, tstr);
        allTickets[ticketCount++] = t;
        cout << "\n  Vehicle successfully parked at Slot #"
             << slot->getSlotID() << endl;
        t->generateTicket();        // Feature 3 – Ticket Generation
        return t;
    }

    // ---- exitVehicle – Fee Calc + Payment (Feature 4 & 5) ----
    void exitVehicle(int ticketID, const char* payMethod) {
        for (int i = 0; i < ticketCount; i++) {
            Ticket* t = allTickets[i];
            if (t && t->getTicketID() == ticketID && !t->isClosed()) {

                int hours;
                cout << "  Hours parked: ";
                cin  >> hours;
                cin.ignore();
                if (hours < 1) hours = 1;

                sessionTime += hours;
                char tstr[30]; makeTimeStr(tstr);

                t->closeTicket(tstr, hours);  // Feature 4 – Fee Calculation
                t->printTicket();

                // Free the slot
                for (int j = 0; j < slotCount; j++)
                    if (slots[j]->getSlotID() == t->getSlotID())
                        slots[j]->vacate();

                // Feature 5 – Payment Processing
                Payment pay(ticketID, t->getTotalFee(), payMethod);
                if (pay.processPayment())
                    pay.getReceipt();
                else
                    cout << "  Payment failed. Please try again."<<endl;
                return;
            }
        }
        cout << "  Ticket #" << ticketID << " not found or already closed."<<endl;
    }

    // ---- searchVehicle – Search by Plate (Feature 6) ----
    void searchVehicle(const char* plate) const {
        cout << endl;
        bool found = false;
        for (int i = 0; i < slotCount; i++) {
            ParkingSlot* s = slots[i];
            if (s->getStatus() && s->getVehicle() &&
                strEq(s->getVehicle()->getPlate(), plate)) {
                printLine('-');
                cout << "  Vehicle found at Slot #" << s->getSlotID() << endl;
                printLine('-');
                s->getVehicle()->display();
                printLine('-');
                found = true;
            }
        }
        if (!found)
            cout << "  No vehicle with plate \"" << plate << "\" is currently parked.\n";
        cout << endl;
    }

    // ---- generateReport – Admin Report (Feature 7) ----
    void generateReport() const {
        int occupied = totalSlots - getAvailability();
        cout << "\n";
        printLine('=');
        cout << "       SMART CAR PARKING SYSTEM\n";
        cout << "         ADMIN OCCUPANCY REPORT\n";
        printLine('=');
        cout << "  Lot Name       : " << lotName    << endl;
        cout << "  Total Slots    : " << totalSlots << endl;
        cout << "  Occupied       : " << occupied   << endl;
        cout << "  Available      : " << getAvailability() << endl;
        printLine('-');

        // Per-type breakdown
        int carTotal=0, carOcc=0;
        int bikeTotal=0, bikeOcc=0;
        int truckTotal=0, truckOcc=0;
        for (int i = 0; i < slotCount; i++) {
            ParkingSlot* s = slots[i];
            if (strEq(s->getType(),"Car"))  { carTotal++;   if(s->getStatus()) carOcc++;   }
            if (strEq(s->getType(),"Bike")) { bikeTotal++;  if(s->getStatus()) bikeOcc++;  }
            if (strEq(s->getType(),"Truck")){ truckTotal++; if(s->getStatus()) truckOcc++; }
        }
        cout << "  Cars  : " << carOcc   << "/" << carTotal   << " occupied"<<endl;
        cout << "  Bikes : " << bikeOcc  << "/" << bikeTotal  << " occupied"<<endl;
        cout << "  Trucks: " << truckOcc << "/" << truckTotal << " occupied"<<endl;
        printLine('-');

        // Ticket history
        cout << "  Total Tickets Issued : " << ticketCount << endl;
        float totalRevenue = 0;
        int   closedCount  = 0;
        for (int i = 0; i < ticketCount; i++) {
            if (allTickets[i]->isClosed()) {
                totalRevenue += allTickets[i]->getTotalFee();
                closedCount++;
            }
        }
        cout << "  Completed Exits      : " << closedCount << endl;
        cout << "  Currently Parked     : " << (ticketCount - closedCount) << endl;
        cout << "  Total Revenue        : PKR "; printMoney(totalRevenue); cout << endl;
        printLine('=');
        cout << endl;
    }
};
// ================================================================
//  MODULE 6 – VEHICLE REGISTRATION  (Feature 2 helper)
// ================================================================
namespace VehicleModule {

    Vehicle* registerVehicle() {
        char plate[20], owner[30], contact[15];
        int  choice;

        cout << "\n";
        printLine('-');
        cout << "       VEHICLE REGISTRATION"<<endl;
        printLine('-');
        cout << "  Select Vehicle Type:"<<endl
             << "    1. Car   (PKR 50 / hr)"<<endl
             << "    2. Bike  (PKR 20 / hr)"<<endl
             << "    3. Truck (PKR 100 / hr)"<<endl
             << "  Choice: ";
        cin >> choice;
        cin.ignore();

        cout << "  License Plate : "; readLine(plate,   20);
        cout << "  Owner Name    : "; readLine(owner,   30);
        cout << "  Contact No    : "; readLine(contact, 15);
        printLine('-');

        if (choice == 1) return new Car  (plate, owner, contact);
        if (choice == 2) return new Bike (plate, owner, contact);
        if (choice == 3) return new Truck(plate, owner, contact);

        cout << "  Invalid — defaulting to Car."<<endl;
        return new Car(plate, owner, contact);
    }
}

// ================================================================
//  MODULE 7 – MAIN MENU & PROGRAM ENTRY POINT
// ================================================================
void showMenu() {
    cout << "\n";
    printLine('=');
    cout << "        SMART CAR PARKING SYSTEM"<<endl;
    cout << "    Object-Oriented Programming (C++)"<<endl;
    printLine('=');
    cout << "  1. View Slot Availability\n";
    cout << "  2. Park a Vehicle (Register + Assign Slot)"<<endl;
    cout << "  3. Exit a Vehicle (Calculate Fee + Pay)"<<endl;
    cout << "  4. Search Vehicle by License Plate"<<endl;
    cout << "  5. Generate Admin Report"<<endl;
    cout << "  6. Exit Program"<<endl;
    printLine('=');
    cout << "  Enter choice: ";
}

int main() {

    // ── Setup Parking Lot (Composition: ParkingLot owns ParkingSlots) ──
    ParkingLot lot(1, "City Center Parking");

    lot.addSlot(1,  "Car");   lot.addSlot(2,  "Car");
    lot.addSlot(3,  "Car");   lot.addSlot(4,  "Car");
    lot.addSlot(5,  "Car");
    lot.addSlot(6,  "Bike");  lot.addSlot(7,  "Bike");
    lot.addSlot(8,  "Bike");
    lot.addSlot(9,  "Truck"); lot.addSlot(10, "Truck");

    // ── Vehicle registry (to manage memory) ──
    static const int MAX_V = 100;
    Vehicle* vehicles[MAX_V];
    int      vCount = 0;

    cout << "\n";
    printLine('*');
    cout << "  Welcome to Smart Car Parking System"<<endl;
    cout << "  10 Slots Ready: 5 Car | 3 Bike | 2 Truck"<<endl;
    printLine('*');

    int choice;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {

        // ── Feature 1: Slot Availability Display ──────────────
        case 1:
            lot.displayAll();
            break;

        // ── Feature 2 + 3: Park Vehicle + Generate Ticket ─────
        case 2: {
            Vehicle* v = VehicleModule::registerVehicle();
            if (vCount < MAX_V) vehicles[vCount++] = v;
            lot.parkVehicle(v);
            break;
        }

        // ── Feature 4 + 5: Fee Calculation + Payment ──────────
        case 3: {
            int  tid;
            char method[20];
            cout << "\n  Enter Ticket ID          : ";
            cin  >> tid; cin.ignore();
            cout << "  Payment Method (Cash/Card): ";
            readLine(method, 20);
            lot.exitVehicle(tid, method);
            break;
        }

        // ── Feature 6: Search Vehicle by Plate ────────────────
        case 4: {
            char plate[20];
            cin.ignore();
            cout << "\n  Enter License Plate: ";
            readLine(plate, 20);
            lot.searchVehicle(plate);
            break;
        }

        // ── Feature 7: Admin Report (Occupancy) ───────────────
        case 5:
            lot.generateReport();
            break;

        case 6:
            cout << "\n";
            printLine('*');
            cout << "  Thank you for using Smart Car Parking System!"<<endl;
            printLine('*');
            cout << endl;
            break;

        default:
            cout << endl<<"  Invalid choice. Please enter 1-6."<<endl;
        }

    } while (choice != 6);

    // ── Cleanup all heap-allocated vehicles ──
    for (int i = 0; i < vCount; i++) delete vehicles[i];

    return 0;
}

