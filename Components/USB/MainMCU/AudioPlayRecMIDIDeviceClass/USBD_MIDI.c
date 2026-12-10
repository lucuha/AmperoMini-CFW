/*
 * 在 MIDI 字节流与 USB MIDI 事件包之间转换，并缓冲主机收发数据。
 * Converts between MIDI byte streams and USB MIDI event packets and buffers transfers to and from the host.
 */

#include "USBD_MIDI.h"

#define USB_MIDI_IN_BUFF     (9*1024)
#define USB_MIDI_OUT_BUFF    (9*1024)
#define MIDI_EVENT_MAX_LEN   (9*1024)

uint8_t midi_out_temp_buff[MIDI_EVENT_MAX_LEN];
uint16_t midi_out_temp_wr=0;

uint8_t USBmidiEvent[64];

uint8_t usb_midi_in_buff[USB_MIDI_IN_BUFF];
uint16_t usb_midi_in_wr;
uint16_t usb_midi_in_rd;
uint16_t usb_midi_in_cnt;

uint8_t usb_midi_out_buff[USB_MIDI_OUT_BUFF];
uint16_t usb_midi_out_wr;
uint16_t usb_midi_out_rd;
uint16_t usb_midi_out_cnt;

uint16_t HostConnectFlag=0;

void SetHostConnectFlag(uint16_t Flag)
{
	HostConnectFlag = Flag;
}

uint16_t GetHostConnectFlag(void)
{
	return HostConnectFlag;
}

void USBMIDI_Init(void)
{
    for(midi_out_temp_wr=0;midi_out_temp_wr<MIDI_EVENT_MAX_LEN;midi_out_temp_wr++)
        midi_out_temp_buff[midi_out_temp_wr]=0;

    for(usb_midi_in_wr=0;usb_midi_in_wr<USB_MIDI_IN_BUFF;usb_midi_in_wr++)
        usb_midi_in_buff[usb_midi_in_wr]=0;

    for(usb_midi_out_wr=0;usb_midi_out_wr<USB_MIDI_OUT_BUFF;usb_midi_out_wr++)
        usb_midi_in_buff[usb_midi_out_wr]=0;

    midi_out_temp_wr=0;

    usb_midi_in_wr=0;
    usb_midi_in_rd=0;
    usb_midi_in_cnt=0;

    usb_midi_out_wr=0;
    usb_midi_out_rd=0;
    usb_midi_out_cnt=0;

    HardwareParamter.USBMIDI_IN_state=STATE_IDE;

	HostConnectFlag=0;
}

static uint8_t MIDI_OUT_wr(uint8_t *data, uint16_t len)
{
    uint16_t i;
    usb_midi_out_cnt = (usb_midi_out_wr >= usb_midi_out_rd)?
                       (USB_MIDI_OUT_BUFF - (usb_midi_out_wr - usb_midi_out_rd)):
                       (usb_midi_out_rd - usb_midi_out_wr);
    if(usb_midi_out_cnt>len)
    {
        for(i=0;i<len;i++)
        {
            usb_midi_out_buff[usb_midi_out_wr++] = *data++;
            if(usb_midi_out_wr>=USB_MIDI_OUT_BUFF)
                usb_midi_out_wr=0;
        }
        return 1;
    }
    else
        return 0;
}

uint8_t midi_dat[MIDI_EVENT_MAX_LEN];

static uint8_t const *MIDI_OUT_rd(uint16_t *len)
{
    uint16_t i;
    uint32_t coun=0;
    if(usb_midi_out_rd != usb_midi_out_wr)
    {
        if(usb_midi_out_buff[usb_midi_out_rd]>=0x80 && 
           usb_midi_out_buff[usb_midi_out_rd] < 0xf0)
        {
            switch(usb_midi_out_buff[usb_midi_out_rd]&0xf0)
            {
            case 0x80:
            case 0x90:   
            case 0xA0:
            case 0xB0:
            case 0xE0:
                for(i=0;i<3;i++)
                {
                    midi_dat[i]=usb_midi_out_buff[usb_midi_out_rd++];
                    if(usb_midi_out_rd>=USB_MIDI_OUT_BUFF)
                        usb_midi_out_rd=0;
                }
                *len=3;
                break;
            case 0xc0:
            case 0xD0:
                for(i=0;i<2;i++)
                {
                    midi_dat[i]=usb_midi_out_buff[usb_midi_out_rd++];
                    if(usb_midi_out_rd>=USB_MIDI_OUT_BUFF)
                        usb_midi_out_rd=0;
                }
                *len=2;
                break;
            default:
                usb_midi_out_rd += 1;*len=0;
                return NULL;
            }
            return midi_dat;
        }
        else if(usb_midi_out_buff[usb_midi_out_rd] == 0xf0)
        {
            coun=0;
			uint32_t usb_midi_out_rd_temp = usb_midi_out_rd;
			uint32_t DataSize = ((usb_midi_out_wr>=usb_midi_out_rd)?\
								(usb_midi_out_wr-usb_midi_out_rd):\
								(USB_MIDI_OUT_BUFF+usb_midi_out_wr-usb_midi_out_rd));
			uint32_t flag=0;
			for(uint32_t i=0;i<DataSize;i++)
            {
                if(usb_midi_out_buff[usb_midi_out_rd_temp++] == 0xf7)
				{
					flag = 1;
					break;
				}
                if(usb_midi_out_rd_temp>=USB_MIDI_OUT_BUFF)
                    usb_midi_out_rd_temp=0;
				flag = 0;
            }

			if(flag == 1)
			{
				coun=0;
				while(usb_midi_out_buff[usb_midi_out_rd]!=0xf7)
				{
					midi_dat[coun]=usb_midi_out_buff[usb_midi_out_rd++];
					coun++;
					if(usb_midi_out_rd>=USB_MIDI_OUT_BUFF)
						usb_midi_out_rd=0;
				}
				midi_dat[coun]=usb_midi_out_buff[usb_midi_out_rd++];
				if(usb_midi_out_rd>=USB_MIDI_OUT_BUFF)
					usb_midi_out_rd=0;

				coun++;
				*len=coun;  
				return midi_dat;
			}
			else
			{
				*len=0;  
				return NULL;
			}
        }
        else if(usb_midi_out_buff[usb_midi_out_rd] == 0xff)
        {
            *len = 2 + 1 + usb_midi_out_buff[usb_midi_out_rd+2];
            for(i=0;i<*len;i++)
            {
                midi_dat[i]=usb_midi_out_buff[usb_midi_out_rd++];
                if(usb_midi_out_rd>=USB_MIDI_OUT_BUFF)
                    usb_midi_out_rd=0;
            }
            return midi_dat;
        }
        else
        {
            return NULL;
        }
    }
    else
    {
        *len=0;
        return NULL;
    }
}

static uint8_t MIDI_IN_rd(uint8_t *dat, uint16_t len, uint16_t Flag)
{
    uint16_t i, DataLen;
	DataLen = (usb_midi_in_wr >= usb_midi_in_rd)?
			  (usb_midi_in_wr - usb_midi_in_rd):
			  ((usb_midi_in_wr+USB_MIDI_IN_BUFF) - usb_midi_in_rd);

    if(DataLen>=len)
    {
		if(Flag==0)
		{
			for(i=0;i<len;i++)
			{
				dat[i]=usb_midi_in_buff[usb_midi_in_rd++];
				if(usb_midi_in_rd>=USB_MIDI_IN_BUFF)
					usb_midi_in_rd=0;
			}
		}
		else
		{
			DataLen = usb_midi_in_rd;
			for(i=0;i<len;i++)
			{
				dat[i]=usb_midi_in_buff[DataLen++];
				if(DataLen>=USB_MIDI_IN_BUFF)
					DataLen=0;
			}
		}
        return 1;
    }
    else
        return 0;
}

uint8_t MIDI_IN_wr(uint8_t const *dat, uint16_t len)
{
    uint16_t i;
	if(GetHostConnectFlag() == 1)
	{
		usb_midi_in_cnt = (usb_midi_in_wr >= usb_midi_in_rd)?
						  (USB_MIDI_IN_BUFF - (usb_midi_in_wr - usb_midi_in_rd)):
						  (usb_midi_in_rd - usb_midi_in_wr);
		if(usb_midi_in_cnt>=len)
		{
			for(i=0;i<len;i++)
			{
				usb_midi_in_buff[usb_midi_in_wr++] = *dat++;
				if(usb_midi_in_wr>=USB_MIDI_OUT_BUFF)
					usb_midi_in_wr=0;
			}
			return 1;
		}
		else
			return 0;
	}
	else
		return 3;
}

static void USBMIDI_Encoding(uint8_t *dat, uint16_t *len)
{
    static uint8_t Encoding_F0F7FF_flag=0;
    uint8_t cmd[3]={0};
    *len=0;
    if(Encoding_F0F7FF_flag==0)
    {
    start:
        while(MIDI_IN_rd(cmd, 1, 1))
        {
            switch(cmd[0]&0xf0)
            {
            case 0x80:
            case 0x90:
            case 0xA0:
            case 0xB0:
            case 0xE0:
                *dat++ = cmd[0]>>4;
                if(MIDI_IN_rd(dat, 3, 0)==1)
				{
					dat += 3; *len += 4;
				}
				else
					*len = 0;
                break;
            case 0xC0:
            case 0xD0:
                *dat++ = cmd[0]>>4;
                if(MIDI_IN_rd(dat, 2, 0)==1)
				{
					dat += 2; *len += 4;
				}
				else
					*len = 0;
                break;
            case 0xf0:
                if(cmd[0]==0xf0)
                {
                    *dat++ = 0x04;
                    if(MIDI_IN_rd(dat, 3, 0)==1)
					{
						if(dat[0]!=0xf0)
						{
							*len = 0;return;
						}
						if(dat[1]==0xf7)
						{
							*(dat-1)=0x06;*(dat+2)=0x00;
						}
						if(dat[2]==0xf7)
						{
							*(dat-1)=0x07;
						}
						dat += 3; *len += 4;
					}
					else
					{
						*len = 0;return;
					}
                    while(*len<64)
                    {
                        *dat++ = 0x04;
                        if(MIDI_IN_rd(dat, 1, 0)==0)
                            return;
                        if(*dat==0xf7)
                        {
                            *(dat-1)=0x05;
                            dat++;*dat++ = 0x00;*dat++ = 0x00;
                            *len += 4;Encoding_F0F7FF_flag=0;
                            goto start;
                        }

                        dat++;
                        if(MIDI_IN_rd(dat, 1, 0)==0)
                            return;
                        if(*dat==0xf7)
                        {
                            *(dat-2)=0x06;
                            dat++;*dat++ = 0x00;
                            *len += 4;Encoding_F0F7FF_flag=0;
                            goto start;
                        }

                        dat++;
                        if(MIDI_IN_rd(dat, 1, 0)==0)
                            return;
                        if(*dat==0xf7)
                        {
                            *(dat-3)=0x07;
                            *len += 4;Encoding_F0F7FF_flag=0;
							dat++;
                            goto start;
                        }
                        dat++;
                        *len += 4;
                    }
                    Encoding_F0F7FF_flag=1;
					return;
                }
                else
                {
                }
                break;
			case 0xf8:
				MIDI_IN_rd(cmd, 1, 0);
				break;
            default:
				*len = 0;
				uint8_t temp[20];
				if (MIDI_IN_rd(temp, 20, 1))
				    hintProcess(temp);
				MIDI_IN_rd(temp, 1, 0);
                break;
            }
        }
        return;
    }
    else if(Encoding_F0F7FF_flag==1)
    {
        while(*len<64)
        {
            *dat++ = 0x04;
            if(MIDI_IN_rd(dat, 1, 0)==0)
                return;
            if(*dat==0xf7)
            {
                *(dat-1)=0x05;
                dat++;*dat++ = 0x00;*dat++ = 0x00;
                *len += 4;Encoding_F0F7FF_flag=0;
                return;
            }

            dat++;
            if(MIDI_IN_rd(dat, 1, 0)==0)
                return;
            if(*dat==0xf7)
            {
                *(dat-2)=0x06;
                dat++;*dat++ = 0x00;
                *len += 4;Encoding_F0F7FF_flag=0;
                return;
            }

            dat++;
            if(MIDI_IN_rd(dat, 1, 0)==0)
                return;
            if(*dat==0xf7)
            {
                *(dat-3)=0x07;
                *len += 4;Encoding_F0F7FF_flag=0;
                return;
            }

            dat++;
            *len += 4;
        }
        Encoding_F0F7FF_flag=1;
        return;
    }
    else if(Encoding_F0F7FF_flag==2)
    {
        return;
    }
    return;
}

void USBMIDI_StateIde(void)
{
    HardwareParamter.USBMIDI_IN_state=STATE_IDE;
}

void USBMIDI_StateBus(void)
{
    HardwareParamter.USBMIDI_IN_state=STATE_BUS;
}

void MIDI_IN_EncodingSend(void)
{
    uint16_t len;
    if((GetHostConnectFlag() == 1)&&
		(HardwareParamter.USBMIDI_IN_state==STATE_IDE))
    {
        USBMIDI_Encoding(USBmidiEvent, &len);
        if(len!=0)
        {
            HardwareParamter.USBMIDI_IN_state=STATE_BUS;
			USB_MIDI_IN_Send(USBmidiEvent, len);
        }
    }
}

void MIDI_OUT_Process(void)
{
    uint16_t len;
    uint8_t const *dat;
	for(uint8_t i=0;i<5;i++)
	{
		if((HostConnectFlag == 1)&&
		   ((dat = MIDI_OUT_rd(&len))!=NULL))
		{
			if(*dat==0xf0)
			{
				MIDI_F0_Proc(dat, len);
			}
			else if((*dat&0xf0)==0x80 ||
					(*dat&0xf0)==0x90 ||
					(*dat&0xf0)==0xA0 ||
					(*dat&0xf0)==0xB0 ||
					(*dat&0xf0)==0xE0)
			{
				MIDI_8x9xAxBxEx_Proc(dat, len);
			}
			else if((*dat&0xf0)==0xC0 ||
					(*dat&0xf0)==0xD0 )
			{
				MIDI_CxDx_Proc(dat, len);
			}
			else if(*dat==0xff)
			{
				MIDI_FF_Proc(dat, len);
			}
		}
	}
}

void USBMIDI_Decode(uint8_t *wMIDI, uint16_t len)
{
    uint16_t i,j;
    for(i=0;i<len;)
    {
        if((wMIDI[i]&0x0f)==0x04)
        {
            i++;
            for(j=0;j<3;j++)
                midi_out_temp_buff[midi_out_temp_wr++]=wMIDI[i++];

            MIDI_OUT_wr(midi_out_temp_buff, midi_out_temp_wr);

            midi_out_temp_wr=0;
        }
        else if((wMIDI[i]&0x0f)==0x05)
        {
            i++;
            midi_out_temp_buff[midi_out_temp_wr++]=wMIDI[i++];
            i+=2;
            MIDI_OUT_wr(midi_out_temp_buff, midi_out_temp_wr);

            midi_out_temp_wr=0;
        }
        else if((wMIDI[i]&0x0f)==0x06 ||
                (wMIDI[i]&0x0f)==0x0C ||
                (wMIDI[i]&0x0f)==0x0D)
        {
            i++;
            for(j=0;j<2;j++)
                midi_out_temp_buff[midi_out_temp_wr++]=wMIDI[i++];
            i+=1;
            MIDI_OUT_wr(midi_out_temp_buff, midi_out_temp_wr);

            midi_out_temp_wr=0;
        }
        else if((wMIDI[i]&0x0f)==0x07 ||
                 (wMIDI[i]&0x0f)==0x08 ||
                 (wMIDI[i]&0x0f)==0x09 ||
                 (wMIDI[i]&0x0f)==0x0A ||
                 (wMIDI[i]&0x0f)==0x0B ||
                 (wMIDI[i]&0x0f)==0x0E)
        {
            i++;
            for(j=0;j<3;j++)
                midi_out_temp_buff[midi_out_temp_wr++]=wMIDI[i++];
            MIDI_OUT_wr(midi_out_temp_buff, midi_out_temp_wr);

            midi_out_temp_wr=0;
        }
        else
        {
            i++;
        }
    }
}
