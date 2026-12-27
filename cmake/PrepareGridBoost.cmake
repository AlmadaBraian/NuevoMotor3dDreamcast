# Offline, run from the repository root. Source and license in the IV report.
set(archive "${CMAKE_CURRENT_BINARY_DIR}/build/III/boost_1_93_0.zip")
file(SHA256 "${archive}" digest)
if(NOT digest STREQUAL "bbd41bccca000a50cb1b7ad0cd62a852978edbb851a222a613601b2d35092b6c")
    message(FATAL_ERROR "Unexpected Boost archive")
endif()
file(ARCHIVE_EXTRACT INPUT "${archive}" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/build/III"
    PATTERNS "boost_1_93_0/boost/*" "boost_1_93_0/LICENSE_1_0.txt")
