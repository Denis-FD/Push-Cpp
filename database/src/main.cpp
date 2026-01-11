#include <string>
#include <filesystem>
#include <iostream>

#include "sqlite_db.h"
#include "test.h"
#include "test_db_012.h"

using namespace std::literals;

int main() {
    auto exe_path = std::filesystem::current_path();
    std::string db_path = (exe_path / "push-cpp-server.db").string();
    
    sqlite_db::Database db(db_path);

    std::cout << "TEST DB-003 BEGIN" << std::endl;

    const std::string db_name = "push_events.db"s;
    test_db::CreateAndFillDB(db_name);
    test_db::PrintDBTab(db_name);
    test_db::TestSelectElementsType1();

    std::cout << "TEST DB-003 END" << std::endl;
    std::cout << "---------------" << std::endl;
    std::cout << "TEST DB-012 BEGIN" << std::endl;

    test_db::TestFull(db);

    std::cout << "TEST DB-012 END" << std::endl;    

    return 0;
}
