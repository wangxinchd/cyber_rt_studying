cmake_minimum_required(VERSION 3.5.1)

project(class05_class01_send_time)

set(CMAKE_CXX_STANDARD 14)
include_directories(${CMAKE_SOURCE_DIR})

add_library(class05_class01_send_time SHARED
    send_time_component.cc
    ${CMAKE_SOURCE_DIR}/cyber/proto/clock.pb.cc
)

target_link_libraries(class05_class01_send_time cyber)

# install path
set(INSTALL_PATH ${CMAKE_SOURCE_DIR}/../install)

install(TARGETS class05_class01_send_time
    ARCHIVE DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class01_send_time/lib
    LIBRARY DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class01_send_time/lib
    RUNTIME DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class01_send_time/bin
)

file(GLOB DAG_FILES "dag/*.dag")
install(FILES ${DAG_FILES}
    DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class01_send_time/dag
)

install(FILES conf/cyber.pb.conf
    DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class01_send_time/conf
)

file(GLOB SCRIPT_FILES "scripts/*.sh")
install(FILES ${SCRIPT_FILES}
    DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class01_send_time/scripts
    PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ
                GROUP_EXECUTE GROUP_READ
                WORLD_EXECUTE WORLD_READ
)
