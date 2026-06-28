cmake_minimum_required(VERSION 4.0)

# list of source files
set(cuberilleTableGenerator_files cuberilleTableGenerator.cpp)

# define the executable
if(WIN32)
  add_executable(ctg WIN32 ${cuberilleTableGenerator_files})
else()
  add_executable(ctg ${cuberilleTableGenerator_files})
endif()

# in Windows + Visual Studio we need this to make it a console application
if(WIN32)
  if(MSVC)
    set_target_properties(ctg PROPERTIES LINK_FLAGS "/SUBSYSTEM:CONSOLE")
  endif(MSVC)
endif(WIN32)

# install application
set(BIN_DIR ${CMAKE_INSTALL_PREFIX}/bin)

# target_link_libraries(cuberilleTableGenerator core io util wrl)
target_link_libraries(ctg ${LIB_LIST})

install(TARGETS ctg DESTINATION ${BIN_DIR})

