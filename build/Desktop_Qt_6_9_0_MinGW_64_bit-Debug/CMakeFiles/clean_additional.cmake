# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\ParallelExperiment_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ParallelExperiment_autogen.dir\\ParseCache.txt"
  "ParallelExperiment_autogen"
  )
endif()
