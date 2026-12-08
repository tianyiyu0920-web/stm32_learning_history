#ifndef     _MYMALLOC_H
#define     _MYMALLOC_H
#include    "main.h"


#define     RAMLIST_TYPE        uint32_t
#define     RAMBASE_TYPE        uint8_t

#define     RAMBANK_NUMBER      1

#define     RAMMEMSRAM          0

 /* the volume of STM32f103c8t6 RAM is 20K 
    the memeryplace to be organized is 12K */
#define     BLOCKMAXSIZE        12 * 1024                  /* unit Byte */
#define     BLOCKSIZE           192
#define     BLOCKNUMBER         BLOCKMAXSIZE/BLOCKSIZE


typedef enum 
{
    MALLOC_OK,
    MALLOC_ERROR,
    MALLOC_NOTFOUND,
    MALLOC_ILLEGALADD,
}Malloc_StateTypeDef;


typedef struct
{
    Malloc_StateTypeDef (*malloc_Init)(uint8_t memx);
    uint8_t (*malloc_perused)(uint8_t memx);
    RAMBASE_TYPE *membase[RAMBANK_NUMBER];
    RAMLIST_TYPE *memlist[RAMBANK_NUMBER];
    uint8_t memrdyflag[RAMBANK_NUMBER];
}my_malloc_dev;


Malloc_StateTypeDef mymalloc_Init(uint8_t memx);
void* mymalloc(uint8_t memx, uint32_t size);
uint8_t mymalloc_Perused(uint8_t memx);
Malloc_StateTypeDef mymalloc_free(uint8_t memx, RAMBASE_TYPE *membase);


extern my_malloc_dev malloc_dev;


#endif
