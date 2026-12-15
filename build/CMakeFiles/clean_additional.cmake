# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  [[CMakeFiles\tictactoe_core_autogen.dir\AutogenUsed.txt]]
  [[CMakeFiles\tictactoe_core_autogen.dir\ParseCache.txt]]
  [[CMakeFiles\tictactoe_gui_autogen.dir\AutogenUsed.txt]]
  [[CMakeFiles\tictactoe_gui_autogen.dir\ParseCache.txt]]
  [[CMakeFiles\tictactoe_tests_autogen.dir\AutogenUsed.txt]]
  [[CMakeFiles\tictactoe_tests_autogen.dir\ParseCache.txt]]
  "tictactoe_core_autogen"
  "tictactoe_gui_autogen"
  "tictactoe_tests_autogen"
  )
endif()
