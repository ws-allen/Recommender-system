cmake_minimum_required(VERSION 3.13)

## We must specify the C and C++ compilers before the project command
# set(CMAKE_C_COMPILER "/usr/bin/clang")
# set(CMAKE_CXX_COMPILER "/usr/bin/clang++")
set(CMAKE_CXX_FLAGS "-Wall")
set(CMAKE_CXX_STANDARD 17)

project(test_recommender_system)

# Import Microsoft SEAL
find_package(SEAL 4.1 REQUIRED
              PATHS /usr/local/include/) 

# # Import Microsoft SEAL
# find_package(SEAL 4.1.1 EXACT REQUIRED
#               PATHS /home/hs/seal/SEAL-main) 



#   找到seal版本
# find_package(SEAL 4.1 REQUIRED)
# set(SEAL_LIBRARY "SEAL::seal")

# 添加 OpenMP 支持
find_package(OpenMP REQUIRED)
if(OpenMP_CXX_FOUND)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_CXX_LINK_FLAGS}")
endif()


set(REAL_SOURCE_DIR ${PROJECT_SOURCE_DIR}/../src)
set(TEST_SOURCE_DIR ${PROJECT_SOURCE_DIR})



add_executable(test_recommender
               ${TEST_SOURCE_DIR}/test_recommender.cpp
               ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/Bootstrapper.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/ModularReducer.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/Choosemax.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/MinicompFunc.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/MinicompRemez.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/Point.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/PolyUpdate.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/func.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/Polynomial.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/Remez.cpp
                ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common/RemezApp.cpp
            #    ${TEST_SOURCE_DIR}/../src/utils.cpp
               ${TEST_SOURCE_DIR}/../src/matrix.cpp
            #  ${TEST_SOURCE_DIR}/../src/Bootstrapper.cpp
            # #    ${TEST_SOURCE_DIR}/../src/enc_mat_mul.cpp
            #    ${TEST_SOURCE_DIR}/../src/long_enc_cipher.h
            #    ${TEST_SOURCE_DIR}/../src/jiang_enc_cipher.h
            #    ${TEST_SOURCE_DIR}/../src/strassen_block.h
            #    ${TEST_SOURCE_DIR}/../src/R_T_enc_cipher.h
            #    ${TEST_SOURCE_DIR}/../src/coprime_enc_cipher.h
            #    ${TEST_SOURCE_DIR}/../src/block_long_cipher.h
               )
target_include_directories(test_recommender PUBLIC
    /usr/local/include
    /usr/local/include/NTL
    ${CMAKE_SOURCE_DIR}/../include
    ${CMAKE_SOURCE_DIR}/../include/source
    ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping
    ${CMAKE_SOURCE_DIR}/../include/source/bootstrapping/common
)

#set_target_properties(test_recommender PROPERTIES LINK_FLAGS "-static")
                    
if(TARGET SEAL::seal)
    target_link_libraries(test_recommender SEAL::seal)
elseif(TARGET SEAL::seal_shared)
    target_link_libraries(test_recommender SEAL::seal_shared)
else()
    message(FATAL_ERROR "Cannot find target SEAL::seal or SEAL::seal_shared")
endif()

target_link_libraries(test_recommender
    ntl
    gmp
)
