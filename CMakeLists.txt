cmake_minimum_required(VERSION 3.20)
project(SchoolPersonnel)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 控制台人员信息管理程序
add_executable(school_system
        main.cpp
        personmanager.cpp
        person.cpp
        teacher.cpp
        adminstaff.cpp
        student.cpp
        worker.cpp
        graduate.cpp
        account.cpp
        crypto.cpp)

# 类结构测试：多重继承共享基类、静态计数、运算符重载、函数模板
add_executable(test_models
        tests/test_models.cpp
        person.cpp
        teacher.cpp
        adminstaff.cpp
        student.cpp
        worker.cpp
        graduate.cpp)
target_include_directories(test_models PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
    target_compile_options(school_system PRIVATE /utf-8 /W4)
    target_compile_options(test_models PRIVATE /utf-8 /W4 /UNDEBUG)
else()
    target_compile_options(school_system PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(test_models PRIVATE -Wall -Wextra -Wpedantic -UNDEBUG)
endif()
