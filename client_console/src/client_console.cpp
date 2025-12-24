#include "client_console_ui.h"

int main() {
    auto client = createUser();
    console_ui::ConsoleUI ui(*client);
    ui.run();
    return 0;
}


