#include "MainWindow.h"
#include "LegacyBridge.h"

#include <QFrame>
#include <QGridLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QAbstractItemView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
}

void MainWindow::setupUi()
{
    setWindowTitle("Z2A Logistics");
    resize(1280, 820);

    QWidget *root = new QWidget(this);
    QHBoxLayout *rootLayout = new QHBoxLayout(root);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    QWidget *sidebar = new QWidget(root);
    sidebar->setFixedWidth(250);
    sidebar->setStyleSheet("background:#111827;");

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(18, 24, 18, 18);
    sideLayout->setSpacing(7);

    QLabel *brand = new QLabel("Z2A", sidebar);
    brand->setStyleSheet("color:#ffffff; font-size:29px; font-weight:800; letter-spacing:2px;");
    QLabel *brandSub = new QLabel("CARGO & LOGISTICS", sidebar);
    brandSub->setStyleSheet("color:#60a5fa; font-size:10px; font-weight:700;");
    sideLayout->addWidget(brand);
    sideLayout->addWidget(brandSub);

    QFrame *divider = new QFrame(sidebar);
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet("color:#374151;");
    sideLayout->addSpacing(14);
    sideLayout->addWidget(divider);
    sideLayout->addSpacing(10);

    addSidebarButton(sidebar, "Dashboard", "", 0);
    addSidebarButton(sidebar, "Inventory", "", 1);
    addSidebarButton(sidebar, "Warehouses", "", 2);
    addSidebarButton(sidebar, "Suppliers", "", 3);
    addSidebarButton(sidebar, "Procurement", "", 4);
    addSidebarButton(sidebar, "Customers", "", 5);
    addSidebarButton(sidebar, "Sales & Orders", "", 6);
    addSidebarButton(sidebar, "Shipments", "", 7);
    addSidebarButton(sidebar, "Transport", "", 8);
    addSidebarButton(sidebar, "Reports", "", 9);

    sideLayout->addStretch();

    QPushButton *exitButton = new QPushButton("Exit System", sidebar);
    exitButton->setCursor(Qt::PointingHandCursor);
    exitButton->setStyleSheet("QPushButton { color:#fca5a5; background:#1f2937; border:1px solid #ef4444; border-radius:8px; padding:12px; font-weight:700; } QPushButton:hover { background:#7f1d1d; }");
    connect(exitButton, &QPushButton::clicked, this, &MainWindow::close);
    sideLayout->addWidget(exitButton);

    pages = new QStackedWidget(root);
    pages->setStyleSheet("background:#f3f4f6;");
    pages->addWidget(createDashboard());
    pages->addWidget(createModulePage(1, "Inventory Management", "Add products, update stock and monitor alerts", {"Add Product", "View Products", "Update Stock", "Low Stock Alert"}));
    pages->addWidget(createModulePage(2, "Warehouse Management", "Manage warehouse capacity and stock locations", {"Add Warehouse", "View Warehouses", "Check Capacity"}));
    pages->addWidget(createModulePage(3, "Supplier Management", "Maintain supplier records and contacts", {"Add Supplier", "View Suppliers"}));
    pages->addWidget(createModulePage(4, "Procurement Management", "Create and track purchase orders", {"Create Purchase Order", "View Purchase Orders", "Update Status"}));
    pages->addWidget(createModulePage(5, "Customer Management", "Register customers and view their records", {"Register Customer", "View Customers"}));
    pages->addWidget(createModulePage(6, "Sales & Order Management", "Process sales and monitor order value", {"Create Sales Order", "View Orders"}));
    pages->addWidget(createModulePage(7, "Shipment Management", "Create shipments and track delivery status", {"Create Shipment", "View Shipments", "Update Shipment Status"}));
    pages->addWidget(createModulePage(8, "Transport Management", "Manage vehicles and calculate trip costs", {"Add Vehicle", "View Vehicles", "Calculate Costs"}));
    pages->addWidget(createReportsPage());

    rootLayout->addWidget(sidebar);
    rootLayout->addWidget(pages);
    setCentralWidget(root);
    refreshData();
}

void MainWindow::addSidebarButton(QWidget *sidebar, const QString &text,
                                  const QString &, int pageIndex)
{
    QVBoxLayout *layout = qobject_cast<QVBoxLayout *>(sidebar->layout());
    QPushButton *button = new QPushButton(text, sidebar);
    button->setCursor(Qt::PointingHandCursor);
    button->setFixedHeight(44);
    button->setStyleSheet("QPushButton { text-align:left; padding-left:14px; color:#d1d5db; background:transparent; border:none; border-radius:8px; font-size:13px; font-weight:600; } QPushButton:hover { color:white; background:#1f2937; } QPushButton:checked { color:white; background:#2563eb; }");
    button->setCheckable(true);
    if (pageIndex == 0) button->setChecked(true);

    connect(button, &QPushButton::clicked, this, [this, sidebar, pageIndex, button]() {
        for (QPushButton *other : sidebar->findChildren<QPushButton *>()) {
            if (other != button) other->setChecked(false);
        }
        pages->setCurrentIndex(pageIndex);
    });

    layout->addWidget(button);
}

QWidget *MainWindow::createHeader(const QString &title, const QString &subtitle)
{
    QWidget *header = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(header);
    layout->setContentsMargins(30, 24, 30, 18);

    QLabel *titleLabel = new QLabel(title);
    titleLabel->setStyleSheet("color:#111827; font-size:25px; font-weight:800;");
    QLabel *subLabel = new QLabel(subtitle);
    subLabel->setStyleSheet("color:#6b7280; font-size:12px;");

    layout->addWidget(titleLabel);
    layout->addWidget(subLabel);
    return header;
}

QWidget *MainWindow::createCard(const QString &title, const QString &value,
                                const QString &detail, const QString &color)
{
    QWidget *card = new QWidget;
    card->setMinimumHeight(150);
    card->setStyleSheet(QString("background:white; border:1px solid #e5e7eb; border-top:4px solid %1; border-radius:12px;").arg(color));

    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 17, 20, 17);

    QLabel *titleLabel = new QLabel(title);
    titleLabel->setStyleSheet("color:#6b7280; font-size:12px; font-weight:700; border:none;");
    QLabel *valueLabel = new QLabel(value);
    valueLabel->setObjectName("cardValue");
    valueLabel->setStyleSheet(QString("color:%1; font-size:31px; font-weight:800; border:none;").arg(color));
    QLabel *detailLabel = new QLabel(detail);
    detailLabel->setStyleSheet("color:#9ca3af; font-size:11px; border:none;");

    layout->addWidget(titleLabel);
    layout->addWidget(valueLabel);
    layout->addWidget(detailLabel);
    layout->addStretch();
    return card;
}

QWidget *MainWindow::createDashboard()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    layout->addWidget(createHeader("Main Dashboard", "Real-time logistics overview"));

    QWidget *content = new QWidget;
    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(30, 5, 30, 30);

    QGridLayout *grid = new QGridLayout;
    grid->setSpacing(16);
    const QList<QPair<QString, QStringList>> cards = {
        {"TOTAL PRODUCTS", {"Active inventory items", "#2563eb"}},
        {"AVAILABLE UNITS", {"Across all warehouses", "#059669"}},
        {"ACTIVE ORDERS", {"Sales orders", "#7c3aed"}},
        {"SHIPMENTS", {"Pending / Delivered", "#ea580c"}},
        {"SUPPLIERS", {"Registered vendors", "#0891b2"}},
        {"CUSTOMERS", {"Registered clients", "#db2777"}}
    };
    for (int i = 0; i < cards.size(); ++i) {
        QWidget *card = createCard(cards[i].first, "0", cards[i].second[0], cards[i].second[1]);
        dashboardValues.append(card->findChild<QLabel *>("cardValue"));
        grid->addWidget(card, i / 3, i % 3);
    }

    contentLayout->addLayout(grid);
    contentLayout->addSpacing(16);

    QLabel *section = new QLabel("Recent Activity");
    section->setStyleSheet("color:#374151; font-size:16px; font-weight:700;");
    contentLayout->addWidget(section);

    dashboardActivity = new QTableWidget(0, 4);
    dashboardActivity->setHorizontalHeaderLabels({"Module", "Record", "Status", "Summary"});
    dashboardActivity->setEditTriggers(QAbstractItemView::NoEditTriggers);
    dashboardActivity->setSelectionBehavior(QAbstractItemView::SelectRows);
    dashboardActivity->setAlternatingRowColors(true);
    dashboardActivity->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    dashboardActivity->setStyleSheet("QTableWidget { background:white; border:1px solid #e5e7eb; border-radius:8px; gridline-color:#f3f4f6; } QHeaderView::section { background:#f9fafb; color:#4b5563; padding:8px; border:none; border-bottom:1px solid #e5e7eb; font-weight:700; }");
    contentLayout->addWidget(dashboardActivity);

    layout->addWidget(content);
    return page;
}

QWidget *MainWindow::createModulePage(int moduleIndex,
                                      const QString &title,
                                      const QString &subtitle,
                                      const QStringList &actions)
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);

    layout->addWidget(createHeader(title, subtitle));

    QWidget *content = new QWidget;
    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(30, 5, 30, 30);

    QGridLayout *toolbar = new QGridLayout;
    toolbar->setHorizontalSpacing(8);
    toolbar->setVerticalSpacing(8);
    for (int i = 0; i < actions.size(); ++i) {
        const QString action = actions[i];
        QPushButton *button = new QPushButton(action);
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(38);
        button->setStyleSheet("QPushButton { background:#2563eb; color:white; border:none; border-radius:7px; padding:10px 14px; font-weight:700; } QPushButton:hover { background:#1d4ed8; }");
        connect(button, &QPushButton::clicked, this, [this, moduleIndex, action]() {
            handleAction(moduleIndex, action);
        });
        toolbar->addWidget(button, i / 3, i % 3);
    }

    QLineEdit *search = new QLineEdit;
    search->setPlaceholderText("Search records...");
    search->setMinimumHeight(38);
    search->setStyleSheet("background:white; border:1px solid #d1d5db; border-radius:7px; padding:8px 12px;");
    toolbar->addWidget(search, 0, 3);
    contentLayout->addLayout(toolbar);

    QTableWidget *table = new QTableWidget(0, 0);
    table->setAlternatingRowColors(true);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setStyleSheet("QTableWidget { background:white; border:1px solid #e5e7eb; border-radius:8px; gridline-color:#f3f4f6; } QHeaderView::section { background:#f9fafb; color:#4b5563; padding:9px; border:none; border-bottom:1px solid #e5e7eb; font-weight:700; }");
    moduleTables.insert(moduleIndex, table);
    moduleSearches.insert(moduleIndex, search);
    connect(search, &QLineEdit::textChanged, this, [table](const QString &query) {
        const QString needle = query.trimmed();
        for (int row = 0; row < table->rowCount(); ++row) {
            bool matches = needle.isEmpty();
            for (int column = 0; !matches && column < table->columnCount(); ++column) {
                QTableWidgetItem *item = table->item(row, column);
                matches = item && item->text().contains(needle, Qt::CaseInsensitive);
            }
            table->setRowHidden(row, !matches);
        }
    });

    contentLayout->addWidget(table);
    layout->addWidget(content);
    return page;
}

QWidget *MainWindow::createReportsPage()
{
    QWidget *page = createModulePage(9, "Reports & Analytics", "Monitor inventory, procurement, sales and logistics",
                                     {"Inventory Report", "Procurement Report", "Sales Report", "Shipment Report", "Warehouse Report", "Transportation Report", "Full Logistics Report"});
    return page;
}

QString MainWindow::chooseRecord(int moduleIndex, const QString &title, bool chooseSlot)
{
    const TableData data = logisticsModuleData(moduleIndex);
    QStringList choices;
    for (int i = 0; i < data.rows.size(); ++i) {
        const QStringList record = data.rows[i];
        const QString key = chooseSlot ? QString::number(i + 1) : record.value(0);
        choices.append(key + " - " + record.value(1));
    }
    if (choices.isEmpty()) return QString();

    bool accepted = false;
    const QString selected = QInputDialog::getItem(this, title, title, choices, 0, false, &accepted);
    return accepted ? selected.section(" - ", 0, 0) : QString();
}

bool MainWindow::collectInputs(const QString &action, QStringList &inputs)
{
    auto askText = [this, &action, &inputs](const QString &prompt) {
        bool accepted = false;
        const QString value = QInputDialog::getText(this, action, prompt, QLineEdit::Normal, QString(), &accepted);
        if (accepted) inputs.append(value);
        return accepted;
    };
    auto askInt = [this, &action, &inputs](const QString &prompt, int minimum = 0) {
        bool accepted = false;
        const int value = QInputDialog::getInt(this, action, prompt, minimum, minimum, 1000000000, 1, &accepted);
        if (accepted) inputs.append(QString::number(value));
        return accepted;
    };
    auto askDouble = [this, &action, &inputs](const QString &prompt) {
        bool accepted = false;
        const double value = QInputDialog::getDouble(this, action, prompt, 0.0, 0.0, 1000000000000.0, 2, &accepted);
        if (accepted) inputs.append(QString::number(value, 'f', 2));
        return accepted;
    };
    auto askRecord = [this, &inputs](int moduleIndex, const QString &title, bool slot = false) {
        const QString value = chooseRecord(moduleIndex, title, slot);
        if (value.isEmpty()) return false;
        inputs.append(value);
        return true;
    };
    auto askStatus = [this, &inputs, &action](const QStringList &statuses) {
        bool accepted = false;
        const QString selected = QInputDialog::getItem(this, action, "Select status", statuses, 0, false, &accepted);
        if (!accepted) return false;
        inputs.append(QString::number(statuses.indexOf(selected) + 1));
        return true;
    };

    if (action == "Add Product") return askInt("Product ID", 1) && askText("Product name") && askInt("Quantity") && askDouble("Unit price (PKR)");
    if (action == "Update Stock") return askRecord(1, "Select product", true) && askInt("New stock quantity");
    if (action == "Add Warehouse") return askInt("Warehouse ID", 1) && askText("Warehouse name") && askText("Location") && askInt("Storage capacity", 1) && askInt("Current stock");
    if (action == "Add Supplier") return askInt("Supplier ID", 1) && askText("Supplier name") && askText("Contact number") && askText("Supplied product") && askDouble("Unit price (PKR)");
    if (action == "Create Purchase Order") return askInt("Purchase order ID", 1) && askRecord(3, "Select supplier") && askRecord(1, "Select product") && askInt("Order quantity", 1) && askDouble("Unit price (PKR)");
    if (action == "Update Status") return askRecord(4, "Select purchase order", true) && askStatus({"Pending", "Approved", "Received", "Cancelled"});
    if (action == "Register Customer") return askInt("Customer ID", 1) && askText("Customer name") && askText("Contact number") && askText("Delivery address");
    if (action == "Create Sales Order") return askInt("Order ID", 1) && askRecord(5, "Select customer") && askRecord(1, "Select product") && askInt("Quantity", 1) && askDouble("Selling price per unit (PKR)");
    if (action == "Create Shipment") return askInt("Shipment ID", 1) && askRecord(6, "Select sales order") && askText("Destination") && askDouble("Delivery distance (km)") && askDouble("Transportation cost (PKR)");
    if (action == "Update Shipment Status") return askRecord(7, "Select shipment", true) && askStatus({"Pending", "Processing", "Dispatched", "In Transit", "Delivered", "Cancelled"});
    if (action == "Add Vehicle") return askInt("Vehicle ID", 1) && askText("Registration number") && askText("Driver name") && askDouble("Vehicle capacity (tons)") && askDouble("Fuel consumption (liters/km)") && askDouble("Travel distance (km)");
    if (action == "Calculate Costs") return askDouble("Fuel consumption (liters/km)") && askDouble("Distance (km)") && askDouble("Fuel price per liter (PKR)");
    return true;
}

void MainWindow::handleAction(int moduleIndex, const QString &action)
{
    QStringList inputs;
    if (!collectInputs(action, inputs)) return;

    const QString output = runLogisticsAction(action, inputs);
    refreshData();
    if (!output.isEmpty()) QMessageBox::information(this, action, output);
}

void MainWindow::refreshModuleTable(int moduleIndex)
{
    QTableWidget *table = moduleTables.value(moduleIndex, nullptr);
    if (!table) return;

    const TableData data = logisticsModuleData(moduleIndex);
    table->clear();
    table->setColumnCount(data.headers.size());
    table->setHorizontalHeaderLabels(data.headers);
    table->setRowCount(data.rows.size());
    for (int row = 0; row < data.rows.size(); ++row) {
        table->setRowHeight(row, 40);
        for (int column = 0; column < data.headers.size(); ++column) {
            table->setItem(row, column, new QTableWidgetItem(data.rows[row].value(column)));
        }
    }
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    if (QLineEdit *search = moduleSearches.value(moduleIndex, nullptr)) {
        const QString query = search->text().trimmed();
        for (int row = 0; row < table->rowCount(); ++row) {
            bool matches = query.isEmpty();
            for (int column = 0; !matches && column < table->columnCount(); ++column) {
                QTableWidgetItem *item = table->item(row, column);
                matches = item && item->text().contains(query, Qt::CaseInsensitive);
            }
            table->setRowHidden(row, !matches);
        }
    }
}

void MainWindow::refreshData()
{
    const QStringList values = logisticsDashboardValues();
    for (int i = 0; i < dashboardValues.size() && i < values.size(); ++i) {
        if (dashboardValues[i]) dashboardValues[i]->setText(values[i]);
    }

    for (int moduleIndex = 1; moduleIndex <= 9; ++moduleIndex) refreshModuleTable(moduleIndex);

    if (dashboardActivity) {
        dashboardActivity->setRowCount(0);
        const QStringList moduleNames = {"", "Inventory", "Warehouses", "Suppliers", "Procurement", "Customers", "Sales", "Shipments", "Transport"};
        for (int moduleIndex = 1; moduleIndex <= 8 && dashboardActivity->rowCount() < 6; ++moduleIndex) {
            const TableData data = logisticsModuleData(moduleIndex);
            const int statusColumn = data.headers.indexOf("Status");
            for (const QStringList &record : data.rows) {
                if (dashboardActivity->rowCount() >= 6) break;
                const int row = dashboardActivity->rowCount();
                dashboardActivity->insertRow(row);
                const QString status = statusColumn >= 0 ? record.value(statusColumn) : "Active";
                const QString summary = record.isEmpty() ? QString() : record.last();
                const QStringList cells = {moduleNames.value(moduleIndex), record.value(0) + " / " + record.value(1), status, summary};
                for (int column = 0; column < cells.size(); ++column) dashboardActivity->setItem(row, column, new QTableWidgetItem(cells[column]));
                dashboardActivity->setRowHeight(row, 40);
            }
        }
        dashboardActivity->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
}
