/* PC speaker aka Beep of DooM! */
#include "os.h"
#include "io.h"

static void beep_stfu(void)
{
	unsigned int temp = inportb(0x61) & ~3;
	outportb(0x61, temp);
}

static void beep(unsigned short frequency)
{
	if (frequency == 0) {
		beep_stfu();
		return;
	}
	
	/* the PIT's clock is 1193182Hz */
	unsigned int temp = 1193182 / frequency;
	
	outportb(0x43, 0xB6);
	outportb(0x42, (temp & 0xFF));
	outportb(0x42, (temp >> 8));
	
	temp = inportb(0x61) | 3;
	outportb(0x61, temp); 
}

void entry(void)
{
	unsigned int beep_rqst;
	
	set_ipc_name("beep");
	
	/* PIT channel 2 and its control port, and the speaker gate */
	grab_ioports(0x42, 2);
	grab_ioports(0x61, 1);
	
	while(1) {
		struct ipc_mesg ipc_in = { .to = INVALID_PID, .copy_data = &beep_rqst, .copy_length = sizeof(unsigned int) };
		receive_ipc(&ipc_in);
		switch(ipc_in.message) {
		case 0:
			beep_stfu();
			break;
		case 1:
			beep(beep_rqst >> 16);
			break;
		case 2:
			beep(beep_rqst >> 16);
			thread_sleep(beep_rqst & 0xFFFF);
			beep_stfu();
			break;
		default:
			break;
		}
	}
}
