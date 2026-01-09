#include "nyanlogger.hpp"
#include <ctime>
#include <stdexcept>
#include <filesystem>
#include <fstream>


using namespace nyan_log;
namespace fs = std::filesystem;
//using namespace std;

// Generate File Name
std::string Logger::generate_file_name() {
    std::time_t now = std::time(nullptr);
    std::tm* local_time = std::localtime(&now);

    std::ostringstream file_name;
    file_name << std::put_time(local_time, "log_%Y-%m-%d_%H-%M-%S.txt");

    return file_name.str();
}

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


// Constructor: Output to LINE
Logger::Logger(const std::string& new_format, Output_Type type) 
    : format_(new_format) {
    if (type != LINE) {
        throw std::invalid_argument("Use Logger(format, FILE, path) for FILE output");
    }
    type_ = LINE;

    line_out_ = &std::cout;
}

// Constructorр: Output to FILE OR Output to All
Logger::Logger(const std::string& new_format, Output_Type type, const std::string& dir)
    : format_(new_format) {
    if (type != FILE && type != ALL) {
        throw std::invalid_argument("Use Logger(format, LINE) for LINE output");
    }
    type_ = type;

    fs::create_directories(dir);
    fs::path file_path = fs::path(dir) / generate_file_name();

    file_.open(file_path, std::ios::out);
    if (!file_.is_open()) {
        throw std::runtime_error("Cannot open log file");
    }
}

void Logger::log(const Log_Levels& level, const std::string& message, const char* file, const int& line_number) {
    if(type_ == LINE || type_ == ALL) write_to_line(message);
    if(type_ == FILE || type_ == ALL) write_to_file(message);
}

// Set new message format
void Logger::set_fromat(std::string new_format) {
    if(!check_format(new_format)) {
        throw std::invalid_argument("Use correct tokens after %: T, D, F, L, M, t, f, #");
    }
    format_ = new_format;
}

// Set new output time (FILE, LINE, ALL(FILE & LINE))
void Logger::set_output_type(Output_Type new_type) {
    if(new_type != LINE || new_type != FILE || new_type != ALL) {
        throw std::invalid_argument("Use FILE / LINE / ALL");
    }
    type_ = new_type;
}


int main() {
    Logger logfile(" ", FILE, "../logs/");
    Logger logline(" ", LINE);
    Logger logALL(" ", ALL, "../logs/");

    //log_msg(logfile, DEBUG, "EEEE");

    //log_msg(logline, DEBUG, "EEEE");

    log_msg(logALL, DEBUG, "EEEE");

    return 0;
}