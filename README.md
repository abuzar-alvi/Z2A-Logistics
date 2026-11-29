# Z2A Logistics

**Programming Fundamentals — Semester 1 Final Project**

A C++ logistics and supply-chain management application with a Qt 6 desktop interface.

## Team

| Member | Roll number |
|---|---|
| Zohaib Salman | F26CYS049 |
| Abuzar Alvi | F26CYS023 |
| Ahmed Bin Saeed | F26CYS040 |

## Run the application (Windows)

1. Download or clone this folder to a Windows 10/11 64-bit computer.
2. Keep the `app` folder and its subfolders together.
3. Double-click **Run Z2A Logistics.bat**, or open `app\Z2A_Logistics.exe`.

The ready-to-run application and its Qt/MinGW runtime files are included. No Qt, compiler, CMake, or administrator installation is needed to run it. Do not move the EXE out of its `app` folder.

## Project contents

- `app/` — ready-to-run Windows application and its runtime dependencies.
- `source/` — C++ project source and CMake configuration.
- `PROJECT_REPORT.md` — project report.
- `PROJECT_REPORT.docx` — editable Word report.
- `PRESENTATION.pptx` — presentation slides.
- `PRESENTATION_OUTLINE.md` — slide text in a readable, GitHub-friendly format.

## Features

- Dashboard with product, stock, order, shipment, supplier, and customer counts.
- Inventory and low-stock monitoring.
- Warehouse, supplier, and purchase-order management.
- Customer and sales-order management.
- Shipment status and vehicle/transport cost management.
- Searchable tables and inventory, procurement, sales, shipment, warehouse, transport, and full logistics reports.
- Input checks reject duplicate IDs, blank required details, and orders or shipments that reference missing records.

## Data behavior and scope

This is a Programming Fundamentals demonstration, not a production database system. The app saves records as JSON under the current Windows user's application-data folder and loads them the next time it starts. Data is local to that Windows account and is not included in the GitHub repository or automatically backed up. Each record category still has a fixed capacity of three entries. A missing data file starts a new empty workspace.

## Build from source (optional)

The bundled Windows application does not need a developer toolchain. Rebuilding the source requires CMake, a C++17 compiler, and Qt 6 Core/Gui/Widgets:

```powershell
cmake -S source\QtLogisticsApp -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The CMake project links Qt 6 Widgets and includes the original C++ logic through `LegacyBridge.cpp`. See [PROJECT_REPORT.md](PROJECT_REPORT.md) for the architecture, requirements, limitations, and suggested test cases.

## Third-party runtime

Qt and MinGW runtime libraries are bundled for convenience. See [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) for licensing references.
