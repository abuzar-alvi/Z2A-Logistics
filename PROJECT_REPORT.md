# Z2A Logistics

## Programming Fundamentals — Semester 1 Final Project Report

### Project team

| Name | Roll number |
|---|---|
| Zohaib Salman | F26CYS049 |
| Abuzar Alvi | F26CYS023 |
| Ahmed Bin Saeed | F26CYS040 |

## Abstract

Z2A Logistics is a desktop demonstration of common logistics and supply-chain operations. It brings inventory, warehouse, supplier, procurement, customer, sales, shipment, transport, and reporting tasks together in one Qt-based interface. The application is implemented in C++ and demonstrates Programming Fundamentals concepts such as variables, functions, arithmetic, input/output, conditions, loops, and switch-based navigation.

The current application is intentionally small: it supports up to three records in each record category and saves its data locally for the current Windows user. Its purpose is to demonstrate core programming logic and simple desktop interaction, not to provide a shared or production database system.

## 1. Introduction

Logistics operations connect stock, suppliers, customers, orders, warehouses, vehicles, and deliveries. Keeping these details in separate manual records makes it difficult to see how one operation affects another. This project demonstrates how a basic computer program can organize related information and calculate useful totals.

The program is delivered as a Windows desktop application. The interface is built with Qt 6 Widgets, while its logistics rules and calculations are implemented in the original C++ source file.

## 2. Objectives

- Organize basic logistics operations into clear modules.
- Demonstrate fundamental C++ programming structures in a practical application.
- Calculate inventory, sales, procurement, transport, and overall logistics totals.
- Provide tables and summaries that make current session data easier to review.
- Package a Windows build with its runtime dependencies for a simple demonstration.

## 3. Scope and features

| Module | Main operations |
|---|---|
| Dashboard | Show active products, stock quantity, orders, shipment counts, suppliers, and customers |
| Inventory | Add and view products, update stock, and check low-stock items |
| Warehouses | Add and view warehouses and check storage capacity |
| Suppliers | Add and view supplier contact and product details |
| Procurement | Create purchase orders, view them, and update their status |
| Customers | Register and view customers |
| Sales and orders | Create and view customer orders and their totals |
| Shipments | Create shipments, view them, and update delivery status |
| Transport | Add and view vehicles and calculate transport costs |
| Reports | Produce inventory, procurement, sales, shipment, warehouse, transport, and combined reports |

The interface also provides searchable module tables. User input is collected through Qt dialogs; successful operations refresh the visible tables and dashboard. Core checks reject duplicate IDs, blank required text, missing supplier/customer/order references, and invalid quantity or capacity values before creating the affected record.

## 4. Requirements

### Run the supplied application

- Windows 10 or Windows 11, 64-bit.
- Keep the `app` directory and the included Qt plugin subdirectories together.
- No Qt SDK, C++ compiler, CMake, network connection, or administrator installation is required to run the bundled application.

### Rebuild the source (optional)

- CMake.
- A C++17 compiler.
- Qt 6 Core, Gui, and Widgets development packages.

The included Windows executable was built for the Windows x64 environment used for this project. The supplied runtime bundle is not a Linux or macOS build.

## 5. Design and implementation

### Architecture

The program has two principal parts:

1. **C++ logistics logic** — `source/LogisticsSystem_PF_Project.cpp` contains the data variables, calculations, operations, console functions, and reports.
2. **Qt desktop interface** — `source\QtLogisticsApp\` builds the window, dashboard, module tables, search fields, and input dialogs.

`LegacyBridge.cpp` includes the C++ logic and exposes functions that the interface calls. It captures the legacy functions' console output so the GUI can show operation results in a message box. CMake builds both parts as one Qt Widgets executable.

### Data model

The program represents products, warehouses, suppliers, customers, purchase orders, sales orders, shipments, and vehicles using individual variables for up to three entries of each category. Related values include IDs, names, quantities, prices, capacities, destinations, and statuses.

The Qt desktop app serializes these fixed slots to a versioned JSON file in the current Windows user's application-data folder. It loads a valid file at startup and atomically saves after data-changing operations. A malformed or unsupported file is preserved and reported rather than silently overwritten. The console-only entry point retains its original session-only behavior.

### Core calculations

- Inventory value = sum of each product's quantity multiplied by its unit price.
- Sales value = sum of sales-order line totals.
- Procurement cost = sum of purchase-order totals.
- Transport cost = sum of the transport costs stored on vehicle records.
- Overall logistics cost = procurement plus transport costs, as combined by the program's calculation function.

### Programming Fundamentals concepts

- **Variables and data types:** integers, floating-point values, strings, and Boolean flags store records and totals.
- **Functions:** separate operations handle record entry, display, updates, counts, and reports.
- **Selection:** `if`/`else` and `switch` statements validate choices and route operations.
- **Repetition:** loops display menus, traverse fixed record slots, and collect report data.
- **Input/output:** console streams are used by the original logic; Qt dialogs and widgets provide the desktop interaction.
- **Operators:** arithmetic and comparison operators calculate totals, compare statuses, and check stock/capacity.

## 6. Typical workflows

### Create a sales order

1. Register a customer in **Customers**.
2. Add a product in **Inventory** and set its available quantity.
3. Open **Sales & Orders** and choose **Create Sales Order**.
4. Enter an order ID, select a customer and product, then enter quantity and unit selling price.
5. Review the refreshed order table and dashboard.

### Track a shipment

1. Create a sales order.
2. Open **Shipments**, choose **Create Shipment**, and select the order.
3. Enter the destination, distance, and transport cost.
4. Use **Update Shipment Status** as delivery progresses.
5. Review shipment totals in the dashboard and reports.

### Run the application

Double-click `Run Z2A Logistics.bat` in the project folder or launch `app\Z2A_Logistics.exe`. Keep the `app` subfolders beside the executable because they contain its Qt platform and runtime libraries. No installation step is required.

## 7. Verification and test plan

The packaged CMake project was configured and built successfully with the included project's Qt 6 environment. The following focused checks are suitable for a live demonstration:

| Check | Expected result |
|---|---|
| Launch the bundled executable with its `app` directory intact | Main dashboard opens |
| Add a product with an ID, name, quantity, and price | Product appears in Inventory and dashboard totals update |
| Search a module table for a known product/customer | Matching rows remain visible |
| Update a product's stock | Updated quantity is shown and low-stock status reflects the new value |
| Create a customer, order, and shipment in sequence | Each record appears in its module table |
| Change a shipment status | The new status appears in the shipment table and report |
| Close and reopen the application | Saved records reload for the same Windows user |
| Enter a duplicate supplier ID or whitespace-only customer name | The operation is rejected and no duplicate or incomplete record is added |
| Create a purchase order, sales order, or shipment with a missing linked record | The operation is rejected; an unsuccessful sales order does not reduce stock |
| Run `ctest --test-dir build --output-on-failure` after building | Automated persistence and validation regression test passes |
| Corrupt the local JSON file, then launch | A warning appears, the file is preserved, and saving is disabled until it is repaired or removed |
| Run with a required `app` plugin/DLL missing | Application may fail to start; restore the complete `app` folder |

The CMake test target checks persistence round-tripping, automatic saves, corrupt-file protection, and representative validation failures. GUI workflows remain suitable for manual demonstration.

## 8. Limitations

- A maximum of three records per category is supported.
- Data is local to one Windows user profile; it is not synchronized to other computers or accounts, and there is no automatic backup.
- There are no user accounts, roles, network synchronization, or concurrent-user support.
- Input is collected through basic dialogs; validation covers common required fields, duplicate IDs, and record relationships, but there are no audit trails or production-grade controls.
- Reports operate on the records loaded in the current application process.

## 9. Future improvements

- Replace individual record slots with arrays, vectors, or structured record types if the course requirements allow it.
- Add import/export, backups, or database storage.
- Add broader validation coverage and clearer user-facing error details.
- Add automated unit and UI tests.
- Introduce authentication, audit history, and role-based access if the system is extended for real users.

## 10. Conclusion

Z2A Logistics demonstrates how foundational C++ concepts can be used to connect several related logistics tasks in one desktop program. The modular Qt interface makes the current-session data accessible, while the calculations and report functions show how records can support operational summaries. The fixed capacity and session-only storage are important limitations and are documented so the project can be assessed accurately.
