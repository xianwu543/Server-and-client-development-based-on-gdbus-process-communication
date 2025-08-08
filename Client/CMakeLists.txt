cmake_minimum_required(VERSION 3.10)
project(TestClient)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GIO REQUIRED gio-2.0)
link_directories(../Service/build)

# Debug客户端
add_executable(client_debug src/TestClient.cpp)
target_include_directories(client_debug PRIVATE ../Service/include)
target_compile_options(client_debug PRIVATE ${GIO_CFLAGS} -Wall -g)
target_link_libraries(client_debug training_debug ${GIO_LIBRARIES})
set_target_properties(client_debug PROPERTIES RUNTIME_OUTPUT_DIRECTORY build)

# Release客户端
add_executable(client_release src/TestClient.cpp)
target_include_directories(client_release PRIVATE ../Service/include)
target_compile_options(client_release PRIVATE ${GIO_CFLAGS} -Wall -O2 -s)
target_link_libraries(client_release training ${GIO_LIBRARIES})
set_target_properties(client_release PROPERTIES RUNTIME_OUTPUT_DIRECTORY build)

# 测试客户端
add_executable(test_client src/test_client.cpp)
target_include_directories(test_client PRIVATE ../Service/include)
target_compile_options(test_client PRIVATE ${GIO_CFLAGS} -Wall -O2 -s)
target_link_libraries(test_client training ${GIO_LIBRARIES})
set_target_properties(test_client PROPERTIES RUNTIME_OUTPUT_DIRECTORY build)
