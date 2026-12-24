#include "databasemanager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QStandardPaths>
#include <appdirectories.h>
#include <QDirIterator>

DatabaseManager::DatabaseManager()
{

}

void DatabaseManager::setup_connection()
{
    QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE");
    database.setDatabaseName(getRootFolder());

    database.open();

// Read the folders from iiSU Launcher Folder, then update the current .db file
}

void DatabaseManager::sync_with_folder() // This assume setup_db() has already run.
{
    // Initalize the Database Connection (to the db file)
    QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE");
    database.setDatabaseName(getRootFolder()); // Don't forget to add the actual filepath.

    database.open();

    // Create the Missing from db and fs containers

    QSet<QString> missingFromFs;
    QList<QString> missingFromDb;

    // Retrieve all of them currently in Db
    QSqlQuery fromDb;
    fromDb.prepare("SELECT folder FROM games");
    fromDb.exec();

    while(fromDb.next())
    {
        QString fsPath = QDir::cleanPath(fromDb.value("folder").toString()); // don't forget to clean path using  QDir::cleanPath()
        missingFromFs.insert(fsPath);
    }

    QSet<QString> currentDB = missingFromFs;

    QDirIterator consoleFolderIterator(QDir(getGamesFolder()), QDirIterator::NoIteratorFlags);
    // if it's in the file system, then put it in missingFromDb

//TODO A WHILE LOOP THAT CHECKS ALL GAMES AND NOT CONSOLES.
    while (consoleFolderIterator.hasNext())
    {
        QString fsPath = QDir::cleanPath(consoleFolderIterator.next());

        // Try to remove from the DB set in one lookup
        // if remove() returns false, it wasn't in the DB
        if (!missingFromFs.remove(fsPath))
        {
            missingFromDb.append(fsPath);
        }
    }

    // Update the db file on what boxarts/folders are actually present from the folder
    // From the db, we will populate our vectors with the data for the images that we're getting from the folder.
    return;
}