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

void DatabaseManager::sync_with_folder() // This assume setup_db() has already run.
{
    // Create the Missing from db and fs containers

    QSet<QString> missingFromFs;
    QList<QString> missingFromDb;

    // Retrieve all of them currently in Db
    QSqlQuery fromDb;
    fromDb.prepare("SELECT folder FROM games");
    fromDb.exec();

    while(fromDb.next())
    {

    }


    // Update the db file on what boxarts/folders are actually present from the folder
    // From the db, we will populate our vectors with the data for the images that we're getting from the folder.
    return;
}