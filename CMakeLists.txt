cmake_minimum_required(VERSION 3.29)
project(FileRename VERSION 0.1.0 LANGUAGES CXX)


add_executable(fr src/main.cxx)
set_property(TARGET fr PROPERTY CXX_STANDARD 17)
install(TARGETS fr)
