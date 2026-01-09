#ifndef NYAN_LOGGER_HPP
#define NYAN_LOGGER_HPP

#include <iostream>

namespace nyan_log {

    enum Log_Levels { DEBUG, INFO, WARNING, ERROR, FATAL };
    enum Output_Type { FILE, LINE, ALL };

    class Logger {
    private:
        // Generate File Name
        std::string generate_file_name();

        // Write to file
        void write_to_file(const std::string& message);

        // Write to line
        void write_to_line(const std::string& message);

        // Checking for correct format
        bool check_format(const std::string& format);

    public:
        // Default constructor
        Logger() = default;

        // Constructor: Output to LINE
        Logger(const std::string& new_format, Output_Type type);

        // Constructorр: Output to FILE
        Logger(const std::string& new_format, Output_Type type, const std::string& dir);

        // Destructor
        ~Logger() = default;


        // Writes to a file or to the console depending on the input type
        void log(const Log_Levels& level, const std::string& message, const char* file, const int& line_number);

        // Set new message format
        void set_fromat(std::string new_format);

        // Set new output time (FILE, LINE, ALL(FILE & LINE))
        void set_output_type(Output_Type new_type);
           
    private:
        // T - Time
        // D - Date
        // F - File Name
        // L - log level 
        // M - Message
        // t - Thread id
        // f - function name
        // # - Line number

        //[18:33:32.231] [main/DEBUG] Hello world
        std::string format_ = "[%T] [%f/%L]: %M\n";  // <- default format
        Log_Levels level_ = DEBUG;                   // <- default level

        Output_Type type_ = LINE;
        std::ostream* line_out_ = &std::cout;
        std::ofstream file_;
    };

    // <-- Output Type -->
    #define LINE nyan_log::LINE
    #define FILE nyan_log::FILE
    #define ALL nyan_log::ALL

    // <-- Log Level -->
    #define DEBUG nyan_log::DEBUG
    #define INFO nyan_log::INFO
    #define WARNING nyan_log::WARNING
    #define ERROR nyan_log::ERROR
    #define FATAL nyan_log::FATAL


    /* <======= HANDMADE LOGER OBJECT =======> */

    // <-- Log Message -->
    #define log_msg(loger, level, message) loger.log(level, message, __FILE__, __LINE__)

    #define log_debug(loger, message) loger.log(DEBUG, message, __FILE__, __LINE__)
    #define log_info(loger, message) loger.log(INFO, message, __FILE__, __LINE__)
    #define log_warn(loger, message) loger.log(WARNING, message, __FILE__, __LINE__)
    #define log_error(loger, message) loger.log(ERROR, message, __FILE__, __LINE__)
    #define log_fatal(loger, message) loger.log(FATAL, message, __FILE__, __LINE__)


    /* <======= GLOBAL LOGER OBJECT =======> */

    Logger global_logger("[%T] [%f/%L]: %M\n", LINE);

    // <-- Global Log Message -->
    #define glog_msg(level, message) global_loger.log(level, message, __FILE__, __LINE__)

    #define glog_debug(message) global_loger.log(DEBUG, message, __FILE__, __LINE__)
    #define glog_info(message) global_loger.log(INFO, message, __FILE__, __LINE__)
    #define glog_warn(message) global_loger.log(WARNING, message, __FILE__, __LINE__)
    #define glog_error(message) global_loger.log(ERROR, message, __FILE__, __LINE__)
    #define glog_fatal(message) global_loger.log(FATAL, message, __FILE__, __LINE__)

    // <-- Global log Utilites -->
    #define set_global_format(new_format) global_loger.set_fromat(new_format)
    #define set_global_output_type(new_type) global_loger.set_output_type(new_type)
    #define set_global_output_path(new_path) global_loger.set_output_path(new_path)

} // namespace nyan_log


#endif // NYAN_LOGGER_HPP