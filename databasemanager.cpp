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
    database.setDatabaseName(getDbLoc());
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

    QDirIterator consolesFolderIterator(getConsolesFolder(), QDirIterator::NoIteratorFlags);
    // if it's in the file system, then put it in missingFromDb

//TODO A WHILE LOOP THAT CHECKS ALL GAMES AND NOT CONSOLES.
//NOTE: If the file paths don't exist, you're kinda-
    while (consolesFolderIterator.hasNext())
    {
        QString consolePath = consolesFolderIterator.next();
        QDirIterator gameFolderIterator(consolePath, QDir::Dirs | QDir::NoDotAndDotDot, QDirIterator::NoIteratorFlags);

        while (gameFolderIterator.hasNext())
        {
            QString fsPath = QDir::cleanPath(gameFolderIterator.next());

            if (!missingFromFs.remove(fsPath))
            {
                missingFromDb.append(fsPath);
            }
        }
    }




    // Update the db file on what boxarts/folders are actually present from the folder
    // From the db, we will populate our vectors with the data for the images that we're getting from the folder.
    return;
}

void DatabaseManager::update_db()
{

}