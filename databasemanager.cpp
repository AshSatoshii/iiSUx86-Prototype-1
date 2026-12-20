#include "databasemanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QStandardPaths>
#include <appdirectories.h>

DatabaseManager::DatabaseManager()
{

}

void DatabaseManager::setup_db()
{
    QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE");
    database.setDatabaseName(getRootFolder());

    database.open();

// Read the folders from iiSU Launcher Folder, then update the current .db file
}