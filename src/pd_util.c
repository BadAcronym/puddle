#include "pd_util.h"
#include "pd_print_macros.h"

#include <memory.h>
#include <inttypes.h>

BinBuffer pdReadBinFile
(
    const char *filepath
){
    FILE *file = fopen(filepath, "rb");
    if(!file)
    {
        PD_ERROR("failed to open file for reading: '%s'", filepath);
        return (BinBuffer){0};
    }

    fseek(file, 0, SEEK_END);
    size filesize = (size)ftell(file);
    fseek(file, 0, SEEK_SET);

    u08 *fileBuf = malloc(filesize);
    if(!fileBuf)
    {
        PD_ERROR("failed to allocate fileBuf of size %"PRIu64, filesize);
        return (BinBuffer){0};
    }

    if(fread(fileBuf, 1, filesize, file) != filesize)
    {
        PD_ERROR("failed to read entire file into fileBuf.");
        fclose(file);
        return (BinBuffer){0};
    }
    fclose(file);

    BinBuffer buf = {0};
    buf.data = fileBuf;
    buf.size = filesize;
    return buf;
}

BinBuffer pdBBCpy
(
    BinBuffer bb
){
    PD_ASSERT(bb.data, "passed nullptr as bb.data.");

    u08 *buf = (u08*)malloc(bb.size);

    memcpy(buf, bb.data, bb.size);

    return(BinBuffer)
    {
        .data    = buf,
        .size    = bb.size,
        .mallocd = true
    };
}

void pdBBFree
(
    BinBuffer *bb
){
    if(!bb)
    {
        return;
    }

    if(bb->mallocd && bb->data)
    {
        free((void*)bb->data);
    }

    bb->data    = 0;
    bb->size    = 0;
    bb->mallocd = false;
}
