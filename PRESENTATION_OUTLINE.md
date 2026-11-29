# Z2A Logistics — Presentation

## Slide 1 — Title

**Z2A Logistics**  
Logistics & Supply-Chain Management System  
Programming Fundamentals — Semester 1 Final Project

**Team:** Zohaib Salman (F26CYS049) · Abuzar Alvi (F26CYS023) · Ahmed Bin Saeed (F26CYS040)

## Slide 2 — Problem and objective

- Logistics connects stock, suppliers, customers, orders, and deliveries.
- Separate manual records make it harder to review the current operation.
- Our objective: demonstrate how fundamental C++ programming can organize these related tasks in one desktop application.

## Slide 3 — What the application does

- Dashboard: products, available units, orders, shipments, suppliers, customers.
- Inventory and low-stock checks; warehouse capacity.
- Supplier records and purchase orders.
- Customers, sales orders, shipments, and delivery status.
- Vehicles, transport costs, operational reports, and basic input validation.

## Slide 4 — Modules and workflow

1. Register a customer and add a product.
2. Create a sales order for that customer and product.
3. Create a shipment for the order and update its delivery status.
4. Review the dashboard and relevant reports.

The application refreshes tables and dashboard values after successful operations.

## Slide 5 — Design and technology

- **Language:** C++17
- **Desktop interface:** Qt 6 Widgets
- **Build:** CMake
- **Architecture:** Qt window and tables → LegacyBridge → existing C++ logistics functions
- **Run:** Windows x64 app bundle with Qt runtime files included

## Slide 6 — Programming Fundamentals demonstrated

- Variables and types: `int`, `double`, `string`, `bool`
- Functions for operations, counts, calculations, and reports
- `if`/`else` and `switch` for decisions and navigation
- Loops for menus, record slots, and summaries
- Arithmetic and comparisons for totals, statuses, stock, and capacity
- Input/output through console logic and Qt dialogs

## Slide 7 — Example calculations and reports

- Inventory value: quantity × unit price, summed across products.
- Sales and procurement totals: summed order values.
- Transport and overall logistics costs: computed from locally saved records.
- Reports: inventory, procurement, sales, shipments, warehouses, transport, and full logistics.

## Slide 8 — Limitations and future work

**Current limitations**

- Up to three records in each category.
- JSON data is saved locally for the current Windows user; there is no cloud sync or automatic backup.
- Basic checks reject duplicate IDs, blank details, and missing linked records.
- No user accounts, database, or concurrent access; validation is basic rather than production-grade.

**Future work**

- Use structured collections if course rules allow; add data export and backups.
- Improve validation error messages.
- Add automated tests, backups, and access controls.

## Slide 9 — Team and closing

**Zohaib Salman** — F26CYS049  
**Abuzar Alvi** — F26CYS023  
**Ahmed Bin Saeed** — F26CYS040

**Thank you — Questions?**
