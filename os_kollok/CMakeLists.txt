cmake_minimum_required(VERSION 3.16)

project(os_kollok LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(os_kollok main.cpp)

include(GNUInstallDirs)
install(TARGETS os_kollok
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
