#include "..\AT89X52.H"

/*
P1輸出”秒”(0..3 bit個位數;4-7bit十位數) ，P0輸出”分”(0..3 bit個位數;4-7bit十位數). 
預設時間22:58:XX不跳動 (XX為你的學號末兩碼除以60取餘數,請以程式寫出). 

    並且(a)一開始利用按鈕Timer/Counter 1 外部計數(T1即P35)透過來啟動，
當跳了3次後電子鐘開始每秒自動跳動。(b)之後可利用P32(INT0)可隨時將電子鐘自動跳秒暫停與繼續，
並且每按一次輸出於P2一跑馬燈。(c)此外，P33(INT1)可隨時將電子鐘歸零00:00:00後自動跳秒。

1. 利用外部計數Timer/Counter 1 Mode 1由 T1(P35)，每按一次計數一次，
   當跳了3次後開始每秒自動跳動請利用一副程式Counter_XX(學號後兩碼) 來處理外部計數設定與判斷。
2. 計時器(Timer)部分,請利用 Timer 0, Mode2(8 bits) 以中斷方式來自動跳秒。(註設定為(256-256)中斷一次為1/3600秒)。
3. 之後可利用P32(INT0 負緣觸發)可隨時按一下時鐘暫停跳秒,再按一次則繼續跳秒。
   每按一次P1迴圈輸出一跑馬燈陣列 {0xf2, 0xf2,0x0f,0x01,0x10,0x20,0x02,0x40,0x04,0x02}一次，
   請利用一副程式RunningXX 來輸出跑馬燈 (XX為你的學號末兩碼)  
4. P33(INT1 負緣觸發)可隨時按一下時鐘歸零(時:分:秒 00:00:00) ,歸零後仍自動跳秒。
5. 時分秒變數請命名為hor58XX, min58XX, sec58 XX  (XX為你的學號末兩碼) 。
6. 每個中斷函數或一般副程式命名最後請加你的學號後兩碼。
7. 請編譯完成後，開啟Keil C開發Debug環境，觀察其變化。
*/

void Delay_sec58(unsigned char dly); // 延時函數
void timer(); //時間遞增函數
void Running58(void); //跑馬燈輸出
void Counter_58(void);

char hor58=22, min58=58, sec58=58;
char flag = 0; // 是否暫停, 預設為暫停
int table[] = {0xf2, 0xf2,0x0f,0x01,0x10,0x20,0x02,0x40,0x04,0x02};

main()
{
	TMOD=0X50;	//啟用Timer1和mode1外部計數
	TMOD|=0X02;   //啟用Timer0和mode2外部計數
	TL0=TH0=256-256;
	TR0=1; TR1=1;   // 啟動Timer0、1
	
	EA=1;
	EX0=1; EX1=1; // 啟用外部中斷0和1
	IT0=1; IT1=1; // 啟用負緣觸發
	PX1=1;
	
	Counter_58();
	while(1) {
		while(flag)
		{
			Delay_ms(1000);
			timer(); //時間遞增
			P1 = sec58; // 輸出秒數
			P0 = min58;
		}
	}
}

void timer() {
	sec58++;
	if(sec58<60) return;
	sec58=0; min58++;
	if(min58<60) return;
	min58=0; hor58++;
	if(hor58<24) return;
	hor58=0; min58=0; sec58=0;
}

void start(void) interrupt 0
{
	Running58();
	flag = !flag;
}

//重置
void reset(void) interrupt 2
{
	hor58=0; min58=0; sec58=0;
	flag = 1;
}

void Counter_58(void)
{
	TL1 = (65536-3);
	TH1 = (65536-3)>>8;
	TR1=1;
	while(TF1==0);
	TR1=0;
	TF1=0;
	flag = 1;
}

void Running58(void)
{
	char i;
	for(i=0; i<10; i++)
		P2 = table[i];
}

void Delay_sec58(unsigned char dly) // 延時函數
{
	while(dly--)
	{
		while(TF0==0); //等待計時溢位
		TF0=0;
	}
}

