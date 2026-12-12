#include "raster.hpp"
#include <stdexcept>

namespace raster {
// Temporary shortcut for testing demos. Task 10 designs the final menu.
Scene demo(int number) {
    if (number < 1 || number > 9) throw std::out_of_range("Unknown demo");
    static Scene (*const tasks[])() = {
        task1, task2, task3, task4, task5, task6, task7, task8, task9
    };
    return tasks[number - 1]();
}
}
