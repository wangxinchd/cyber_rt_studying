add_subdirectory(class01_test_mainboard)
add_subdirectory(class02_test_callback)
add_subdirectory(class03_different_component)
add_subdirectory(class04_test_hack)
add_subdirectory(class05_time_studying)

add_subdirectory(class11_protobuf_reflection)


# install path
set(INSTALL_PATH ${CMAKE_SOURCE_DIR}/../install)
install(FILES conf/cyber.pb.conf
  DESTINATION ${INSTALL_PATH}/examples/conf
)