set(orflib_SOURCES
    math/interpol/piecewisepolynomial.cpp 
    math/random/sobolurng.cpp
    math/stats/errorfunction.cpp
    math/linalg/choldcmp.cpp
    math/linalg/eigensym.cpp
    math/linalg/spectrunc.cpp
    methods/montecarlo/pathgenerator.cpp
    methods/pde/pdebase.cpp
    methods/pde/pde1dsolver.cpp
    pricers/simplepricers.cpp
    pricers/bsmcpricer.cpp
    pricers/bsmcquantopricer.cpp
    pricers/multiassetbsmcpricer.cpp
    pricers/ptpricers.cpp
    market/market.cpp
    market/yieldcurve.cpp
    market/volatilitytermstructure.cpp
)

add_library(orflib STATIC ${orflib_SOURCES})

target_include_directories(orflib PRIVATE 
    .. 
    ${THIRDPARTY_DIRECTORY}/armadillo-${ARMA_VERSION}/include
)
