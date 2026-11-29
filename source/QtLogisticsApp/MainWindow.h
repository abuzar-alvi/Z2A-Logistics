#pragma once

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QString>
#include <QHash>
#include <QList>

class QLabel;
class QLineEdit;
class QTableWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QStackedWidget *pages;
    QHash<int, QTableWidget *> moduleTables;
    QHash<int, QLineEdit *> moduleSearches;
    QList<QLabel *> dashboardValues;
    QTableWidget *dashboardActivity = nullptr;

    void setupUi();
    void addSidebarButton(QWidget *sidebar, const QString &text,
                          const QString &icon, int pageIndex);
    QWidget *createHeader(const QString &title, const QString &subtitle);
    QWidget *createDashboard();
    QWidget *createModulePage(int moduleIndex,
                              const QString &title,
                              const QString &subtitle,
                              const QStringList &actions);
    QWidget *createCard(const QString &title, const QString &value,
                        const QString &detail, const QString &color);
    QWidget *createReportsPage();
    void handleAction(int moduleIndex, const QString &action);
    bool collectInputs(const QString &action, QStringList &inputs);
    QString chooseRecord(int moduleIndex, const QString &title, bool chooseSlot = false);
    void refreshData();
    void refreshModuleTable(int moduleIndex);
};
