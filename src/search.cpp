#include "modules.h"
#include "input.h"
#include <iostream>

using namespace std;

// mode 1 = ID, 2 = name-equivalent, 3 = status-equivalent
bool beforeRoad(const Road& a, const Road& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.name) <= toLower(b.name);
    return toLower(a.condition) <= toLower(b.condition);
}
bool beforeFacility(const Facility& a, const Facility& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.name) <= toLower(b.name);
    return toLower(a.status) <= toLower(b.status);
}
bool beforeEmergency(const Emergency& a, const Emergency& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.type) <= toLower(b.type);
    return toLower(a.responseStatus) <= toLower(b.responseStatus);
}
bool beforeUtility(const Utility& a, const Utility& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.type) <= toLower(b.type);
    return toLower(a.status) <= toLower(b.status);
}
bool beforeRequest(const Request& a, const Request& b, int mode) {
    if (mode == 1)
        return a.id <= b.id;
    if (mode == 2)
        return toLower(a.requester) <= toLower(b.requester);
    return toLower(a.status) <= toLower(b.status);
}

// Copy the two sorted halves, then merge them back into the original array.
void mergeRoad(Road records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Road* leftRecords = new Road[leftSize];
    Road* rightRecords = new Road[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeRoad(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortRoad(Road records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortRoad(records, left, mid, mode);
    mergeSortRoad(records, mid + 1, right, mode);
    mergeRoad(records, left, mid, right, mode);
}

void mergeFacility(Facility records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Facility* leftRecords = new Facility[leftSize];
    Facility* rightRecords = new Facility[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeFacility(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortFacility(Facility records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortFacility(records, left, mid, mode);
    mergeSortFacility(records, mid + 1, right, mode);
    mergeFacility(records, left, mid, right, mode);
}

void mergeEmergency(Emergency records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Emergency* leftRecords = new Emergency[leftSize];
    Emergency* rightRecords = new Emergency[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeEmergency(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortEmergency(Emergency records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortEmergency(records, left, mid, mode);
    mergeSortEmergency(records, mid + 1, right, mode);
    mergeEmergency(records, left, mid, right, mode);
}

void mergeUtility(Utility records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Utility* leftRecords = new Utility[leftSize];
    Utility* rightRecords = new Utility[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeUtility(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortUtility(Utility records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortUtility(records, left, mid, mode);
    mergeSortUtility(records, mid + 1, right, mode);
    mergeUtility(records, left, mid, right, mode);
}

void mergeRequest(Request records[], int left, int mid, int right, int mode) {
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Request* leftRecords = new Request[leftSize];
    Request* rightRecords = new Request[rightSize];

    for (int i = 0; i < leftSize; i++) {
        leftRecords[i] = records[left + i];
    }
    for (int i = 0; i < rightSize; i++) {
        rightRecords[i] = records[mid + 1 + i];
    }

    int leftIndex = 0;
    int rightIndex = 0;
    int writeIndex = left;
    while (leftIndex < leftSize && rightIndex < rightSize) {
        if (beforeRequest(leftRecords[leftIndex], rightRecords[rightIndex], mode)) {
            records[writeIndex] = leftRecords[leftIndex];
            leftIndex++;
        } else {
            records[writeIndex] = rightRecords[rightIndex];
            rightIndex++;
        }
        writeIndex++;
    }

    while (leftIndex < leftSize) {
        records[writeIndex] = leftRecords[leftIndex];
        leftIndex++;
        writeIndex++;
    }
    while (rightIndex < rightSize) {
        records[writeIndex] = rightRecords[rightIndex];
        rightIndex++;
        writeIndex++;
    }

    delete[] leftRecords;
    delete[] rightRecords;
}

void mergeSortRequest(Request records[], int left, int right, int mode) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortRequest(records, left, mid, mode);
    mergeSortRequest(records, mid + 1, right, mode);
    mergeRequest(records, left, mid, right, mode);
}

int countFor(const CityData& c, int module) {
    if (module == 1)
        return c.roadCount;
    if (module == 2)
        return c.facilityCount;
    if (module == 3)
        return c.emergencyCount;
    if (module == 4)
        return c.utilityCount;
    return c.requestCount;
}
void sortModule(CityData& c, int module, int mode) {
    if (module == 1)
        mergeSortRoad(c.roads, 0, c.roadCount - 1, mode);
    else if (module == 2)
        mergeSortFacility(c.facilities, 0, c.facilityCount - 1, mode);
    else if (module == 3)
        mergeSortEmergency(c.emergencies, 0, c.emergencyCount - 1, mode);
    else if (module == 4)
        mergeSortUtility(c.utilities, 0, c.utilityCount - 1, mode);
    else
        mergeSortRequest(c.requests, 0, c.requestCount - 1, mode);
}
int idAt(const CityData& c, int module, int index) {
    if (module == 1)
        return c.roads[index].id;
    if (module == 2)
        return c.facilities[index].id;
    if (module == 3)
        return c.emergencies[index].id;
    if (module == 4)
        return c.utilities[index].id;
    return c.requests[index].id;
}

int linearSearch(const CityData& c, int module, int target) {
    int count = countFor(c, module);
    for (int i = 0; i < count; i++) {
        if (idAt(c, module, i) == target) {
            return i;
        }
    }
    return -1;
}

int binarySearch(const CityData& c, int module, int target) {
    int low = 0;
    int high = countFor(c, module) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int middleId = idAt(c, module, mid);
        if (middleId == target) {
            return mid;
        }
        if (target < middleId) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return -1;
}

void searchSortMenu(CityData& c) {
    while (true) {
        cout << "\n=== SEARCH AND SORT CENTER ===\n"
             << "[1] Linear Search\n"
             << "[2] Binary Search\n"
             << "[3] Sort by ID\n"
             << "[4] Sort by Name\n"
             << "[5] Sort by Status\n"
             << "[0] Back\n";
        cout << "Choice: ";
        int action = readInt(0, 5);
        if (action == 0) {
            return;
        }
        cout << "Modules: [1] Roads [2] Facilities [3] Emergency [4] Utilities [5] Requests "
                "[0] Cancel\n";
        cout << "Module: ";
        int module = readInt(0, 5);
        if (module == 0) {
            continue;
        }
        int count = countFor(c, module);
        if (count == 0) {
            cout << "Selected module is empty.\n";
            continue;
        }
        if (action == 1) {
            cout << "Target ID: ";
            int target = readInt(1, 999999);
            int result = linearSearch(c, module, target);
            if (result < 0)
                cout << "Not found.\n";
            else
                cout << "Found at zero-based index " << result << ".\n";
            cout << "Sequential Linear Search is O(n).\n";
        } else if (action == 2) {
            sortModule(c, module, 1);
            cout << "Target ID: ";
            int target = readInt(1, 999999);
            int result = binarySearch(c, module, target);
            if (result < 0)
                cout << "Not found.\n";
            else
                cout << "Found at zero-based index " << result << ".\n";
            cout << "ID Merge Sort preparation is O(n log n); iterative Binary Search itself "
                    "is O(log n).\n";
        } else {
            // Menu choices 3, 4 and 5 map to sort modes 1, 2 and 3.
            int mode = action - 2;
            if (mode == 2) {
                if (module == 3)
                    cout << "Name-equivalent field: Unit Type.\n";
                else if (module == 4)
                    cout << "Name-equivalent field: Utility Type.\n";
                else if (module == 5)
                    cout << "Name-equivalent field: Requester Name.\n";
            }
            if (mode == 3) {
                if (module == 1)
                    cout << "Status-equivalent field: Road Condition.\n";
                else if (module == 3)
                    cout << "Status field: Response Status.\n";
            }
            sortModule(c, module, mode);
            cout << "Complete records sorted by Merge Sort in O(n log n) time using O(n) "
                    "temporary auxiliary memory.\n";
        }
    }
}
