cmake_minimum_required(VERSION 3.10)
project(TestService)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GIO REQUIRED gio-2.0)

# Debug动态库
add_library(training_debug SHARED src/SharedMemory.cpp)
target_include_directories(training_debug PUBLIC include)
target_compile_options(training_debug PRIVATE ${GIO_CFLAGS} -Wall -g)
target_link_libraries(training_debug ${GIO_LIBRARIES} ssl crypto)
set_target_properties(training_debug PROPERTIES LIBRARY_OUTPUT_DIRECTORY build)

# Release动态库
add_library(training SHARED src/SharedMemory.cpp)
target_include_directories(training PUBLIC include)
target_compile_options(training PRIVATE ${GIO_CFLAGS} -Wall -O2 -s)
target_link_libraries(training ${GIO_LIBRARIES} ssl crypto)
set_target_properties(training PROPERTIES LIBRARY_OUTPUT_DIRECTORY build)

# Debug服务端
add_executable(server_debug src/TestService.cpp src/DBusService.cpp src/SharedMemory.cpp src/ConfigManager.cpp)
target_include_directories(server_debug PRIVATE include)
target_compile_options(server_debug PRIVATE ${GIO_CFLAGS} -Wall -g)
target_link_libraries(server_debug ${GIO_LIBRARIES} ssl crypto)
set_target_properties(server_debug PROPERTIES RUNTIME_OUTPUT_DIRECTORY build)

# Release服务端
add_executable(server_release src/TestService.cpp src/DBusService.cpp src/SharedMemory.cpp src/ConfigManager.cpp)
target_include_directories(server_release PRIVATE include)
target_compile_options(server_release PRIVATE ${GIO_CFLAGS} -Wall -O2 -s)
target_link_libraries(server_release ${GIO_LIBRARIES} ssl crypto)
set_target_properties(server_release PROPERTIES RUNTIME_OUTPUT_DIRECTORY build)



