
#ifndef MAX41463GUB_REG_CONFIG_HEADER
#define MAX41463GUB_REG_CONFIG_HEADER

#define MAX41463GUB_REG_NUMBER				16

typedef struct
{
	unsigned int address; /* 16-bit register address */
	unsigned char value; /* 8-bit register data */

} max41463gub_reg_t;

max41463gub_reg_t const max41463gub_reg[MAX41463GUB_REG_NUMBER] =
{
	{ 0x0000, 0x11 },
	{ 0x0001, 0x43 },
	{ 0x0002, 0x80 },
	{ 0x0003, 0x02 },
	{ 0x0004, 0x00 },
	{ 0x0005, 0x04 },
	{ 0x0006, 0x00 },
	{ 0x0007, 0x00 },
	{ 0x0008, 0xe3 }, 
	{ 0x0009, 0x83 },
	{ 0x000A, 0x04 },
	{ 0x000B, 0x2F },
	{ 0x000C, 0x9A },
	{ 0x000D, 0xAA },
	{ 0x0010, 0x04 },
	{ 0x0011, 0x00 },
//	{ 0x0012, 0xff },
//	{ 0x0013, 0xaa },
//	{ 0x0018, 0x00 },

};
/*
s/n	reg	name	DATA	D7	D6	D5	D4	D3	D2	D1	D0
0 	0x0	CFG1	0x20	XOCLKDELAY[7:6]		XOCLKDIV[5:4]	NA		FSKSHAPE	SYNC	MODMODE
1 	0x1	CFG2	0x41	CLKODELAY[7:6]		NA[5:4]			BCLK_POSTDIV[2:0]		
2 	0x2	CFG3	0x03	BCLK_PREDIV[7:0]							
3 	0x3	CFG4	0x00	NA[7:2]						PWDN_MODE[1:0]	
4 	0x4	CFG5	0x00	TSTEP[7:0]					
5 	0x5	SHDN	0x04	NA[7:1]						PA_BOOST
6 	0x6	PA1		0x04	PABIAS[7:5] NA[4:3]	PAPWR[2:0]		
7 	0x7	PA2		0x00	PACAP[7:5], NA[4:3] PACAP[2:0]				
8 	0x8	PLL1	0xE3	CPLIN[7:6]	FRAC-MODE LOOPBW[4:3] LODIV[2:1]	LOMODE
9 	0x9	PLL2	0x00	LCVCO_PWR LCVCO_FAST NA[5:2]	CPVAL[1:0]	
10 	0xA	CFG6	0x00	I2CTXEN1 NA[1:0]		
11 	0xB	PLL3	0x2F	FREQ[23:16]							
12 	0xC	PLL4	0x9A	FREQ[15:8]							
13 	0xD	PLL5	0xAA	FREQ[7:0]							
14 	0xE	PLL6	0x00	NA DELTAF[6:0]						
15 	0xF	PLL7	0x00	NA[7:4]			DELTAF_SHAPE[3:0]			
16 	0x10	CFG7		NA[7:3]			I2CTXEN2 NA[1:0]		
17 	0x11	I2C1		PK-TLEN_MODE	PKTLEN[14:8]						
18 	0x12	I2C2		PKTLEN[7:0]							
19 	0x13	I2C3		I2C_TX_DATA[7:0]							
20 	0x14	I2C4		PKT-COMPLETED	TX_PKTLEN[14:8]						
21 	0x15	I2C5		TX_PKTLEN[7:0]							
22 	0x16	I2C6		UFLOW	OFLOW	FIFO_EMPTY	FIFO_FULL		FIFO_WORDS[2:0]		
23 	0x17	CFG8		NA[7:1]					SOFTRESET
24 	0x18	CFG9		TSET_ANA[7:3]	PAEN	PLLEN	XOEN							
25 	0x19	ADDL1		XTAL_GM[7:5]	BIAS_TRIM[5:4]	RING_TRIM[3:2]	RING_BIAS[1:0]							
26 	0x1A	ADDL2		SCL_STRETCH	ADDLCTRL2[6:0]								

*/

#endif