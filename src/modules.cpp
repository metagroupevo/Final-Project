#include "modules.h"
#include "input.h"
#include <iostream>
#include <iomanip>

using namespace std;

const string TRAFFIC[] = {"Low", "Medium", "High"};
const string ROAD_CONDITION[] = {"Good", "Fair", "Poor", "Closed"};
const string FACILITY_STATUS[] = {"Operational", "Maintenance", "Closed"};
const string AVAILABILITY[] = {"Available", "Unavailable"};
const string RESPONSE_STATUS[] = {"Ready", "Responding", "Returning"};
const string UTILITY_STATUS[] = {"Normal", "Warning", "Outage"};
const string PRIORITY[] = {"Low", "Medium", "High", "Critical"};
const string REQUEST_STATUS[] = {"Pending", "In Progress", "Resolved"};

void initializeCity(CityData& city, int capacity) {
    city.roadCount = 0;
    city.facilityCount = 0;
    city.emergencyCount = 0;
    city.utilityCount = 0;
    city.requestCount = 0;
    city.utilityCapacity = capacity;
    city.utilities = new Utility[capacity];
    city.districts[0] = "D1-Central";
    city.districts[1] = "D2-North";
    city.districts[2] = "D3-South";
    city.districts[3] = "D4-East";
    city.districts[4] = "D5-West";
    for (int row = 0; row < DISTRICT_COUNT; row++) {
        for (int column = 0; column < DISTRICT_COUNT; column++) {
            city.matrix[row][column] = 0;
        }
    }
}

int findRoad(const CityData& city, int id) {
    for (int i = 0; i < city.roadCount; i++) {
        if (city.roads[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findFacility(const CityData& city, int id) {
    for (int i = 0; i < city.facilityCount; i++) {
        if (city.facilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findEmergency(const CityData& city, int id) {
    for (int i = 0; i < city.emergencyCount; i++) {
        if (city.emergencies[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findUtility(const CityData& city, int id) {
    for (int i = 0; i < city.utilityCount; i++) {
        if (city.utilities[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findRequest(const CityData& city, int id) {
    for (int i = 0; i < city.requestCount; i++) {
        if (city.requests[i].id == id) {
            return i;
        }
    }
    return -1;
}

int menu(const string& title, bool showMatrixOption) {
    cout << "\n=== " << title << " ===\n";
    cout << "[1] Add\n";
    cout << "[2] Display All\n";
    cout << "[3] Update\n";
    cout << "[4] Delete\n";
    cout << "[5] Search by ID\n";

    int maxChoice = 5;
    if (showMatrixOption) {
        cout << "[6] District Connectivity Matrix\n";
        maxChoice = 6;
    }
    cout << "[0] Back\n";
    cout << "Choice: ";
    return readInt(0, maxChoice);
}

void printRoad(const Road& road) {
    cout << road.id << " | " << road.name << " | " << road.location << " | " << road.traffic << " | "
         << road.condition << '\n';
}

void printFacility(const Facility& facility) {
    cout << facility.id << " | " << facility.name << " | " << facility.type << " | "
         << facility.location << " | " << facility.capacity << " | " << facility.status << '\n';
}

void printEmergency(const Emergency& unit) {
    cout << unit.id << " | " << unit.type << " | " << unit.location << " | "
         << unit.availability << " | " << unit.responseStatus << '\n';
}

void printUtility(const Utility& utility) {
    cout << utility.id << " | " << utility.type << " | " << utility.area << " | "
         << utility.status << " | " << utility.usage << "%\n";
}

void printRequest(const Request& request) {
    cout << request.id << " | " << request.requester << " | " << request.category << " | "
         << request.location << " | " << request.priority << " | " << request.status << '\n';
}

void matrixMenu(CityData& city) {
    while (true) {
        cout << "\nRows and columns are fixed district identifiers. 0=no direct connection; "
                "1=direct connection.\n"
             << "[1] Display Matrix\n[2] Update Connection\n[3] Count Each Row's "
                "Connections\n[0] Back\n";
        cout << "Choice: ";
        int choice = readInt(0, 3);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            cout << setw(14) << "";
            for (int column = 0; column < DISTRICT_COUNT; column++) {
                cout << setw(4) << column;
            }
            cout << '\n';
            for (int row = 0; row < DISTRICT_COUNT; row++) {
                cout << setw(14) << city.districts[row];
                for (int column = 0; column < DISTRICT_COUNT; column++) {
                    cout << setw(4) << city.matrix[row][column];
                }
                cout << '\n';
            }
            cout << "Nested loops visit rows then columns, matching C++ row-major storage.\n";
        } else if (choice == 2) {
            for (int i = 0; i < DISTRICT_COUNT; i++) {
                cout << i << " = " << city.districts[i] << '\n';
            }
            cout << "First district index: ";
            int firstDistrict = readInt(0, DISTRICT_COUNT - 1);
            cout << "Second district index: ";
            int secondDistrict = readInt(0, DISTRICT_COUNT - 1);
            if (firstDistrict == secondDistrict) {
                cout << "A district cannot connect to itself.\n";
                continue;
            }
            cout << "Connection (0 or 1): ";
            int connection = readInt(0, 1);
            city.matrix[firstDistrict][secondDistrict] = connection;
            city.matrix[secondDistrict][firstDistrict] = connection;
            cout << "Both symmetric cells were updated.\n";
        } else {
            for (int row = 0; row < DISTRICT_COUNT; row++) {
                int total = 0;
                for (int column = 0; column < DISTRICT_COUNT; column++) {
                    total += city.matrix[row][column];
                }
                cout << city.districts[row] << ": " << total << " direct connection(s)\n";
            }
            cout << "One row costs O(D); processing all rows costs O(D^2).\n";
        }
    }
}

void roadMenu(CityData& city) {
    while (true) {
        int choice = menu("ROAD & TRANSPORTATION", true);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.roadCount == MAX_RECORDS) {
                cout << "Road array is full.\n";
                continue;
            }
            Road road;
            cout << "Road ID: ";
            road.id = readInt(1, 999999);
            if (findRoad(city, road.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Road name: ";
            road.name = readRequired();
            cout << "Location: ";
            road.location = readRequired();
            cout << "Traffic (Low/Medium/High): ";
            road.traffic = readChoice(TRAFFIC, 3);
            cout << "Condition (Good/Fair/Poor/Closed): ";
            road.condition = readChoice(ROAD_CONDITION, 4);
            cout << "Insertion position (1 to count+1): ";
            int position = readInt(1, city.roadCount + 1);
            int index = position - 1;
            for (int i = city.roadCount; i > index; i--) {
                city.roads[i] = city.roads[i - 1];
            }
            city.roads[index] = road;
            city.roadCount++;
            cout << "Road inserted; later records shifted right.\n";
        } else if (choice == 2) {
            if (city.roadCount == 0) {
                cout << "No roads.\n";
            } else {
                for (int i = 0; i < city.roadCount; i++) {
                    printRoad(city.roads[i]);
                }
            }
        } else if (choice == 3) {
            cout << "ID to update: ";
            int id = readInt(1, 999999);
            int index = findRoad(city, id);
            if (index < 0) {
                cout << "Road not found.\n";
                continue;
            }
            Road* pointer = &city.roads[index];
            cout << "Address (&record): " << pointer
                 << "; dereferenced ID ((*pointer).id): " << (*pointer).id << '\n';
            cout << "New name: ";
            pointer->name = readRequired();
            cout << "New location: ";
            pointer->location = readRequired();
            cout << "Traffic: ";
            pointer->traffic = readChoice(TRAFFIC, 3);
            cout << "Condition: ";
            pointer->condition = readChoice(ROAD_CONDITION, 4);
            cout << "Road updated.\n";
        } else if (choice == 4) {
            cout << "ID to delete: ";
            int id = readInt(1, 999999);
            int index = findRoad(city, id);
            if (index < 0) {
                cout << "Road not found.\n";
                continue;
            }
            for (int i = index; i < city.roadCount - 1; i++) {
                city.roads[i] = city.roads[i + 1];
            }
            city.roadCount--;
            cout << "Road deleted; later records shifted left.\n";
        } else if (choice == 5) {
            cout << "ID to search: ";
            int id = readInt(1, 999999);
            int index = findRoad(city, id);
            if (index < 0) {
                cout << "Road not found.\n";
            } else {
                printRoad(city.roads[index]);
            }
        } else {
            matrixMenu(city);
        }
    }
}

void facilityMenu(CityData& city) {
    while (true) {
        int choice = menu("PUBLIC FACILITIES", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.facilityCount == MAX_RECORDS) {
                cout << "Facility array is full.\n";
                continue;
            }
            Facility facility;
            cout << "Facility ID: ";
            facility.id = readInt(1, 999999);
            if (findFacility(city, facility.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Facility name: ";
            facility.name = readRequired();
            cout << "Type: ";
            facility.type = readRequired();
            cout << "Location: ";
            facility.location = readRequired();
            cout << "Capacity: ";
            facility.capacity = readInt(0, 1000000);
            cout << "Status (Operational/Maintenance/Closed): ";
            facility.status = readChoice(FACILITY_STATUS, 3);
            city.facilities[city.facilityCount] = facility;
            city.facilityCount++;
            cout << "Facility added.\n";
        } else if (choice == 2) {
            if (city.facilityCount == 0) {
                cout << "No facilities.\n";
            } else {
                for (int i = 0; i < city.facilityCount; i++) {
                    printFacility(city.facilities[i]);
                }
            }
        } else {
            if (choice == 3) {
                cout << "ID to update: ";
            } else if (choice == 4) {
                cout << "ID to delete: ";
            } else {
                cout << "ID to search: ";
            }
            int id = readInt(1, 999999);
            int index = findFacility(city, id);
            if (index < 0) {
                cout << "Facility not found.\n";
                continue;
            }
            if (choice == 3) {
                Facility& facility = city.facilities[index];
                cout << "New name: ";
                facility.name = readRequired();
                cout << "New type: ";
                facility.type = readRequired();
                cout << "New location: ";
                facility.location = readRequired();
                cout << "New capacity: ";
                facility.capacity = readInt(0, 1000000);
                cout << "New status: ";
                facility.status = readChoice(FACILITY_STATUS, 3);
                cout << "Facility updated.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.facilityCount - 1; j++) {
                    city.facilities[j] = city.facilities[j + 1];
                }
                city.facilityCount--;
                cout << "Facility deleted.\n";
            } else {
                printFacility(city.facilities[index]);
            }
        }
    }
}

void emergencyMenu(CityData& city) {
    while (true) {
        int choice = menu("EMERGENCY SERVICES", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.emergencyCount == MAX_RECORDS) {
                cout << "Emergency array is full.\n";
                continue;
            }
            Emergency unit;
            cout << "Unit ID: ";
            unit.id = readInt(1, 999999);
            if (findEmergency(city, unit.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Unit type: ";
            unit.type = readRequired();
            cout << "Location: ";
            unit.location = readRequired();
            cout << "Availability (Available/Unavailable): ";
            unit.availability = readChoice(AVAILABILITY, 2);
            cout << "Response (Ready/Responding/Returning): ";
            unit.responseStatus = readChoice(RESPONSE_STATUS, 3);
            city.emergencies[city.emergencyCount] = unit;
            city.emergencyCount++;
            cout << "Unit added.\n";
        } else if (choice == 2) {
            if (city.emergencyCount == 0) {
                cout << "No emergency units.\n";
            } else {
                for (int i = 0; i < city.emergencyCount; i++) {
                    printEmergency(city.emergencies[i]);
                }
            }
        } else {
            if (choice == 3) {
                cout << "ID to update: ";
            } else if (choice == 4) {
                cout << "ID to delete: ";
            } else {
                cout << "ID to search: ";
            }
            int id = readInt(1, 999999);
            int index = findEmergency(city, id);
            if (index < 0) {
                cout << "Unit not found.\n";
                continue;
            }
            if (choice == 3) {
                Emergency& unit = city.emergencies[index];
                cout << "New type: ";
                unit.type = readRequired();
                cout << "New location: ";
                unit.location = readRequired();
                cout << "Availability: ";
                unit.availability = readChoice(AVAILABILITY, 2);
                cout << "Response: ";
                unit.responseStatus = readChoice(RESPONSE_STATUS, 3);
                cout << "Unit updated.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.emergencyCount - 1; j++) {
                    city.emergencies[j] = city.emergencies[j + 1];
                }
                city.emergencyCount--;
                cout << "Unit deleted.\n";
            } else {
                printEmergency(city.emergencies[index]);
            }
        }
    }
}

void utilityMenu(CityData& city) {
    while (true) {
        int choice = menu("UTILITY MONITORING (DYNAMIC ARRAY)", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.utilityCount == city.utilityCapacity) {
                cout << "Dynamic array is full. Its allocated capacity remains fixed until "
                        "explicitly reallocated.\n";
                continue;
            }
            Utility utility;
            cout << "Utility ID: ";
            utility.id = readInt(1, 999999);
            if (findUtility(city, utility.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Utility type: ";
            utility.type = readRequired();
            cout << "Area: ";
            utility.area = readRequired();
            cout << "Status (Normal/Warning/Outage): ";
            utility.status = readChoice(UTILITY_STATUS, 3);
            cout << "Usage (0-100): ";
            utility.usage = readDouble(0, 100);
            *(city.utilities + city.utilityCount) = utility;
            city.utilityCount++;
            cout << "Added using pointer arithmetic: *(utilities + index).\n";
        } else if (choice == 2) {
            if (city.utilityCount == 0) {
                cout << "No utility records.\n";
            } else {
                for (int i = 0; i < city.utilityCount; i++) {
                    Utility* utility = city.utilities + i;
                    cout << "Address " << utility << " -> ";
                    printUtility(*utility);
                }
            }
        } else {
            if (choice == 3) {
                cout << "ID to update: ";
            } else if (choice == 4) {
                cout << "ID to delete: ";
            } else {
                cout << "ID to search: ";
            }
            int id = readInt(1, 999999);
            int index = findUtility(city, id);
            if (index < 0) {
                cout << "Utility not found.\n";
                continue;
            }
            if (choice == 3) {
                Utility* utility = city.utilities + index;
                cout << "New type: ";
                utility->type = readRequired();
                cout << "New area: ";
                utility->area = readRequired();
                cout << "New status: ";
                utility->status = readChoice(UTILITY_STATUS, 3);
                cout << "New usage: ";
                utility->usage = readDouble(0, 100);
                cout << "Utility updated through pointer access.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.utilityCount - 1; j++) {
                    *(city.utilities + j) = *(city.utilities + j + 1);
                }
                city.utilityCount--;
                cout << "Utility deleted.\n";
            } else {
                printUtility(*(city.utilities + index));
            }
        }
    }
}

void requestMenu(CityData& city) {
    while (true) {
        int choice = menu("CITIZEN SERVICE REQUESTS", false);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            if (city.requestCount == MAX_RECORDS) {
                cout << "Request array is full.\n";
                continue;
            }
            Request request;
            cout << "Request ID: ";
            request.id = readInt(1, 999999);
            if (findRequest(city, request.id) >= 0) {
                cout << "Duplicate ID rejected.\n";
                continue;
            }
            cout << "Requester name: ";
            request.requester = readRequired();
            cout << "Category: ";
            request.category = readRequired();
            cout << "Location: ";
            request.location = readRequired();
            cout << "Priority (Low/Medium/High/Critical): ";
            request.priority = readChoice(PRIORITY, 4);
            cout << "Status (Pending/In Progress/Resolved): ";
            request.status = readChoice(REQUEST_STATUS, 3);
            city.requests[city.requestCount] = request;
            city.requestCount++;
            cout << "Request added.\n";
        } else if (choice == 2) {
            if (city.requestCount == 0) {
                cout << "No requests.\n";
            } else {
                for (int i = 0; i < city.requestCount; i++) {
                    printRequest(city.requests[i]);
                }
            }
        } else {
            if (choice == 3) {
                cout << "ID to update: ";
            } else if (choice == 4) {
                cout << "ID to delete: ";
            } else {
                cout << "ID to search: ";
            }
            int id = readInt(1, 999999);
            int index = findRequest(city, id);
            if (index < 0) {
                cout << "Request not found.\n";
                continue;
            }
            if (choice == 3) {
                Request& request = city.requests[index];
                cout << "New requester: ";
                request.requester = readRequired();
                cout << "New category: ";
                request.category = readRequired();
                cout << "New location: ";
                request.location = readRequired();
                cout << "New priority: ";
                request.priority = readChoice(PRIORITY, 4);
                cout << "New status: ";
                request.status = readChoice(REQUEST_STATUS, 3);
                cout << "Request updated.\n";
            } else if (choice == 4) {
                for (int j = index; j < city.requestCount - 1; j++) {
                    city.requests[j] = city.requests[j + 1];
                }
                city.requestCount--;
                cout << "Request deleted.\n";
            } else {
                printRequest(city.requests[index]);
            }
        }
    }
}

void showStatistics(const CityData& city) {
    int highTrafficRoads = 0;
    int availableUnits = 0;
    int pendingRequests = 0;
    int requestsInProgress = 0;
    int resolvedRequests = 0;
    for (int i = 0; i < city.roadCount; i++) {
        if (city.roads[i].traffic == "High") {
            highTrafficRoads++;
        }
    }
    for (int i = 0; i < city.emergencyCount; i++) {
        if (city.emergencies[i].availability == "Available") {
            availableUnits++;
        }
    }
    for (int i = 0; i < city.requestCount; i++) {
        if (city.requests[i].status == "Pending") {
            pendingRequests++;
        } else if (city.requests[i].status == "In Progress") {
            requestsInProgress++;
        } else if (city.requests[i].status == "Resolved") {
            resolvedRequests++;
        }
    }
    cout << "\nTotal roads: " << city.roadCount << "\nHigh-traffic roads: " << highTrafficRoads
         << "\nTotal public facilities: " << city.facilityCount
         << "\nTotal emergency units: " << city.emergencyCount
         << "\nAvailable units: " << availableUnits << "\nTotal utility records: " << city.utilityCount
         << "\nPending requests: " << pendingRequests
         << "\nIn Progress requests: " << requestsInProgress
         << "\nResolved requests: " << resolvedRequests << '\n';
}

void showSystemInformation(const CityData& city) {
    cout
        << "\nStructures store complete city records. Fixed arrays have capacity 100.\n"
        << "Utility Monitoring uses new[] with count/capacity " << city.utilityCount << '/'
        << city.utilityCapacity << ".\n"
        << "Utility base address: " << city.utilities << "\n"
        << "array[i] and *(array+i) access the same element. Pointer arithmetic advances by one "
           "complete Utility object.\n"
        << "new creates one object and uses delete; new[] creates an array and must use delete[].\n"
        << "Using memory after delete[] is invalid. Forgetting delete[] causes a memory leak.\n"
        << "Traffic: Low/Medium/High. Request status: Pending/In Progress/Resolved.\n";
}

void releaseCity(CityData& city) {
    delete[] city.utilities;
    city.utilities = nullptr;
    city.utilityCount = 0;
    city.utilityCapacity = 0;
}
