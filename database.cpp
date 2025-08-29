#include "database.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

void Database::init()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("names.db");
    if (!db.open()) {
        qWarning() << "Failed to open DB:" << db.lastError().text();
        return;
    }
    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS names (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT)");
}

bool Database::addName(const QString& name)
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query;
    query.prepare("INSERT INTO names (name) VALUES (:name)");
    query.bindValue(":name", name);
    return query.exec();
}

QString Database::getFirstName()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return QString();
    QSqlQuery query("SELECT name FROM names ORDER BY id ASC LIMIT 1");
    if (query.next()) {
        return query.value(0).toString();
    }
    return QString();
}