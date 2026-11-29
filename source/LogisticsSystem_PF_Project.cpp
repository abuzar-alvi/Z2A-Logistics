// ============================================================
//   LOGISTICS & SUPPLY CHAIN MANAGEMENT SYSTEM
//   Team:
//   Zohaib Salman | F26CYS049
//   Abuzar Alvi    | F26CYS023
//   Ahmed Bin Saeed | F26CYS040
// ============================================================
//
//   C++ CONCEPTS USED:
//   - Variables: int, double, string, bool, char
//   - Constants: const
//   - Input/Output: cin, cout
//   - Conditions: if, else if, else, switch
//   - Loops: while, do-while
//   - Functions: void functions, return-value functions
//   - Operators: arithmetic, comparison, logical, assignment
//   - Windows.h: ONLY for console color and cursor (display layer)
//
// ============================================================

#include <iostream>
#include <string>
// ANSI color codes - works on Windows 10+, Linux, macOS, VS Code terminal
#include <cstdlib>     // For system("cls")

using namespace std;

// ============================================================
//   SECTION 1: GLOBAL DASHBOARD VARIABLES
//   (These track system-wide statistics)
//   NOTE: Individual variables used - NO arrays or structs
// ============================================================

// Dashboard counters - updated by each module
int    totalProducts       = 0;
int    totalOrders         = 0;
int    totalShipments      = 0;
int    availableInventory  = 0;
int    pendingDeliveries   = 0;
int    deliveredShipments  = 0;
int    totalSuppliers      = 0;
int    totalCustomers      = 0;
double totalLogisticsExpenses = 0.0;

// ============================================================
//   SECTION 2: PRODUCT VARIABLES (up to 3 products)
//   Individual variables instead of arrays (academic requirement)
// ============================================================

// Product 1
int    product1ID       = 0;
string product1Name     = "";
int    product1Quantity = 0;
double product1Price    = 0.0;
bool   product1Exists   = false;

// Product 2
int    product2ID       = 0;
string product2Name     = "";
int    product2Quantity = 0;
double product2Price    = 0.0;
bool   product2Exists   = false;

// Product 3
int    product3ID       = 0;
string product3Name     = "";
int    product3Quantity = 0;
double product3Price    = 0.0;
bool   product3Exists   = false;

// ============================================================
//   SECTION 3: WAREHOUSE VARIABLES (up to 3 warehouses)
// ============================================================

// Warehouse 1
int    warehouse1ID       = 0;
string warehouse1Name     = "";
string warehouse1Location = "";
int    warehouse1Capacity = 0;
int    warehouse1Stock    = 0;
bool   warehouse1Exists   = false;

// Warehouse 2
int    warehouse2ID       = 0;
string warehouse2Name     = "";
string warehouse2Location = "";
int    warehouse2Capacity = 0;
int    warehouse2Stock    = 0;
bool   warehouse2Exists   = false;

// Warehouse 3
int    warehouse3ID       = 0;
string warehouse3Name     = "";
string warehouse3Location = "";
int    warehouse3Capacity = 0;
int    warehouse3Stock    = 0;
bool   warehouse3Exists   = false;

// ============================================================
//   SECTION 4: SUPPLIER VARIABLES (up to 3 suppliers)
// ============================================================

int    supplier1ID      = 0;
string supplier1Name    = "";
string supplier1Contact = "";
string supplier1Product = "";
double supplier1Price   = 0.0;
bool   supplier1Exists  = false;

int    supplier2ID      = 0;
string supplier2Name    = "";
string supplier2Contact = "";
string supplier2Product = "";
double supplier2Price   = 0.0;
bool   supplier2Exists  = false;

int    supplier3ID      = 0;
string supplier3Name    = "";
string supplier3Contact = "";
string supplier3Product = "";
double supplier3Price   = 0.0;
bool   supplier3Exists  = false;

// ============================================================
//   SECTION 5: CUSTOMER VARIABLES (up to 3 customers)
// ============================================================

int    customer1ID      = 0;
string customer1Name    = "";
string customer1Contact = "";
string customer1Address = "";
bool   customer1Exists  = false;

int    customer2ID      = 0;
string customer2Name    = "";
string customer2Contact = "";
string customer2Address = "";
bool   customer2Exists  = false;

int    customer3ID      = 0;
string customer3Name    = "";
string customer3Contact = "";
string customer3Address = "";
bool   customer3Exists  = false;

// ============================================================
//   SECTION 6: ORDER VARIABLES (up to 3 orders)
// ============================================================

int    order1ID         = 0;
int    order1CustomerID = 0;
int    order1ProductID  = 0;
int    order1Quantity   = 0;
double order1UnitPrice  = 0.0;
double order1TotalValue = 0.0;
string order1Status     = "";
bool   order1Exists     = false;

int    order2ID         = 0;
int    order2CustomerID = 0;
int    order2ProductID  = 0;
int    order2Quantity   = 0;
double order2UnitPrice  = 0.0;
double order2TotalValue = 0.0;
string order2Status     = "";
bool   order2Exists     = false;

int    order3ID         = 0;
int    order3CustomerID = 0;
int    order3ProductID  = 0;
int    order3Quantity   = 0;
double order3UnitPrice  = 0.0;
double order3TotalValue = 0.0;
string order3Status     = "";
bool   order3Exists     = false;

// ============================================================
//   SECTION 7: SHIPMENT VARIABLES (up to 3 shipments)
// ============================================================

int    shipment1ID       = 0;
int    shipment1OrderID  = 0;
string shipment1Dest     = "";
double shipment1TransCost= 0.0;
double shipment1Distance = 0.0;
string shipment1Status   = "Pending";
bool   shipment1Exists   = false;

int    shipment2ID       = 0;
int    shipment2OrderID  = 0;
string shipment2Dest     = "";
double shipment2TransCost= 0.0;
double shipment2Distance = 0.0;
string shipment2Status   = "Pending";
bool   shipment2Exists   = false;

int    shipment3ID       = 0;
int    shipment3OrderID  = 0;
string shipment3Dest     = "";
double shipment3TransCost= 0.0;
double shipment3Distance = 0.0;
string shipment3Status   = "Pending";
bool   shipment3Exists   = false;

// ============================================================
//   SECTION 8: PURCHASE ORDER VARIABLES (up to 3 POs)
// ============================================================

int    po1ID         = 0;
int    po1SupplierID = 0;
int    po1ProductID  = 0;
int    po1Quantity   = 0;
double po1UnitPrice  = 0.0;
double po1TotalCost  = 0.0;
string po1Status     = "Pending";
bool   po1Exists     = false;

int    po2ID         = 0;
int    po2SupplierID = 0;
int    po2ProductID  = 0;
int    po2Quantity   = 0;
double po2UnitPrice  = 0.0;
double po2TotalCost  = 0.0;
string po2Status     = "Pending";
bool   po2Exists     = false;

int    po3ID         = 0;
int    po3SupplierID = 0;
int    po3ProductID  = 0;
int    po3Quantity   = 0;
double po3UnitPrice  = 0.0;
double po3TotalCost  = 0.0;
string po3Status     = "Pending";
bool   po3Exists     = false;

// ============================================================
//   SECTION 9: TRANSPORT VARIABLES (up to 3 vehicles)
// ============================================================

int    vehicle1ID           = 0;
string vehicle1Reg          = "";
string vehicle1Driver       = "";
double vehicle1Capacity     = 0.0;
double vehicle1FuelPerKm    = 0.0;
double vehicle1Distance     = 0.0;
double vehicle1FuelEstimate = 0.0;
double vehicle1TransCost    = 0.0;
bool   vehicle1Exists       = false;

int    vehicle2ID           = 0;
string vehicle2Reg          = "";
string vehicle2Driver       = "";
double vehicle2Capacity     = 0.0;
double vehicle2FuelPerKm    = 0.0;
double vehicle2Distance     = 0.0;
double vehicle2FuelEstimate = 0.0;
double vehicle2TransCost    = 0.0;
bool   vehicle2Exists       = false;

int    vehicle3ID           = 0;
string vehicle3Reg          = "";
string vehicle3Driver       = "";
double vehicle3Capacity     = 0.0;
double vehicle3FuelPerKm    = 0.0;
double vehicle3Distance     = 0.0;
double vehicle3FuelEstimate = 0.0;
double vehicle3TransCost    = 0.0;
bool   vehicle3Exists       = false;

// ============================================================
//   SECTION 10: COLOR CONSTANTS
//   Windows console color codes (display layer only)
// ============================================================

const int COLOR_DEFAULT     = 7;   // White on black
const int COLOR_HEADER      = 11;  // Bright cyan
const int COLOR_TITLE       = 14;  // Bright yellow
const int COLOR_BORDER      = 9;   // Bright blue
const int COLOR_MENU_ITEM   = 15;  // Bright white
const int COLOR_HIGHLIGHT   = 10;  // Bright green
const int COLOR_WARNING     = 12;  // Bright red
const int COLOR_INFO        = 13;  // Bright magenta
const int COLOR_SUBTEXT     = 8;   // Dark grey
const int COLOR_VALUE       = 11;  // Cyan for data values
const int COLOR_SUCCESS     = 10;  // Green for success
const int COLOR_ERROR       = 12;  // Red for errors

// ============================================================
//   SECTION 11: FUNCTION DECLARATIONS
//   All functions declared before main() - good C++ practice
// ============================================================

// --- GUI / Display Helper Functions ---
void setColor(int colorCode);
void resetColor();
void clearScreen();
void pauseScreen();
void printLine(char ch, int length);
void printDoubleLine(int length);
void printHeader(string title);
void printSectionTitle(string title);
void printBox(string message, int width);
void printSuccess(string message);
void printError(string message);
void printInfo(string message);

// --- Utility / Calculation Functions ---
int  countActiveProducts();
int  countActiveWarehouses();
int  countActiveSuppliers();
int  countActiveCustomers();
int  countActiveOrders();
int  countActiveShipments();
int  countPendingShipments();
int  countDeliveredShipments();
double calculateTotalInventoryValue();
double calculateTotalSalesValue();
double calculateTotalProcurementCost();
double calculateTotalTransportCost();
double calculateTotalLogisticsCost();
int  calculateTotalInventoryQuantity();

// --- Module Functions ---
void displayDashboard();
void inventoryManagement();
void warehouseManagement();
void supplierManagement();
void procurementManagement();
void customerManagement();
void salesManagement();
void shipmentManagement();
void transportManagement();
void generateReports();

// --- Sub-module helper functions ---
// Inventory
void addProduct();
void viewProducts();
void updateStock();
void checkLowStock();
void displayProductInfo(int pNum);

// Warehouse
void addWarehouse();
void viewWarehouses();
void checkWarehouseCapacity();
void displayWarehouseInfo(int wNum);

// Supplier
void addSupplier();
void viewSuppliers();
void displaySupplierInfo(int sNum);

// Procurement
void createPurchaseOrder();
void viewPurchaseOrders();
void updatePOStatus();
void displayPOInfo(int poNum);

// Customer
void registerCustomer();
void viewCustomers();
void displayCustomerInfo(int cNum);

// Sales
void createSalesOrder();
void viewSalesOrders();
void displayOrderInfo(int oNum);

// Shipment
void createShipment();
void viewShipments();
void updateShipmentStatus();
void displayShipmentInfo(int shNum);

// Transport
void addVehicle();
void viewVehicles();
void calculateVehicleCosts();
void displayVehicleInfo(int vNum);

// Reports
void inventoryReport();
void procurementReport();
void salesReport();
void shipmentReport();
void warehouseReport();
void transportReport();
void fullLogisticsReport();

// ============================================================
//   SECTION 12: GUI HELPER FUNCTION DEFINITIONS
// ============================================================

// --- setColor(): Changes console text color ---
// Uses Windows API HANDLE - only for display, not business logic
// ANSI color map for Windows console color codes -> ANSI escape sequences
void setColor(int colorCode)
{
    // Maps Windows console color codes to ANSI escape sequences
    // These work on Windows 10/11 Terminal, VS Code, and most modern terminals
    if      (colorCode == 7)  cout << "\033[0m";          // Default (white)
    else if (colorCode == 8)  cout << "\033[90m";         // Dark grey
    else if (colorCode == 9)  cout << "\033[94m";         // Bright blue
    else if (colorCode == 10) cout << "\033[92m";         // Bright green
    else if (colorCode == 11) cout << "\033[96m";         // Bright cyan
    else if (colorCode == 12) cout << "\033[91m";         // Bright red
    else if (colorCode == 13) cout << "\033[95m";         // Bright magenta
    else if (colorCode == 14) cout << "\033[93m";         // Bright yellow
    else if (colorCode == 15) cout << "\033[97m";         // Bright white
    else                      cout << "\033[0m";          // Default fallback
}

// --- resetColor(): Resets to default white text ---
void resetColor()
{
    setColor(COLOR_DEFAULT);
}

// --- clearScreen(): Clears the console screen ---
void clearScreen()
{
    cout << "\033[2J\033[H";  // ANSI clear screen
}

// --- pauseScreen(): Waits for user to press Enter ---
void pauseScreen()
{
    cout << endl;
    setColor(COLOR_SUBTEXT);
    cout << "   Press Enter to continue...";
    resetColor();
    cin.ignore();
    cin.get();
}

// --- printLine(): Prints a horizontal line of a given character ---
void printLine(char ch, int length)
{
    setColor(COLOR_BORDER);
    for (int i = 0; i < length; i++)
    {
        cout << ch;
    }
    cout << endl;
    resetColor();
}

// --- printDoubleLine(): Prints a double-line separator ---
void printDoubleLine(int length)
{
    setColor(COLOR_BORDER);
    for (int i = 0; i < length; i++)
    {
        cout << "=";
    }
    cout << endl;
    resetColor();
}

// --- printHeader(): Prints a styled page header ---
void printHeader(string title)
{
    clearScreen();
    setColor(COLOR_BORDER);
    cout << "  +";
    for (int i = 0; i < 74; i++) cout << "=";
    cout << "+" << endl;

    // Top spacing line
    cout << "  |";
    setColor(COLOR_SUBTEXT);
    for (int i = 0; i < 74; i++) cout << " ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    // Company name line
    cout << "  |";
    setColor(COLOR_HEADER);
    cout << "       LOGISTICS & SUPPLY CHAIN MANAGEMENT SYSTEM                      ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    // Module title line
    cout << "  |";
    setColor(COLOR_TITLE);
    // Center the title (simple centering)
    int spaces = (74 - (int)title.length()) / 2;
    for (int i = 0; i < spaces; i++) cout << " ";
    cout << title;
    int remaining = 74 - spaces - (int)title.length();
    for (int i = 0; i < remaining; i++) cout << " ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    // Bottom spacing line
    cout << "  |";
    setColor(COLOR_SUBTEXT);
    for (int i = 0; i < 74; i++) cout << " ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    cout << "  +";
    for (int i = 0; i < 74; i++) cout << "=";
    cout << "+" << endl;

    resetColor();
    cout << endl;
}

// --- printSectionTitle(): Prints a section sub-header ---
void printSectionTitle(string title)
{
    cout << endl;
    setColor(COLOR_BORDER);
    cout << "  +--";
    setColor(COLOR_TITLE);
    cout << " " << title << " ";
    setColor(COLOR_BORDER);
    // Fill rest of line to 76 chars total
    int filled = 7 + (int)title.length();
    for (int i = filled; i < 76; i++) cout << "-";
    cout << "+" << endl;
    resetColor();
}

// --- printSuccess(): Shows a green success message ---
void printSuccess(string message)
{
    cout << endl;
    setColor(COLOR_SUCCESS);
    cout << "  [SUCCESS] " << message << endl;
    resetColor();
}

// --- printError(): Shows a red error message ---
void printError(string message)
{
    cout << endl;
    setColor(COLOR_ERROR);
    cout << "  [ERROR]   " << message << endl;
    resetColor();
}

// --- printInfo(): Shows a cyan info message ---
void printInfo(string message)
{
    cout << endl;
    setColor(COLOR_INFO);
    cout << "  [INFO]    " << message << endl;
    resetColor();
}

// ============================================================
//   SECTION 13: UTILITY / CALCULATION FUNCTIONS
// ============================================================

bool isBlank(const string &value)
{
    return value.find_first_not_of(" \t\r\n") == string::npos;
}

bool idExistsInSlots(int candidate, int id1, bool exists1,
                     int id2, bool exists2, int id3, bool exists3)
{
    return (exists1 && id1 == candidate) ||
           (exists2 && id2 == candidate) ||
           (exists3 && id3 == candidate);
}

bool productIdExists(int id)
{
    return idExistsInSlots(id, product1ID, product1Exists,
                           product2ID, product2Exists, product3ID, product3Exists);
}

bool supplierIdExists(int id)
{
    return idExistsInSlots(id, supplier1ID, supplier1Exists,
                           supplier2ID, supplier2Exists, supplier3ID, supplier3Exists);
}

bool customerIdExists(int id)
{
    return idExistsInSlots(id, customer1ID, customer1Exists,
                           customer2ID, customer2Exists, customer3ID, customer3Exists);
}

bool purchaseOrderIdExists(int id)
{
    return idExistsInSlots(id, po1ID, po1Exists, po2ID, po2Exists, po3ID, po3Exists);
}

bool salesOrderIdExists(int id)
{
    return idExistsInSlots(id, order1ID, order1Exists, order2ID, order2Exists, order3ID, order3Exists);
}

bool shipmentIdExists(int id)
{
    return idExistsInSlots(id, shipment1ID, shipment1Exists,
                           shipment2ID, shipment2Exists, shipment3ID, shipment3Exists);
}

bool vehicleIdExists(int id)
{
    return idExistsInSlots(id, vehicle1ID, vehicle1Exists,
                           vehicle2ID, vehicle2Exists, vehicle3ID, vehicle3Exists);
}

// --- countActiveProducts(): Returns number of products added ---
int countActiveProducts()
{
    int count = 0;
    if (product1Exists) count++;
    if (product2Exists) count++;
    if (product3Exists) count++;
    return count;
}

// --- countActiveWarehouses() ---
int countActiveWarehouses()
{
    int count = 0;
    if (warehouse1Exists) count++;
    if (warehouse2Exists) count++;
    if (warehouse3Exists) count++;
    return count;
}

// --- countActiveSuppliers() ---
int countActiveSuppliers()
{
    int count = 0;
    if (supplier1Exists) count++;
    if (supplier2Exists) count++;
    if (supplier3Exists) count++;
    return count;
}

// --- countActiveCustomers() ---
int countActiveCustomers()
{
    int count = 0;
    if (customer1Exists) count++;
    if (customer2Exists) count++;
    if (customer3Exists) count++;
    return count;
}

// --- countActiveOrders() ---
int countActiveOrders()
{
    int count = 0;
    if (order1Exists) count++;
    if (order2Exists) count++;
    if (order3Exists) count++;
    return count;
}

// --- countActiveShipments() ---
int countActiveShipments()
{
    int count = 0;
    if (shipment1Exists) count++;
    if (shipment2Exists) count++;
    if (shipment3Exists) count++;
    return count;
}

// --- countPendingShipments(): Counts non-delivered, non-cancelled ---
int countPendingShipments()
{
    int count = 0;
    if (shipment1Exists && shipment1Status != "Delivered" && shipment1Status != "Cancelled") count++;
    if (shipment2Exists && shipment2Status != "Delivered" && shipment2Status != "Cancelled") count++;
    if (shipment3Exists && shipment3Status != "Delivered" && shipment3Status != "Cancelled") count++;
    return count;
}

// --- countDeliveredShipments() ---
int countDeliveredShipments()
{
    int count = 0;
    if (shipment1Exists && shipment1Status == "Delivered") count++;
    if (shipment2Exists && shipment2Status == "Delivered") count++;
    if (shipment3Exists && shipment3Status == "Delivered") count++;
    return count;
}

// --- calculateTotalInventoryValue(): Sum of (qty * price) for all products ---
double calculateTotalInventoryValue()
{
    double total = 0.0;
    if (product1Exists) total += product1Quantity * product1Price;
    if (product2Exists) total += product2Quantity * product2Price;
    if (product3Exists) total += product3Quantity * product3Price;
    return total;
}

// --- calculateTotalInventoryQuantity(): Sum of all product quantities ---
int calculateTotalInventoryQuantity()
{
    int total = 0;
    if (product1Exists) total += product1Quantity;
    if (product2Exists) total += product2Quantity;
    if (product3Exists) total += product3Quantity;
    return total;
}

// --- calculateTotalSalesValue(): Sum of all order totals ---
double calculateTotalSalesValue()
{
    double total = 0.0;
    if (order1Exists) total += order1TotalValue;
    if (order2Exists) total += order2TotalValue;
    if (order3Exists) total += order3TotalValue;
    return total;
}

// --- calculateTotalProcurementCost(): Sum of all PO costs ---
double calculateTotalProcurementCost()
{
    double total = 0.0;
    if (po1Exists) total += po1TotalCost;
    if (po2Exists) total += po2TotalCost;
    if (po3Exists) total += po3TotalCost;
    return total;
}

// --- calculateTotalTransportCost(): Sum of all vehicle transport costs ---
double calculateTotalTransportCost()
{
    double total = 0.0;
    if (vehicle1Exists) total += vehicle1TransCost;
    if (vehicle2Exists) total += vehicle2TransCost;
    if (vehicle3Exists) total += vehicle3TransCost;
    return total;
}

// --- calculateTotalLogisticsCost(): Procurement + Transport ---
double calculateTotalLogisticsCost()
{
    return calculateTotalProcurementCost() + calculateTotalTransportCost();
}

// ============================================================
//   SECTION 14: DASHBOARD DISPLAY
// ============================================================

void displayDashboard()
{
    // Update live values before displaying
    totalProducts          = countActiveProducts();
    totalOrders            = countActiveOrders();
    totalShipments         = countActiveShipments();
    availableInventory     = calculateTotalInventoryQuantity();
    pendingDeliveries      = countPendingShipments();
    deliveredShipments     = countDeliveredShipments();
    totalSuppliers         = countActiveSuppliers();
    totalCustomers         = countActiveCustomers();
    totalLogisticsExpenses = calculateTotalLogisticsCost();

    printHeader("MAIN DASHBOARD");

    // --- KPI Cards Row 1 ---
    printSectionTitle("INVENTORY & PRODUCTS");
    cout << endl;

    setColor(COLOR_BORDER);
    cout << "  +--------------------+  +--------------------+  +--------------------+" << endl;

    // Line 1: Labels
    cout << "  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Total Products      ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Avail. Inventory    ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Total Suppliers     ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    // Line 2: Values
    cout << "  |";
    setColor(COLOR_VALUE);
    cout << "       " << totalProducts << "              ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_VALUE);
    cout << "      " << availableInventory << " units        ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_VALUE);
    cout << "       " << totalSuppliers << "              ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    cout << "  +--------------------+  +--------------------+  +--------------------+" << endl;
    cout << endl;

    // --- KPI Cards Row 2 ---
    setColor(COLOR_BORDER);
    cout << "  +--------------------+  +--------------------+  +--------------------+" << endl;

    cout << "  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Total Orders        ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Pending Deliveries  ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Delivered           ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    cout << "  |";
    setColor(COLOR_VALUE);
    cout << "       " << totalOrders << "              ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_WARNING);
    cout << "       " << pendingDeliveries << "              ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_SUCCESS);
    cout << "       " << deliveredShipments << "              ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    cout << "  +--------------------+  +--------------------+  +--------------------+" << endl;
    cout << endl;

    // --- KPI Cards Row 3 ---
    setColor(COLOR_BORDER);
    cout << "  +--------------------+  +--------------------+  +--------------------+" << endl;

    cout << "  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Total Shipments     ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Total Customers     ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_SUBTEXT);
    cout << "  Logistics Expenses  ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    cout << "  |";
    setColor(COLOR_VALUE);
    cout << "       " << totalShipments << "              ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_VALUE);
    cout << "       " << totalCustomers << "              ";
    setColor(COLOR_BORDER);
    cout << "|  |";
    setColor(COLOR_WARNING);
    cout << " PKR " << totalLogisticsExpenses;
    // Pad to fit box width
    if (totalLogisticsExpenses < 10)       cout << "           ";
    else if (totalLogisticsExpenses < 100)  cout << "          ";
    else if (totalLogisticsExpenses < 1000) cout << "         ";
    else                                    cout << "       ";
    setColor(COLOR_BORDER);
    cout << "|" << endl;

    cout << "  +--------------------+  +--------------------+  +--------------------+" << endl;
    cout << endl;

    // --- Financial Summary ---
    printSectionTitle("FINANCIAL SUMMARY");
    cout << endl;

    setColor(COLOR_MENU_ITEM);
    cout << "  Inventory Value    : ";
    setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalInventoryValue() << endl;

    setColor(COLOR_MENU_ITEM);
    cout << "  Total Sales        : ";
    setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalSalesValue() << endl;

    setColor(COLOR_MENU_ITEM);
    cout << "  Procurement Cost   : ";
    setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalProcurementCost() << endl;

    setColor(COLOR_MENU_ITEM);
    cout << "  Transport Cost     : ";
    setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalTransportCost() << endl;

    cout << endl;
    setColor(COLOR_BORDER);
    for (int i = 0; i < 50; i++) cout << "-";
    cout << endl;

    setColor(COLOR_TITLE);
    cout << "  NET LOGISTICS COST : ";
    setColor(COLOR_WARNING);
    cout << "PKR " << calculateTotalLogisticsCost() << endl;

    resetColor();
    cout << endl;

    printInfo("Dashboard shows live data. Data resets when program closes (no file storage).");
    pauseScreen();
}

// ============================================================
//   SECTION 15: MODULE STUB FUNCTIONS (Phases 2-7)
//   These will be fully implemented in later phases.
//   For now they show a placeholder screen.
// ============================================================

void inventoryManagement()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("INVENTORY MANAGEMENT");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Add New Product" << endl;
        cout << "  [2]  View All Products" << endl;
        cout << "  [3]  Update Stock Quantity" << endl;
        cout << "  [4]  Check Low Stock Alert" << endl;
        cout << "  [5]  Calculate Inventory Value" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: addProduct();      break;
            case 2: viewProducts();    break;
            case 3: updateStock();     break;
            case 4: checkLowStock();   break;
            case 5:
                printHeader("INVENTORY VALUE CALCULATION");
                setColor(COLOR_VALUE);
                cout << "  Total Inventory Value: PKR " << calculateTotalInventoryValue() << endl;
                cout << "  Total Units in Stock : " << calculateTotalInventoryQuantity() << " units" << endl;
                resetColor();
                pauseScreen();
                break;
            case 0:
                returnToMain = true;
                break;
            default:
                printError("Invalid choice. Please enter 0-5.");
                pauseScreen();
        }
    }
}

void warehouseManagement()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("WAREHOUSE MANAGEMENT");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Add Warehouse" << endl;
        cout << "  [2]  View All Warehouses" << endl;
        cout << "  [3]  Check Warehouse Capacity" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: addWarehouse();             break;
            case 2: viewWarehouses();           break;
            case 3: checkWarehouseCapacity();   break;
            case 0: returnToMain = true;        break;
            default:
                printError("Invalid choice. Please enter 0-3.");
                pauseScreen();
        }
    }
}

void supplierManagement()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("SUPPLIER MANAGEMENT");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Add Supplier" << endl;
        cout << "  [2]  View All Suppliers" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: addSupplier();      break;
            case 2: viewSuppliers();    break;
            case 0: returnToMain = true; break;
            default:
                printError("Invalid choice. Please enter 0-2.");
                pauseScreen();
        }
    }
}

void procurementManagement()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("PROCUREMENT MANAGEMENT");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Create Purchase Order" << endl;
        cout << "  [2]  View Purchase Orders" << endl;
        cout << "  [3]  Update Order Status" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: createPurchaseOrder(); break;
            case 2: viewPurchaseOrders();  break;
            case 3: updatePOStatus();      break;
            case 0: returnToMain = true;   break;
            default:
                printError("Invalid choice. Please enter 0-3.");
                pauseScreen();
        }
    }
}

void customerManagement()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("CUSTOMER MANAGEMENT");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Register Customer" << endl;
        cout << "  [2]  View All Customers" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: registerCustomer(); break;
            case 2: viewCustomers();    break;
            case 0: returnToMain = true; break;
            default:
                printError("Invalid choice. Please enter 0-2.");
                pauseScreen();
        }
    }
}

void salesManagement()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("SALES & ORDER MANAGEMENT");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Create Sales Order" << endl;
        cout << "  [2]  View All Orders" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: createSalesOrder(); break;
            case 2: viewSalesOrders();  break;
            case 0: returnToMain = true; break;
            default:
                printError("Invalid choice. Please enter 0-2.");
                pauseScreen();
        }
    }
}

void shipmentManagement()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("LOGISTICS & SHIPMENT MANAGEMENT");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Create Shipment" << endl;
        cout << "  [2]  View All Shipments" << endl;
        cout << "  [3]  Update Shipment Status" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: createShipment();         break;
            case 2: viewShipments();          break;
            case 3: updateShipmentStatus();   break;
            case 0: returnToMain = true;      break;
            default:
                printError("Invalid choice. Please enter 0-3.");
                pauseScreen();
        }
    }
}

void transportManagement()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("TRANSPORT MANAGEMENT");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Add Vehicle" << endl;
        cout << "  [2]  View All Vehicles" << endl;
        cout << "  [3]  Calculate Vehicle Costs" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: addVehicle();              break;
            case 2: viewVehicles();            break;
            case 3: calculateVehicleCosts();   break;
            case 0: returnToMain = true;       break;
            default:
                printError("Invalid choice. Please enter 0-3.");
                pauseScreen();
        }
    }
}

void generateReports()
{
    bool returnToMain = false;

    while (!returnToMain)
    {
        printHeader("REPORTS & ANALYTICS");
        printSectionTitle("MENU OPTIONS");
        cout << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  [1]  Inventory Summary Report" << endl;
        cout << "  [2]  Procurement Summary Report" << endl;
        cout << "  [3]  Sales Summary Report" << endl;
        cout << "  [4]  Shipment Summary Report" << endl;
        cout << "  [5]  Warehouse Summary Report" << endl;
        cout << "  [6]  Transportation Expense Report" << endl;
        cout << "  [7]  Full Logistics Cost Report" << endl;
        cout << "  [0]  Return to Main Menu" << endl;
        cout << endl;

        setColor(COLOR_BORDER);
        cout << "  Enter your choice: ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1: inventoryReport();    break;
            case 2: procurementReport();  break;
            case 3: salesReport();        break;
            case 4: shipmentReport();     break;
            case 5: warehouseReport();    break;
            case 6: transportReport();    break;
            case 7: fullLogisticsReport(); break;
            case 0: returnToMain = true;  break;
            default:
                printError("Invalid choice. Please enter 0-7.");
                pauseScreen();
        }
    }
}

// ============================================================
//   SECTION 16: INVENTORY MODULE - FULL IMPLEMENTATION
// ============================================================

// --- displayProductInfo(): Shows product data for given slot ---
void displayProductInfo(int pNum)
{
    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;

    if (pNum == 1 && product1Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Product Slot #1                          |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID       : "; setColor(COLOR_VALUE); cout << product1ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name     : "; setColor(COLOR_VALUE); cout << product1Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity : "; setColor(COLOR_VALUE); cout << product1Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Price    : "; setColor(COLOR_VALUE); cout << "PKR " << product1Price << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Value: "; setColor(COLOR_VALUE); cout << "PKR " << (product1Quantity * product1Price) << endl;

        // Low stock warning
        if (product1Quantity < 10)
        {
            setColor(COLOR_WARNING);
            cout << "  | ** LOW STOCK WARNING **                  |" << endl;
        }
    }
    else if (pNum == 2 && product2Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Product Slot #2                          |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID       : "; setColor(COLOR_VALUE); cout << product2ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name     : "; setColor(COLOR_VALUE); cout << product2Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity : "; setColor(COLOR_VALUE); cout << product2Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Price    : "; setColor(COLOR_VALUE); cout << "PKR " << product2Price << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Value: "; setColor(COLOR_VALUE); cout << "PKR " << (product2Quantity * product2Price) << endl;
        if (product2Quantity < 10)
        {
            setColor(COLOR_WARNING);
            cout << "  | ** LOW STOCK WARNING **                  |" << endl;
        }
    }
    else if (pNum == 3 && product3Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Product Slot #3                          |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID       : "; setColor(COLOR_VALUE); cout << product3ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name     : "; setColor(COLOR_VALUE); cout << product3Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity : "; setColor(COLOR_VALUE); cout << product3Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Price    : "; setColor(COLOR_VALUE); cout << "PKR " << product3Price << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Value: "; setColor(COLOR_VALUE); cout << "PKR " << (product3Quantity * product3Price) << endl;
        if (product3Quantity < 10)
        {
            setColor(COLOR_WARNING);
            cout << "  | ** LOW STOCK WARNING **                  |" << endl;
        }
    }
    else
    {
        setColor(COLOR_SUBTEXT);
        cout << "  | Slot #" << pNum << " - EMPTY                           |" << endl;
    }

    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;
    resetColor();
}

// --- addProduct(): Adds a new product to next available slot ---
void addProduct()
{
    printHeader("ADD NEW PRODUCT");

    // Check if all 3 slots are taken
    if (product1Exists && product2Exists && product3Exists)
    {
        printError("Maximum product limit reached (3 products). Academic version limit.");
        printInfo("This is a demonstration limitation. Real systems use databases.");
        pauseScreen();
        return;
    }

    // Determine which slot to use
    int slot = 0;
    if      (!product1Exists) slot = 1;
    else if (!product2Exists) slot = 2;
    else if (!product3Exists) slot = 3;

    setColor(COLOR_INFO);
    cout << "  Storing product in Slot #" << slot << endl;
    cout << endl;
    resetColor();

    // --- Collect product data ---
    int    newID;
    string newName;
    int    newQty;
    double newPrice;

    // Product ID input with validation
    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Product ID (positive number): ";
    resetColor();
    cin >> newID;
    cin.ignore();

    if (newID <= 0)
    {
        printError("Product ID must be a positive number.");
        pauseScreen();
        return;
    }

    if (productIdExists(newID))
    {
        printError("Product ID already exists.");
        pauseScreen();
        return;
    }

    // Product Name
    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Product Name: ";
    resetColor();
    getline(cin, newName);

    if (isBlank(newName))
    {
        printError("Product name cannot be blank.");
        pauseScreen();
        return;
    }

    // Quantity
    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Product Quantity: ";
    resetColor();
    cin >> newQty;
    cin.ignore();

    if (newQty < 0)
    {
        printError("Quantity cannot be negative.");
        pauseScreen();
        return;
    }

    // Price
    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Product Price (PKR): ";
    resetColor();
    cin >> newPrice;
    cin.ignore();

    if (newPrice < 0)
    {
        printError("Price cannot be negative.");
        pauseScreen();
        return;
    }

    // Store in appropriate slot using if-else (no arrays!)
    if (slot == 1)
    {
        product1ID       = newID;
        product1Name     = newName;
        product1Quantity = newQty;
        product1Price    = newPrice;
        product1Exists   = true;
    }
    else if (slot == 2)
    {
        product2ID       = newID;
        product2Name     = newName;
        product2Quantity = newQty;
        product2Price    = newPrice;
        product2Exists   = true;
    }
    else if (slot == 3)
    {
        product3ID       = newID;
        product3Name     = newName;
        product3Quantity = newQty;
        product3Price    = newPrice;
        product3Exists   = true;
    }

    // Calculate and show total value
    double totalValue = newQty * newPrice;

    printSuccess("Product added successfully!");
    setColor(COLOR_VALUE);
    cout << "  Total Value of this product: PKR " << totalValue << endl;
    resetColor();

    pauseScreen();
}

// --- viewProducts(): Displays all products ---
void viewProducts()
{
    printHeader("ALL PRODUCTS");

    int activeCount = countActiveProducts();

    if (activeCount == 0)
    {
        printInfo("No products added yet. Use 'Add New Product' first.");
        pauseScreen();
        return;
    }

    setColor(COLOR_SUBTEXT);
    cout << "  Total Products: " << activeCount << " / 3 slots used" << endl;
    cout << endl;
    resetColor();

    // Display each slot
    displayProductInfo(1);
    cout << endl;
    displayProductInfo(2);
    cout << endl;
    displayProductInfo(3);

    cout << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Inventory Value: ";
    setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalInventoryValue() << endl;
    resetColor();

    pauseScreen();
}

// --- updateStock(): Updates quantity for a chosen product slot ---
void updateStock()
{
    printHeader("UPDATE STOCK QUANTITY");

    int activeCount = countActiveProducts();

    if (activeCount == 0)
    {
        printInfo("No products to update. Add products first.");
        pauseScreen();
        return;
    }

    // Show current products
    setColor(COLOR_MENU_ITEM);
    cout << "  Available Products:" << endl;
    if (product1Exists)
        cout << "  [1] " << product1Name << " (Current Stock: " << product1Quantity << ")" << endl;
    if (product2Exists)
        cout << "  [2] " << product2Name << " (Current Stock: " << product2Quantity << ")" << endl;
    if (product3Exists)
        cout << "  [3] " << product3Name << " (Current Stock: " << product3Quantity << ")" << endl;

    cout << endl;
    setColor(COLOR_BORDER);
    cout << "  Select product slot to update (1-3): ";
    resetColor();

    int slot;
    cin >> slot;
    cin.ignore();

    // Validate slot selection
    if (slot < 1 || slot > 3)
    {
        printError("Invalid slot. Enter 1, 2, or 3.");
        pauseScreen();
        return;
    }

    // Check selected slot exists
    if (slot == 1 && !product1Exists)
    {
        printError("Slot 1 is empty.");
        pauseScreen();
        return;
    }
    if (slot == 2 && !product2Exists)
    {
        printError("Slot 2 is empty.");
        pauseScreen();
        return;
    }
    if (slot == 3 && !product3Exists)
    {
        printError("Slot 3 is empty.");
        pauseScreen();
        return;
    }

    int newQuantity;
    setColor(COLOR_MENU_ITEM);
    cout << "  Enter new quantity: ";
    resetColor();
    cin >> newQuantity;
    cin.ignore();

    if (newQuantity < 0)
    {
        printError("Quantity cannot be negative.");
        pauseScreen();
        return;
    }

    // Update the correct slot
    if (slot == 1)
    {
        int oldQty = product1Quantity;
        product1Quantity = newQuantity;
        printSuccess("Stock updated for: " + product1Name);
        setColor(COLOR_VALUE);
        cout << "  Old Quantity: " << oldQty << " units" << endl;
        cout << "  New Quantity: " << newQuantity << " units" << endl;
        resetColor();
    }
    else if (slot == 2)
    {
        int oldQty = product2Quantity;
        product2Quantity = newQuantity;
        printSuccess("Stock updated for: " + product2Name);
        setColor(COLOR_VALUE);
        cout << "  Old Quantity: " << oldQty << " units" << endl;
        cout << "  New Quantity: " << newQuantity << " units" << endl;
        resetColor();
    }
    else if (slot == 3)
    {
        int oldQty = product3Quantity;
        product3Quantity = newQuantity;
        printSuccess("Stock updated for: " + product3Name);
        setColor(COLOR_VALUE);
        cout << "  Old Quantity: " << oldQty << " units" << endl;
        cout << "  New Quantity: " << newQuantity << " units" << endl;
        resetColor();
    }

    pauseScreen();
}

// --- checkLowStock(): Flags any product with quantity below threshold ---
void checkLowStock()
{
    printHeader("LOW STOCK ALERT");

    const int LOW_STOCK_THRESHOLD = 10;  // Using const for threshold value

    setColor(COLOR_SUBTEXT);
    cout << "  Low stock threshold: " << LOW_STOCK_THRESHOLD << " units" << endl;
    cout << endl;
    resetColor();

    bool anyLowStock = false;

    // Check each product slot
    if (product1Exists && product1Quantity < LOW_STOCK_THRESHOLD)
    {
        anyLowStock = true;
        setColor(COLOR_WARNING);
        cout << "  [!] LOW STOCK: " << product1Name
             << " - Only " << product1Quantity << " units remaining" << endl;
        resetColor();
    }
    if (product2Exists && product2Quantity < LOW_STOCK_THRESHOLD)
    {
        anyLowStock = true;
        setColor(COLOR_WARNING);
        cout << "  [!] LOW STOCK: " << product2Name
             << " - Only " << product2Quantity << " units remaining" << endl;
        resetColor();
    }
    if (product3Exists && product3Quantity < LOW_STOCK_THRESHOLD)
    {
        anyLowStock = true;
        setColor(COLOR_WARNING);
        cout << "  [!] LOW STOCK: " << product3Name
             << " - Only " << product3Quantity << " units remaining" << endl;
        resetColor();
    }

    if (!anyLowStock)
    {
     printSuccess("All products have sufficient stock (above 10 units).");
    }

    pauseScreen();
}

// ============================================================
//   SECTION 17: WAREHOUSE MODULE - FULL IMPLEMENTATION
// ============================================================

void displayWarehouseInfo(int wNum)
{
    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;

    if (wNum == 1 && warehouse1Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Warehouse Slot #1                        |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID       : "; setColor(COLOR_VALUE); cout << warehouse1ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name     : "; setColor(COLOR_VALUE); cout << warehouse1Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Location : "; setColor(COLOR_VALUE); cout << warehouse1Location << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Capacity : "; setColor(COLOR_VALUE); cout << warehouse1Capacity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | In Stock : "; setColor(COLOR_VALUE); cout << warehouse1Stock << " units" << endl;
        int remaining1 = warehouse1Capacity - warehouse1Stock;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Remaining: ";
        if (remaining1 < 20)
            setColor(COLOR_WARNING);
        else
            setColor(COLOR_SUCCESS);
        cout << remaining1 << " units" << endl;
    }
    else if (wNum == 2 && warehouse2Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Warehouse Slot #2                        |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID       : "; setColor(COLOR_VALUE); cout << warehouse2ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name     : "; setColor(COLOR_VALUE); cout << warehouse2Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Location : "; setColor(COLOR_VALUE); cout << warehouse2Location << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Capacity : "; setColor(COLOR_VALUE); cout << warehouse2Capacity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | In Stock : "; setColor(COLOR_VALUE); cout << warehouse2Stock << " units" << endl;
        int remaining2 = warehouse2Capacity - warehouse2Stock;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Remaining: ";
        if (remaining2 < 20) setColor(COLOR_WARNING);
        else setColor(COLOR_SUCCESS);
        cout << remaining2 << " units" << endl;
    }
    else if (wNum == 3 && warehouse3Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Warehouse Slot #3                        |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID       : "; setColor(COLOR_VALUE); cout << warehouse3ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name     : "; setColor(COLOR_VALUE); cout << warehouse3Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Location : "; setColor(COLOR_VALUE); cout << warehouse3Location << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Capacity : "; setColor(COLOR_VALUE); cout << warehouse3Capacity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | In Stock : "; setColor(COLOR_VALUE); cout << warehouse3Stock << " units" << endl;
        int remaining3 = warehouse3Capacity - warehouse3Stock;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Remaining: ";
        if (remaining3 < 20) setColor(COLOR_WARNING);
        else setColor(COLOR_SUCCESS);
        cout << remaining3 << " units" << endl;
    }
    else
    {
        setColor(COLOR_SUBTEXT);
        cout << "  | Slot #" << wNum << " - EMPTY                           |" << endl;
    }

    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;
    resetColor();
}

void addWarehouse()
{
    printHeader("ADD WAREHOUSE");

    if (warehouse1Exists && warehouse2Exists && warehouse3Exists)
    {
        printError("Maximum warehouse limit reached (3 warehouses). Academic version limit.");
        pauseScreen();
        return;
    }

    int slot = 0;
    if      (!warehouse1Exists) slot = 1;
    else if (!warehouse2Exists) slot = 2;
    else if (!warehouse3Exists) slot = 3;

    int    newID;
    string newName;
    string newLocation;
    int    newCapacity;
    int    newStock;

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Warehouse ID: ";
    resetColor();
    cin >> newID;
    cin.ignore();

    if (newID <= 0)
    {
        printError("Warehouse ID must be positive.");
        pauseScreen();
        return;
    }

    if (idExistsInSlots(newID, warehouse1ID, warehouse1Exists,
                        warehouse2ID, warehouse2Exists, warehouse3ID, warehouse3Exists))
    {
        printError("Warehouse ID already exists.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Warehouse Name: ";
    resetColor();
    getline(cin, newName);

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Warehouse Location: ";
    resetColor();
    getline(cin, newLocation);

    if (isBlank(newName) || isBlank(newLocation))
    {
        printError("Warehouse name and location cannot be blank.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Storage Capacity (units): ";
    resetColor();
    cin >> newCapacity;
    cin.ignore();

    if (newCapacity <= 0)
    {
        printError("Capacity must be greater than zero.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Current Available Stock: ";
    resetColor();
    cin >> newStock;
    cin.ignore();

    if (newStock < 0)
    {
        printError("Stock cannot be negative.");
        pauseScreen();
        return;
    }

    if (newStock > newCapacity)
    {
        printError("Stock cannot exceed capacity.");
        pauseScreen();
        return;
    }

    // Store in correct slot
    if (slot == 1)
    {
        warehouse1ID       = newID;
        warehouse1Name     = newName;
        warehouse1Location = newLocation;
        warehouse1Capacity = newCapacity;
        warehouse1Stock    = newStock;
        warehouse1Exists   = true;
    }
    else if (slot == 2)
    {
        warehouse2ID       = newID;
        warehouse2Name     = newName;
        warehouse2Location = newLocation;
        warehouse2Capacity = newCapacity;
        warehouse2Stock    = newStock;
        warehouse2Exists   = true;
    }
    else if (slot == 3)
    {
        warehouse3ID       = newID;
        warehouse3Name     = newName;
        warehouse3Location = newLocation;
        warehouse3Capacity = newCapacity;
        warehouse3Stock    = newStock;
        warehouse3Exists   = true;
    }

    int remaining = newCapacity - newStock;
    printSuccess("Warehouse added successfully!");
    setColor(COLOR_VALUE);
    cout << "  Remaining Capacity: " << remaining << " units" << endl;
    resetColor();

    pauseScreen();
}

void viewWarehouses()
{
    printHeader("ALL WAREHOUSES");

    if (countActiveWarehouses() == 0)
    {
        printInfo("No warehouses added yet.");
        pauseScreen();
        return;
    }

    displayWarehouseInfo(1);
    cout << endl;
    displayWarehouseInfo(2);
    cout << endl;
    displayWarehouseInfo(3);

    pauseScreen();
}

void checkWarehouseCapacity()
{
    printHeader("WAREHOUSE CAPACITY CHECK");

    if (countActiveWarehouses() == 0)
    {
        printInfo("No warehouses to check.");
        pauseScreen();
        return;
    }

    const int CAPACITY_ALERT = 90;  // Alert if 90% or more full

    bool anyAlert = false;

    if (warehouse1Exists)
    {
        int used1 = warehouse1Stock;
        int cap1  = warehouse1Capacity;
        int pct1  = (cap1 > 0) ? (used1 * 100 / cap1) : 0;
        setColor(COLOR_MENU_ITEM);
        cout << "  " << warehouse1Name << " - " << pct1 << "% used";
        if (pct1 >= CAPACITY_ALERT)
        {
            setColor(COLOR_WARNING);
            cout << " [NEAR FULL]";
            anyAlert = true;
        }
        cout << endl;
        resetColor();
    }

    if (warehouse2Exists)
    {
        int used2 = warehouse2Stock;
        int cap2  = warehouse2Capacity;
        int pct2  = (cap2 > 0) ? (used2 * 100 / cap2) : 0;
        setColor(COLOR_MENU_ITEM);
        cout << "  " << warehouse2Name << " - " << pct2 << "% used";
        if (pct2 >= CAPACITY_ALERT)
        {
            setColor(COLOR_WARNING);
            cout << " [NEAR FULL]";
            anyAlert = true;
        }
        cout << endl;
        resetColor();
    }

    if (warehouse3Exists)
    {
        int used3 = warehouse3Stock;
        int cap3  = warehouse3Capacity;
        int pct3  = (cap3 > 0) ? (used3 * 100 / cap3) : 0;
        setColor(COLOR_MENU_ITEM);
        cout << "  " << warehouse3Name << " - " << pct3 << "% used";
        if (pct3 >= CAPACITY_ALERT)
        {
            setColor(COLOR_WARNING);
            cout << " [NEAR FULL]";
            anyAlert = true;
        }
        cout << endl;
        resetColor();
    }

    if (!anyAlert)
    {
        printSuccess("All warehouses have adequate capacity available.");
    }

    pauseScreen();
}

// ============================================================
//   SECTION 18: SUPPLIER MODULE
// ============================================================

void displaySupplierInfo(int sNum)
{
    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;

    if (sNum == 1 && supplier1Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Supplier Slot #1                         |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID      : "; setColor(COLOR_VALUE); cout << supplier1ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name    : "; setColor(COLOR_VALUE); cout << supplier1Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Contact : "; setColor(COLOR_VALUE); cout << supplier1Contact << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product : "; setColor(COLOR_VALUE); cout << supplier1Product << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Price   : "; setColor(COLOR_VALUE); cout << "PKR " << supplier1Price << endl;
    }
    else if (sNum == 2 && supplier2Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Supplier Slot #2                         |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID      : "; setColor(COLOR_VALUE); cout << supplier2ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name    : "; setColor(COLOR_VALUE); cout << supplier2Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Contact : "; setColor(COLOR_VALUE); cout << supplier2Contact << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product : "; setColor(COLOR_VALUE); cout << supplier2Product << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Price   : "; setColor(COLOR_VALUE); cout << "PKR " << supplier2Price << endl;
    }
    else if (sNum == 3 && supplier3Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Supplier Slot #3                         |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID      : "; setColor(COLOR_VALUE); cout << supplier3ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name    : "; setColor(COLOR_VALUE); cout << supplier3Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Contact : "; setColor(COLOR_VALUE); cout << supplier3Contact << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product : "; setColor(COLOR_VALUE); cout << supplier3Product << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Price   : "; setColor(COLOR_VALUE); cout << "PKR " << supplier3Price << endl;
    }
    else
    {
        setColor(COLOR_SUBTEXT);
        cout << "  | Slot #" << sNum << " - EMPTY                           |" << endl;
    }

    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;
    resetColor();
}

void addSupplier()
{
    printHeader("ADD SUPPLIER");

    if (supplier1Exists && supplier2Exists && supplier3Exists)
    {
        printError("Maximum supplier limit (3) reached.");
        pauseScreen();
        return;
    }

    int slot = 0;
    if      (!supplier1Exists) slot = 1;
    else if (!supplier2Exists) slot = 2;
    else if (!supplier3Exists) slot = 3;

    int    newID;
    string newName;
    string newContact;
    string newProduct;
    double newPrice;

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Supplier ID: ";
    resetColor();
    cin >> newID;
    cin.ignore();

    if (newID <= 0)
    {
        printError("Supplier ID must be positive.");
        pauseScreen();
        return;
    }

    if (idExistsInSlots(newID, supplier1ID, supplier1Exists,
                        supplier2ID, supplier2Exists, supplier3ID, supplier3Exists))
    {
        printError("Supplier ID already exists.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Supplier Name: ";
    resetColor();
    getline(cin, newName);

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Contact Number: ";
    resetColor();
    getline(cin, newContact);

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Supplied Product: ";
    resetColor();
    getline(cin, newProduct);

    if (isBlank(newName) || isBlank(newContact) || isBlank(newProduct))
    {
        printError("Supplier name, contact, and supplied product cannot be blank.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Unit Price (PKR): ";
    resetColor();
    cin >> newPrice;
    cin.ignore();

    if (newPrice < 0)
    {
        printError("Price cannot be negative.");
        pauseScreen();
        return;
    }

    if (slot == 1)
    {
        supplier1ID      = newID;
        supplier1Name    = newName;
        supplier1Contact = newContact;
        supplier1Product = newProduct;
        supplier1Price   = newPrice;
        supplier1Exists  = true;
    }
    else if (slot == 2)
    {
        supplier2ID      = newID;
        supplier2Name    = newName;
        supplier2Contact = newContact;
        supplier2Product = newProduct;
        supplier2Price   = newPrice;
        supplier2Exists  = true;
    }
    else if (slot == 3)
    {
        supplier3ID      = newID;
        supplier3Name    = newName;
        supplier3Contact = newContact;
        supplier3Product = newProduct;
        supplier3Price   = newPrice;
        supplier3Exists  = true;
    }

    cout << endl;
setColor(COLOR_SUCCESS);
cout << "  [SUCCESS] Supplier added successfully in Slot #" << slot << "!" << endl;
resetColor();
    pauseScreen();
}

void viewSuppliers()
{
    printHeader("ALL SUPPLIERS");

    if (countActiveSuppliers() == 0)
    {
        printInfo("No suppliers added yet.");
        pauseScreen();
        return;
    }

    displaySupplierInfo(1);
    cout << endl;
    displaySupplierInfo(2);
    cout << endl;
    displaySupplierInfo(3);

    pauseScreen();
}

// ============================================================
//   SECTION 19: PROCUREMENT MODULE
// ============================================================

void displayPOInfo(int poNum)
{
    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;

    if (poNum == 1 && po1Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Purchase Order #1                        |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | PO ID       : "; setColor(COLOR_VALUE); cout << po1ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Supplier ID : "; setColor(COLOR_VALUE); cout << po1SupplierID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product ID  : "; setColor(COLOR_VALUE); cout << po1ProductID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity    : "; setColor(COLOR_VALUE); cout << po1Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Unit Price  : "; setColor(COLOR_VALUE); cout << "PKR " << po1UnitPrice << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Cost  : "; setColor(COLOR_VALUE); cout << "PKR " << po1TotalCost << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (po1Status == "Received") setColor(COLOR_SUCCESS);
        else if (po1Status == "Cancelled") setColor(COLOR_ERROR);
        else setColor(COLOR_WARNING);
        cout << po1Status << endl;
    }
    else if (poNum == 2 && po2Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Purchase Order #2                        |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | PO ID       : "; setColor(COLOR_VALUE); cout << po2ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Supplier ID : "; setColor(COLOR_VALUE); cout << po2SupplierID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product ID  : "; setColor(COLOR_VALUE); cout << po2ProductID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity    : "; setColor(COLOR_VALUE); cout << po2Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Unit Price  : "; setColor(COLOR_VALUE); cout << "PKR " << po2UnitPrice << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Cost  : "; setColor(COLOR_VALUE); cout << "PKR " << po2TotalCost << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (po2Status == "Received") setColor(COLOR_SUCCESS);
        else if (po2Status == "Cancelled") setColor(COLOR_ERROR);
        else setColor(COLOR_WARNING);
        cout << po2Status << endl;
    }
    else if (poNum == 3 && po3Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Purchase Order #3                        |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | PO ID       : "; setColor(COLOR_VALUE); cout << po3ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Supplier ID : "; setColor(COLOR_VALUE); cout << po3SupplierID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product ID  : "; setColor(COLOR_VALUE); cout << po3ProductID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity    : "; setColor(COLOR_VALUE); cout << po3Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Unit Price  : "; setColor(COLOR_VALUE); cout << "PKR " << po3UnitPrice << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Cost  : "; setColor(COLOR_VALUE); cout << "PKR " << po3TotalCost << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (po3Status == "Received") setColor(COLOR_SUCCESS);
        else if (po3Status == "Cancelled") setColor(COLOR_ERROR);
        else setColor(COLOR_WARNING);
        cout << po3Status << endl;
    }
    else
    {
        setColor(COLOR_SUBTEXT);
        cout << "  | Slot #" << poNum << " - EMPTY                           |" << endl;
    }

    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;
    resetColor();
}

void createPurchaseOrder()
{
    printHeader("CREATE PURCHASE ORDER");

    if (po1Exists && po2Exists && po3Exists)
    {
        printError("Maximum purchase order limit (3) reached.");
        pauseScreen();
        return;
    }

    int slot = 0;
    if      (!po1Exists) slot = 1;
    else if (!po2Exists) slot = 2;
    else if (!po3Exists) slot = 3;

    int    newID;
    int    newSupplierID;
    int    newProductID;
    int    newQty;
    double newUnitPrice;

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Purchase Order ID: ";
    resetColor();
    cin >> newID;
    cin.ignore();

    if (newID <= 0)
    {
        printError("PO ID must be positive.");
        pauseScreen();
        return;
    }

    if (purchaseOrderIdExists(newID))
    {
        printError("Purchase Order ID already exists.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Supplier ID: ";
    resetColor();
    cin >> newSupplierID;
    cin.ignore();

    if (!supplierIdExists(newSupplierID))
    {
        printError("Supplier ID does not exist. Add or select a registered supplier.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Product ID: ";
    resetColor();
    cin >> newProductID;
    cin.ignore();

    if (!productIdExists(newProductID))
    {
        printError("Product ID does not exist. Add or select a registered product.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Quantity to Order: ";
    resetColor();
    cin >> newQty;
    cin.ignore();

    if (newQty <= 0)
    {
        printError("Quantity must be greater than zero.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Unit Price (PKR): ";
    resetColor();
    cin >> newUnitPrice;
    cin.ignore();

    if (newUnitPrice < 0)
    {
        printError("Price cannot be negative.");
        pauseScreen();
        return;
    }

    // Calculate total cost (basic arithmetic)
    double totalCost = newQty * newUnitPrice;

    if (slot == 1)
    {
        po1ID         = newID;
        po1SupplierID = newSupplierID;
        po1ProductID  = newProductID;
        po1Quantity   = newQty;
        po1UnitPrice  = newUnitPrice;
        po1TotalCost  = totalCost;
        po1Status     = "Pending";
        po1Exists     = true;
    }
    else if (slot == 2)
    {
        po2ID         = newID;
        po2SupplierID = newSupplierID;
        po2ProductID  = newProductID;
        po2Quantity   = newQty;
        po2UnitPrice  = newUnitPrice;
        po2TotalCost  = totalCost;
        po2Status     = "Pending";
        po2Exists     = true;
    }
    else if (slot == 3)
    {
        po3ID         = newID;
        po3SupplierID = newSupplierID;
        po3ProductID  = newProductID;
        po3Quantity   = newQty;
        po3UnitPrice  = newUnitPrice;
        po3TotalCost  = totalCost;
        po3Status     = "Pending";
        po3Exists     = true;
    }

    printSuccess("Purchase Order created successfully!");
    setColor(COLOR_VALUE);
    cout << "  Total Purchase Cost: PKR " << totalCost << endl;
    resetColor();

    pauseScreen();
}

void viewPurchaseOrders()
{
    printHeader("ALL PURCHASE ORDERS");

    bool anyExists = po1Exists || po2Exists || po3Exists;
    if (!anyExists)
    {
        printInfo("No purchase orders created yet.");
        pauseScreen();
        return;
    }

    displayPOInfo(1);
    cout << endl;
    displayPOInfo(2);
    cout << endl;
    displayPOInfo(3);

    cout << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Procurement Cost: ";
    setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalProcurementCost() << endl;
    resetColor();

    pauseScreen();
}

void updatePOStatus()
{
    printHeader("UPDATE PURCHASE ORDER STATUS");

    bool anyExists = po1Exists || po2Exists || po3Exists;
    if (!anyExists)
    {
        printInfo("No purchase orders to update.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Select PO to update:" << endl;
    if (po1Exists) cout << "  [1] PO #" << po1ID << " - Status: " << po1Status << endl;
    if (po2Exists) cout << "  [2] PO #" << po2ID << " - Status: " << po2Status << endl;
    if (po3Exists) cout << "  [3] PO #" << po3ID << " - Status: " << po3Status << endl;
    cout << endl;

    setColor(COLOR_BORDER);
    cout << "  Select slot (1-3): ";
    resetColor();
    int slot;
    cin >> slot;
    cin.ignore();

    if (slot < 1 || slot > 3)
    {
        printError("Invalid slot.");
        pauseScreen();
        return;
    }

    cout << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Select new status:" << endl;
    cout << "  [1] Pending" << endl;
    cout << "  [2] Approved" << endl;
    cout << "  [3] Received" << endl;
    cout << "  [4] Cancelled" << endl;
    cout << endl;

    setColor(COLOR_BORDER);
    cout << "  Enter status choice: ";
    resetColor();
    int statusChoice;
    cin >> statusChoice;
    cin.ignore();

    string newStatus = "";
    if      (statusChoice == 1) newStatus = "Pending";
    else if (statusChoice == 2) newStatus = "Approved";
    else if (statusChoice == 3) newStatus = "Received";
    else if (statusChoice == 4) newStatus = "Cancelled";
    else
    {
        printError("Invalid status choice.");
        pauseScreen();
        return;
    }

    if (slot == 1 && po1Exists)      { po1Status = newStatus; }
    else if (slot == 2 && po2Exists) { po2Status = newStatus; }
    else if (slot == 3 && po3Exists) { po3Status = newStatus; }
    else
    {
        printError("Selected slot is empty.");
        pauseScreen();
        return;
    }

    printSuccess("Purchase Order status updated to: " + newStatus);
    pauseScreen();
}

// ============================================================
//   SECTION 20: CUSTOMER MODULE
// ============================================================

void displayCustomerInfo(int cNum)
{
    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;

    if (cNum == 1 && customer1Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Customer Slot #1                         |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID      : "; setColor(COLOR_VALUE); cout << customer1ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name    : "; setColor(COLOR_VALUE); cout << customer1Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Contact : "; setColor(COLOR_VALUE); cout << customer1Contact << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Address : "; setColor(COLOR_VALUE); cout << customer1Address << endl;
    }
    else if (cNum == 2 && customer2Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Customer Slot #2                         |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID      : "; setColor(COLOR_VALUE); cout << customer2ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name    : "; setColor(COLOR_VALUE); cout << customer2Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Contact : "; setColor(COLOR_VALUE); cout << customer2Contact << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Address : "; setColor(COLOR_VALUE); cout << customer2Address << endl;
    }
    else if (cNum == 3 && customer3Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Customer Slot #3                         |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | ID      : "; setColor(COLOR_VALUE); cout << customer3ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Name    : "; setColor(COLOR_VALUE); cout << customer3Name << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Contact : "; setColor(COLOR_VALUE); cout << customer3Contact << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Address : "; setColor(COLOR_VALUE); cout << customer3Address << endl;
    }
    else
    {
        setColor(COLOR_SUBTEXT);
        cout << "  | Slot #" << cNum << " - EMPTY                           |" << endl;
    }

    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;
    resetColor();
}

void registerCustomer()
{
    printHeader("REGISTER CUSTOMER");

    if (customer1Exists && customer2Exists && customer3Exists)
    {
        printError("Maximum customer limit (3) reached.");
        pauseScreen();
        return;
    }

    int slot = 0;
    if      (!customer1Exists) slot = 1;
    else if (!customer2Exists) slot = 2;
    else if (!customer3Exists) slot = 3;

    int    newID;
    string newName;
    string newContact;
    string newAddress;

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Customer ID: ";
    resetColor();
    cin >> newID;
    cin.ignore();

    if (newID <= 0)
    {
        printError("Customer ID must be positive.");
        pauseScreen();
        return;
    }

    if (idExistsInSlots(newID, customer1ID, customer1Exists,
                        customer2ID, customer2Exists, customer3ID, customer3Exists))
    {
        printError("Customer ID already exists.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Customer Name: ";
    resetColor();
    getline(cin, newName);

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Contact Number: ";
    resetColor();
    getline(cin, newContact);

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Delivery Address: ";
    resetColor();
    getline(cin, newAddress);

    if (isBlank(newName) || isBlank(newContact) || isBlank(newAddress))
    {
        printError("Customer name, contact, and delivery address cannot be blank.");
        pauseScreen();
        return;
    }

    if (slot == 1)
    {
        customer1ID      = newID;
        customer1Name    = newName;
        customer1Contact = newContact;
        customer1Address = newAddress;
        customer1Exists  = true;
    }
    else if (slot == 2)
    {
        customer2ID      = newID;
        customer2Name    = newName;
        customer2Contact = newContact;
        customer2Address = newAddress;
        customer2Exists  = true;
    }
    else if (slot == 3)
    {
        customer3ID      = newID;
        customer3Name    = newName;
        customer3Contact = newContact;
        customer3Address = newAddress;
        customer3Exists  = true;
    }

    cout << endl;
setColor(COLOR_SUCCESS);
cout << "  [SUCCESS] Customer registered successfully in Slot #" << slot << "!" << endl;
resetColor();
    pauseScreen();
}

void viewCustomers()
{
    printHeader("ALL CUSTOMERS");

    if (countActiveCustomers() == 0)
    {
        printInfo("No customers registered yet.");
        pauseScreen();
        return;
    }

    displayCustomerInfo(1);
    cout << endl;
    displayCustomerInfo(2);
    cout << endl;
    displayCustomerInfo(3);

    pauseScreen();
}

// ============================================================
//   SECTION 21: SALES / ORDER MODULE
// ============================================================

void displayOrderInfo(int oNum)
{
    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;

    if (oNum == 1 && order1Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Sales Order #1                           |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Order ID    : "; setColor(COLOR_VALUE); cout << order1ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Customer ID : "; setColor(COLOR_VALUE); cout << order1CustomerID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product ID  : "; setColor(COLOR_VALUE); cout << order1ProductID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity    : "; setColor(COLOR_VALUE); cout << order1Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Unit Price  : "; setColor(COLOR_VALUE); cout << "PKR " << order1UnitPrice << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Value : "; setColor(COLOR_VALUE); cout << "PKR " << order1TotalValue << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (order1Status == "Confirmed") setColor(COLOR_SUCCESS);
        else if (order1Status == "Cancelled") setColor(COLOR_ERROR);
        else setColor(COLOR_WARNING);
        cout << order1Status << endl;
    }
    else if (oNum == 2 && order2Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Sales Order #2                           |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Order ID    : "; setColor(COLOR_VALUE); cout << order2ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Customer ID : "; setColor(COLOR_VALUE); cout << order2CustomerID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product ID  : "; setColor(COLOR_VALUE); cout << order2ProductID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity    : "; setColor(COLOR_VALUE); cout << order2Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Unit Price  : "; setColor(COLOR_VALUE); cout << "PKR " << order2UnitPrice << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Value : "; setColor(COLOR_VALUE); cout << "PKR " << order2TotalValue << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (order2Status == "Confirmed") setColor(COLOR_SUCCESS);
        else if (order2Status == "Cancelled") setColor(COLOR_ERROR);
        else setColor(COLOR_WARNING);
        cout << order2Status << endl;
    }
    else if (oNum == 3 && order3Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Sales Order #3                           |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Order ID    : "; setColor(COLOR_VALUE); cout << order3ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Customer ID : "; setColor(COLOR_VALUE); cout << order3CustomerID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Product ID  : "; setColor(COLOR_VALUE); cout << order3ProductID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Quantity    : "; setColor(COLOR_VALUE); cout << order3Quantity << " units" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Unit Price  : "; setColor(COLOR_VALUE); cout << "PKR " << order3UnitPrice << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Total Value : "; setColor(COLOR_VALUE); cout << "PKR " << order3TotalValue << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (order3Status == "Confirmed") setColor(COLOR_SUCCESS);
        else if (order3Status == "Cancelled") setColor(COLOR_ERROR);
        else setColor(COLOR_WARNING);
        cout << order3Status << endl;
    }
    else
    {
        setColor(COLOR_SUBTEXT);
        cout << "  | Slot #" << oNum << " - EMPTY                           |" << endl;
    }

    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;
    resetColor();
}

void createSalesOrder()
{
    printHeader("CREATE SALES ORDER");

    if (order1Exists && order2Exists && order3Exists)
    {
        printError("Maximum sales order limit (3) reached.");
        pauseScreen();
        return;
    }

    // Need at least one product and customer
    if (countActiveProducts() == 0)
    {
        printError("No products available. Add products to Inventory first.");
        pauseScreen();
        return;
    }

    if (countActiveCustomers() == 0)
    {
        printError("No customers registered. Register a customer first.");
        pauseScreen();
        return;
    }

    int slot = 0;
    if      (!order1Exists) slot = 1;
    else if (!order2Exists) slot = 2;
    else if (!order3Exists) slot = 3;

    int    newOrderID;
    int    newCustID;
    int    newProdID;
    int    newQty;
    double newUnitPrice;

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Order ID: ";
    resetColor();
    cin >> newOrderID;
    cin.ignore();

    if (newOrderID <= 0)
    {
        printError("Order ID must be positive.");
        pauseScreen();
        return;
    }

    if (idExistsInSlots(newOrderID, order1ID, order1Exists,
                        order2ID, order2Exists, order3ID, order3Exists))
    {
        printError("Sales Order ID already exists.");
        pauseScreen();
        return;
    }

    // Show customers
    setColor(COLOR_SUBTEXT);
    cout << "  Available Customers:" << endl;
    if (customer1Exists) cout << "  ID: " << customer1ID << " - " << customer1Name << endl;
    if (customer2Exists) cout << "  ID: " << customer2ID << " - " << customer2Name << endl;
    if (customer3Exists) cout << "  ID: " << customer3ID << " - " << customer3Name << endl;
    resetColor();

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Customer ID: ";
    resetColor();
    cin >> newCustID;
    cin.ignore();

    if (!customerIdExists(newCustID))
    {
        printError("Customer ID does not exist. Register or select a customer first.");
        pauseScreen();
        return;
    }

    // Show products
    setColor(COLOR_SUBTEXT);
    cout << "  Available Products:" << endl;
    if (product1Exists) cout << "  ID: " << product1ID << " - " << product1Name << " (Stock: " << product1Quantity << ")" << endl;
    if (product2Exists) cout << "  ID: " << product2ID << " - " << product2Name << " (Stock: " << product2Quantity << ")" << endl;
    if (product3Exists) cout << "  ID: " << product3ID << " - " << product3Name << " (Stock: " << product3Quantity << ")" << endl;
    resetColor();

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Product ID: ";
    resetColor();
    cin >> newProdID;
    cin.ignore();

    if (!productIdExists(newProdID))
    {
        printError("Product ID does not exist. Add or select a product first.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Quantity: ";
    resetColor();
    cin >> newQty;
    cin.ignore();

    if (newQty <= 0)
    {
        printError("Quantity must be greater than zero.");
        pauseScreen();
        return;
    }

    // Check stock availability for the selected product
    bool stockOK = false;
    if (product1Exists && product1ID == newProdID && product1Quantity >= newQty)
        stockOK = true;
    else if (product2Exists && product2ID == newProdID && product2Quantity >= newQty)
        stockOK = true;
    else if (product3Exists && product3ID == newProdID && product3Quantity >= newQty)
        stockOK = true;

    if (!stockOK)
    {
        printError("Insufficient stock for the requested quantity.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Selling Price per unit (PKR): ";
    resetColor();
    cin >> newUnitPrice;
    cin.ignore();

    if (newUnitPrice < 0)
    {
        printError("Price cannot be negative.");
        pauseScreen();
        return;
    }

    double totalValue = newQty * newUnitPrice;

    // Store order
    if (slot == 1)
    {
        order1ID         = newOrderID;
        order1CustomerID = newCustID;
        order1ProductID  = newProdID;
        order1Quantity   = newQty;
        order1UnitPrice  = newUnitPrice;
        order1TotalValue = totalValue;
        order1Status     = "Confirmed";
        order1Exists     = true;
    }
    else if (slot == 2)
    {
        order2ID         = newOrderID;
        order2CustomerID = newCustID;
        order2ProductID  = newProdID;
        order2Quantity   = newQty;
        order2UnitPrice  = newUnitPrice;
        order2TotalValue = totalValue;
        order2Status     = "Confirmed";
        order2Exists     = true;
    }
    else if (slot == 3)
    {
        order3ID         = newOrderID;
        order3CustomerID = newCustID;
        order3ProductID  = newProdID;
        order3Quantity   = newQty;
        order3UnitPrice  = newUnitPrice;
        order3TotalValue = totalValue;
        order3Status     = "Confirmed";
        order3Exists     = true;
    }

    // Deduct stock from matched product
    if (product1Exists && product1ID == newProdID)      { product1Quantity -= newQty; }
    else if (product2Exists && product2ID == newProdID) { product2Quantity -= newQty; }
    else if (product3Exists && product3ID == newProdID) { product3Quantity -= newQty; }

    printSuccess("Sales Order created and confirmed!");
    setColor(COLOR_VALUE);
    cout << "  Total Order Value: PKR " << totalValue << endl;
    cout << "  Stock has been deducted from inventory." << endl;
    resetColor();

    pauseScreen();
}

void viewSalesOrders()
{
    printHeader("ALL SALES ORDERS");

    bool anyExists = order1Exists || order2Exists || order3Exists;
    if (!anyExists)
    {
        printInfo("No sales orders created yet.");
        pauseScreen();
        return;
    }

    displayOrderInfo(1);
    cout << endl;
    displayOrderInfo(2);
    cout << endl;
    displayOrderInfo(3);

    cout << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Sales Value: ";
    setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalSalesValue() << endl;
    resetColor();

    pauseScreen();
}

// ============================================================
//   SECTION 22: SHIPMENT MODULE
// ============================================================

void displayShipmentInfo(int shNum)
{
    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;

    if (shNum == 1 && shipment1Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Shipment #1                              |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Shipment ID : "; setColor(COLOR_VALUE); cout << shipment1ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Order ID    : "; setColor(COLOR_VALUE); cout << shipment1OrderID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Destination : "; setColor(COLOR_VALUE); cout << shipment1Dest << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Distance    : "; setColor(COLOR_VALUE); cout << shipment1Distance << " km" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Trans. Cost : "; setColor(COLOR_VALUE); cout << "PKR " << shipment1TransCost << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (shipment1Status == "Delivered")         setColor(COLOR_SUCCESS);
        else if (shipment1Status == "Cancelled")    setColor(COLOR_ERROR);
        else if (shipment1Status == "In Transit")   setColor(COLOR_INFO);
        else                                        setColor(COLOR_WARNING);
        cout << shipment1Status << endl;
    }
    else if (shNum == 2 && shipment2Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Shipment #2                              |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Shipment ID : "; setColor(COLOR_VALUE); cout << shipment2ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Order ID    : "; setColor(COLOR_VALUE); cout << shipment2OrderID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Destination : "; setColor(COLOR_VALUE); cout << shipment2Dest << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Distance    : "; setColor(COLOR_VALUE); cout << shipment2Distance << " km" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Trans. Cost : "; setColor(COLOR_VALUE); cout << "PKR " << shipment2TransCost << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (shipment2Status == "Delivered")         setColor(COLOR_SUCCESS);
        else if (shipment2Status == "Cancelled")    setColor(COLOR_ERROR);
        else if (shipment2Status == "In Transit")   setColor(COLOR_INFO);
        else                                        setColor(COLOR_WARNING);
        cout << shipment2Status << endl;
    }
    else if (shNum == 3 && shipment3Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Shipment #3                              |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Shipment ID : "; setColor(COLOR_VALUE); cout << shipment3ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Order ID    : "; setColor(COLOR_VALUE); cout << shipment3OrderID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Destination : "; setColor(COLOR_VALUE); cout << shipment3Dest << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Distance    : "; setColor(COLOR_VALUE); cout << shipment3Distance << " km" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Trans. Cost : "; setColor(COLOR_VALUE); cout << "PKR " << shipment3TransCost << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Status      : ";
        if (shipment3Status == "Delivered")         setColor(COLOR_SUCCESS);
        else if (shipment3Status == "Cancelled")    setColor(COLOR_ERROR);
        else if (shipment3Status == "In Transit")   setColor(COLOR_INFO);
        else                                        setColor(COLOR_WARNING);
        cout << shipment3Status << endl;
    }
    else
    {
        setColor(COLOR_SUBTEXT);
        cout << "  | Slot #" << shNum << " - EMPTY                           |" << endl;
    }

    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;
    resetColor();
}

void createShipment()
{
    printHeader("CREATE SHIPMENT");

    if (shipment1Exists && shipment2Exists && shipment3Exists)
    {
        printError("Maximum shipment limit (3) reached.");
        pauseScreen();
        return;
    }

    int slot = 0;
    if      (!shipment1Exists) slot = 1;
    else if (!shipment2Exists) slot = 2;
    else if (!shipment3Exists) slot = 3;

    int    newShipID;
    int    newOrderID;
    string newDest;
    double newTransCost;
    double newDistance;

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Shipment ID: ";
    resetColor();
    cin >> newShipID;
    cin.ignore();

    if (newShipID <= 0)
    {
        printError("Shipment ID must be positive.");
        pauseScreen();
        return;
    }

    if (shipmentIdExists(newShipID))
    {
        printError("Shipment ID already exists.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Order ID this shipment is for: ";
    resetColor();
    cin >> newOrderID;
    cin.ignore();

    if (!salesOrderIdExists(newOrderID))
    {
        printError("Sales Order ID does not exist. Create or select an order first.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Destination: ";
    resetColor();
    getline(cin, newDest);

    if (isBlank(newDest))
    {
        printError("Shipment destination cannot be blank.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Delivery Distance (km): ";
    resetColor();
    cin >> newDistance;
    cin.ignore();

    if (newDistance < 0)
    {
        printError("Distance cannot be negative.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Transportation Cost (PKR): ";
    resetColor();
    cin >> newTransCost;
    cin.ignore();

    if (newTransCost < 0)
    {
        printError("Cost cannot be negative.");
        pauseScreen();
        return;
    }

    if (slot == 1)
    {
        shipment1ID        = newShipID;
        shipment1OrderID   = newOrderID;
        shipment1Dest      = newDest;
        shipment1Distance  = newDistance;
        shipment1TransCost = newTransCost;
        shipment1Status    = "Pending";
        shipment1Exists    = true;
    }
    else if (slot == 2)
    {
        shipment2ID        = newShipID;
        shipment2OrderID   = newOrderID;
        shipment2Dest      = newDest;
        shipment2Distance  = newDistance;
        shipment2TransCost = newTransCost;
        shipment2Status    = "Pending";
        shipment2Exists    = true;
    }
    else if (slot == 3)
    {
        shipment3ID        = newShipID;
        shipment3OrderID   = newOrderID;
        shipment3Dest      = newDest;
        shipment3Distance  = newDistance;
        shipment3TransCost = newTransCost;
        shipment3Status    = "Pending";
        shipment3Exists    = true;
    }

    printSuccess("Shipment created successfully with status: Pending");
    pauseScreen();
}

void viewShipments()
{
    printHeader("ALL SHIPMENTS");

    bool anyExists = shipment1Exists || shipment2Exists || shipment3Exists;
    if (!anyExists)
    {
        printInfo("No shipments created yet.");
        pauseScreen();
        return;
    }

    displayShipmentInfo(1);
    cout << endl;
    displayShipmentInfo(2);
    cout << endl;
    displayShipmentInfo(3);

    cout << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Pending  : " << countPendingShipments() << " shipments" << endl;
    cout << "  Delivered: " << countDeliveredShipments() << " shipments" << endl;
    resetColor();

    pauseScreen();
}

void updateShipmentStatus()
{
    printHeader("UPDATE SHIPMENT STATUS");

    bool anyExists = shipment1Exists || shipment2Exists || shipment3Exists;
    if (!anyExists)
    {
        printInfo("No shipments to update.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Select Shipment:" << endl;
    if (shipment1Exists) cout << "  [1] Shipment #" << shipment1ID << " - " << shipment1Status << endl;
    if (shipment2Exists) cout << "  [2] Shipment #" << shipment2ID << " - " << shipment2Status << endl;
    if (shipment3Exists) cout << "  [3] Shipment #" << shipment3ID << " - " << shipment3Status << endl;
    cout << endl;

    setColor(COLOR_BORDER);
    cout << "  Enter slot (1-3): ";
    resetColor();
    int slot;
    cin >> slot;
    cin.ignore();

    if (slot < 1 || slot > 3)
    {
        printError("Invalid slot.");
        pauseScreen();
        return;
    }

    cout << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Select New Status:" << endl;
    cout << "  [1] Pending" << endl;
    cout << "  [2] Processing" << endl;
    cout << "  [3] Dispatched" << endl;
    cout << "  [4] In Transit" << endl;
    cout << "  [5] Delivered" << endl;
    cout << "  [6] Cancelled" << endl;
    cout << endl;

    setColor(COLOR_BORDER);
    cout << "  Enter status (1-6): ";
    resetColor();
    int statusChoice;
    cin >> statusChoice;
    cin.ignore();

    string newStatus = "";
    if      (statusChoice == 1) newStatus = "Pending";
    else if (statusChoice == 2) newStatus = "Processing";
    else if (statusChoice == 3) newStatus = "Dispatched";
    else if (statusChoice == 4) newStatus = "In Transit";
    else if (statusChoice == 5) newStatus = "Delivered";
    else if (statusChoice == 6) newStatus = "Cancelled";
    else
    {
        printError("Invalid status choice.");
        pauseScreen();
        return;
    }

    if      (slot == 1 && shipment1Exists) { shipment1Status = newStatus; }
    else if (slot == 2 && shipment2Exists) { shipment2Status = newStatus; }
    else if (slot == 3 && shipment3Exists) { shipment3Status = newStatus; }
    else
    {
        printError("Selected slot is empty.");
        pauseScreen();
        return;
    }

    printSuccess("Shipment status updated to: " + newStatus);
    pauseScreen();
}

// ============================================================
//   SECTION 23: TRANSPORT MODULE
// ============================================================

void displayVehicleInfo(int vNum)
{
    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;

    if (vNum == 1 && vehicle1Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Vehicle Slot #1                          |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Vehicle ID  : "; setColor(COLOR_VALUE); cout << vehicle1ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Reg. Number : "; setColor(COLOR_VALUE); cout << vehicle1Reg << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Driver      : "; setColor(COLOR_VALUE); cout << vehicle1Driver << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Capacity    : "; setColor(COLOR_VALUE); cout << vehicle1Capacity << " tons" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Fuel/km     : "; setColor(COLOR_VALUE); cout << vehicle1FuelPerKm << " liters" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Distance    : "; setColor(COLOR_VALUE); cout << vehicle1Distance << " km" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Fuel Est.   : "; setColor(COLOR_VALUE); cout << vehicle1FuelEstimate << " liters" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Trans. Cost : "; setColor(COLOR_VALUE); cout << "PKR " << vehicle1TransCost << endl;
    }
    else if (vNum == 2 && vehicle2Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Vehicle Slot #2                          |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Vehicle ID  : "; setColor(COLOR_VALUE); cout << vehicle2ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Reg. Number : "; setColor(COLOR_VALUE); cout << vehicle2Reg << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Driver      : "; setColor(COLOR_VALUE); cout << vehicle2Driver << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Capacity    : "; setColor(COLOR_VALUE); cout << vehicle2Capacity << " tons" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Fuel/km     : "; setColor(COLOR_VALUE); cout << vehicle2FuelPerKm << " liters" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Distance    : "; setColor(COLOR_VALUE); cout << vehicle2Distance << " km" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Fuel Est.   : "; setColor(COLOR_VALUE); cout << vehicle2FuelEstimate << " liters" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Trans. Cost : "; setColor(COLOR_VALUE); cout << "PKR " << vehicle2TransCost << endl;
    }
    else if (vNum == 3 && vehicle3Exists)
    {
        setColor(COLOR_TITLE);
        cout << "  | Vehicle Slot #3                          |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +------------------------------------------+" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Vehicle ID  : "; setColor(COLOR_VALUE); cout << vehicle3ID << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Reg. Number : "; setColor(COLOR_VALUE); cout << vehicle3Reg << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Driver      : "; setColor(COLOR_VALUE); cout << vehicle3Driver << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Capacity    : "; setColor(COLOR_VALUE); cout << vehicle3Capacity << " tons" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Fuel/km     : "; setColor(COLOR_VALUE); cout << vehicle3FuelPerKm << " liters" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Distance    : "; setColor(COLOR_VALUE); cout << vehicle3Distance << " km" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Fuel Est.   : "; setColor(COLOR_VALUE); cout << vehicle3FuelEstimate << " liters" << endl;
        setColor(COLOR_MENU_ITEM);
        cout << "  | Trans. Cost : "; setColor(COLOR_VALUE); cout << "PKR " << vehicle3TransCost << endl;
    }
    else
    {
        setColor(COLOR_SUBTEXT);
        cout << "  | Slot #" << vNum << " - EMPTY                           |" << endl;
    }

    setColor(COLOR_BORDER);
    cout << "  +------------------------------------------+" << endl;
    resetColor();
}

void addVehicle()
{
    printHeader("ADD VEHICLE");

    if (vehicle1Exists && vehicle2Exists && vehicle3Exists)
    {
        printError("Maximum vehicle limit (3) reached.");
        pauseScreen();
        return;
    }

    int slot = 0;
    if      (!vehicle1Exists) slot = 1;
    else if (!vehicle2Exists) slot = 2;
    else if (!vehicle3Exists) slot = 3;

    int    newID;
    string newReg;
    string newDriver;
    double newCapacity;
    double newFuelPerKm;
    double newDistance;

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Vehicle ID: ";
    resetColor();
    cin >> newID;
    cin.ignore();

    if (newID <= 0)
    {
        printError("Vehicle ID must be positive.");
        pauseScreen();
        return;
    }

    if (vehicleIdExists(newID))
    {
        printError("Vehicle ID already exists.");
        pauseScreen();
        return;
    }

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Registration Number: ";
    resetColor();
    getline(cin, newReg);

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Driver Name: ";
    resetColor();
    getline(cin, newDriver);

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Vehicle Capacity (tons): ";
    resetColor();
    cin >> newCapacity;
    cin.ignore();

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Fuel Consumption (liters per km): ";
    resetColor();
    cin >> newFuelPerKm;
    cin.ignore();

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter Travel Distance (km): ";
    resetColor();
    cin >> newDistance;
    cin.ignore();

    if (isBlank(newReg) || isBlank(newDriver))
    {
        printError("Vehicle registration and driver name cannot be blank.");
        pauseScreen();
        return;
    }

    if (newDistance < 0 || newFuelPerKm < 0 || newCapacity <= 0)
    {
        printError("Capacity must be positive; fuel consumption and distance cannot be negative.");
        pauseScreen();
        return;
    }

    // Calculate estimated fuel consumption (basic arithmetic)
    double fuelEstimate = newFuelPerKm * newDistance;

    // Cost = fuel consumption * PKR 300 per liter (fuel price constant)
    const double FUEL_PRICE_PER_LITER = 300.0;
    double transCost = fuelEstimate * FUEL_PRICE_PER_LITER;

    if (slot == 1)
    {
        vehicle1ID           = newID;
        vehicle1Reg          = newReg;
        vehicle1Driver       = newDriver;
        vehicle1Capacity     = newCapacity;
        vehicle1FuelPerKm    = newFuelPerKm;
        vehicle1Distance     = newDistance;
        vehicle1FuelEstimate = fuelEstimate;
        vehicle1TransCost    = transCost;
        vehicle1Exists       = true;
    }
    else if (slot == 2)
    {
        vehicle2ID           = newID;
        vehicle2Reg          = newReg;
        vehicle2Driver       = newDriver;
        vehicle2Capacity     = newCapacity;
        vehicle2FuelPerKm    = newFuelPerKm;
        vehicle2Distance     = newDistance;
        vehicle2FuelEstimate = fuelEstimate;
        vehicle2TransCost    = transCost;
        vehicle2Exists       = true;
    }
    else if (slot == 3)
    {
        vehicle3ID           = newID;
        vehicle3Reg          = newReg;
        vehicle3Driver       = newDriver;
        vehicle3Capacity     = newCapacity;
        vehicle3FuelPerKm    = newFuelPerKm;
        vehicle3Distance     = newDistance;
        vehicle3FuelEstimate = fuelEstimate;
        vehicle3TransCost    = transCost;
        vehicle3Exists       = true;
    }

    printSuccess("Vehicle added successfully!");
    setColor(COLOR_VALUE);
    cout << "  Estimated Fuel Needed : " << fuelEstimate << " liters" << endl;
    cout << "  Estimated Trans. Cost : PKR " << transCost
         << " (at PKR " << FUEL_PRICE_PER_LITER << "/liter)" << endl;
    resetColor();

    pauseScreen();
}

void viewVehicles()
{
    printHeader("ALL VEHICLES");

    bool anyExists = vehicle1Exists || vehicle2Exists || vehicle3Exists;
    if (!anyExists)
    {
        printInfo("No vehicles added yet.");
        pauseScreen();
        return;
    }

    displayVehicleInfo(1);
    cout << endl;
    displayVehicleInfo(2);
    cout << endl;
    displayVehicleInfo(3);

    cout << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Transport Cost: ";
    setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalTransportCost() << endl;
    resetColor();

    pauseScreen();
}

void calculateVehicleCosts()
{
    printHeader("VEHICLE COST CALCULATOR");

    setColor(COLOR_INFO);
    cout << "  Calculate transport cost for a hypothetical trip:" << endl << endl;
    resetColor();

    double fuelPerKm;
    double distance;
    double fuelPrice;

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter fuel consumption (liters/km): ";
    resetColor();
    cin >> fuelPerKm;
    cin.ignore();

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter distance (km): ";
    resetColor();
    cin >> distance;
    cin.ignore();

    setColor(COLOR_MENU_ITEM);
    cout << "  Enter fuel price per liter (PKR): ";
    resetColor();
    cin >> fuelPrice;
    cin.ignore();

    if (fuelPerKm < 0 || distance < 0 || fuelPrice < 0)
    {
        printError("Values cannot be negative.");
        pauseScreen();
        return;
    }

    // Calculations using basic arithmetic
    double totalFuel = fuelPerKm * distance;
    double totalCost = totalFuel * fuelPrice;

    cout << endl;
    setColor(COLOR_BORDER);
    for (int i = 0; i < 50; i++) cout << "-";
    cout << endl;

    setColor(COLOR_MENU_ITEM);
    cout << "  Estimated Fuel Required : ";
    setColor(COLOR_VALUE);
    cout << totalFuel << " liters" << endl;

    setColor(COLOR_MENU_ITEM);
    cout << "  Estimated Transport Cost: ";
    setColor(COLOR_VALUE);
    cout << "PKR " << totalCost << endl;

    setColor(COLOR_BORDER);
    for (int i = 0; i < 50; i++) cout << "-";
    cout << endl;
    resetColor();

    pauseScreen();
}

// ============================================================
//   SECTION 24: REPORTS MODULE
// ============================================================

void inventoryReport()
{
    printHeader("INVENTORY SUMMARY REPORT");

    setColor(COLOR_TITLE);
    cout << "  === INVENTORY SUMMARY ===" << endl << endl;
    resetColor();

    setColor(COLOR_MENU_ITEM);
    cout << "  Total Products     : "; setColor(COLOR_VALUE); cout << countActiveProducts() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Units Stock  : "; setColor(COLOR_VALUE); cout << calculateTotalInventoryQuantity() << " units" << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Inv. Value   : "; setColor(COLOR_VALUE); cout << "PKR " << calculateTotalInventoryValue() << endl;
    cout << endl;

    if (countActiveProducts() > 0)
    {
        setColor(COLOR_SUBTEXT);
        cout << "  Product Details:" << endl;
        resetColor();
        if (product1Exists)
        {
            cout << "  - " << product1Name << ": " << product1Quantity
                 << " units @ PKR " << product1Price
                 << " = PKR " << (product1Quantity * product1Price) << endl;
        }
        if (product2Exists)
        {
            cout << "  - " << product2Name << ": " << product2Quantity
                 << " units @ PKR " << product2Price
                 << " = PKR " << (product2Quantity * product2Price) << endl;
        }
        if (product3Exists)
        {
            cout << "  - " << product3Name << ": " << product3Quantity
                 << " units @ PKR " << product3Price
                 << " = PKR " << (product3Quantity * product3Price) << endl;
        }
    }

    pauseScreen();
}

void procurementReport()
{
    printHeader("PROCUREMENT SUMMARY REPORT");

    setColor(COLOR_TITLE);
    cout << "  === PROCUREMENT SUMMARY ===" << endl << endl;
    resetColor();

    bool anyExists = po1Exists || po2Exists || po3Exists;

    setColor(COLOR_MENU_ITEM);
    cout << "  Total POs Created  : "; setColor(COLOR_VALUE);
    int poCount = 0;
    if (po1Exists) poCount++;
    if (po2Exists) poCount++;
    if (po3Exists) poCount++;
    cout << poCount << endl;

    setColor(COLOR_MENU_ITEM);
    cout << "  Total Procurement  : "; setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalProcurementCost() << endl;
    cout << endl;

    if (anyExists)
    {
        setColor(COLOR_SUBTEXT);
        cout << "  Purchase Order Details:" << endl;
        resetColor();
        if (po1Exists)
            cout << "  - PO #" << po1ID << ": " << po1Quantity << " units @ PKR " << po1UnitPrice
                 << " = PKR " << po1TotalCost << " [" << po1Status << "]" << endl;
        if (po2Exists)
            cout << "  - PO #" << po2ID << ": " << po2Quantity << " units @ PKR " << po2UnitPrice
                 << " = PKR " << po2TotalCost << " [" << po2Status << "]" << endl;
        if (po3Exists)
            cout << "  - PO #" << po3ID << ": " << po3Quantity << " units @ PKR " << po3UnitPrice
                 << " = PKR " << po3TotalCost << " [" << po3Status << "]" << endl;
    }
    else
    {
        printInfo("No purchase orders on record.");
    }

    pauseScreen();
}

void salesReport()
{
    printHeader("SALES SUMMARY REPORT");

    setColor(COLOR_TITLE);
    cout << "  === SALES SUMMARY ===" << endl << endl;
    resetColor();

    int orderCount = countActiveOrders();
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Orders       : "; setColor(COLOR_VALUE); cout << orderCount << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Sales Value  : "; setColor(COLOR_VALUE); cout << "PKR " << calculateTotalSalesValue() << endl;
    cout << endl;

    if (orderCount > 0)
    {
        setColor(COLOR_SUBTEXT);
        cout << "  Order Details:" << endl;
        resetColor();
        if (order1Exists)
            cout << "  - Order #" << order1ID << ": " << order1Quantity << " units @ PKR " << order1UnitPrice
                 << " = PKR " << order1TotalValue << " [" << order1Status << "]" << endl;
        if (order2Exists)
            cout << "  - Order #" << order2ID << ": " << order2Quantity << " units @ PKR " << order2UnitPrice
                 << " = PKR " << order2TotalValue << " [" << order2Status << "]" << endl;
        if (order3Exists)
            cout << "  - Order #" << order3ID << ": " << order3Quantity << " units @ PKR " << order3UnitPrice
                 << " = PKR " << order3TotalValue << " [" << order3Status << "]" << endl;
    }
    else
    {
        printInfo("No sales orders on record.");
    }

    pauseScreen();
}

void shipmentReport()
{
    printHeader("SHIPMENT SUMMARY REPORT");

    setColor(COLOR_TITLE);
    cout << "  === SHIPMENT SUMMARY ===" << endl << endl;
    resetColor();

    setColor(COLOR_MENU_ITEM);
    cout << "  Total Shipments    : "; setColor(COLOR_VALUE); cout << countActiveShipments() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Pending            : "; setColor(COLOR_WARNING); cout << countPendingShipments() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Delivered          : "; setColor(COLOR_SUCCESS); cout << countDeliveredShipments() << endl;
    cout << endl;
    resetColor();

    bool anyExists = shipment1Exists || shipment2Exists || shipment3Exists;
    if (anyExists)
    {
        setColor(COLOR_SUBTEXT);
        cout << "  Shipment Details:" << endl;
        resetColor();
        if (shipment1Exists)
            cout << "  - Shipment #" << shipment1ID << " to " << shipment1Dest
                 << " | " << shipment1Distance << " km | PKR " << shipment1TransCost
                 << " [" << shipment1Status << "]" << endl;
        if (shipment2Exists)
            cout << "  - Shipment #" << shipment2ID << " to " << shipment2Dest
                 << " | " << shipment2Distance << " km | PKR " << shipment2TransCost
                 << " [" << shipment2Status << "]" << endl;
        if (shipment3Exists)
            cout << "  - Shipment #" << shipment3ID << " to " << shipment3Dest
                 << " | " << shipment3Distance << " km | PKR " << shipment3TransCost
                 << " [" << shipment3Status << "]" << endl;
    }
    else
    {
        printInfo("No shipments on record.");
    }

    pauseScreen();
}

void warehouseReport()
{
    printHeader("WAREHOUSE SUMMARY REPORT");

    setColor(COLOR_TITLE);
    cout << "  === WAREHOUSE SUMMARY ===" << endl << endl;
    resetColor();

    int warehouseCount = countActiveWarehouses();
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Warehouses   : "; setColor(COLOR_VALUE); cout << warehouseCount << endl;
    cout << endl;

    if (warehouseCount > 0)
    {
        setColor(COLOR_SUBTEXT);
        cout << "  Warehouse Details:" << endl;
        resetColor();
        if (warehouse1Exists)
        {
            int used1 = warehouse1Stock;
            int cap1  = warehouse1Capacity;
            int pct1  = (cap1 > 0) ? (used1 * 100 / cap1) : 0;
            cout << "  - " << warehouse1Name << " (" << warehouse1Location << "): "
                 << warehouse1Stock << "/" << warehouse1Capacity
                 << " units used (" << pct1 << "%)" << endl;
        }
        if (warehouse2Exists)
        {
            int used2 = warehouse2Stock;
            int cap2  = warehouse2Capacity;
            int pct2  = (cap2 > 0) ? (used2 * 100 / cap2) : 0;
            cout << "  - " << warehouse2Name << " (" << warehouse2Location << "): "
                 << warehouse2Stock << "/" << warehouse2Capacity
                 << " units used (" << pct2 << "%)" << endl;
        }
        if (warehouse3Exists)
        {
            int used3 = warehouse3Stock;
            int cap3  = warehouse3Capacity;
            int pct3  = (cap3 > 0) ? (used3 * 100 / cap3) : 0;
            cout << "  - " << warehouse3Name << " (" << warehouse3Location << "): "
                 << warehouse3Stock << "/" << warehouse3Capacity
                 << " units used (" << pct3 << "%)" << endl;
        }
    }
    else
    {
        printInfo("No warehouses on record.");
    }

    pauseScreen();
}

void transportReport()
{
    printHeader("TRANSPORTATION EXPENSE REPORT");

    setColor(COLOR_TITLE);
    cout << "  === TRANSPORT EXPENSES ===" << endl << endl;
    resetColor();

    bool anyExists = vehicle1Exists || vehicle2Exists || vehicle3Exists;
    int vCount = 0;
    if (vehicle1Exists) vCount++;
    if (vehicle2Exists) vCount++;
    if (vehicle3Exists) vCount++;

    setColor(COLOR_MENU_ITEM);
    cout << "  Total Vehicles     : "; setColor(COLOR_VALUE); cout << vCount << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Trans. Cost  : "; setColor(COLOR_VALUE);
    cout << "PKR " << calculateTotalTransportCost() << endl;
    cout << endl;

    if (anyExists)
    {
        setColor(COLOR_SUBTEXT);
        cout << "  Vehicle Details:" << endl;
        resetColor();
        if (vehicle1Exists)
            cout << "  - " << vehicle1Reg << " (" << vehicle1Driver << "): "
                 << vehicle1Distance << " km | Fuel: " << vehicle1FuelEstimate
                 << " L | Cost: PKR " << vehicle1TransCost << endl;
        if (vehicle2Exists)
            cout << "  - " << vehicle2Reg << " (" << vehicle2Driver << "): "
                 << vehicle2Distance << " km | Fuel: " << vehicle2FuelEstimate
                 << " L | Cost: PKR " << vehicle2TransCost << endl;
        if (vehicle3Exists)
            cout << "  - " << vehicle3Reg << " (" << vehicle3Driver << "): "
                 << vehicle3Distance << " km | Fuel: " << vehicle3FuelEstimate
                 << " L | Cost: PKR " << vehicle3TransCost << endl;
    }
    else
    {
        printInfo("No vehicles on record.");
    }

    pauseScreen();
}

void fullLogisticsReport()
{
    printHeader("FULL LOGISTICS COST REPORT");

    setColor(COLOR_TITLE);
    cout << "  === COMPLETE LOGISTICS SUMMARY ===" << endl << endl;
    resetColor();

    // All KPIs
    setColor(COLOR_MENU_ITEM);
    cout << "  Products           : "; setColor(COLOR_VALUE); cout << countActiveProducts() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Warehouses         : "; setColor(COLOR_VALUE); cout << countActiveWarehouses() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Suppliers          : "; setColor(COLOR_VALUE); cout << countActiveSuppliers() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Customers          : "; setColor(COLOR_VALUE); cout << countActiveCustomers() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Orders             : "; setColor(COLOR_VALUE); cout << countActiveOrders() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Shipments          : "; setColor(COLOR_VALUE); cout << countActiveShipments() << endl;
    cout << endl;

    // Financials
    setColor(COLOR_BORDER);
    for (int i = 0; i < 50; i++) cout << "=";
    cout << endl;

    setColor(COLOR_MENU_ITEM);
    cout << "  Inventory Value    : "; setColor(COLOR_VALUE); cout << "PKR " << calculateTotalInventoryValue() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Total Sales        : "; setColor(COLOR_VALUE); cout << "PKR " << calculateTotalSalesValue() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Procurement Cost   : "; setColor(COLOR_VALUE); cout << "PKR " << calculateTotalProcurementCost() << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "  Transport Cost     : "; setColor(COLOR_VALUE); cout << "PKR " << calculateTotalTransportCost() << endl;
    cout << endl;

    setColor(COLOR_BORDER);
    for (int i = 0; i < 50; i++) cout << "-";
    cout << endl;

    double totalCost   = calculateTotalLogisticsCost();
    double totalSales  = calculateTotalSalesValue();
    double netProfit   = totalSales - totalCost;

    setColor(COLOR_TITLE);
    cout << "  TOTAL LOGISTICS COST: "; setColor(COLOR_WARNING);
    cout << "PKR " << totalCost << endl;

    setColor(COLOR_TITLE);
    cout << "  NET PROFIT/LOSS     : ";
    if (netProfit >= 0)
    {
        setColor(COLOR_SUCCESS);
        cout << "PKR " << netProfit << " (PROFIT)" << endl;
    }
    else
    {
        setColor(COLOR_ERROR);
        cout << "PKR " << netProfit << " (LOSS)" << endl;
    }

    setColor(COLOR_BORDER);
    for (int i = 0; i < 50; i++) cout << "=";
    cout << endl;
    resetColor();

    pauseScreen();
}

// ============================================================
//   SECTION 25: MAIN FUNCTION - Program Entry Point
// ============================================================

int main()
{
    // Set console window title
    // Window title set via ANSI escape (optional)
    cout << "\033]0;Z2A Logistics Management System\007";

    bool running = true;  // Controls the main application loop

    // --- Splash Screen ---
    clearScreen();
    setColor(COLOR_BORDER);
    cout << endl << endl;
    for (int i = 0; i < 76; i++) cout << "=";
    cout << endl;
    setColor(COLOR_HEADER);
    cout << "       LOGISTICS & SUPPLY CHAIN MANAGEMENT SYSTEM" << endl;
    setColor(COLOR_SUBTEXT);
    cout << "              Academic Project - Basic C++ Implementation" << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "       Developed by: Z2A Logistics" << endl;
    setColor(COLOR_BORDER);
    for (int i = 0; i < 76; i++) cout << "=";
    cout << endl << endl;
    setColor(COLOR_SUBTEXT);
    cout << "   NOTE: This system stores up to 3 records per module." << endl;
    cout << "   Data is session-only (no file storage - academic limitation)." << endl;
    cout << "   Concepts used: variables, functions, loops, conditions, switch." << endl << endl;
    resetColor();
    pauseScreen();

    // --- Main Application Loop ---
    // Uses do-while so the menu always shows at least once
    do
    {
        printHeader("MAIN MENU - NAVIGATION");

        // Sidebar-style navigation menu
        setColor(COLOR_BORDER);
        cout << "  +---------------------------------------------+" << endl;
        setColor(COLOR_TITLE);
        cout << "  |        SYSTEM MODULES                       |" << endl;
        setColor(COLOR_BORDER);
        cout << "  +---------------------------------------------+" << endl;

        setColor(COLOR_MENU_ITEM);
        cout << "  |  [1]  Dashboard Overview                    |" << endl;
        cout << "  |  [2]  Inventory Management                  |" << endl;
        cout << "  |  [3]  Warehouse Management                  |" << endl;
        cout << "  |  [4]  Supplier Management                   |" << endl;
        cout << "  |  [5]  Procurement Management                |" << endl;
        cout << "  |  [6]  Customer Management                   |" << endl;
        cout << "  |  [7]  Sales & Order Management              |" << endl;
        cout << "  |  [8]  Logistics & Shipment Management       |" << endl;
        cout << "  |  [9]  Transport Management                  |" << endl;
        cout << "  |  [10] Reports & Analytics                   |" << endl;

        setColor(COLOR_BORDER);
        cout << "  +---------------------------------------------+" << endl;

        setColor(COLOR_WARNING);
        cout << "  |  [0]  EXIT SYSTEM                           |" << endl;

        setColor(COLOR_BORDER);
        cout << "  +---------------------------------------------+" << endl;

        cout << endl;

        // Show live dashboard counters on main menu
        setColor(COLOR_SUBTEXT);
        cout << "  Quick Stats: ";
        setColor(COLOR_VALUE);
        cout << countActiveProducts() << " Products | ";
        cout << countActiveOrders() << " Orders | ";
        cout << countActiveShipments() << " Shipments | ";
        cout << countActiveCustomers() << " Customers";
        cout << endl << endl;
        resetColor();

        setColor(COLOR_BORDER);
        cout << "  Enter your choice (0-10): ";
        resetColor();

        int choice;
        cin >> choice;
        cin.ignore();

        // Input validation using if-else
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            printError("Invalid input. Please enter a number between 0 and 10.");
            pauseScreen();
            continue;  // Restart the loop
        }

        // Switch statement for module navigation
        switch (choice)
        {
            case 1:  displayDashboard();        break;
            case 2:  inventoryManagement();     break;
            case 3:  warehouseManagement();     break;
            case 4:  supplierManagement();      break;
            case 5:  procurementManagement();   break;
            case 6:  customerManagement();      break;
            case 7:  salesManagement();         break;
            case 8:  shipmentManagement();      break;
            case 9:  transportManagement();     break;
            case 10: generateReports();         break;
            case 0:
                // Exit confirmation
                clearScreen();
                setColor(COLOR_WARNING);
                cout << endl << "  Are you sure you want to exit? (y/n): ";
                resetColor();
                char confirm;
                cin >> confirm;
                cin.ignore();

                if (confirm == 'y' || confirm == 'Y')
                {
                    running = false;  // Set flag to exit do-while loop
                }
                break;
            default:
                printError("Invalid choice. Please enter a number between 0 and 10.");
                pauseScreen();
        }

    } while (running);  // Loop continues while running == true

    // --- Exit Screen ---
    clearScreen();
    setColor(COLOR_BORDER);
    cout << endl << endl;
    for (int i = 0; i < 60; i++) cout << "=";
    cout << endl;
    setColor(COLOR_HEADER);
    cout << "   Thank you for using the Logistics Management System" << endl;
    setColor(COLOR_MENU_ITEM);
    cout << "   Developed by: Z2A Logistics" << endl;
    setColor(COLOR_BORDER);
    for (int i = 0; i < 60; i++) cout << "=";
    cout << endl << endl;
    resetColor();

    return 0;
}
