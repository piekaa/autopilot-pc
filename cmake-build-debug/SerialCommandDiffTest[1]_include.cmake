if(EXISTS "C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug/SerialCommandDiffTest.exe")
  if(NOT EXISTS "C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug/SerialCommandDiffTest[1]_tests.cmake" OR
     NOT "C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug/SerialCommandDiffTest[1]_tests.cmake" IS_NEWER_THAN "C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug/SerialCommandDiffTest.exe" OR
     NOT "C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug/SerialCommandDiffTest[1]_tests.cmake" IS_NEWER_THAN "${CMAKE_CURRENT_LIST_FILE}")
    include("C:/Program Files/CMake/share/cmake-3.30/Modules/GoogleTestAddTests.cmake")
    gtest_discover_tests_impl(
      TEST_EXECUTABLE [==[C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug/SerialCommandDiffTest.exe]==]
      TEST_EXECUTOR [==[]==]
      TEST_WORKING_DIR [==[C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug]==]
      TEST_EXTRA_ARGS [==[]==]
      TEST_PROPERTIES [==[]==]
      TEST_PREFIX [==[]==]
      TEST_SUFFIX [==[]==]
      TEST_FILTER [==[]==]
      NO_PRETTY_TYPES [==[FALSE]==]
      NO_PRETTY_VALUES [==[FALSE]==]
      TEST_LIST [==[SerialCommandDiffTest_TESTS]==]
      CTEST_FILE [==[C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug/SerialCommandDiffTest[1]_tests.cmake]==]
      TEST_DISCOVERY_TIMEOUT [==[5]==]
      TEST_XML_OUTPUT_DIR [==[]==]
    )
  endif()
  include("C:/Users/Piotr/CLionProjects/MSFS-controller/cmake-build-debug/SerialCommandDiffTest[1]_tests.cmake")
else()
  add_test(SerialCommandDiffTest_NOT_BUILT SerialCommandDiffTest_NOT_BUILT)
endif()
