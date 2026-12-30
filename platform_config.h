// ****************************************************************************
//                                 
//  Config!
//
// ****************************************************************************

//#define CPU_EMU       1  // standalone emulated CPU
//#define CPU_6502      1  // standlone with 6502 CPU
#define PET_32K       1  // inside PET

//#define PET_16K       1  // inside PET


#define PET 1 			// For HyperGFX!


#if (defined(PET_16K) || defined(PET_32K))
#define OLD_LAYOUT      1
#endif


#if (defined(CPU_EMU) || defined(CPU_6502))
//#define HAS_NETWORK     1     // enable network wifi (standalone mode emu only)  
//#define HAS_USBHOST     1		// enable USB keyboard (standalone mode only)
#endif

#define PETIO_A000      1     // enable A000-AFFF ROM emulation
//#define PETIO_EDIT      1     // enable E000-E7FF ROM emulation

#define SIXTYHZ         1     // 60Hz mode
//#define WIFI_AP         1     // WIFI as access point (preferred!)

#if (defined(CPU_EMU) || defined(CPU_6502))
#define PETIO_EDIT      1
#endif

#define HAS_SND     1       // enable audio

#define VGA_DMA_CHANNEL 2 // requires 2 channels
#define AUD_DMA_CHANNEL 4 // requires 1 channel

#define HDMI_D0_PLUS    0 // GPIO12
#define HDMI_D0_MINUS   1 // GPIO13
#define HDMI_CLK_PLUS   2 // GPIO14 
#define HDMI_CLK_MINUS  3 // GPIO15
#define HDMI_D2_PLUS    4 // GPIO16
#define HDMI_D2_MINUS   5 // GPIO17
#define HDMI_D1_PLUS    6 // GPIO18
#define HDMI_D1_MINUS   7 // GPIO19

// Speaker
#define AUDIO_PIN       21

// Petbus PIO config
#define CONFIG_PIN_BUS_DATA_BASE 0 /* 8+1(RW) pins */
#define CONFIG_PIN_BUS_RW (CONFIG_PIN_BUS_DATA_BASE + 8)
#define CONFIG_PIN_BUS_CONTROL_BASE (CONFIG_PIN_BUS_DATA_BASE + 9) //CE DATA,ADDRLO,ADDRHI
//#define CONFIG_PIN_BUS_PHI2  buswrite_PIN_BUS_PHI2 // defined in pio code

#ifdef OLD_LAYOUT // VGA/HDMI for hyperpetpico (DATADIR inverted, DATADIR and RESET reversed, CS0/1/2 reversed order)
#define CONFIG_PIN_BUS_DATADIR 28
#define CONFIG_PIN_BUS_RESET   22
#else
#define CONFIG_PIN_BUS_DATADIR 22
#define CONFIG_PIN_BUS_RESET   28
#define CONFIG_PIN_CLOCK       27  // 6502 clock IN
#define CONFIG_PIN_IRQ         20  // PET_IRQ to 6502 CPU standalone


#endif
