#include "appdirectories.h"
#include <QStandardPaths>

QString getRootFolder()
{
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/iiSU-x86";
}

QString getConsolesFolder()
{ // What do I do if it doesn't exist?
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/iiSU-x86/iiSULauncher/assets/media/roms/consoles";
}

QString getDbLoc()
{
    return (getConsolesFolder() + "/user_database.db");
}