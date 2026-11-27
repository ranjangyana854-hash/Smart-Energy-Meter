//******************************* FUNCTION DECLARATIONS ****************************************
void my_lcd_pin_init (void);
void my_lcd_init(void);
void my_lcd_write_data(unsigned char);
void my_lcd_write_cmd(unsigned char);
static void write_low_nibble(unsigned char);
static void write_high_nibble(unsigned char);
void my_lcd_write_str(char []);
void my_lcd_write_cus(char arr[]);

//********************MACROS**********************//
#define LCD_D4 0
#define LCD_D5 1
#define LCD_D6 2
#define LCD_D7 3
#define LCD_RS 4
#define LCD_RW 5
#define LCD_EN 8