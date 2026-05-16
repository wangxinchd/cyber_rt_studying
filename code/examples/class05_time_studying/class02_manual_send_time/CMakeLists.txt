cmake_minimum_required(VERSION 3.5.1)

project(class05_manual_send_time)

set(CMAKE_CXX_STANDARD 14)
include_directories(${CMAKE_SOURCE_DIR})

add_executable(manual_send_time
    main.cc
    ${CMAKE_SOURCE_DIR}/cyber/proto/clock.pb.cc
)

target_link_libraries(manual_send_time cyber)

# install path
set(INSTALL_PATH ${CMAKE_SOURCE_DIR}/../install)

install(TARGETS manual_send_time
    RUNTIME DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class02_manual_send_time/bin
)

install(FILES conf/cyber.pb.conf
    DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class02_manual_send_time/conf
)

file(GLOB SCRIPT_FILES "scripts/*.sh")
install(FILES ${SCRIPT_FILES}
    DESTINATION ${INSTALL_PATH}/examples/class05_time_studying/class02_manual_send_time/scripts
    PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ
                GROUP_EXECUTE GROUP_READ
                WORLD_EXECUTE WORLD_READ
)

