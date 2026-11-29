#include "LegacyBridge.h"

#define main legacyLogisticsMain
#include "../LogisticsSystem_PF_Project.cpp"
#undef main

#include <QRegularExpression>
#include <sstream>

namespace
{
QString number(double value)
{
    return QString::number(value, 'f', 2);
}

QStringList row(std::initializer_list<QString> values)
{
    return QStringList(values);
}

template <typename Function>
QString captureOutput(Function function, const QStringList &inputs)
{
    std::string inputText;
    for (const QString &input : inputs)
    {
        inputText += input.toStdString();
        inputText += '\n';
    }

    std::istringstream input(inputText);
    std::ostringstream output;
    std::streambuf *oldInput = cin.rdbuf(input.rdbuf());
    std::streambuf *oldOutput = cout.rdbuf(output.rdbuf());
    cin.clear();
    cout.clear();

    function();
    cout.flush();

    cin.rdbuf(oldInput);
    cout.rdbuf(oldOutput);
    cin.clear();
    cout.clear();

    QString result = QString::fromStdString(output.str());
    result.remove(QRegularExpression("\\x1B\\[[0-9;]*[A-Za-z]"));
    result.remove(QRegularExpression("\\x1B\\][^\\x07]*\\x07"));
    return result.trimmed();
}
}

QStringList logisticsDashboardValues()
{
    return {
        QString::number(countActiveProducts()),
        QString::number(calculateTotalInventoryQuantity()),
        QString::number(countActiveOrders()),
        QString("%1 pending / %2 delivered").arg(countPendingShipments()).arg(countDeliveredShipments()),
        QString::number(countActiveSuppliers()),
        QString::number(countActiveCustomers())
    };
}

TableData logisticsModuleData(int moduleIndex)
{
    TableData data;

    switch (moduleIndex)
    {
    case 1:
        data.headers = {"ID", "Product", "Quantity", "Unit Price (PKR)", "Inventory Value (PKR)", "Stock"};
        if (product1Exists) data.rows.append(row({QString::number(product1ID), QString::fromStdString(product1Name), QString::number(product1Quantity), number(product1Price), number(product1Quantity * product1Price), product1Quantity < 10 ? "Low" : "Available"}));
        if (product2Exists) data.rows.append(row({QString::number(product2ID), QString::fromStdString(product2Name), QString::number(product2Quantity), number(product2Price), number(product2Quantity * product2Price), product2Quantity < 10 ? "Low" : "Available"}));
        if (product3Exists) data.rows.append(row({QString::number(product3ID), QString::fromStdString(product3Name), QString::number(product3Quantity), number(product3Price), number(product3Quantity * product3Price), product3Quantity < 10 ? "Low" : "Available"}));
        break;
    case 2:
        data.headers = {"ID", "Warehouse", "Location", "Capacity", "In Stock", "Remaining"};
        if (warehouse1Exists) data.rows.append(row({QString::number(warehouse1ID), QString::fromStdString(warehouse1Name), QString::fromStdString(warehouse1Location), QString::number(warehouse1Capacity), QString::number(warehouse1Stock), QString::number(warehouse1Capacity - warehouse1Stock)}));
        if (warehouse2Exists) data.rows.append(row({QString::number(warehouse2ID), QString::fromStdString(warehouse2Name), QString::fromStdString(warehouse2Location), QString::number(warehouse2Capacity), QString::number(warehouse2Stock), QString::number(warehouse2Capacity - warehouse2Stock)}));
        if (warehouse3Exists) data.rows.append(row({QString::number(warehouse3ID), QString::fromStdString(warehouse3Name), QString::fromStdString(warehouse3Location), QString::number(warehouse3Capacity), QString::number(warehouse3Stock), QString::number(warehouse3Capacity - warehouse3Stock)}));
        break;
    case 3:
        data.headers = {"ID", "Supplier", "Contact", "Product", "Unit Price (PKR)"};
        if (supplier1Exists) data.rows.append(row({QString::number(supplier1ID), QString::fromStdString(supplier1Name), QString::fromStdString(supplier1Contact), QString::fromStdString(supplier1Product), number(supplier1Price)}));
        if (supplier2Exists) data.rows.append(row({QString::number(supplier2ID), QString::fromStdString(supplier2Name), QString::fromStdString(supplier2Contact), QString::fromStdString(supplier2Product), number(supplier2Price)}));
        if (supplier3Exists) data.rows.append(row({QString::number(supplier3ID), QString::fromStdString(supplier3Name), QString::fromStdString(supplier3Contact), QString::fromStdString(supplier3Product), number(supplier3Price)}));
        break;
    case 4:
        data.headers = {"PO ID", "Supplier ID", "Product ID", "Quantity", "Unit Price (PKR)", "Total (PKR)", "Status"};
        if (po1Exists) data.rows.append(row({QString::number(po1ID), QString::number(po1SupplierID), QString::number(po1ProductID), QString::number(po1Quantity), number(po1UnitPrice), number(po1TotalCost), QString::fromStdString(po1Status)}));
        if (po2Exists) data.rows.append(row({QString::number(po2ID), QString::number(po2SupplierID), QString::number(po2ProductID), QString::number(po2Quantity), number(po2UnitPrice), number(po2TotalCost), QString::fromStdString(po2Status)}));
        if (po3Exists) data.rows.append(row({QString::number(po3ID), QString::number(po3SupplierID), QString::number(po3ProductID), QString::number(po3Quantity), number(po3UnitPrice), number(po3TotalCost), QString::fromStdString(po3Status)}));
        break;
    case 5:
        data.headers = {"ID", "Customer", "Contact", "Address"};
        if (customer1Exists) data.rows.append(row({QString::number(customer1ID), QString::fromStdString(customer1Name), QString::fromStdString(customer1Contact), QString::fromStdString(customer1Address)}));
        if (customer2Exists) data.rows.append(row({QString::number(customer2ID), QString::fromStdString(customer2Name), QString::fromStdString(customer2Contact), QString::fromStdString(customer2Address)}));
        if (customer3Exists) data.rows.append(row({QString::number(customer3ID), QString::fromStdString(customer3Name), QString::fromStdString(customer3Contact), QString::fromStdString(customer3Address)}));
        break;
    case 6:
        data.headers = {"Order ID", "Customer ID", "Product ID", "Quantity", "Unit Price (PKR)", "Total (PKR)", "Status"};
        if (order1Exists) data.rows.append(row({QString::number(order1ID), QString::number(order1CustomerID), QString::number(order1ProductID), QString::number(order1Quantity), number(order1UnitPrice), number(order1TotalValue), QString::fromStdString(order1Status)}));
        if (order2Exists) data.rows.append(row({QString::number(order2ID), QString::number(order2CustomerID), QString::number(order2ProductID), QString::number(order2Quantity), number(order2UnitPrice), number(order2TotalValue), QString::fromStdString(order2Status)}));
        if (order3Exists) data.rows.append(row({QString::number(order3ID), QString::number(order3CustomerID), QString::number(order3ProductID), QString::number(order3Quantity), number(order3UnitPrice), number(order3TotalValue), QString::fromStdString(order3Status)}));
        break;
    case 7:
        data.headers = {"Shipment ID", "Order ID", "Destination", "Distance (km)", "Cost (PKR)", "Status"};
        if (shipment1Exists) data.rows.append(row({QString::number(shipment1ID), QString::number(shipment1OrderID), QString::fromStdString(shipment1Dest), number(shipment1Distance), number(shipment1TransCost), QString::fromStdString(shipment1Status)}));
        if (shipment2Exists) data.rows.append(row({QString::number(shipment2ID), QString::number(shipment2OrderID), QString::fromStdString(shipment2Dest), number(shipment2Distance), number(shipment2TransCost), QString::fromStdString(shipment2Status)}));
        if (shipment3Exists) data.rows.append(row({QString::number(shipment3ID), QString::number(shipment3OrderID), QString::fromStdString(shipment3Dest), number(shipment3Distance), number(shipment3TransCost), QString::fromStdString(shipment3Status)}));
        break;
    case 8:
        data.headers = {"ID", "Registration", "Driver", "Capacity (tons)", "Fuel/km", "Distance (km)", "Cost (PKR)"};
        if (vehicle1Exists) data.rows.append(row({QString::number(vehicle1ID), QString::fromStdString(vehicle1Reg), QString::fromStdString(vehicle1Driver), number(vehicle1Capacity), number(vehicle1FuelPerKm), number(vehicle1Distance), number(vehicle1TransCost)}));
        if (vehicle2Exists) data.rows.append(row({QString::number(vehicle2ID), QString::fromStdString(vehicle2Reg), QString::fromStdString(vehicle2Driver), number(vehicle2Capacity), number(vehicle2FuelPerKm), number(vehicle2Distance), number(vehicle2TransCost)}));
        if (vehicle3Exists) data.rows.append(row({QString::number(vehicle3ID), QString::fromStdString(vehicle3Reg), QString::fromStdString(vehicle3Driver), number(vehicle3Capacity), number(vehicle3FuelPerKm), number(vehicle3Distance), number(vehicle3TransCost)}));
        break;
    case 9:
        data.headers = {"Metric", "Value"};
        data.rows = {
            row({"Inventory value (PKR)", number(calculateTotalInventoryValue())}),
            row({"Sales value (PKR)", number(calculateTotalSalesValue())}),
            row({"Procurement cost (PKR)", number(calculateTotalProcurementCost())}),
            row({"Transport cost (PKR)", number(calculateTotalTransportCost())}),
            row({"Logistics cost (PKR)", number(calculateTotalLogisticsCost())})
        };
        break;
    }

    return data;
}

QString runLogisticsAction(const QString &action, const QStringList &inputs)
{
    if (action == "Add Product") return captureOutput(addProduct, inputs);
    if (action == "View Products") return captureOutput(viewProducts, inputs);
    if (action == "Update Stock") return captureOutput(updateStock, inputs);
    if (action == "Low Stock Alert") return captureOutput(checkLowStock, inputs);
    if (action == "Add Warehouse") return captureOutput(addWarehouse, inputs);
    if (action == "View Warehouses") return captureOutput(viewWarehouses, inputs);
    if (action == "Check Capacity") return captureOutput(checkWarehouseCapacity, inputs);
    if (action == "Add Supplier") return captureOutput(addSupplier, inputs);
    if (action == "View Suppliers") return captureOutput(viewSuppliers, inputs);
    if (action == "Create Purchase Order") return captureOutput(createPurchaseOrder, inputs);
    if (action == "View Purchase Orders") return captureOutput(viewPurchaseOrders, inputs);
    if (action == "Update Status") return captureOutput(updatePOStatus, inputs);
    if (action == "Register Customer") return captureOutput(registerCustomer, inputs);
    if (action == "View Customers") return captureOutput(viewCustomers, inputs);
    if (action == "Create Sales Order") return captureOutput(createSalesOrder, inputs);
    if (action == "View Orders") return captureOutput(viewSalesOrders, inputs);
    if (action == "Create Shipment") return captureOutput(createShipment, inputs);
    if (action == "View Shipments") return captureOutput(viewShipments, inputs);
    if (action == "Update Shipment Status") return captureOutput(updateShipmentStatus, inputs);
    if (action == "Add Vehicle") return captureOutput(addVehicle, inputs);
    if (action == "View Vehicles") return captureOutput(viewVehicles, inputs);
    if (action == "Calculate Costs") return captureOutput(calculateVehicleCosts, inputs);
    if (action == "Inventory Report") return captureOutput(inventoryReport, inputs);
    if (action == "Procurement Report") return captureOutput(procurementReport, inputs);
    if (action == "Sales Report") return captureOutput(salesReport, inputs);
    if (action == "Shipment Report") return captureOutput(shipmentReport, inputs);
    if (action == "Warehouse Report") return captureOutput(warehouseReport, inputs);
    if (action == "Transportation Report") return captureOutput(transportReport, inputs);
    if (action == "Full Logistics Report") return captureOutput(fullLogisticsReport, inputs);
    return "Unknown action.";
}
