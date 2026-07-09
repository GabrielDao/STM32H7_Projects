#include "stm32h723xx.h"
#include "lcd1602.h"
#include "delay.h"


// USE PORTA on STM32 H7

// PA0 = RS
// PA1 = R/W
// PA2 = E

// PA3 = DB0
// PA4 = DB1
// PA5 = DB2
// PA6 = DB3
// PA7 = DB4
// PA8 = DB5
// PA9 = DB6
// PA10 = DB7

// Enable AHB4 BUS Peripheral

void LCD_PORT_Init(void){
    
    // Enable GPIOA Clock
    RCC->AHB4ENR |= RCC_AHB4ENR_GPIOAEN;

    // MODER  (GPIO port mode register) PB0-PB2 (RS, R/W, E)
    GPIOA->MODER &= ~(0x0000003FU); // MODER[5:0] CLEAR
    GPIOA->MODER |= (0x00000015U); // MODER[5:0] SET 01: General purpose output mode

    // OTYPER (GPIO port output type register)
    GPIOA->OTYPER &= ~(0x00000007U); // OTYPER[2:0] CLEAR 0: Output push-pull (reset state)

    // PUPDR  (GPIO port pull-up/pull-down register)
    GPIOA->PUPDR &= ~(0x0000003FU); // PUPDR[5:0] CLEAR 0: No pull-up, pull-down

    // IDR    (GPIO port input data register)
    // BSRR   (GPIO port bit set/reset)


}

void LCD_Init(void){

    // Power on

    // Wait time > 15 ms after VDD > 4.5V

    // Function set: 8-bit mode
    
    // Wait time > 4.1 ms

    // Function set: 8-bit mode

    // Wait time > 100 us

    // Function set: 8-bit mode

    // Specify number of display lines
    // Specify character font

    // Display off

    // Display clear

    // Entry mode set
}


// PIN DESCRIPTION

// VSS = Ground
// VDD = +5.0V Power supply for logic operating
// V0 = Adjusting supply voltage for LCD driving (Potentiometer)

/*
    RS = A signal for selecting registers:
    1: Data Register (for read and write)
    0: Instruction Register (for write), Busy flag-Address Counter (for read)
*/

/*
    R/W = Read/Write Mode
    1: Read mode
    0: Write mode
*/

/*
    E = An enable signal for writing or reading data
*/

// DB0-DB7 = 8-bit bi-directional data bus


// A = +5.0V Power supply for backlight
// K = The backlight ground



// Write "00H" to DDRAM and set DDRAM address to "00H" from AC
void clear_display(void){
    
    // Write 00H to DDRAM

    // RS = 0
    LCD_RS_LOW();
    // R/W = 0
    LCD_RW_LOW();

    // DB7 = 0
    // DB6 = 0
    // DB5 = 0
    // DB4 = 0
    // DB3 = 0
    // DB2 = 0
    // DB1 = 0
    // DB0 = 1

    LCD_DATABUS_WRITE(0x01);

    LCD_EnablePulse();
    delay_ms(2U);   // 1.53ms execultion time

}


// Set DDRAM address to "00H" from AC and return cursor to its original position if shifted.
// The contents of DDRAM are not changed.
void return_home(void){

    LCD_RS_LOW();

    LCD_RW_LOW();

    LCD_DATABUS_WRITE(0x02U);

    LCD_EnablePulse();

    delay_ms(2U);   // 1.53ms execution time

}


// Assign cursor moving direction and enable/disable shift of entire display
// RS=0 R/W=0 | 0 0 0 0 0 1 I/D SH 
void entry_mode_set(uint8_t ID, uint8_t SH) {

    // I/D = 1 (cursor moves right)
    // I/D = 0 (cursor moves left)

    // SH = 0 (do not shift display)
    // SH = 1 (shift entire display after each data write)

    LCD_RS_LOW();
    LCD_RW_LOW();

    uint8_t cmd = 0x04U
                | ((ID & 0x01U) << 1)       // I/D -> DB1
                | (SH & 0x01U);             // SH  -> DB0

    LCD_DATABUS_WRITE(cmd);
    LCD_EnablePulse();
    delay_us(39U);

}


// Set display (D), cursor (C), and cursor blink (B) on/off
// RS=0 R/W=0 | 0 0 0 0 1 D C B
void display_on_off_control(uint8_t D, uint8_t C, uint8_t B) {

    // D = 1 (display ON)
    // D = 0 (display OFF)

    // C = 1 (cursor ON)
    // C = 0 (cursor OFF)

    // B = 1 (cursor blink ON)
    // B = 0 (cursor blink OFF)

    LCD_RS_LOW();
    LCD_RW_LOW();

    uint8_t cmd = 0x08U
                | ((D & 0x01U) << 2)
                | ((C & 0x01U) << 1)
                | (B & 0x01U);

    LCD_DATABUS_WRITE(cmd);
    LCD_EnablePulse();
    delay_us(39U);

}


// Set cursor moving/display shift control and direction (DDRAM unchanged)
// RS=0 R/W=0 | 0 0 0 1 S/C R/L X X
void cursor_or_display_shift(uint8_t SC, uint8_t RL) {

    // S/C = 0 (move cursor)
    // S/C = 1 (shift entire display)

    // R/L = 0 (shift/move left)
    // R/L = 1 (shift/move right)

    LCD_RS_LOW();
    LCD_RW_LOW();

    uint8_t cmd = 0x10U
                | ((SC & 0x01U) << 3)
                | ((RL & 0x01U) << 2);

    LCD_DATABUS_WRITE(cmd);
    LCD_EnablePulse();
    delay_us(39U);

}

// Set interface data length, display lines, and font
// RS=0 R/W=0 | 0 0 1 DL N F X X
void function_set(uint8_t DL, uint8_t N, uint8_t F){

    LCD_RS_LOW();
    LCD_RW_LOW();

    uint8_t cmd = 0x20U
                | ((DL & 0x01U) << 4)
                | ((N & 0x01U) << 3)
                | ((F & 0x01U) << 2);
    
    LCD_DATABUS_WRITE(cmd);
    LCD_EnablePulse();
    delay_us(39U);
    

    // DL = 1 (8-bit interface)
    // DL = 0 (4-bit interface)

    // N = 1 (2-line display)
    // N = 0 (1-line display)

    // F = 1 (5x11 dot font)
    // F = 0 (5x8 dot font)

}





// Set CGRAM address in address counter
// RS=0 R/W=0 | 0 1 AC5 AC4 AC3 AC2 AC1 AC0
void set_CGRAM_address(uint8_t value){

    LCD_RS_LOW();

    LCD_RW_LOW();

    GPIOA->BSRR |= (0x00000200U); // Set DB6 = 1

    LCD_DATABUS_WRITE(value);

    LCD_EnablePulse();

}


// Set DDRAM address in address counter
// RS=0 R/W=0 | 1 AC6 AC5 AC4 AC3 AC1 AC0
void set_DDRAM_address(uint8_t value){

    LCD_RS_LOW();

    LCD_RW_LOW();

    GPIOA->BSRR |= (0x00000400U); // Set DB7 = 1

    LCD_DATABUS_WRITE(value);

    LCD_EnablePulse();

}


// Whether during internal operation or not can be known by reading BF.
// The contents of address counter can also be read.
void read_busyflag_and_address(void){
    // TODO: requires switching DB0-DB7 to input mode temporarily
}


// Write data into internal RAM (DDRAM/CGRAM).
void write_data_to_RAM(uint8_t value){

    LCD_RS_HI();

    LCD_RW_LOW();

    LCD_DATABUS_WRITE(value);

    LCD_EnablePulse();
    
}


// Read data from internal RAM (DDRAM/CGRAM).
void read_data_from_RAM(void){

}


void LCD_EnablePulse(void){

    // Drive Enable pin HI
    LCD_E_HIGH();
    // Delay
    delay_us(1U);       // >450ns pulse width, 1us safe margin

    // Drive Enable pin LOW
    LCD_E_LOW();
    // Delay

}


// E = PA2
void LCD_E_HIGH(void){

    GPIOA->BSRR |= (0x00000004U); // SET PA2 in BSRR

}

void LCD_E_LOW(void){

    GPIOA->BSRR |= (0x00040000U); // CLEAR PA2 in BSRR

}



// RS = PA0
void LCD_RS_HI(void){

    GPIOA->BSRR |= (0x00000001U); // SET PA0 in BSRR

}

void LCD_RS_LOW(void){

    GPIOA->BSRR |= (0x00010000U); // CLEAR PA0 in BSRR

}

// R/W = PA1
// R/W = 0 (WRITE)
void LCD_RW_LOW(void){

    GPIOA->BSRR |= (0x00020000U); // CLEAR PA1 in BSRR

}

// R/W = 1 (READ)
void LCD_RW_HI(void){

    GPIOA->BSRR |= (0x00000002U); // SET PA1 in BSRR

}





// PA3 = DB0
// PA4 = DB1
// PA5 = DB2
// PA6 = DB3
// PA7 = DB4
// PA8 = DB5
// PA9 = DB6
// PA10 = DB7

void LCD_DATABUS_WRITE(uint8_t value){

    //MODER
    //OTYPER
    //PUPDR
    //BSRR

    GPIOA->MODER &= ~(0x003FFFC0U); // CLEAR PA3-PA10 MODER[21:6]
    GPIOA->MODER |= (0x00155540U); // MODER[21:6] SET 01: General purpose output mode

    GPIOA->OTYPER &= ~(0x000007F8U); // OTYPER[10:3]: Output push-pull (reset state)
    
    GPIOA->PUPDR &= ~(0x003FFFC0U); // PUPDR[21:6] CLEAR 0: No pull-up, pull-down

    GPIOA->BSRR |= (value << 3);

}

void LCD_DATABUS_READ(void){
    // TODO: requires switching DB0-DB7 to input mode temporarily
}