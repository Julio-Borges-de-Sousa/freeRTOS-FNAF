# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/julio/pico/pico-sdk/tools/pioasm"
  "/home/julio/UFC/SO2/projeto_final/build/pioasm"
  "/home/julio/UFC/SO2/projeto_final/build/pioasm-install"
  "/home/julio/UFC/SO2/projeto_final/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/tmp"
  "/home/julio/UFC/SO2/projeto_final/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp"
  "/home/julio/UFC/SO2/projeto_final/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src"
  "/home/julio/UFC/SO2/projeto_final/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/julio/UFC/SO2/projeto_final/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/julio/UFC/SO2/projeto_final/build/pico-sdk/src/rp2_common/pico_cyw43_driver/pioasm/src/pioasmBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()
