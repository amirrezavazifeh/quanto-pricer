set(xlorflib_SOURCES
    xlfunctions0.cpp 
    xlfunctions1.cpp 
    xlfunctions2.cpp 
    xlfunctions3.cpp 
    xlfunctions4.cpp 
    xlfunctions5.cpp     
    xlregister0.cpp 
    xlregister1.cpp 
    xlregister2.cpp 
    xlregister3.cpp 
    xlregister4.cpp 
    xlregister5.cpp     
    xlutils.cpp 	
)

add_library(xlorflib SHARED ${xlorflib_SOURCES})

add_dependencies(xlorflib orflib)

target_include_directories(xlorflib PRIVATE
    ..
    ${THIRDPARTY_DIRECTORY}/xlw-${XLW_VERSION}/xlw/include 
    ${THIRDPARTY_DIRECTORY}/armadillo-${ARMA_VERSION}/include 
)

set_target_properties(xlorflib PROPERTIES SUFFIX ".xll")

# compiler and linker option adjustments for targets
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_link_libraries(xlorflib PRIVATE
        ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/orflib${CMAKE_DEBUG_POSTFIX}.lib 
        ${THIRDPARTY_DIRECTORY}/xlw-${XLW_VERSION}/lib/${PLATFORM_TARGET}/xlw${CMAKE_DEBUG_POSTFIX}.lib 
        ${THIRDPARTY_DIRECTORY}/armadillo-${ARMA_VERSION}/lib/${PLATFORM_TARGET}/lapack${CMAKE_DEBUG_POSTFIX}.lib  
        ${THIRDPARTY_DIRECTORY}/armadillo-${ARMA_VERSION}/lib/${PLATFORM_TARGET}/blas${CMAKE_DEBUG_POSTFIX}.lib  
        ${THIRDPARTY_DIRECTORY}/armadillo-${ARMA_VERSION}/lib/${PLATFORM_TARGET}/f2c${CMAKE_DEBUG_POSTFIX}.lib      
    )
    target_link_options(xlorflib PRIVATE /MANIFEST:NO /INCREMENTAL:NO /DEBUG)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_libraries(xlorflib PRIVATE 
	    ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}/liborflib${CMAKE_DEBUG_POSTFIX}.a
	    ${THIRDPARTY_DIRECTORY}/xlw-${XLW_VERSION}/lib/${PLATFORM_TARGET}/libxlw${CMAKE_DEBUG_POSTFIX}.a 
		${THIRDPARTY_DIRECTORY}/armadillo-${ARMA_VERSION}/lib/${PLATFORM_TARGET}/libopenblas.a 
		libgfortran.a libquadmath.a
    )
    target_link_options(xlorflib PRIVATE -static-libgcc -Wl,--undefined=xlAutoOpen)
endif()
