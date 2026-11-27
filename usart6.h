

void usart6_init();
void usart6_outchar(unsigned char ch);
void out_string(char arr[]);
unsigned char usart6_inchar_blocking();
unsigned char usart6_inchar_unblock();
unsigned char usart6_inchar_timeout(int time);