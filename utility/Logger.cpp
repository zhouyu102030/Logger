#include <iostream>
#include "Logger.h"

using namespace yazi::utility;

const char* Logger::s_level[LEVEL_COUNT] = {
    "DEBUG",
    "INFO",
    "WARN",
    "ERROR",
    "FATAL"
};

Logger::Logger() : m_level(DEBUG), m_maxbyte(0), m_currbyte(0){

}

Logger::~Logger(){
    close();
}

Logger* Logger::m_instance = nullptr;

Logger* Logger::instance(){
    if(m_instance == nullptr){
        m_instance = new Logger();
    }
    return m_instance;
}

void Logger::open(const std::string & filename){
    m_filename = filename;
    m_fout.open(filename, std::ios::app);
    if(m_fout.fail()){
        throw std::logic_error("open log file error" + filename);
    }
    m_file = fopen(filename.c_str(), "a");
    m_fd = fileno(m_file);
}

void Logger::close(){
    if(m_fout.is_open()){
        m_fout.close();
    }
}

void Logger::rotate(){

    close(); // 关闭当前日志文件

    // 生成时间戳
    time_t t = time(nullptr);
    struct tm* ptm = localtime(&t);
    char timestamp[32];
    memset(timestamp, 0, sizeof(timestamp));
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d_%H-%M-%S", ptm);
    // 生成新的文件名
    std::string new_filename = m_filename + "_" + timestamp;
    
    if(rename(m_filename.c_str(), new_filename.c_str()) != 0){
        std::cerr << "Failed to rename log file: " << strerror(errno) << std::endl;
    }

    open(m_filename); // 重新打开日志文件
    m_currbyte = 0; // 重置当前字节数
}

