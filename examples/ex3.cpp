#include <nyanlogger/nyanlogger.hpp>

using namespace nyanlog;

/*  
    I'll copy the example from the previous file, but now 
    I'll output the message to a new file AND to the terminal. 
*/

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
    Logger log("%M\n", Output_Type::ALL, "examples/logs/");   //  <--- Output_Type::ALL
    // If you use Output_Type::ALL, be sure to specify the path where the logs folder will appear.

    log_msg(log, INFO , "A simple example of using Nyan Logger.");

    // If you want to change the message format, use the set_format("new format")
    log.set_fromat("[%T] [%D] {%L} %M (line: %#)\n");  // <-- /n at the end of the line

    // Output: [local time] [local date] {LEVEL} Your message (line)


    log_debug(log, "This is Debug level baaa");               // default level: DEBUG
    log_info(log, "This is Info level beee");                 // default level: INFO
    log_warn(log, "ALARM ALARM WARNING LEVEL");               // default level: WARNING
    log_error(log, "This is just error, don't worry");        // default level: ERROR

    // The file log_[date]_[time].txt should appear


    // You can also change the output type
    log.set_output_type(Output_Type::LINE);

    log_msg(log, INFO , "MEOW MEOW MEOW");

    return 0;
}