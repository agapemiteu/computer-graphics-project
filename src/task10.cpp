#include "raster.hpp"
#include <sstream>
#include <stdexcept>

namespace raster {
Scene demo(int number) {
    if(number<1 || number>9) throw std::out_of_range("Unknown demo");
    static Scene (*const tasks[])()={task1,task2,task3,task4,task5,task6,task7,task8,task9};
    return tasks[number-1]();
}

bool parseNumbers(const std::string& input, std::vector<int>& values) {
    values.clear();
    std::istringstream stream(input);
    std::string token;
    while(stream>>token) {
        std::istringstream item(token);
        int value;
        char extra;
        if(!(item>>value) || (item>>extra) || values.size()>=60) {
            values.clear(); return false;
        }
        values.push_back(value);
    }
    return !values.empty();
}
}
