#include "nyanlogger/nyanlogger.hpp"
#include <ctime>
#include <stdexcept>
#include <filesystem>
#include <fstream>



namespace fs = std::filesystem;
//using namespace std;

namespace nyanlog {

    // Generate Time and Date
    std::string generate_time(const char* str) {
        // для файла "log_%d-%m-%Y_%H-%M-%S.txt"
        // для даты "%H:%M:%S"
        // для времени "%d-%m-%Y"

        std::time_t now = std::time(nullptr);
        std::tm* local_time = std::localtime(&now);

        std::ostringstream file_name;
        file_name << std::put_time(local_time, str);

        return file_name.str();
    }

    std::time_t now = std::time(nullptr);
    std::tm* local_time = std::localtime(&now);


    // Write to file
    void Logger::write_to_file(const std::string& message) {
        file_ << message;
        file_.flush();
    }

    // Write to line
    void Logger::write_to_line(const std::string& message) {
        (*line_out_) << message;
        line_out_->flush();
    }

    // Checking for correct format
    bool Logger::check_format(const std::string& format) {
        const std::string tokens = "TDFLMtf#%";

        for(int i = 0; i < format.size(); ++i) {
            if(format[i] != '%') continue;
            if(i + 1 >= format.size()) return false;

            char spec = format[i + 1];

            if(spec == '%') {
                ++i;
                continue;
            }

            if(tokens.find(spec) == std::string::npos) return false;

            ++i;
        }
        return true;
    }

    // level to string
    const char* to_string(Log_Levels lvl) {
        switch (lvl) {
            case DEBUG:   return "DEBUG";
            case INFO:    return "INFO";
            case WARNING: return "WARNING";
            case ERROR:   return "ERROR";
            case FATAL:   return "FATAL";
        }
        return "UNKNOWN";
    }


    // Constructor: Output to LINE
    Logger::Logger(const std::string& new_format, Output_Type type) {
        if (type != Output_Type::LINE) {
            throw std::invalid_argument("Use Logger(format, FILE, path) for FILE output");
        }
        if(!check_format(new_format)) {
            throw std::invalid_argument("Use correct tokens after %: T, D, F, L, M, t, f, #, %");
        }
        type_ = Output_Type::LINE;
        line_out_ = &std::cout;
        format_ = new_format;
    }

    // Constructorр: Output to FILE OR Output to All
    Logger::Logger(const std::string& new_format, Output_Type type, const std::string& dir) {
        if (type != Output_Type::FILE && type != Output_Type::ALL) {
            throw std::invalid_argument("Use Logger(format, LINE) for LINE output");
        }
        if(!check_format(new_format)) {
            throw std::invalid_argument("Use correct tokens after %: T, D, F, L, M, t, f, #, %");
        }
        format_ = new_format;
        type_ = type;

        fs::create_directories(dir);
        fs::path file_path = fs::path(dir) / generate_time("log_%d-%m-%Y_%H-%M-%S.txt");

        file_.open(file_path, std::ios::out);
        if (!file_.is_open()) {
            throw std::runtime_error("Cannot open log file");
        }
    }

    // Create full message
    std::string Logger::log_formatting(Log_Levels level, const std::string &message, 
        const char *file, int line, const char* func) {

        std::string result;
        
        for(int i = 0; i < format_.size(); ++i) {
            if(format_[i] != '%') {
                result += format_[i];
                continue;
            }
            
            if(i + 1 >= format_.size()) return result;

            char spec = format_[i + 1];

            if (spec == '%') { 
                result += '%'; 
                ++i; 
                continue; 
            }

            switch (format_[i + 1]) {
                case 'T': {
                    result += generate_time("%H:%M:%S");
                    break;
                }
                case 'D': {
                    result += generate_time("%d-%m-%Y");
                    break;
                }
                case 'F':
                    result += file;
                    break;
                case 'L':
                    result += to_string(level);
                    break;
                case 'M':
                    result += message;
                    break;
                case 't':          // ЕБАНАЯ МНОГОПОТОЧНООООООООООООООСТЬ
                    result += 't'; // ЕБАНАЯ МНОГОПОТОЧНООООООООООООООСТЬ
                    break;         // ЕБАНАЯ МНОГОПОТОЧНООООООООООООООСТЬ
                case 'f':
                    result += func;
                    break;
                case '#':
                    result += std::to_string(line);
                    break;
                default:
                    result += '%'; 
                    result += spec;
                    break;
            }
            ++i;
        }
        return result + '\n';
    }

    // Writes to a file or to the console depending on the input type
    void Logger::log(Log_Levels level, const std::string& message, 
        const char* file, int line, const char* func) {

        std::string format_msg = log_formatting(level, message, file, line, func);

        if(type_ == Output_Type::LINE || type_ == Output_Type::ALL) write_to_line(format_msg);
        if(type_ == Output_Type::FILE || type_ == Output_Type::ALL) write_to_file(format_msg);
    }

    // Set new message format
    void Logger::set_fromat(std::string new_format) {
        if(!check_format(new_format)) {
            throw std::invalid_argument("Use correct tokens after %: T, D, F, L, M, t, f, #, %");
        }
        format_ = new_format;
    }

    // Set new output time (FILE, LINE, ALL(FILE & LINE))
    void Logger::set_output_type(Output_Type new_type) {
        if(new_type != Output_Type::LINE && new_type != Output_Type::FILE && new_type != Output_Type::ALL) {
            throw std::invalid_argument("Use FILE / LINE / ALL");
        }
        type_ = new_type;
    }

}