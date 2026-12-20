#include "appdirectories.h"
#include <QStandardPaths>

QString getRootFolder()
{
    return QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/iiSU-x86";
}