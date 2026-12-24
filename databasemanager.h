#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

class DatabaseManager
{
public:
    DatabaseManager();
    static void setup_connection();
    static void sync_with_folder();
    static void update_db();

private:

};

#endif // DATABASEMANAGER_H
