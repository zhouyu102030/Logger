#include <iostream>
#include "utility/Logger.h"
#include <unistd.h>

using namespace yazi::utility;

int main() {
    Logger::instance()->open("test.log");
    std::cout << "Logger test start..." << std::endl;

    // __FILE__ 和 __LINE__ 是预定义宏，分别表示当前文件名和行号
    // Logger::instance()->log(Logger::Level::INFO, __FILE__, __LINE__, "This is an info message111. {}, {} ", 42, "Tom");
    
    // Logger::instance()->setLevel(Logger::Level::DEBUG); // 设置日志级别,低于该级别的日志将被忽略
    Logger::instance()->setMaxByte(100); // 设置日志文件最大行数，超过该行数将重新创建日志文件

    // 上面直接写 Logger::instance()->log() 也可以用宏来简化
    // debug("No{}", 1);
    // sleep(1);
    // info("No{}", 2);
    // sleep(1);
    // warn("No{}", 3);
    // sleep(1);
    // error("No{}", 4);
    // sleep(1);
    // fatal("No{}", 5);

    debug("No{}", 1);
    info("No{}", 2);
    warn("No{}", 3);
    error("No{}", 4);
    fatal("No{}", 5);
    
    return 0;
}