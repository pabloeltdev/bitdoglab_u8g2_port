cmake_minimum_required(VERSION 3.10)

project(bitdoglab_u8g2_port VERSION 0.0.1 DESCRIPTION "Port da biblioteca u8g2 para a placa BitDogLab")

add_library(bitdoglab_u8g2_port src/u8g2_port.c)

target_include_directories(bitdoglab_u8g2_port
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(bitdoglab_u8g2_port
    PRIVATE
        hardware_i2c
        bitdoglab_joystick
    PUBLIC
        pico_stdlib
        u8g2
)