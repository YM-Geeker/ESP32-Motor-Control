# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "D:/o00886731/ESP32_IDF/V5_5/v5.5/esp-idf/components/bootloader/subproject")
  file(MAKE_DIRECTORY "D:/o00886731/ESP32_IDF/V5_5/v5.5/esp-idf/components/bootloader/subproject")
endif()
file(MAKE_DIRECTORY
  "D:/o00886731/ESP32_Demo/esp32_no_board/esp32_no_board/build/bootloader"
  "D:/o00886731/ESP32_Demo/esp32_no_board/esp32_no_board/build/bootloader-prefix"
  "D:/o00886731/ESP32_Demo/esp32_no_board/esp32_no_board/build/bootloader-prefix/tmp"
  "D:/o00886731/ESP32_Demo/esp32_no_board/esp32_no_board/build/bootloader-prefix/src/bootloader-stamp"
  "D:/o00886731/ESP32_Demo/esp32_no_board/esp32_no_board/build/bootloader-prefix/src"
  "D:/o00886731/ESP32_Demo/esp32_no_board/esp32_no_board/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/o00886731/ESP32_Demo/esp32_no_board/esp32_no_board/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "D:/o00886731/ESP32_Demo/esp32_no_board/esp32_no_board/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
