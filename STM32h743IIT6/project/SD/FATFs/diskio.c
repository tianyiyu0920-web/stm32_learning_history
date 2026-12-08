/*-----------------------------------------------------------------------*/
/* Low level disk I/O module SKELETON for FatFs     (C)ChaN, 2025        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include "ff.h"			/* Basic definitions of FatFs */
#include "diskio.h"		/* Declarations FatFs MAI */

/* Example: Declarations of the platform and disk functions in the project */
#include "main.h"

/* Example: Mapping of physical drive number for each drive */
#define DEV_SD	0	/* Map SD to physical drive 0 */



/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
    return RES_OK;
}



/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
    int result;
    
    if(pdrv != DEV_SD)
    {
        return STA_NOINIT;
    }
    else
    {
        result = SD_Init();
        if(result)
        {
            return STA_NOINIT;
        }
    }
    
    return RES_OK;
}



/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
/*-----------------------------------------------------------------------*/

DRESULT disk_read (
	BYTE pdrv,		/* Physical drive nmuber to identify the drive */
	BYTE *buff,		/* Data buffer to store read data */
	LBA_t sector,	/* Start sector in LBA */
	UINT count		/* Number of sectors to read */
)
{
    uint8_t result;
    
    if(pdrv != 0)
    {
        return RES_PARERR;
    }
    
    result = SD_Read_Block((uint8_t *)buff, (uint32_t)sector, count);
    if(result)
    {
        return RES_PARERR;
    }
    
    return RES_OK;
}



/*-----------------------------------------------------------------------*/
/* Write Sector(s)                                                       */
/*-----------------------------------------------------------------------*/

#if FF_FS_READONLY == 0

DRESULT disk_write (
	BYTE pdrv,			/* Physical drive nmuber to identify the drive */
	const BYTE *buff,	/* Data to be written */
	LBA_t sector,		/* Start sector in LBA */
	UINT count			/* Number of sectors to write */
)
{
    uint8_t result;
    if(pdrv != 0)
    {
        return RES_PARERR;
    }
    
    result = SD_Write_Block((uint8_t *)buff, (uint32_t) sector, count);
    if(result)
    {
        return RES_PARERR;
    }
        return RES_OK;
}

#endif


/*-----------------------------------------------------------------------*/
/* Miscellaneous Functions                                               */
/*-----------------------------------------------------------------------*/

DRESULT disk_ioctl (
	BYTE pdrv,		/* Physical drive nmuber (0..) */
	BYTE cmd,		/* Control code */
	void *buff		/* Buffer to send/receive control data */
)
{
    if(pdrv != 0)
    {
        return RES_PARERR;
    }
    HAL_SD_CardInfoTypeDef  CardInfo;
    uint32_t timeout = 1000000;
    uint8_t res = RES_ERROR;
    switch(cmd)
    {
        case CTRL_SYNC:
            while(HAL_SD_GetCardState(&hsd1) != HAL_SD_CARD_TRANSFER)
            {
                timeout --;
                if(timeout == 0)
                {
                    return RES_PARERR;
                }
            }
            res = RES_OK;
            
        case GET_SECTOR_COUNT:
            HAL_SD_GetCardInfo(&hsd1, &CardInfo);
            *(LBA_t*)buff = CardInfo.LogBlockNbr;
            res = RES_OK;
            break;
        
        case GET_SECTOR_SIZE:
            HAL_SD_GetCardInfo(&hsd1, &CardInfo);
            *(WORD*)buff = CardInfo.LogBlockSize;
            res = RES_OK;
            break;
        
        case GET_BLOCK_SIZE:
            *(DWORD*)buff = 1;
            res = RES_OK;
            break;
        
        default:
            res = RES_PARERR;
            break;
    }
    return res;
}

