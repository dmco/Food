#pragma once

#include <QString>

class Database
{
public:
    static void init();
    static bool addName(const QString& name);
    static QString getFirstName();
};