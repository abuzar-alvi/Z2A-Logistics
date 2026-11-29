#include "LegacyBridge.h"

#define main legacyLogisticsMain
#include "../LogisticsSystem_PF_Project.cpp"
#undef main

#include <QRegularExpression>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>
#include <cmath>
#include <limits>
#include <sstream>

namespace
{
bool storageReady = true;

QString number(double value)
{
    return QString::number(value, 'f', 2);
}

QString dataFilePath()
{
    const QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return appDataPath.isEmpty() ? QString() : QDir(appDataPath).filePath("logistics-data.json");
}

QStringList row(std::initializer_list<QString> values)
{
    return QStringList(values);
}

bool validRecord(const QJsonObject &root, const QString &slot,
                 const QStringList &integerFields, const QStringList &numberFields,
                 const QStringList &stringFields)
{
    const QJsonObject record = root.value(slot).toObject();
    if (!root.value(slot).isObject() || !record.value("exists").isBool())
    {
        return false;
    }

    for (const QString &field : integerFields)
    {
        const QJsonValue value = record.value(field);
        if (!value.isDouble())
        {
            return false;
        }

        const double numberValue = value.toDouble();
        if (!std::isfinite(numberValue) || std::floor(numberValue) != numberValue ||
            numberValue < 0 || numberValue > std::numeric_limits<int>::max())
        {
            return false;
        }
    }

    for (const QString &field : numberFields)
    {
        const QJsonValue value = record.value(field);
        if (!value.isDouble() || !std::isfinite(value.toDouble()) || value.toDouble() < 0)
        {
            return false;
        }
    }

    for (const QString &field : stringFields)
    {
        if (!record.value(field).isString())
        {
            return false;
        }
    }

    return true;
}

bool validDocument(const QJsonObject &root)
{
    if (!root.value("schemaVersion").isDouble() || root.value("schemaVersion").toDouble() != 1)
    {
        return false;
    }

    const QStringList ids = {"id"};

    return validRecord(root, "product1", {"id", "quantity"}, {"price"}, {"name"}) &&
           validRecord(root, "product2", {"id", "quantity"}, {"price"}, {"name"}) &&
           validRecord(root, "product3", {"id", "quantity"}, {"price"}, {"name"}) &&
           validRecord(root, "warehouse1", {"id", "capacity", "stock"}, {}, {"name", "location"}) &&
           validRecord(root, "warehouse2", {"id", "capacity", "stock"}, {}, {"name", "location"}) &&
           validRecord(root, "warehouse3", {"id", "capacity", "stock"}, {}, {"name", "location"}) &&
           validRecord(root, "supplier1", ids, {"price"}, {"name", "contact", "product"}) &&
           validRecord(root, "supplier2", ids, {"price"}, {"name", "contact", "product"}) &&
           validRecord(root, "supplier3", ids, {"price"}, {"name", "contact", "product"}) &&
           validRecord(root, "customer1", ids, {}, {"name", "contact", "address"}) &&
           validRecord(root, "customer2", ids, {}, {"name", "contact", "address"}) &&
           validRecord(root, "customer3", ids, {}, {"name", "contact", "address"}) &&
           validRecord(root, "po1", {"id", "supplierId", "productId", "quantity"},
                       {"unitPrice", "totalCost"}, {"status"}) &&
           validRecord(root, "po2", {"id", "supplierId", "productId", "quantity"},
                       {"unitPrice", "totalCost"}, {"status"}) &&
           validRecord(root, "po3", {"id", "supplierId", "productId", "quantity"},
                       {"unitPrice", "totalCost"}, {"status"}) &&
           validRecord(root, "order1", {"id", "customerId", "productId", "quantity"},
                       {"unitPrice", "totalValue"}, {"status"}) &&
           validRecord(root, "order2", {"id", "customerId", "productId", "quantity"},
                       {"unitPrice", "totalValue"}, {"status"}) &&
           validRecord(root, "order3", {"id", "customerId", "productId", "quantity"},
                       {"unitPrice", "totalValue"}, {"status"}) &&
           validRecord(root, "shipment1", {"id", "orderId"},
                       {"transportCost", "distance"}, {"destination", "status"}) &&
           validRecord(root, "shipment2", {"id", "orderId"},
                       {"transportCost", "distance"}, {"destination", "status"}) &&
           validRecord(root, "shipment3", {"id", "orderId"},
                       {"transportCost", "distance"}, {"destination", "status"}) &&
           validRecord(root, "vehicle1", {"id"},
                       {"capacity", "fuelPerKm", "distance", "fuelEstimate", "transportCost"},
                       {"registration", "driver"}) &&
           validRecord(root, "vehicle2", {"id"},
                       {"capacity", "fuelPerKm", "distance", "fuelEstimate", "transportCost"},
                       {"registration", "driver"}) &&
           validRecord(root, "vehicle3", {"id"},
                       {"capacity", "fuelPerKm", "distance", "fuelEstimate", "transportCost"},
                       {"registration", "driver"});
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

bool loadLogisticsData(QString &error)
{
    error.clear();
    storageReady = true;

    const QString path = dataFilePath();
    if (path.isEmpty())
    {
        storageReady = false;
        error = "The Windows application-data folder could not be located.";
        return false;
    }

    if (!QFile::exists(path))
    {
        return true;
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
    {
        storageReady = false;
        error = "Saved logistics data could not be opened: " + file.errorString();
        return false;
    }

    const QByteArray contents = file.readAll();
    if (file.error() != QFileDevice::NoError)
    {
        storageReady = false;
        error = "Saved logistics data could not be read: " + file.errorString();
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(contents, &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject() ||
        !validDocument(document.object()))
    {
        storageReady = false;
        error = "Saved logistics data is invalid or uses an unsupported format. The file has been preserved.";
        return false;
    }

    const QJsonObject root = document.object();
    QJsonObject record = root.value("product1").toObject();
    product1Exists = record.value("exists").toBool();
    product1ID = record.value("id").toInt();
    product1Name = record.value("name").toString().toStdString();
    product1Quantity = record.value("quantity").toInt();
    product1Price = record.value("price").toDouble();

    record = root.value("product2").toObject();
    product2Exists = record.value("exists").toBool();
    product2ID = record.value("id").toInt();
    product2Name = record.value("name").toString().toStdString();
    product2Quantity = record.value("quantity").toInt();
    product2Price = record.value("price").toDouble();

    record = root.value("product3").toObject();
    product3Exists = record.value("exists").toBool();
    product3ID = record.value("id").toInt();
    product3Name = record.value("name").toString().toStdString();
    product3Quantity = record.value("quantity").toInt();
    product3Price = record.value("price").toDouble();

    record = root.value("warehouse1").toObject();
    warehouse1Exists = record.value("exists").toBool();
    warehouse1ID = record.value("id").toInt();
    warehouse1Name = record.value("name").toString().toStdString();
    warehouse1Location = record.value("location").toString().toStdString();
    warehouse1Capacity = record.value("capacity").toInt();
    warehouse1Stock = record.value("stock").toInt();

    record = root.value("warehouse2").toObject();
    warehouse2Exists = record.value("exists").toBool();
    warehouse2ID = record.value("id").toInt();
    warehouse2Name = record.value("name").toString().toStdString();
    warehouse2Location = record.value("location").toString().toStdString();
    warehouse2Capacity = record.value("capacity").toInt();
    warehouse2Stock = record.value("stock").toInt();

    record = root.value("warehouse3").toObject();
    warehouse3Exists = record.value("exists").toBool();
    warehouse3ID = record.value("id").toInt();
    warehouse3Name = record.value("name").toString().toStdString();
    warehouse3Location = record.value("location").toString().toStdString();
    warehouse3Capacity = record.value("capacity").toInt();
    warehouse3Stock = record.value("stock").toInt();

    record = root.value("supplier1").toObject();
    supplier1Exists = record.value("exists").toBool();
    supplier1ID = record.value("id").toInt();
    supplier1Name = record.value("name").toString().toStdString();
    supplier1Contact = record.value("contact").toString().toStdString();
    supplier1Product = record.value("product").toString().toStdString();
    supplier1Price = record.value("price").toDouble();

    record = root.value("supplier2").toObject();
    supplier2Exists = record.value("exists").toBool();
    supplier2ID = record.value("id").toInt();
    supplier2Name = record.value("name").toString().toStdString();
    supplier2Contact = record.value("contact").toString().toStdString();
    supplier2Product = record.value("product").toString().toStdString();
    supplier2Price = record.value("price").toDouble();

    record = root.value("supplier3").toObject();
    supplier3Exists = record.value("exists").toBool();
    supplier3ID = record.value("id").toInt();
    supplier3Name = record.value("name").toString().toStdString();
    supplier3Contact = record.value("contact").toString().toStdString();
    supplier3Product = record.value("product").toString().toStdString();
    supplier3Price = record.value("price").toDouble();

    record = root.value("customer1").toObject();
    customer1Exists = record.value("exists").toBool();
    customer1ID = record.value("id").toInt();
    customer1Name = record.value("name").toString().toStdString();
    customer1Contact = record.value("contact").toString().toStdString();
    customer1Address = record.value("address").toString().toStdString();

    record = root.value("customer2").toObject();
    customer2Exists = record.value("exists").toBool();
    customer2ID = record.value("id").toInt();
    customer2Name = record.value("name").toString().toStdString();
    customer2Contact = record.value("contact").toString().toStdString();
    customer2Address = record.value("address").toString().toStdString();

    record = root.value("customer3").toObject();
    customer3Exists = record.value("exists").toBool();
    customer3ID = record.value("id").toInt();
    customer3Name = record.value("name").toString().toStdString();
    customer3Contact = record.value("contact").toString().toStdString();
    customer3Address = record.value("address").toString().toStdString();

    record = root.value("po1").toObject();
    po1Exists = record.value("exists").toBool();
    po1ID = record.value("id").toInt();
    po1SupplierID = record.value("supplierId").toInt();
    po1ProductID = record.value("productId").toInt();
    po1Quantity = record.value("quantity").toInt();
    po1UnitPrice = record.value("unitPrice").toDouble();
    po1TotalCost = record.value("totalCost").toDouble();
    po1Status = record.value("status").toString().toStdString();

    record = root.value("po2").toObject();
    po2Exists = record.value("exists").toBool();
    po2ID = record.value("id").toInt();
    po2SupplierID = record.value("supplierId").toInt();
    po2ProductID = record.value("productId").toInt();
    po2Quantity = record.value("quantity").toInt();
    po2UnitPrice = record.value("unitPrice").toDouble();
    po2TotalCost = record.value("totalCost").toDouble();
    po2Status = record.value("status").toString().toStdString();

    record = root.value("po3").toObject();
    po3Exists = record.value("exists").toBool();
    po3ID = record.value("id").toInt();
    po3SupplierID = record.value("supplierId").toInt();
    po3ProductID = record.value("productId").toInt();
    po3Quantity = record.value("quantity").toInt();
    po3UnitPrice = record.value("unitPrice").toDouble();
    po3TotalCost = record.value("totalCost").toDouble();
    po3Status = record.value("status").toString().toStdString();

    record = root.value("order1").toObject();
    order1Exists = record.value("exists").toBool();
    order1ID = record.value("id").toInt();
    order1CustomerID = record.value("customerId").toInt();
    order1ProductID = record.value("productId").toInt();
    order1Quantity = record.value("quantity").toInt();
    order1UnitPrice = record.value("unitPrice").toDouble();
    order1TotalValue = record.value("totalValue").toDouble();
    order1Status = record.value("status").toString().toStdString();

    record = root.value("order2").toObject();
    order2Exists = record.value("exists").toBool();
    order2ID = record.value("id").toInt();
    order2CustomerID = record.value("customerId").toInt();
    order2ProductID = record.value("productId").toInt();
    order2Quantity = record.value("quantity").toInt();
    order2UnitPrice = record.value("unitPrice").toDouble();
    order2TotalValue = record.value("totalValue").toDouble();
    order2Status = record.value("status").toString().toStdString();

    record = root.value("order3").toObject();
    order3Exists = record.value("exists").toBool();
    order3ID = record.value("id").toInt();
    order3CustomerID = record.value("customerId").toInt();
    order3ProductID = record.value("productId").toInt();
    order3Quantity = record.value("quantity").toInt();
    order3UnitPrice = record.value("unitPrice").toDouble();
    order3TotalValue = record.value("totalValue").toDouble();
    order3Status = record.value("status").toString().toStdString();

    record = root.value("shipment1").toObject();
    shipment1Exists = record.value("exists").toBool();
    shipment1ID = record.value("id").toInt();
    shipment1OrderID = record.value("orderId").toInt();
    shipment1Dest = record.value("destination").toString().toStdString();
    shipment1TransCost = record.value("transportCost").toDouble();
    shipment1Distance = record.value("distance").toDouble();
    shipment1Status = record.value("status").toString().toStdString();

    record = root.value("shipment2").toObject();
    shipment2Exists = record.value("exists").toBool();
    shipment2ID = record.value("id").toInt();
    shipment2OrderID = record.value("orderId").toInt();
    shipment2Dest = record.value("destination").toString().toStdString();
    shipment2TransCost = record.value("transportCost").toDouble();
    shipment2Distance = record.value("distance").toDouble();
    shipment2Status = record.value("status").toString().toStdString();

    record = root.value("shipment3").toObject();
    shipment3Exists = record.value("exists").toBool();
    shipment3ID = record.value("id").toInt();
    shipment3OrderID = record.value("orderId").toInt();
    shipment3Dest = record.value("destination").toString().toStdString();
    shipment3TransCost = record.value("transportCost").toDouble();
    shipment3Distance = record.value("distance").toDouble();
    shipment3Status = record.value("status").toString().toStdString();

    record = root.value("vehicle1").toObject();
    vehicle1Exists = record.value("exists").toBool();
    vehicle1ID = record.value("id").toInt();
    vehicle1Reg = record.value("registration").toString().toStdString();
    vehicle1Driver = record.value("driver").toString().toStdString();
    vehicle1Capacity = record.value("capacity").toDouble();
    vehicle1FuelPerKm = record.value("fuelPerKm").toDouble();
    vehicle1Distance = record.value("distance").toDouble();
    vehicle1FuelEstimate = record.value("fuelEstimate").toDouble();
    vehicle1TransCost = record.value("transportCost").toDouble();

    record = root.value("vehicle2").toObject();
    vehicle2Exists = record.value("exists").toBool();
    vehicle2ID = record.value("id").toInt();
    vehicle2Reg = record.value("registration").toString().toStdString();
    vehicle2Driver = record.value("driver").toString().toStdString();
    vehicle2Capacity = record.value("capacity").toDouble();
    vehicle2FuelPerKm = record.value("fuelPerKm").toDouble();
    vehicle2Distance = record.value("distance").toDouble();
    vehicle2FuelEstimate = record.value("fuelEstimate").toDouble();
    vehicle2TransCost = record.value("transportCost").toDouble();

    record = root.value("vehicle3").toObject();
    vehicle3Exists = record.value("exists").toBool();
    vehicle3ID = record.value("id").toInt();
    vehicle3Reg = record.value("registration").toString().toStdString();
    vehicle3Driver = record.value("driver").toString().toStdString();
    vehicle3Capacity = record.value("capacity").toDouble();
    vehicle3FuelPerKm = record.value("fuelPerKm").toDouble();
    vehicle3Distance = record.value("distance").toDouble();
    vehicle3FuelEstimate = record.value("fuelEstimate").toDouble();
    vehicle3TransCost = record.value("transportCost").toDouble();

    return true;
}

bool saveLogisticsData(QString &error)
{
    error.clear();
    if (!storageReady)
    {
        error = "The existing data file could not be loaded, so it was preserved. Repair or remove it before saving new changes.";
        return false;
    }

    const QString path = dataFilePath();
    if (path.isEmpty())
    {
        error = "The Windows application-data folder could not be located.";
        return false;
    }

    QJsonObject root;
    root.insert("schemaVersion", 1);
    root.insert("product1", QJsonObject{{"exists", product1Exists}, {"id", product1ID}, {"name", QString::fromStdString(product1Name)}, {"quantity", product1Quantity}, {"price", product1Price}});
    root.insert("product2", QJsonObject{{"exists", product2Exists}, {"id", product2ID}, {"name", QString::fromStdString(product2Name)}, {"quantity", product2Quantity}, {"price", product2Price}});
    root.insert("product3", QJsonObject{{"exists", product3Exists}, {"id", product3ID}, {"name", QString::fromStdString(product3Name)}, {"quantity", product3Quantity}, {"price", product3Price}});
    root.insert("warehouse1", QJsonObject{{"exists", warehouse1Exists}, {"id", warehouse1ID}, {"name", QString::fromStdString(warehouse1Name)}, {"location", QString::fromStdString(warehouse1Location)}, {"capacity", warehouse1Capacity}, {"stock", warehouse1Stock}});
    root.insert("warehouse2", QJsonObject{{"exists", warehouse2Exists}, {"id", warehouse2ID}, {"name", QString::fromStdString(warehouse2Name)}, {"location", QString::fromStdString(warehouse2Location)}, {"capacity", warehouse2Capacity}, {"stock", warehouse2Stock}});
    root.insert("warehouse3", QJsonObject{{"exists", warehouse3Exists}, {"id", warehouse3ID}, {"name", QString::fromStdString(warehouse3Name)}, {"location", QString::fromStdString(warehouse3Location)}, {"capacity", warehouse3Capacity}, {"stock", warehouse3Stock}});
    root.insert("supplier1", QJsonObject{{"exists", supplier1Exists}, {"id", supplier1ID}, {"name", QString::fromStdString(supplier1Name)}, {"contact", QString::fromStdString(supplier1Contact)}, {"product", QString::fromStdString(supplier1Product)}, {"price", supplier1Price}});
    root.insert("supplier2", QJsonObject{{"exists", supplier2Exists}, {"id", supplier2ID}, {"name", QString::fromStdString(supplier2Name)}, {"contact", QString::fromStdString(supplier2Contact)}, {"product", QString::fromStdString(supplier2Product)}, {"price", supplier2Price}});
    root.insert("supplier3", QJsonObject{{"exists", supplier3Exists}, {"id", supplier3ID}, {"name", QString::fromStdString(supplier3Name)}, {"contact", QString::fromStdString(supplier3Contact)}, {"product", QString::fromStdString(supplier3Product)}, {"price", supplier3Price}});
    root.insert("customer1", QJsonObject{{"exists", customer1Exists}, {"id", customer1ID}, {"name", QString::fromStdString(customer1Name)}, {"contact", QString::fromStdString(customer1Contact)}, {"address", QString::fromStdString(customer1Address)}});
    root.insert("customer2", QJsonObject{{"exists", customer2Exists}, {"id", customer2ID}, {"name", QString::fromStdString(customer2Name)}, {"contact", QString::fromStdString(customer2Contact)}, {"address", QString::fromStdString(customer2Address)}});
    root.insert("customer3", QJsonObject{{"exists", customer3Exists}, {"id", customer3ID}, {"name", QString::fromStdString(customer3Name)}, {"contact", QString::fromStdString(customer3Contact)}, {"address", QString::fromStdString(customer3Address)}});
    root.insert("po1", QJsonObject{{"exists", po1Exists}, {"id", po1ID}, {"supplierId", po1SupplierID}, {"productId", po1ProductID}, {"quantity", po1Quantity}, {"unitPrice", po1UnitPrice}, {"totalCost", po1TotalCost}, {"status", QString::fromStdString(po1Status)}});
    root.insert("po2", QJsonObject{{"exists", po2Exists}, {"id", po2ID}, {"supplierId", po2SupplierID}, {"productId", po2ProductID}, {"quantity", po2Quantity}, {"unitPrice", po2UnitPrice}, {"totalCost", po2TotalCost}, {"status", QString::fromStdString(po2Status)}});
    root.insert("po3", QJsonObject{{"exists", po3Exists}, {"id", po3ID}, {"supplierId", po3SupplierID}, {"productId", po3ProductID}, {"quantity", po3Quantity}, {"unitPrice", po3UnitPrice}, {"totalCost", po3TotalCost}, {"status", QString::fromStdString(po3Status)}});
    root.insert("order1", QJsonObject{{"exists", order1Exists}, {"id", order1ID}, {"customerId", order1CustomerID}, {"productId", order1ProductID}, {"quantity", order1Quantity}, {"unitPrice", order1UnitPrice}, {"totalValue", order1TotalValue}, {"status", QString::fromStdString(order1Status)}});
    root.insert("order2", QJsonObject{{"exists", order2Exists}, {"id", order2ID}, {"customerId", order2CustomerID}, {"productId", order2ProductID}, {"quantity", order2Quantity}, {"unitPrice", order2UnitPrice}, {"totalValue", order2TotalValue}, {"status", QString::fromStdString(order2Status)}});
    root.insert("order3", QJsonObject{{"exists", order3Exists}, {"id", order3ID}, {"customerId", order3CustomerID}, {"productId", order3ProductID}, {"quantity", order3Quantity}, {"unitPrice", order3UnitPrice}, {"totalValue", order3TotalValue}, {"status", QString::fromStdString(order3Status)}});
    root.insert("shipment1", QJsonObject{{"exists", shipment1Exists}, {"id", shipment1ID}, {"orderId", shipment1OrderID}, {"destination", QString::fromStdString(shipment1Dest)}, {"transportCost", shipment1TransCost}, {"distance", shipment1Distance}, {"status", QString::fromStdString(shipment1Status)}});
    root.insert("shipment2", QJsonObject{{"exists", shipment2Exists}, {"id", shipment2ID}, {"orderId", shipment2OrderID}, {"destination", QString::fromStdString(shipment2Dest)}, {"transportCost", shipment2TransCost}, {"distance", shipment2Distance}, {"status", QString::fromStdString(shipment2Status)}});
    root.insert("shipment3", QJsonObject{{"exists", shipment3Exists}, {"id", shipment3ID}, {"orderId", shipment3OrderID}, {"destination", QString::fromStdString(shipment3Dest)}, {"transportCost", shipment3TransCost}, {"distance", shipment3Distance}, {"status", QString::fromStdString(shipment3Status)}});
    root.insert("vehicle1", QJsonObject{{"exists", vehicle1Exists}, {"id", vehicle1ID}, {"registration", QString::fromStdString(vehicle1Reg)}, {"driver", QString::fromStdString(vehicle1Driver)}, {"capacity", vehicle1Capacity}, {"fuelPerKm", vehicle1FuelPerKm}, {"distance", vehicle1Distance}, {"fuelEstimate", vehicle1FuelEstimate}, {"transportCost", vehicle1TransCost}});
    root.insert("vehicle2", QJsonObject{{"exists", vehicle2Exists}, {"id", vehicle2ID}, {"registration", QString::fromStdString(vehicle2Reg)}, {"driver", QString::fromStdString(vehicle2Driver)}, {"capacity", vehicle2Capacity}, {"fuelPerKm", vehicle2FuelPerKm}, {"distance", vehicle2Distance}, {"fuelEstimate", vehicle2FuelEstimate}, {"transportCost", vehicle2TransCost}});
    root.insert("vehicle3", QJsonObject{{"exists", vehicle3Exists}, {"id", vehicle3ID}, {"registration", QString::fromStdString(vehicle3Reg)}, {"driver", QString::fromStdString(vehicle3Driver)}, {"capacity", vehicle3Capacity}, {"fuelPerKm", vehicle3FuelPerKm}, {"distance", vehicle3Distance}, {"fuelEstimate", vehicle3FuelEstimate}, {"transportCost", vehicle3TransCost}});

    const QString directory = QFileInfo(path).path();
    if (!QDir().mkpath(directory))
    {
        error = "The application-data folder could not be created.";
        return false;
    }

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly))
    {
        error = "Logistics data could not be saved: " + file.errorString();
        return false;
    }

    const QByteArray contents = QJsonDocument(root).toJson(QJsonDocument::Indented);
    if (file.write(contents) != contents.size())
    {
        error = "Logistics data could not be fully written: " + file.errorString();
        return false;
    }

    if (!file.commit())
    {
        error = "Logistics data could not be finalized: " + file.errorString();
        return false;
    }

    return true;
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
    QString output;
    bool changesData = true;

    if (action == "Add Product") output = captureOutput(addProduct, inputs);
    else if (action == "View Products") { output = captureOutput(viewProducts, inputs); changesData = false; }
    else if (action == "Update Stock") output = captureOutput(updateStock, inputs);
    else if (action == "Low Stock Alert") { output = captureOutput(checkLowStock, inputs); changesData = false; }
    else if (action == "Add Warehouse") output = captureOutput(addWarehouse, inputs);
    else if (action == "View Warehouses") { output = captureOutput(viewWarehouses, inputs); changesData = false; }
    else if (action == "Check Capacity") { output = captureOutput(checkWarehouseCapacity, inputs); changesData = false; }
    else if (action == "Add Supplier") output = captureOutput(addSupplier, inputs);
    else if (action == "View Suppliers") { output = captureOutput(viewSuppliers, inputs); changesData = false; }
    else if (action == "Create Purchase Order") output = captureOutput(createPurchaseOrder, inputs);
    else if (action == "View Purchase Orders") { output = captureOutput(viewPurchaseOrders, inputs); changesData = false; }
    else if (action == "Update Status") output = captureOutput(updatePOStatus, inputs);
    else if (action == "Register Customer") output = captureOutput(registerCustomer, inputs);
    else if (action == "View Customers") { output = captureOutput(viewCustomers, inputs); changesData = false; }
    else if (action == "Create Sales Order") output = captureOutput(createSalesOrder, inputs);
    else if (action == "View Orders") { output = captureOutput(viewSalesOrders, inputs); changesData = false; }
    else if (action == "Create Shipment") output = captureOutput(createShipment, inputs);
    else if (action == "View Shipments") { output = captureOutput(viewShipments, inputs); changesData = false; }
    else if (action == "Update Shipment Status") output = captureOutput(updateShipmentStatus, inputs);
    else if (action == "Add Vehicle") output = captureOutput(addVehicle, inputs);
    else if (action == "View Vehicles") { output = captureOutput(viewVehicles, inputs); changesData = false; }
    else if (action == "Calculate Costs") { output = captureOutput(calculateVehicleCosts, inputs); changesData = false; }
    else if (action == "Inventory Report") { output = captureOutput(inventoryReport, inputs); changesData = false; }
    else if (action == "Procurement Report") { output = captureOutput(procurementReport, inputs); changesData = false; }
    else if (action == "Sales Report") { output = captureOutput(salesReport, inputs); changesData = false; }
    else if (action == "Shipment Report") { output = captureOutput(shipmentReport, inputs); changesData = false; }
    else if (action == "Warehouse Report") { output = captureOutput(warehouseReport, inputs); changesData = false; }
    else if (action == "Transportation Report") { output = captureOutput(transportReport, inputs); changesData = false; }
    else if (action == "Full Logistics Report") { output = captureOutput(fullLogisticsReport, inputs); changesData = false; }
    else return "Unknown action.";

    if (changesData)
    {
        QString error;
        if (!saveLogisticsData(error))
        {
            if (!output.isEmpty()) output += "\n\n";
            output += "Changes are only in memory because saving failed:\n" + error;
        }
    }

    return output;
}
