cmake_minimum_required(VERSION 3.12)

# Pull in PICO SDK (must be before project)
include(pico_sdk_import.cmake)

set(TARGET hyperpetpico)
#set(TARGET hyperpetpicowifi)

project(${TARGET} C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

OPTION(PICO_PLATFORM "Build specific pico platform" OFF)

# Initialize the Pico SDK
pico_sdk_init()

include_directories(.)
include_directories(_vga)
include_directories(_hdmi)
include_directories(_gfx)
include_directories(_audio)
include_directories(_resid)
include_directories(_petemu)
include_directories(_petbus)
include_directories(_network)
include_directories(_usb_kbd)
include_directories(_decomp)
include_directories(_flashfs)
include_directories(_flashfs/fatfs)
include_directories(_usb_serial)

if( ${TARGET} MATCHES "hyperpetpicowifi" )
add_compile_definitions(${TARGET} PUBLIC HAS_NETWORK=1)
endif()

set(MAIN_SOURCES
		main.cpp
	)

set(GFXRENDER_SOURCES
		_gfx/gfx_tile8.S
		_gfx/gfx_tile16.S
		_gfx/gfx_text8.S
		_gfx/gfx_textbi8.S
		_gfx/gfx_sprite16.S
		_gfx/gfx_color.S
		_gfx/hypergfx.cpp
	)

set(GFXOUTPUT_SOURCES
		_hdmi/hdmi_framebuffer.cpp
	)

set(SID_SOURCES 
		_resid/sid.cpp
		_resid/reSID.cpp	
	)

set(PETBUS_SOURCES 
		_petbus/memmap.cpp		
	)

set(PETEMU_SOURCES 
		_petemu/mos6502.cpp		
	)

if( ${TARGET} MATCHES "hyperpetpicowifi" )
set(NETWORK_SOURCES 	
		_network/network.cpp
		_network/dhcpserver.c
	)
endif()

set(USB_SOURCES 	
		_usb_kbd/hid_app.c
	)

set(DECOMP_SOURCES 	
		_decomp/decrunch.c
	)

set(FF_SOURCES
#		_flashfs/flash.c
		_flashfs/fatfs_disk_ro.c
		_flashfs/fatfs/ff.c	
		_flashfs/fatfs/diskio.c
		_flashfs/fatfs/ffunicode.c
	)

if(PICO_PLATFORM MATCHES "rp2350")
set(USBSERIAL_SOURCES
		_usb_serial/dev_lowlevel.c
	)
endif()

add_executable(${TARGET}
		${MAIN_SOURCES}
		${GFXRENDER_SOURCES}
		${GFXOUTPUT_SOURCES}
		${SID_SOURCES}
		${PETEMU_SOURCES}
		${PETBUS_SOURCES}
		${DECOMP_SOURCES}		
		${NETWORK_SOURCES}
		${FF_SOURCES}
		${USB_SOURCES}
		${USBSERIAL_SOURCES}
	)

pico_generate_pio_header(${TARGET} ${CMAKE_CURRENT_LIST_DIR}/_petbus/busreadwrite.pio)
pico_generate_pio_header(${TARGET} ${CMAKE_CURRENT_LIST_DIR}/_petbus/busreadwrite_oldlayout.pio)
pico_generate_pio_header(${TARGET} ${CMAKE_CURRENT_LIST_DIR}/_petbus/clock.pio)

target_link_libraries(${TARGET} 
        pico_multicore
	pico_stdlib
	hardware_dma
	hardware_spi
	hardware_adc
	hardware_pio
	hardware_pwm	    
        hardware_flash
        tinyusb_host 
        tinyusb_board
	tinyusb_pico_pio_usb
	)

if( ${TARGET} MATCHES "hyperpetpicowifi" )
target_link_libraries(${TARGET}
        pico_cyw43_arch_lwip_threadsafe_background
        pico_lwip_tftp
	)
endif()

target_compile_definitions(${TARGET} PRIVATE
        PIO_USB_DP_PIN_DEFAULT=2
	PICO_DEFAULT_PIO_USB_DP_PIN=2
    )

target_include_directories(${TARGET} PRIVATE ${CMAKE_CURRENT_LIST_DIR} )

target_compile_definitions(${TARGET} PRIVATE PICO_CLOCK_AJDUST_PERI_CLOCK_WITH_SYS_CLOCK=1)

#target_compile_definitions(${TARGET} PRIVATE CFG_TUSB_DEBUG=2)
#target_compile_options(${TARGET} PUBLIC -O2)
#target_compile_options(${TARGET} PUBLIC -Wall -Wextra -Wno-unused-function -Wno-unused-parameter)
IF (NOT DEFINED N_SD_CARDS)
    SET(N_SD_CARDS 1)
ENDIF()
target_compile_definitions(${TARGET} PUBLIC N_SD_CARDS=${N_SD_CARDS})

pico_enable_stdio_uart(${TARGET} FALSE)
#pico_enable_stdio_usb(${TARGET} TRUE)

#suppress_pico_sdk_warnings()


pico_add_extra_outputs(${TARGET})
