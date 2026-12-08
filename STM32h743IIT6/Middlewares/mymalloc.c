#include    "mymalloc.h"


/* allocate a memory place from RAM(size BLOCKMAXSIZE Byte)
    Creat a ramorganizedlist */
static __ALIGNED(64) RAMBASE_TYPE                RAMBASE[BLOCKMAXSIZE/sizeof(RAMBASE_TYPE)] = {0};
static RAMLIST_TYPE                RAMLIST[BLOCKNUMBER] = {0};


Malloc_StateTypeDef mymalloc_Init(uint8_t memx);
uint8_t mymalloc_Perused(uint8_t memx);
void* memmap(uint8_t memx, RAMLIST_TYPE *RAMLIST, uint32_t nblk);
void mymemset(RAMLIST_TYPE *RAMLIST, uint32_t value, uint32_t count);

my_malloc_dev malloc_dev =
{
    mymalloc_Init,
    mymalloc_Perused,
    {RAMBASE},
    {RAMLIST},
    {0},
};


Malloc_StateTypeDef mymalloc_Init(uint8_t memx)
{
    /* 判断memx有没有超出定义的RAMBANK_NUMBER上限，如果超了返回错误 */
    if((memx+1) > RAMBANK_NUMBER)return MALLOC_ERROR;
    /* 定义指向RAMLIST_TYPE的指针，把内存管理表全部置0 */
    RAMLIST_TYPE *p = malloc_dev.memlist[memx];
    mymemset(p, 0, BLOCKNUMBER);
    malloc_dev.memrdyflag[memx] = 1;
    return MALLOC_OK;
}


void mymemset(RAMLIST_TYPE *RAMLIST, uint32_t value, uint32_t count)
{
    for(uint32_t i=0; i<count; i++)
    {
        *RAMLIST++ = value;
    }
}


void* mymalloc(uint8_t memx, uint32_t size)
{
    if(size == 0)return NULL;
    uint8_t sta = MALLOC_OK;
    if(!malloc_dev.memrdyflag[memx])sta = mymalloc_Init(memx);
    if(sta != MALLOC_OK) return NULL;
    uint32_t nblk = size/BLOCKSIZE;
    if(size % BLOCKSIZE)nblk++;
    void *p = memmap(memx, malloc_dev.memlist[memx],nblk);
    if(p == ((void*)0xFFFFFFFF))return NULL;
    return p;
}


void* memmap(uint8_t memx, RAMLIST_TYPE *RAMLIST, uint32_t nblk)
{
    uint32_t blk_found = 0;
    void *p = NULL;
    for(int32_t i=(BLOCKNUMBER-1); i>=0; i--)
    {
        if(!RAMLIST[i])
        {
            blk_found++;
            if(blk_found == nblk)
            {
                p = malloc_dev.membase[memx]+(i*BLOCKSIZE);
                RAMLIST_TYPE *q = RAMLIST+i;
                mymemset(q, nblk, nblk);
                return p;
            }
        }
        else
        {
            blk_found = 0;
        }
        
    }
    p = (void*)0xFFFFFFFF;
    return p;
}


uint8_t mymalloc_Perused(uint8_t memx)
{
    if((memx+1)>RAMBANK_NUMBER)return 0;
    uint32_t used = 0;
    for(uint32_t i=0; i<BLOCKNUMBER; i++)
    {
        if(malloc_dev.memlist[memx][i])
        {
            used++;
        }
    }
    return (used*100)/BLOCKNUMBER;
}


Malloc_StateTypeDef mymalloc_free(uint8_t memx, RAMBASE_TYPE *membase)
{
    if(membase == NULL) return MALLOC_OK;
    if((memx + 1)>RAMBANK_NUMBER)return MALLOC_ERROR;
    if(membase < malloc_dev.membase[memx] || membase > &malloc_dev.membase[memx][BLOCKMAXSIZE - 1])return MALLOC_ILLEGALADD;
    if((membase-malloc_dev.membase[memx]) % BLOCKSIZE)return MALLOC_ILLEGALADD;
    /* 计算内存管理表地址偏移量 */
    uint32_t blknr = (membase - malloc_dev.membase[memx]) / BLOCKSIZE;
    uint32_t memsize = malloc_dev.memlist[memx][blknr];
    if(!memsize)return MALLOC_ILLEGALADD;
    if(blknr + memsize > BLOCKNUMBER) return MALLOC_ILLEGALADD;
    /* 检查传入的地址是否合法 */
    for(uint32_t i=0;i<memsize;i++)
    {
        if(malloc_dev.memlist[memx][blknr + i] != memsize)return MALLOC_ILLEGALADD;
    }
    mymemset(&malloc_dev.memlist[memx][blknr], 0, memsize);
    return MALLOC_OK;
}