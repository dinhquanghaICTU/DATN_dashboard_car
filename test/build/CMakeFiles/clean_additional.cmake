# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles/test_qt_app_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/test_qt_app_autogen.dir/ParseCache.txt"
  "test_qt_app_autogen"
  )
endif()
