cmake_minimum_required(VERSION 2.8)
project (test)
set (result ./bin/) 

#add_definitions(-DCGI_MAX_DNB_BASE_COUNT=${dnb_arch_def})
#find_file (google_tcmalloc libtcmalloc.so.0 PATHS  ${CMAKE_CURRENT_SOURCE_DIR}/vendor/google/lib NO_DEFAULT_PATH )

#include_directories()

file (GLOB test_block_src /home/xuweibin/basecall/mine/basecall_module_900/*.c*)
add_library(commonlib ${test_block_src})
add_executable (test_block.out /home/xuweibin/basecall/mine/basecall_module_900/test_block.cpp)


#LINK_DIRECTORIES(/home/xuweibin/workgroup/makeADF/liyuxiang/copyFromCGI/bio/files)//copy library to pwd
#target_link_libraries (test_block.out -lopencv_core -lopencv_imgproc -lopencv_highgui -ltiff -lgsl -lgslcblas -lz -lfftw3 -lboost_system -lboost_thread -lboost_date_time)

#add_subdirectory(libdnbcollection) cmake.list

install(TARGETS test_block.out DESTINATION bin)

