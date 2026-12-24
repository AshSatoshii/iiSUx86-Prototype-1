#include "appdirectories.h"
#include <QStandardPaths>

QString getRootFolder()
{
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/iiSU-x86";
}

QString getGamesFolder()
{
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/iiSU-x86/iiSULauncher/assets/media/roms/consoles";
}