# Capa Windows automática según el perfil Bluetooth. Solo la mitad central (izquierda) maneja perfiles.
if(CONFIG_ZMK_BLE AND ((NOT CONFIG_ZMK_SPLIT) OR CONFIG_ZMK_SPLIT_ROLE_CENTRAL))
  zephyr_library()
  zephyr_library_include_directories(${APPLICATION_SOURCE_DIR}/include)
  zephyr_library_sources(src/os_layer.c)
endif()
