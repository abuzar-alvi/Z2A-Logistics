#pragma once

#include <QList>
#include <QStringList>

struct TableData
{
    QStringList headers;
    QList<QStringList> rows;
};

QStringList logisticsDashboardValues();
TableData logisticsModuleData(int moduleIndex);
QString runLogisticsAction(const QString &action, const QStringList &inputs);
bool loadLogisticsData(QString &error);
bool saveLogisticsData(QString &error);
