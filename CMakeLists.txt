#############################################################################################
#############################################################################################
CMAKE_MINIMUM_REQUIRED(VERSION 3.5)

SET (GCC gcc-15.2.0)
EXECUTE_PROCESS(COMMAND PATH=$PATH:C:/System/MSYS2/ucrt64/bin)
SET (CMAKE_C_COMPILER   C:/System/MSYS2/ucrt64/bin/gcc.exe)
SET (CMAKE_CXX_COMPILER C:/System/MSYS2/ucrt64/bin/g++.exe)


#############################################################################################
# Defintions
PROJECT(OREIntegration)
SET(PROJ_DIR ${CMAKE_CURRENT_SOURCE_DIR})
MESSAGE("-- CMAKE_SYSTEM_NAME: ${CMAKE_SYSTEM_NAME}")
SET (_WINDOWS TRUE)

SET (LIB_TYPE SHARED)
SET (BUILD_SHARED_LIBS ON)
SET (CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS OFF)
IF (NOT CMAKE_BUILD_TYPE)
	SET (CMAKE_BUILD_TYPE Release)
ENDIF ()
SET (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -lm -fPIC -ftls-model=global-dynamic ")
SET (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20 -fPIC -ftls-model=global-dynamic ")
ADD_DEFINITIONS(-DLIB_CONFIGURATION="${CMAKE_BUILD_TYPE}" -DR_NO_REMAP -D_UTL_CURRENT_TIME -D_WIN64 -D_GCC -D_XL
				-D_WINVER=0x0A00 -D_WIN32_WINNT=0x0A00)


#############################################################################################
# Check dependencies
SET (Boost_USE_STATIC_LIBS ON)
SET(Boost_NO_WARN_NEW_VERSIONS TRUE)
SET(BOOST_INCLUDEDIR  C:/System/Boost/include)
SET(BOOST_LIBRARYDIR  C:/System/Boost/lib)
FIND_PACKAGE(Boost REQUIRED COMPONENTS chrono date_time filesystem log log_setup regex log log_setup python3.14 regex serialization thread timer)

SET(CMAKE_FIND_LIBRARY_SUFFIXES .lib .a .dll.a .dll .DLL)

SET (ORE_DIR C:/Library/ORE/ORE)
SET (ORE_LIB C:/Library/ORE/lib)
SET (QL_DIR C:/Library/ORE/ORE/QuantLib)
FIND_LIBRARY (ORELIBS NAMES OREAnalytics OREData QuantExt QuantLib PATHS ${ORE_LIB})
IF (NOT(ORELIBS))
	MESSAGE(FATAL_ERROR "${ORELIBS} -- Can't find QuantLib in ${ORE_LIB} !")
ELSE ()
	MESSAGE(STATUS "${ORELIBS} -- Found QuantLib!")
ENDIF ()

SET (R_DIR C:/Program\ Files/R/R-4.5.2)
FIND_FILE(RDLL NAMES R PATHS ${R_DIR}/bin/x64)
MESSAGE(STATUS "Looking for R File -- ${RDLL} !")
FIND_LIBRARY(RLIB NAMES R.dll PATHS ${R_DIR}/bin/x64)
IF (NOT(RLIB))
	MESSAGE(FATAL_ERROR "${RLIB} -- Can't find R in ${R_DIR} !")
ELSE ()
	MESSAGE(STATUS "${RLIB} -- Found R!")
ENDIF ()

# Rcpp: ask R where the package is installed (override with -DRCPP_DIR=...)
IF (NOT RCPP_DIR)
	EXECUTE_PROCESS(COMMAND "${R_DIR}/bin/Rscript.exe" -e "cat(system.file(package='Rcpp'))"
					OUTPUT_VARIABLE RCPP_DIR OUTPUT_STRIP_TRAILING_WHITESPACE)
ENDIF ()
IF (NOT EXISTS "${RCPP_DIR}/include/Rcpp.h")
	MESSAGE(FATAL_ERROR "Can't find Rcpp (RCPP_DIR='${RCPP_DIR}') - install it in R or pass -DRCPP_DIR=...")
ELSE ()
	MESSAGE(STATUS "${RCPP_DIR} -- Found Rcpp!")
ENDIF ()

SET (XL_DIR C:/Program\ Files/Microsoft\ Office/root/Office16)
FIND_FILE(XLDLL NAMES XLCALL32.DLL PATHS ${XL_DIR})
MESSAGE(STATUS "Looking for XLCALL32.DLL -- ${XLDLL} !")
FIND_LIBRARY(XLDLL NAMES XLCALL32.DLL PATHS ${XL_DIR})
IF (NOT(XLDLL))
	MESSAGE(FATAL_ERROR "${XLDLL} -- Can't find XLCALL32.DLL in ${XL_DIR} !")
ELSE ()
	MESSAGE(STATUS "${XLDLL} -- Found XLCALL32.DLL!")
ENDIF ()

SET (P_DIR C:/System/Python314)
FIND_FILE(PYTHON_INCLUDE NAMES Python.h PATHS ${P_DIR}/include)
MESSAGE(STATUS "Looking for Python.h -- ${PYTHON_INCLUDE} !")
FIND_LIBRARY(PYTHON3_LIB NAMES python3 python314 PATHS ${P_DIR}/libs NO_DEFAULT_PATH)
FIND_LIBRARY(PYTHON314_LIB NAMES python314 python3 PATHS ${P_DIR}/libs NO_DEFAULT_PATH)
IF (NOT(PYTHON3_LIB) OR NOT(PYTHON314_LIB))
	MESSAGE(FATAL_ERROR "${PYTHON3_LIB} ${PYTHON314_LIB} -- Can't find Python libs in ${P_DIR}/libs !")
ELSE ()
	MESSAGE(STATUS "${PYTHON3_LIB} ${PYTHON314_LIB} -- Found Python library: ${PYTHON3_LIB} ${PYTHON314_LIB} ")
ENDIF ()


#############################################################################################
# Directories
INCLUDE_DIRECTORIES(
	 ${PROJ_DIR}
	 ${PROJ_DIR}/src
	 ${QL_DIR}
	 ${ORE_DIR}/OREAnalytics
	 ${ORE_DIR}/OREData
	 ${ORE_DIR}/QuantExt
	 ${R_DIR}/include
	 ${RCPP_DIR}/include
     ${P_DIR}/include
	 ${Boost_INCLUDE_DIRS}
)

LINK_DIRECTORIES(
	 ${PROJ_DIR}/build
	 ${ORE_LIB}
	 ${QL_DIR}/lib
	 ${R_DIR}/bin/x64
	 ${P_DIR}/libs
	 ${Boost_LIBRARY_DIRS}
	 ${XL_DIR}
)


#############################################################################################
# Files

# Base files without Excel dependencies
SET(SRC_FILES_BASE
	${PROJ_DIR}/src/ORE.cpp 
	${PROJ_DIR}/src/Data/Data.cpp
	${PROJ_DIR}/src/Data/DataObject.cpp
	${PROJ_DIR}/src/Data/ExcelLink/EasyXLL.cpp
	${PROJ_DIR}/src/Data/ExcelLink/ExcelLink.cpp
	${PROJ_DIR}/src/Data/ExcelLink/OperUtils.cpp
	${PROJ_DIR}/src/Data/ExcelLink/VariantUtils.cpp
	${PROJ_DIR}/src/Data/KeyID.cpp
	${PROJ_DIR}/src/Data/ObjectContainer.cpp
	${PROJ_DIR}/src/Data/ResultData.cpp
	${PROJ_DIR}/src/Data/Specification.cpp
	${PROJ_DIR}/src/Data/Variant.cpp
	${PROJ_DIR}/src/Data/VariantConverter.cpp
	${PROJ_DIR}/src/Data/VariantReport.cpp
	${PROJ_DIR}/src/Data/XML.cpp
	${PROJ_DIR}/src/Interface/Functions.cpp
	${PROJ_DIR}/src/OREIntegration.cpp
	${PROJ_DIR}/src/Query/Query.cpp
	${PROJ_DIR}/src/Query/QueryCalendar.cpp
	${PROJ_DIR}/src/Query/QueryNumerics.cpp
	${PROJ_DIR}/src/Query/QueryORE.cpp
	${PROJ_DIR}/src/Query/QueryTemplate.cpp
	${PROJ_DIR}/src/Query/QueryYieldCurve.cpp
	${PROJ_DIR}/src/RunPython.cpp
	${PROJ_DIR}/src/Traits/Traits.cpp
	${PROJ_DIR}/src/Utilities/Arguments.cpp
	${PROJ_DIR}/src/Utilities/Definitions.cpp
	${PROJ_DIR}/src/Utilities/Exception.cpp
	${PROJ_DIR}/src/Utilities/Utilities.cpp
)

# Excel-specific files
SET(SRC_FILES_XLL
    ${PROJ_DIR}/src/Data/ExcelLink/comsupp.cpp
	${PROJ_DIR}/src/Interface/ExcelInterface.cpp
    ${PROJ_DIR}/src/Interface/GenericInterface.cpp
    ${PROJ_DIR}/src/Interface/VBAInterface.cpp
)

SET(SRC_FILES_PYTHON
    ${PROJ_DIR}/src/Interface/GenericInterface.cpp
	${PROJ_DIR}/src/Interface/PyInterface.cpp
	${PROJ_DIR}/src/OREPython.cpp
)

SET(SRC_FILES_R
	${PROJ_DIR}/src/Data/R/SEXPUtils.cpp
	${PROJ_DIR}/src/Interface/RInterface.cpp
 	${PROJ_DIR}/src/Interface/RcppExports.cpp
    ${PROJ_DIR}/src/Interface/GenericInterface.cpp
)


#############################################################################################
# Targets
ADD_COMPILE_OPTIONS($<$<NOT:$<CONFIG:Debug>>:-O3> -fPIC -ftls-model=global-dynamic -Wno-dev -Wno-attributes -Wno-deprecated -Wno-write-strings )

# Base static library without Excel dependencies
ADD_LIBRARY(OREBaseArchive STATIC ${SRC_FILES_BASE})
TARGET_LINK_LIBRARIES(OREBaseArchive OREAnalytics OREData QuantExt QuantLib -Wl,--start-group ${Boost_LIBRARIES} -Wl,--end-group odbc32 ole32 oleaut32 secur32 ws2_32 uuid bcrypt synchronization)
TARGET_LINK_OPTIONS(OREBaseArchive PRIVATE)

# Executable
ADD_EXECUTABLE(OREApp ${PROJ_DIR}/src/OREApp.cpp ${PROJ_DIR}/src/Interface/GenericInterface.cpp ${PROJ_DIR}/src/Data/ExcelLink/comsupp.cpp)
TARGET_LINK_LIBRARIES(OREApp OREBaseArchive)
TARGET_LINK_OPTIONS(OREApp PRIVATE)

IF (_WINDOWS)
	# Excel Add-In (.xll)
	ADD_LIBRARY(OREXl ${LIB_TYPE} ${SRC_FILES_XLL})
	SET_TARGET_PROPERTIES(OREXl PROPERTIES
		PREFIX ""
		SUFFIX ".xll"
	)
	TARGET_LINK_LIBRARIES(OREXl OREBaseArchive XLCALL32)
	TARGET_LINK_OPTIONS(OREXl PRIVATE -Wl,${PROJ_DIR}/src/OREXl.def)

	# Python Extension (.pyd)
	ADD_LIBRARY(OREPython ${LIB_TYPE} ${SRC_FILES_PYTHON})
	SET_TARGET_PROPERTIES(OREPython PROPERTIES
		PREFIX ""
		SUFFIX ".pyd"
	)
	TARGET_COMPILE_DEFINITIONS(OREPython PRIVATE HAVE_SNPRINTF=1)
	TARGET_LINK_LIBRARIES(OREPython OREBaseArchive ${Boost_LIBRARIES} ${PYTHON314_LIB} ${PYTHON3_LIB})
	TARGET_LINK_OPTIONS(OREPython PRIVATE -Wl,${PROJ_DIR}/src/OREPython.def -static -static-libgcc -static-libstdc++)

	# R Package (.dll)
	ADD_LIBRARY(ORER ${LIB_TYPE} ${SRC_FILES_R})
	SET_TARGET_PROPERTIES(ORER PROPERTIES
		PREFIX ""
		SUFFIX ".dll"
	)
	TARGET_LINK_LIBRARIES(ORER OREBaseArchive R)
	TARGET_LINK_OPTIONS(ORER PRIVATE -Wl,${PROJ_DIR}/src/ORER.def)
ENDIF()

ADD_DEPENDENCIES(OREXl OREBaseArchive)
ADD_DEPENDENCIES(OREPython OREBaseArchive)
ADD_DEPENDENCIES(ORER OREBaseArchive)
