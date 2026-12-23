set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(mandelbrot
    main.cpp
    mandelbrot.cpp
)

target_include_directories(mandelbrot PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# std::thread требует pthread на Linux/macOS
find_package(Threads REQUIRED)
target_link_libraries(mandelbrot PRIVATE Threads::Threads)