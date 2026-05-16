define_property(GLOBAL PROPERTY exposed_srcs BRIEF_DOCS "SDK exposed sources." FULL_DOCS "SDK exposed sources.")
set_property(GLOBAL PROPERTY exposed_srcs "")

define_property(GLOBAL PROPERTY STATIC_COMPONENTS BRIEF_DOCS "Static libs in compilation." FULL_DOCS "Static libs in compilation.")
set_property(GLOBAL PROPERTY STATIC_COMPONENTS "")

define_property(GLOBAL PROPERTY HAL_ROM_SRCS BRIEF_DOCS "HAL sources placed in ROM." FULL_DOCS "HAL sources placed in ROM.")
set_property(GLOBAL PROPERTY HAL_ROM_SRCS "")

define_property(GLOBAL PROPERTY INCLUDE_ROM BRIEF_DOCS "Link ROM with lib" FULL_DOCS "Link ROM with current lib")
set_property(GLOBAL PROPERTY INCLUDE_ROM "")

define_property(GLOBAL PROPERTY RAM_COMMON_libs BRIEF_DOCS "Stores all RAM_COMMON_libs." FULL_DOCS "Stores all RAM_COMMON_libs")
set_property(GLOBAL PROPERTY RAM_COMMON_libs "")

define_property(GLOBAL PROPERTY RAM_WIFI_libs BRIEF_DOCS "Stores all RAM_WIFI_libs." FULL_DOCS "Stores all RAM_WIFI_libs")
set_property(GLOBAL PROPERTY RAM_WIFI_libs "")

define_property(GLOBAL PROPERTY RAM_BL_libs BRIEF_DOCS "Stores all RAM_BL_libs." FULL_DOCS "Stores all RAM_BL_libs")
set_property(GLOBAL PROPERTY RAM_BL_libs "")

define_property(GLOBAL PROPERTY RAM_APP_libs BRIEF_DOCS "Stores all RAM_APP_libs." FULL_DOCS "Stores all RAM_APP_libs")
set_property(GLOBAL PROPERTY RAM_APP_libs "")

define_property(GLOBAL PROPERTY RAM_USER_APP_libs BRIEF_DOCS "Stores all RAM_USER_APP_libs." FULL_DOCS "Stores all RAM_USER_APP_libs")
set_property(GLOBAL PROPERTY RAM_USER_APP_libs "")

define_property(GLOBAL PROPERTY TB_libs BRIEF_DOCS "Stores all TB_libs." FULL_DOCS "Stores all TB_libs")
set_property(GLOBAL PROPERTY TB_libs "")

define_property(GLOBAL PROPERTY FPGA_libs BRIEF_DOCS "Stores all FPGA_libs." FULL_DOCS "Stores all FPGA_libs")
set_property(GLOBAL PROPERTY FPGA_libs "")
