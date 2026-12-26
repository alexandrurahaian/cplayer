# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\cplayer_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\cplayer_autogen.dir\\ParseCache.txt"
  "SQLiteCpp\\CMakeFiles\\SQLiteCpp_autogen.dir\\AutogenUsed.txt"
  "SQLiteCpp\\CMakeFiles\\SQLiteCpp_autogen.dir\\ParseCache.txt"
  "SQLiteCpp\\SQLiteCpp_autogen"
  "SQLiteCpp\\sqlite3\\CMakeFiles\\sqlite3_autogen.dir\\AutogenUsed.txt"
  "SQLiteCpp\\sqlite3\\CMakeFiles\\sqlite3_autogen.dir\\ParseCache.txt"
  "SQLiteCpp\\sqlite3\\sqlite3_autogen"
  "cplayer_autogen"
  )
endif()
