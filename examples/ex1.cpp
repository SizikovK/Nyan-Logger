#include <nyanlogger/nyanlogger.hpp>

using namespace nyanlog;

/*
    T - Time
    D - Date
    F - File Name
    L - log level 
    M - Message
    t - Thread id
    f - function name
    # - Line number

    Template: %{token}  --> %T or %M
    %% ---> just %
*/

int main() {
    Logger log("%M\n", Output_Type::LINE);   //  <--- Output_Type::LINE

    log_msg(log, INFO , "A simple example of using Nyan Logger.");

    // If you want to change the message format, use the set_format("new format")
    log.set_fromat("[%T] [%D] {%L} %M (line: %#)\n");  // <-- /n at the end of the line

    // Output: [local time] [local date] {LEVEL} Your message (line)

    log_debug(log, "This is Debug level baaa");               // default level: DEBUG
    log_info(log, "This is Info level beee");                 // default level: INFO
    log_warn(log, "ALARM ALARM WARNING LEVEL");               // default level: WARNING
    log_error(log, "This is just error, don't worry");         // default level: ERROR

    return 0;
}
