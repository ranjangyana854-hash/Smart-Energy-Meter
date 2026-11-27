
//************************************************** MACROS *****************************************************
//**************** MODE *********************
#define IN 0
#define OUT 1
#define ALT 2
#define ANL 3
//**************** PORT *********************
#define GPIOA 0
#define GPIOB 1
#define GPIOC 2

//**************** PINS *********************
#define BUZZER 12
#define RED_LED 13
#define GREEN_LED 14
#define SW_UP 8
#define SW_DN 9
#define SW_ENT 10

//***************** DATA *********************
#define SET 1
#define RESET 0


//******************************************* FUNCTION DECLARATIONS *************************************************
void my_gpio_init(int port);
void my_gpio_pin_mode (int port,int pin,int mode);
void my_gpio_write_pin(int port,int pin,int data);
void my_gpio_toggle(int port,int pin);
int my_gpio_read_pin(int port,int pin);
