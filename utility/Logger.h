#pragma once

#include <iostream>
#include <string>
#include <cstring>
#include <fmt/core.h>
#include <fstream>
#include <unistd.h>

namespace yazi{
    namespace utility{

        #define debug(format, ...) \
            Logger::instance()->log(Logger::DEBUG, __FILE__, __LINE__, format, ##__VA_ARGS__)
        #define info(format, ...) \
            Logger::instance()->log(Logger::INFO, __FILE__, __LINE__, format, ##__VA_ARGS__)
        #define warn(format, ...) \
            Logger::instance()->log(Logger::WARN, __FILE__, __LINE__, format, ##__VA_ARGS__)
        #define error(format, ...) \
            Logger::instance()->log(Logger::ERROR, __FILE__, __LINE__, format, ##__VA_ARGS__)
        #define fatal(format, ...) \
            Logger::instance()->log(Logger::FATAL, __FILE__, __LINE__, format, ##__VA_ARGS__)

        class Logger{
        public:
            // 日志级别
            enum Level{
                DEBUG = 0,
                INFO,
                WARN,
                ERROR,
                FATAL,
                LEVEL_COUNT // 用于表示日志级别的数量
            };

            // 将日志写入文件 参数: 日志级别, 文件名, 行号, 格式化字符串, 可变参数
            // 使用引用传递可变参数的时候要注意实参可能是左值也可能是右值，要用 && 来完美转发
            template<typename...Args>
            void log(Level level, const char* file, int line, const char* format, Args&&... arg){

                if(level < m_level){
                    return; // 当前日志级别低于设定级别，忽略该日志
                }

                if(m_fout.fail()){
                    throw std::logic_error("log file is not open");
                }
                
                // 时间戳 - C风格
                time_t ticks = time(NULL); // 获取当前时间戳
                struct tm * ptm = localtime(&ticks); // 转换为本地时间结构体
                char timestamp[32]; // 时间字符串缓冲区
                memset(timestamp, 0, sizeof(timestamp)); // 清空时间字符串缓冲区
                strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", ptm); // 格式化时间字符串

                // 处理可变参数 - C++风格
                std::string message = fmt::format(format, std::forward<Args>(arg)...);

                // 将内容写入文件
                m_fout << timestamp << " "
                    << s_level[level] << " "
                    << file << ":" 
                    << line << " "
                    << message << " "
                    << std::endl;

                m_fout.flush(); // 将缓冲区内容写入硬盘
                fsync(fileno(m_file));  // 强制将操作系统缓冲区数据写入磁盘

                // 写日志后判断是否需要切割日志文件
                m_currbyte = m_fout.tellp(); // 获取当前文件字节数

                std::cout << "m_level: " << m_level << std::endl; // 调试信息
                std::cout << "timestamp: " << timestamp << std::endl; // 调试信息
                std::cout << "currbyte: " << m_currbyte << std::endl; // 调试信息

                if(m_currbyte >= m_maxbyte && m_maxbyte > 0){
                    rotate();
                }
            }

            // 获取单例实例
            static Logger* instance();

            // 打开日志文件
            void open(const std::string & filename);

            // 关闭日志文件
            void close();

            // 设置日志级别
            void setLevel(Level level){
                m_level = level;
            }

            // 日志文件大小限制
            void setMaxByte(int maxbyte){
                m_maxbyte = maxbyte;
            }
        
        private:
            
            // 为了将日志类设计为单例模式，构造函数和析构函数设为私有
            Logger();
            ~Logger();

            // 日志文件切割
            void rotate(); 

        private:
            std::string m_filename; // 日志文件名
            std::ofstream m_fout; // 日志文件输出流
            // 这里将 s_level 声明为类的静态成员变量，为了能够类外定义且能够被所有实例共享
            static const char* s_level[LEVEL_COUNT]; // 日志级别字符串
            static Logger* m_instance; // 单例实例指针
            Level m_level; // 当前日志级别
            int m_maxbyte; // 日志文件最大字节数
            int m_currbyte; // 当前日志文件字节数

            FILE* m_file; // C风格文件指针
            int m_fd; // 文件描述符
        };
    };
}