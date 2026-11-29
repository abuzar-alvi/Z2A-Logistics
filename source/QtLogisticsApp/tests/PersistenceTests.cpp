#include "../LegacyBridge.cpp"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <iostream>

namespace
{
bool expect(bool condition, const char *message)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << message << '\n';
        return false;
    }

    return true;
}

QString testDataFilePath()
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation))
        .filePath("logistics-data.json");
}
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    app.setApplicationName("Z2A Logistics Persistence Test");
    app.setOrganizationName("Z2A Logistics");
    QStandardPaths::setTestModeEnabled(true);

    const QString path = testDataFilePath();
    QFile::remove(path);

    QString error;
    if (!expect(loadLogisticsData(error), "a missing data file starts with an empty session"))
    {
        return 1;
    }

    product3Exists = true;
    product3ID = 303;
    product3Name = "Widget, \"XL\"";
    product3Quantity = 12;
    product3Price = 4.75;

    warehouse2Exists = true;
    warehouse2ID = 202;
    warehouse2Name = "North Depot";
    warehouse2Location = "Sector 5, Block A";
    warehouse2Capacity = 500;
    warehouse2Stock = 125;

    supplier1Exists = true;
    supplier1ID = 101;
    supplier1Name = "Supply Co.";
    supplier1Contact = "555-0101";
    supplier1Product = "Widgets";
    supplier1Price = 4.25;

    customer3Exists = true;
    customer3ID = 303;
    customer3Name = "Customer Three";
    customer3Contact = "555-0303";
    customer3Address = "12 Main Street";

    po2Exists = true;
    po2ID = 502;
    po2SupplierID = 101;
    po2ProductID = 303;
    po2Quantity = 20;
    po2UnitPrice = 4.25;
    po2TotalCost = 85.0;
    po2Status = "Approved";

    order1Exists = true;
    order1ID = 601;
    order1CustomerID = 303;
    order1ProductID = 303;
    order1Quantity = 3;
    order1UnitPrice = 6.5;
    order1TotalValue = 19.5;
    order1Status = "Processing";

    shipment3Exists = true;
    shipment3ID = 703;
    shipment3OrderID = 601;
    shipment3Dest = "12 Main Street";
    shipment3TransCost = 15.0;
    shipment3Distance = 22.5;
    shipment3Status = "In Transit";

    vehicle2Exists = true;
    vehicle2ID = 802;
    vehicle2Reg = "Z2A-802";
    vehicle2Driver = "Driver Two";
    vehicle2Capacity = 3.5;
    vehicle2FuelPerKm = 0.12;
    vehicle2Distance = 22.5;
    vehicle2FuelEstimate = 2.7;
    vehicle2TransCost = 15.0;

    runLogisticsAction("Add Product", {"404", "Saved Product", "5", "12.5"});
    if (!expect(product1Exists && product1ID == 404 && product1Name == "Saved Product",
                "a successful add action saves data automatically"))
    {
        return 1;
    }

    product1Exists = false;
    product1ID = 0;
    product1Name.clear();
    product1Quantity = 0;
    product1Price = 0.0;
    product3Exists = false;
    product3ID = 0;
    product3Name.clear();
    product3Quantity = 0;
    product3Price = 0.0;
    warehouse2Exists = false;
    warehouse2ID = 0;
    warehouse2Name.clear();
    warehouse2Location.clear();
    warehouse2Capacity = 0;
    warehouse2Stock = 0;
    supplier1Exists = false;
    supplier1ID = 0;
    supplier1Name.clear();
    supplier1Contact.clear();
    supplier1Product.clear();
    supplier1Price = 0.0;
    customer3Exists = false;
    customer3ID = 0;
    customer3Name.clear();
    customer3Contact.clear();
    customer3Address.clear();
    po2Exists = false;
    po2ID = 0;
    po2SupplierID = 0;
    po2ProductID = 0;
    po2Quantity = 0;
    po2UnitPrice = 0.0;
    po2TotalCost = 0.0;
    po2Status.clear();
    order1Exists = false;
    order1ID = 0;
    order1CustomerID = 0;
    order1ProductID = 0;
    order1Quantity = 0;
    order1UnitPrice = 0.0;
    order1TotalValue = 0.0;
    order1Status.clear();
    shipment3Exists = false;
    shipment3ID = 0;
    shipment3OrderID = 0;
    shipment3Dest.clear();
    shipment3TransCost = 0.0;
    shipment3Distance = 0.0;
    shipment3Status.clear();
    vehicle2Exists = false;
    vehicle2ID = 0;
    vehicle2Reg.clear();
    vehicle2Driver.clear();
    vehicle2Capacity = 0.0;
    vehicle2FuelPerKm = 0.0;
    vehicle2Distance = 0.0;
    vehicle2FuelEstimate = 0.0;
    vehicle2TransCost = 0.0;

    if (!expect(loadLogisticsData(error), "saved records load successfully"))
    {
        std::cerr << error.toStdString() << '\n';
        return 1;
    }

    if (!expect(product3Exists && product3ID == 303 && product3Name == "Widget, \"XL\"" &&
                product3Quantity == 12 && product3Price == 4.75,
                "product fields and quoted names round-trip") ||
        !expect(product1Exists && product1ID == 404 && product1Name == "Saved Product" &&
                product1Quantity == 5 && product1Price == 12.5,
                "automatically saved action survives reload") ||
        !expect(warehouse2Exists && warehouse2Capacity == 500 && warehouse2Stock == 125 &&
                warehouse2Location == "Sector 5, Block A",
                "warehouse fields round-trip") ||
        !expect(supplier1Exists && supplier1Price == 4.25 && supplier1Contact == "555-0101",
                "supplier fields round-trip") ||
        !expect(customer3Exists && customer3ID == 303 && customer3Address == "12 Main Street",
                "customer fields round-trip") ||
        !expect(po2Exists && po2SupplierID == 101 && po2TotalCost == 85.0 && po2Status == "Approved",
                "purchase order fields round-trip") ||
        !expect(order1Exists && order1CustomerID == 303 && order1TotalValue == 19.5 &&
                order1Status == "Processing",
                "sales order fields round-trip") ||
        !expect(shipment3Exists && shipment3OrderID == 601 && shipment3Distance == 22.5 &&
                shipment3Status == "In Transit",
                "shipment fields round-trip") ||
        !expect(vehicle2Exists && vehicle2FuelEstimate == 2.7 && vehicle2TransCost == 15.0 &&
                vehicle2Reg == "Z2A-802",
                "vehicle fields round-trip"))
    {
        return 1;
    }

    const QString duplicateSupplier = runLogisticsAction(
        "Add Supplier", {"101", "Duplicate", "555-0101", "Widgets", "4.25"});
    const QString invalidPurchaseOrder = runLogisticsAction(
        "Create Purchase Order", {"503", "999", "404", "2", "4.25"});
    const QString invalidSalesOrder = runLogisticsAction(
        "Create Sales Order", {"602", "999", "404", "1", "1.00"});
    const QString invalidSalesProduct = runLogisticsAction(
        "Create Sales Order", {"603", "303", "999"});
    const QString invalidShipment = runLogisticsAction(
        "Create Shipment", {"704", "999", "Destination", "1", "2"});
    const QString blankCustomer = runLogisticsAction(
        "Register Customer", {"777", "   ", "555-0777", "12 Main Street"});
    const QString blankProduct = runLogisticsAction(
        "Add Product", {"505", "   "});

    if (!expect(duplicateSupplier.contains("Supplier ID already exists"),
                "duplicate supplier IDs are rejected") ||
        !expect(invalidPurchaseOrder.contains("Supplier ID does not exist") &&
                !po1Exists && !po3Exists,
                "purchase orders require a registered supplier") ||
        !expect(invalidSalesOrder.contains("Customer ID does not exist") &&
                !order2Exists && !order3Exists && product1Quantity == 5,
                "sales orders require a registered customer without deducting stock") ||
        !expect(invalidSalesProduct.contains("Product ID does not exist") &&
                !order2Exists && !order3Exists && product1Quantity == 5,
                "sales orders require a registered product without deducting stock") ||
        !expect(invalidShipment.contains("Sales Order ID does not exist") &&
                !shipment1Exists && !shipment2Exists,
                "shipments require a registered sales order") ||
        !expect(blankCustomer.contains("cannot be blank") && !customer1Exists && !customer2Exists,
                "customer details cannot be whitespace-only") ||
        !expect(blankProduct.contains("cannot be blank") && !product2Exists,
                "product names cannot be whitespace-only"))
    {
        return 1;
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate) ||
        file.write("{invalid json") < 0)
    {
        std::cerr << "FAIL: could not create corrupt-data test file\n";
        return 1;
    }
    file.close();

    product3ID = 999;
    if (!expect(!loadLogisticsData(error), "corrupt data is rejected") ||
        !expect(product3ID == 999, "failed loading leaves current memory unchanged"))
    {
        return 1;
    }

    const QByteArray corruptContents = "{invalid json";
    if (!expect(!saveLogisticsData(error), "corrupt saved data is not overwritten") ||
        !expect(file.open(QIODevice::ReadOnly) && file.readAll() == corruptContents,
                "the corrupt file is preserved for recovery"))
    {
        return 1;
    }
    file.close();
    QFile::remove(path);

    std::cout << "Persistence tests passed.\n";
    return 0;
}
