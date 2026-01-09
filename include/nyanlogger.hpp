#ifndef NYAN_LOGGER_HPP
#define NYAN_LOGGER_HPP

#include <iostream>


namespace nyan_log {

    enum Log_Levels { DEBUG, INFO, WARNING, ERROR, FATAL };
    enum Output_Type { FILE, LINE };

    class Logger {
    public:

        // Конструктор по умолчанию
        Logger();

        // LINE: путь не нужен
        Logger(const std::string& new_format, Output_Type new_type) 
            : format_(new_format), type_(new_type) {
            if (new_type != LINE) {
                throw std::invalid_argument("Use Logger(format, FILE, path) for FILE output");
            }
        }

        // FILE: путь обязателен
        Logger(const std::string& new_format, Output_Type new_type, const std::string& new_output_path)
            : format_(new_format), type_(new_type), output_path_(new_output_path) {
            if (new_type != FILE) {
                throw std::invalid_argument("Use Logger(format, LINE) for LINE output");
            }
        }

        void log(Log_Levels level, const std::string message, const char* file, int line_number);

        void set_fromat(std::string new_format);

        void set_output_type(Output_Type new_type);

        void set_output_path(const std::string& new_output_path);
        
    private:
        std::string message_;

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
        Output_Type type_ = LINE;                    // <- default type
        std::string output_path_;                    // <- default path
    };

    // <-- File Type -->
    #define LINE nyan_log::LINE
    #define FILE nyan_log::FILE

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


#endif // nyan_log_HPP