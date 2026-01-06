//#version 59 20231104
//  Baud Rate:115200
//  Paurity: EVEN
//  Write : 53  10  12  33  0d 
//           |  |   |    |   end
//           |  |   |    data
//           |  |   Reg Address: 
//           |  DeviceID
//           Start 53: write, %2 Read   
//  Write : 53 30 30 78 0d //register 0x30 data: 0x78
//  Write : 53 30 33 45 0d //register 0x33 data: 0x78
//  Read :  52 30 33 45 0d //register 0x33 data: 0x78
//  Write : 53 FF 30 35 0d //register 0x30 data: 0x35 fast clock
//  Write : 53 FF 32 35 0d  //register 0x2 data: 0x35 fast clock
// 
//
//
#include 	"pic.h" 
#include 	"serial.h" 
#include	"delay.h"
#include	"delay.h"
#include 	<htc.h>
#include 	"pic16f1937_i2c.h"
#include "Si5351AB_19M2_reg.h"
//include "Si5351AB_16M_Reg.h"

#include "MAX41463GUB.h"
#define chip 1934	//for PLLs


//__CONFIG(FOSC_INTOSC & WDTE_OFF & PWRTE_OFF & MCLRE_ON & CP_OFF & BOREN_OFF & CLKOUTEN_OFF & IESO_OFF & FCMEN_OFF);
//__CONFIG(WDTE_ON & STVREN_OFF & LVP_OFF);

__CONFIG(FOSC_INTOSC & WDTE_OFF & PWRTE_OFF & MCLRE_ON & CP_OFF & CPD_OFF & BOREN_ON & CLKOUTEN_OFF & IESO_ON & FCMEN_ON);
__CONFIG(WRT_OFF & PLLEN_ON & STVREN_OFF & LVP_OFF);

//unsigned char deviceID = 0x10 ;

unsigned char cmd[5]={0x53,0x01,0x1c,0x40, 0x0d};  //W light on
unsigned char device_id = 0x69; //0x69 :fsk, 0x60: clock

unsigned char data2, data1, data0 , i ,j; 

//#define 	TXD     	RC6  	//UART by default
//#define  	RXD 		RC7  	//UART by default
//#define 	SDA     	RC4  	//I2C by default
//#define 	SCL     	RC3  	//I2C by default

#define 	EN_I2C   	RB5  	//I2C mux to fsk, 0: mux, 1: diable 
#define 	I2C_SEL0   	RB3  	//I2C to FSK: 10: FSK3, 11: FSK4
#define 	I2C_SEL1   	RB2  	//I2C to FSK: 00: FSK1, 01: FSK2
#define 	FSK_SEL   	RB1  	//10:915M   00:I2C_Mode
#define 	EN_PA   	RA1  	//0:= PA on, 1: PA off
#define 	EN_CLK   	RD5  	//Si5153: 0:Output, 1: disable output
#define 	A1		   	RE1  	//Si5153: 0:Output, 1: disable output
#define 	LED		   	RA4  	//Si5153: 0:Output, 1: disable output
	
//RD4	U7.9,	P06_WKU: falling edge wakeup. rising edge: sleep
//RD2	U7.3	P00_MODE:L: config, H: UART
//RA6	U7.15	P11_STATUS: L: Link is ok, H: Link is broken
//RD3	U7.6	P03_AUX: 	L: UART Transmit in processing, H: UART Tranmit done		


//____________________________________
//  Baud rate: 115200, even,8,1
//write to SPI   S 0x10 0x20 0x30 0x40     //address=0x1020, dat0x3040
//Read from SPI  R 0x10 0x20                //return 0x30 0x40   0x3040   
//-----------------------------------
unsigned  input=0; 
unsigned char address = 0, value = 0, data = 0;
unsigned char rxcount = 0, n = 0;
void uart_tx(unsigned char d);

void i2c_send_data2_bust(uint8_t slave_address, uint8_t start, uint8_t len) ;
void wait4us(unsigned char n) ;
//short int register_read(short int addr);
//void register_write(short int addr, short int data);
//void resister_n_write(short int addr, short int data);



void sub_rx(void);

unsigned char           temp         @ 0x20;
bit D7              @ ((unsigned)&temp*8)+7;
bit D6              @ ((unsigned)&temp*8)+6;
bit D5              @ ((unsigned)&temp*8)+5;
bit D4              @ ((unsigned)&temp*8)+4;
bit D3              @ ((unsigned)&temp*8)+3;
bit D2              @ ((unsigned)&temp*8)+2;
bit D1              @ ((unsigned)&temp*8)+1;
bit D0              @ ((unsigned)&temp*8)+0;


unsigned char           flag           @ 0x21;
bit p7              @ ((unsigned)&flag*8)+7;
bit p6              @ ((unsigned)&flag*8)+6;
bit p5              @ ((unsigned)&flag*8)+5;
bit p4              @ ((unsigned)&flag*8)+4;
bit p3              @ ((unsigned)&flag*8)+3;
bit p2              @ ((unsigned)&flag*8)+2;
bit p1              @ ((unsigned)&flag*8)+1;
bit tx              @ ((unsigned)&flag*8)+0;


void InitMCU() 
	{ 
//1508 config
//		TRISA  = 0b00001000;         // LOCK at RA3 
//		ANSELA = 0b00000100;;         // All Digital I/O A2= VTUNE DAC
//		TRISB  = 0b00100000;         // RXD on RB5 ,TXD:RB7		
//		ANSELB = 0b00000000;;         // All Digital I/O 
//		TRISC  = 0b00000000;         // C1OUT on RA4 ,CPS on RA2
//		ANSELC = 0b00000000;;         // All Digital I/O 
//1937 configa
		TRISA  = 0b00000000;         // RA2 =Analog
		ANSELA = 0b00000100;;        // All Digital I/O  RA2 =Analog
		TRISB  = 0b00000000;         		
		ANSELB = 0b00000000;;        // All Digital I/O 
		TRISC  = 0b10011000;         // RXD on RC7 ,TXD:RC6
		TRISD  = 0b00000000;         // 
		ANSELD = 0b00000000;;        // All Digital I/O 
		TRISE  = 0b00000010;         // RE1 =LOCK 
		ANSELE = 0b00000000;;        // All Digital I/O 
//----------------------------------
	  //  WDTE = 0x11 ;

//---------------------------------------------------------------------------------
		OPTION_REG = 0x08;  // WPUEN INTEDG  TMR0CS TMR0SE  PSA  PS<2:0>  
		OSCCON = 0x78; 	//16MHz=0x78;8MHz=0x70; 4MHz=0x68; 0x58//1MHz  //1508
//		OSCCON = 0x68; 	//16MHz=0x78;8MHz=0x70; 4MHz=0x68; 0x58//1MHz
//		OSCCON = 0xf0; 	//16MHz=0x78;8MHz=0x70; 4MHz=0x68; 0x58//1MHz
//	  	OSCTUNE = 0x00;  //3e 

//****** UART initialization *******************************************
	//	APFCON =0b10000100;    //                   SSSEL T1GSEL     CLC1 NCO1 
		BAUDCON=0b00000000;    //ABDOVF  RCIDL --   SCKP  BRG16 ----  WUE  ABDEN   
		TXSTA  =0b01100000;    //CSRC    TX9   TXEN SYNC  SENDB BRGH  TRMT TX9D 
		RCSTA  =0b11110000;    //SPEN    RX9   SREN CREN  ADDEN FERR  OERR RX9D 
		BRGH=1;   //9600  0:32MHz, //1:115200
		BRG16=1;  //9600, 0:32MHz  //1:115200
//		SYNC=0;
//		SPBRG  =68; //9600 51/32MHz  //115200:68  
		SPBRGL = 34; // 16MHz clock, system clock = 1508   
//		CREN=1;
//		TXEN=1;
//		SPEN=1;
		PIR1  =0b00000000;    //TMR1GIF ADIF RCIF   TXIF SSPIF CCP1IF TMR2IF TMR1IF
		PIE1  =0b00100000;    //TMR1GIE ADIE RCIE   TXIE SSPIE CCP1IE TMR2IE TMR1IE
		INTCON=0b11000000;    //GIE     PEIE TMR0IE INTE IOCIE TMR0IF INTF   IOCIF   
//******end of UART *****************************************************                                                                                                                                                                                                                                                                                                                                 
		
//		T2CON=0x04;
//		T2CON=0x01;
//		PR2=0xB4;
		
//		T1CON  =0b11000101;    //TMR1CS<1:0>   T1CKPS<1:0> T1OSCEN T1SYNC  -  TMR1ON
//		T1GCON =0b11100010;    

//************* Temperature Sensor  *********************
		FVRCON= 0b11000010;  //FVREN  FVRRDY   TSEN TRRNG  CDAFVR<1:0>  ADFVR<1:0>
		//FVRCONbits.CDAFVR=0x00;   // comparator/DAC fixed reference voltage is off
//		FVRCONbits.CDAFVR=0x01;   // comparator/DAC fixed reference voltage = 1.024V
  		//FVRCONbits.CDAFVR=0x02;   // comparator/DAC fixed reference voltage = 2.048V
		// FVRCONbits.CDAFVR=0x03;     // comparator/DAC fixed reference voltage = 4.096V
//    	FVRCONbits.FVREN=1;         // FVR enabled
//***********************************************************************************
		DACCON0= 0b10100000;   //DACEN   DACLPS   DACOE  -  DACPSS[1:0]  -  DACNSS
		DACCON1= 0b00000000;   //-       -        -      DACR[4:0] 
//***********************************************************************************
//		ADCON0 = 0b00001101;  //----   CHS<4:0>             GO/DONE      ADON   
//		ADCON1 = 0b10000011;  //ADFM   ADCS<2:0>            -------      ADPREF<1:0>   
//************* end of Temperature Sensor  *********************
//		CPSCON0= 0b11001111; //CPSON CPSRM - - CPSRNG[1:0] CPSOUT T0CXS
//		CPSCON1= 0b00000010; //CPS2  channel 2
//***************************************************************************
//               PWM
		CCP1CON = 0b00001100;  //PxM<1:0> DCxB<1:0>(LSBs) CCPxM<3:0>(CCP4/CCP5)
		PWM1CON = 0b00000000;  //PxRSEN,  PxDC<6:0>; number of FOSC/4   
// 		TXCON   = 0b0000000;  // TOUTPS<3:0>, TMRxON,TXCKPS<1:0> 
//
//***************************************************************************
/*		slaveaddress=(cmd[1] &0x0f)*8+2;
		p0=parity(cmd[2]);
		addrbit=cmd[2];
		temp=p0?128:0;
		p1=~parity(temp+slaveaddress);
		p2=~parity(cmd[3]);
		temp=cmd[3];
*/
	} 


void main()
	{ 
		InitMCU(); 
//		DelayUs(255);  //25.6us for 32MHz FOSC
//
//		ref_data = 0x50;   //En 

		DelayUs(1023);  //25.6us for 32MHz FOSC
		DelayUs(1023);  //25.6us for 32MHz FOSC
		DelayUs(1023);  //25.6us for 32MHz FOSC
//		uart_tx(0x53);
//		DelayUs(255);  //25.6us for 32MHz FOSC
//		DelayUs(512);  //25.6us for 32MHz FOSC
//		uart_tx(0x54);
//		DelayUs(1023);  //25.6us for 32MHz FOSC
//		while(count<240)
//	       {
//			dimSlowControl();
//		  }
//		count=0;
//		sub_rx();
//		uart_tx(0x00);
		uart_tx(0x53);
		uart_tx(0x69);
		uart_tx(0x20);
		uart_tx(0x31);
		uart_tx(0x0D);
	if(A1==1){
		LED = 1;
		EN_PA = 1 ; 	//0:= PA on, 1: PA off; 
		EN_CLK  = 1 ; 	//Si5153: 0:Output, 1: disable output
		EN_I2C = 1  ; //I2C for FSK 0= enble, 1 = off
		DelayUs(1023);  //25.6us for 32MHz FOSC
		EN_I2C = 0  ; //I2C for FSK 0= enble, 1 = off
		DelayUs(1023);  //25.6us for 32MHz FOSC
		DelayUs(1023);  //25.6us for 32MHz FOSC
		DelayUs(1023);  //25.6us for 32MHz FOSC
		EN_I2C = 1  ; //I2C for FSK 0= enble, 1 = off
		FSK_SEL = 0 ;  	//10:915M   00:I2C_Mode		
		I2C_SEL1 = 0 ;
		I2C_SEL0 = 0 ;

		DelayUs(1023);  //25.6us for 32MHz FOSC
		DelayUs(1023);  //25.6us for 32MHz FOSC
		DelayUs(1023);  //25.6us for 32MHz FOSC
		DelayUs(1023);  //25.6us for 32MHz FOSC
		EN_CLK = 0;  //OEB: Enable clock output = 0

	//	SEN=0;
		

		i2c_init(I2C_SPEED_FAST_400KHZ ); //I2C_SPEED_STANDARD_100KHZ I2C_SPEED_FAST_400KHZ

			for (i = 0 ; i < SI5351A_REVB_REG_CONFIG_NUM_REGS ; i++)
    	{
			//si5351a_revb_register_t  
			address = si5351a_revb_registers[i].address ;   
			value = si5351a_revb_registers[i].value ;
			/*
			i2c_start() ;
 			i2c_send_address(0x60,0); // read=1/write =0
			i2c_send_data(address) ; //send address
			i2c_send_data(value) ; //send data
			i2c_stop();
			DelayUs(1023);  //25.6us for 32MHz FOSC
			*/
			i2c_send_data2_reg(0x60, address, value);
			data = i2c_read_data4_reg(0x60, address);
			
    	}	
		EN_I2C = 0  ; //I2C for FSK 0= enble, 1 = off

		for(n = 0; n< 4;  n++) 
		{
			// 4 fsk need program 1 by 1
			p3 = n >> 1 & 0b1 ;
			p2 = n & 0b1 ;
			
			I2C_SEL1 = p3 ;
			I2C_SEL0 = p2 ;

		  	// Populate max41463gub  write vector
	
			i2c_send_data2_reg(0x69, 0x17, 0x01);   //fsk software reset
			DelayUs(1023);  //25.6us for 32MHz FOSC
			i2c_send_data2_reg(0x69, 0x17, 0x00);   //fsk software reset
			DelayUs(1023);  //25.6us for 32MHz FOSC
	
			data = i2c_read_data4_reg(0x69, 0x17); // check if reset
	
			//while(data){
	
			//	data = i2c_read_data4_reg(0x69, 0x17);
	
			//}
	
			i2c_send_data2_reg(0x69, 0x1A, 0x80);  //	SCL_STRETCH
	
	    	for (i = 0 ; i < MAX41463GUB_REG_NUMBER ; i++)
	    	{
	      
				//max41463gub_reg_t  
				address = max41463gub_reg[i].address ;
				value = max41463gub_reg[i].value ;
				/*
				i2c_start() ;
	 			i2c_send_address(0x69,0); // read=1/write =0
				i2c_send_data(address) ; //send address
				i2c_send_data(value) ; //send data
				i2c_stop();
				DelayUs(1023);  //25.6us for 32MHz FOSC
				*/
				i2c_send_data2_reg(0x69, address, value);
				//data = i2c_read_data4_reg(0x69, address);
	   		}
	
			DelayUs(1023);  //25.6us for 32MHz FOSC
	
			//i2c_send_data2_reg(0x69, 0x0A, 0x00); //bit2:I2CTXEN1
			i2c_send_data2_reg(0x69, 0x10, 0x00); //bit2: I2CTXEN2
	
			DelayUs(5023);  //25.6us for 32MHz FOSC
	
			//i2c_send_data2_reg(0x69, 0x0A, 0x04); //bit2:I2CTXEN1
			i2c_send_data2_reg(0x69, 0x10, 0x04); //bit2: I2CTXEN2

		}		

		DelayUs(5023);  //25.6us for 32MHz FOSC

		for(n = 0; n< 4;  n++) 
		{
			// 4 fsk need program 1 by 1
			p3 = n >> 1 & 0b1 ;
			p2 = n & 0b1 ;
			
			I2C_SEL1 = p3 ;
			I2C_SEL0 = p2 ;
		  	// Populate max41463gub  write vector	
			i2c_send_data2_reg(0x69, 0x06, 0x00);   //fsk software reset
			DelayUs(1023);  //25.6us for 32MHz FOSC
	
		}


		EN_PA = 1 ;

		DelayUs(1023);  //25.6us for 32MHz FOSC
		EN_PA = 0 ;
		p1 = 1 ;

		//set BLE
		tx = 0 ;
		}
	else{ 				//slave=1, master = 0
		tx = 1 ;
		
		}
		while(1)
		{
			if (tx){
				//send adc data to BLE
				
				DelayUs(1023);  //25.6us for 32MHz FOSC
				CLRWDT();
				}
			CLRWDT();

//			mipi(cmd[2],cmd[3]);			
//			DelayUs(1023);  //25.6us for 32MHz FOSC
//			DelayUs(1023);  //25.6us for 32MHz FOSC
//			DelayUs(250);  //25.6us for 32MHz FOSC
/*			uart_tx(0x31);
			uart_tx(0x56);
			uart_tx(0x0d);
			if(!LOCK)
				REF_SEL = ref_data ;
*/
//			tx = 1;
//			register_write(0x0032, 0x57);

//			tx = 0;
//			register_write(0x0082, 0x7c);

		 } 
		
//-----------------------------------------------------------


				

} 

void interrupt ISR(void) 
{
	if(TMR0IF) 
		{
			TMR0IF=0;
//			count++;
//			TMR0=0x80;
		}
 
	if(C1IF)   	C1IF=0;
    if(TXIF) {
			TXIF=0;
			RCIF =0	;
			}
	if(TMR1IF) 
		{
			TMR1IF=0;
			TMR1ON=0;
			TMR1L=0;
			TMR1H=0;
			TMR1ON=1;
		}


	if(RCIF) 
		{                                //SW1 was just pressed
			RCIF=0;
	//		parity_check=RX9D;
	//		RCIF=0;
			input = getch(); //get the first byte and compare with DID;
	//		uart_tx(input);
			if(RX9D==parity(input)) 
			{
				CLRWDT();
				cmd[rxcount]=input;
				if((cmd[0]==0x53) | (cmd[0]==0x52)| (cmd[0]==0x55) )
				 	rxcount++;
				else
					rxcount=0;					
				if(((cmd[0]==0x53) | (cmd[0]==0x52) | (cmd[0]==0x55)) & (rxcount > 4))
					{
				//		uart_tx(cmd[0]);
				//		uart_tx(cmd[1]);
				//		uart_tx(cmd[2]);
				//		uart_tx(cmd[3]);
					  //  cmd[0]=0;
						sub_rx();
						rxcount=0;
						tx = 0 ;

					} 
			 }

		}	
    if(TMR2IF)
            	TMR2IF = 0;   // TMR2 = PR2, WAIT for overflow TMR2IF of PIR1 is set flag 
    
 }

void uart_tx(unsigned char d)
{
	TXIF=0;
//    count=0;	
//	TXEN=1;		     //DEBUG
//	DelayUs(511);    //25.6us for 32MHz FOSC
	TX9D=parity(d);
	putch(d);        //DEBUG
//	TXEN=0;          //DEBUG
	TXIF=0;
}


void sub_rx (void)
{
   if(cmd[0]==0x53)  {
		if(cmd[1] != 0x60) {   //0x30-0x33: clk0-clk3, 0x39 = 0x69
			device_id = 0x69 ;
			if(cmd[2]==0x20) {
				p1     = (cmd[3] == 0x31)? 0 :1;
				EN_PA  = (cmd[3] == 0x31)? 0 :1;
		//		uart_tx(cmd[0]);		
		//		uart_tx(cmd[1]);		
		//		uart_tx(cmd[2]);		
		//		uart_tx(cmd[3]);		
		//		uart_tx(cmd[4]);		
							}

		
			else{				
				// 4 fsk need program 1 by 1
				i = cmd[1] & 0x0f ;
				if(i < 4){
					j = i + 1 ;
					}
				else{
					i = 0;
					j = 4;
					}	
				for( n=i; n<j; n++){
					p3 = (n >> 1) & 0b1 ;
					p2 = n & 0b1 ;
				
					I2C_SEL1 = p3 ;
					I2C_SEL0 = p2 ;
					i2c_start() ;
	 				i2c_send_address(device_id,0); // read=1/write =0
					i2c_send_data(cmd[2]) ; //send address
					i2c_send_data(cmd[3]) ; //send data
					i2c_stop();
				}	

		//		uart_tx(cmd[0]);		
		//		uart_tx(cmd[1]);		
		//		uart_tx(cmd[2]);
		//		uart_tx(cmd[3]);		
		//		uart_tx(cmd[4]);		
				}
						}		
		else{
			i2c_start() ;
 			i2c_send_address(cmd[1],0); // read=1/write =0
			i2c_send_data(cmd[2]) ; //send address
			i2c_send_data(cmd[3]) ; //send data
			i2c_stop();
		//	uart_tx(cmd[0]);		
		//	uart_tx(cmd[1]);		
		//	uart_tx(cmd[2]);		
		//	uart_tx(cmd[3]);		
		//	uart_tx(cmd[4]);				

			}
	
						}

   
	else if(cmd[0]==0x52){ 
		if (cmd[1] != 0x60){
			if (cmd[2] == 0x20){
				cmd[3] = 0x30 | p1;
				uart_tx(cmd[3]);		
							}
			else {
				i = cmd[1] & 0x0f ;			
				cmd[1] = 0x69 ;
				if(cmd[1] < 0x35){
					p3 = (i >> 1) & 0b1 ;
					p2 = i & 0b1 ;
					I2C_SEL1 = p3 ;
					I2C_SEL0 = p2 ;
				}
				cmd[3] = i2c_read_data4_reg(cmd[1], cmd[2] );
				uart_tx(cmd[3]);		
			 	}	
			}	
		else {   
				cmd[3] = i2c_read_data4_reg(cmd[1], cmd[2]);
				uart_tx(cmd[3]);		
			}			
	   }  
}



void i2c_send_data2_bust(uint8_t slave_address, uint8_t start, uint8_t len) 
{
			i2c_start() ;
 			i2c_send_address(slave_address,0); // read=1/write =0
			address = max41463gub_reg[start].address ;
			i2c_send_data(address) ; //send address
			for (j =start; j< (start + len + 1); j++){

				value = max41463gub_reg[j].value ;
				i2c_send_data(data) ; //send data
			}
			i2c_stop();
}
