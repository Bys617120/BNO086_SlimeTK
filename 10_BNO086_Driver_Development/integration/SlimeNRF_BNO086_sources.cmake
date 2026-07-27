# Add this block after the existing vqf-c include configuration in the
# editable SlimeNRF Tracker CMakeLists.txt.

set(BNO086_DRIVER_DIR ${CMAKE_SOURCE_DIR}/../../10_BNO086_Driver_Development)
target_sources(app PRIVATE
  ${BNO086_DRIVER_DIR}/src/bno086_protocol.c
  ${BNO086_DRIVER_DIR}/src/bno086_transport.c
  ${BNO086_DRIVER_DIR}/zephyr/src/bno086_zephyr_i2c.c
)
target_include_directories(app PRIVATE
  ${BNO086_DRIVER_DIR}/include
  ${BNO086_DRIVER_DIR}/zephyr/include
)
