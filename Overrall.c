#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    uint8_t mode;
    uint16_t threshold;
    uint8_t channel;
    uint32_t timestamp;
    float voltage;
    uint64_t id;
} SensorDataAligned_t;

typedef struct __attribute__((packed))
{
    uint8_t mode;
    uint16_t threshold;
    uint8_t channel;
    uint32_t timestamp;
    float voltage;
    uint64_t id;
} SensorDataPacked_t;

typedef struct
{
    uint8_t enable : 1;
    uint8_t mode : 3;
    uint8_t priority : 2;
    uint8_t channel : 3;
    uint8_t reserved : 7;
    uint16_t threshold : 12;
    uint32_t timestamp : 20;
} SensorControlBits_t;

void printStructInfo(const char *name, const void *ptr, size_t size)
{
    printf("\n=== %s ===\n", name);
    printf(" sizeof = %zu bytes\n", size);
    printf(" address = %p\n", ptr);
}

#define PRINT_FIELD(s, type, field)\
    printf("    &%-12s = %p (offset: +%zu)\n", #field,\
        (void*)&((type*)s)->field,\
        offsetof(type, field));
void PrintRawBytes(const void *ptr, size_t size)
    {
        const uint8_t *bytePtr = (const uint8_t *)ptr;
        printf("Raw bytes: ");
        for (size_t i = 0; i < size; ++i)
        {
            printf("%02X ", bytePtr[i]);
        }
        printf("\n");
    }
    void dumpBitfield(const SensorControlBits_t *control)
    {
        printf("Bitfield values:\n");
        printf(" enable: %d\n", control->enable);
        printf(" mode: %d\n", control->mode);
        printf(" priority: %d\n", control->priority);
        printf(" channel: %d\n", control->channel);
        printf(" reserved: %d\n", control->reserved);
        printf(" threshold: %d\n", control->threshold);
        printf(" timestamp: %d\n", control->timestamp);
        printf("Raw bytes of bitfield: ");
        
        PrintRawBytes(control, sizeof(*control));
    }
    int main()
    {
        printf("===DemoStructs, aligned vs packed structs and bitfields===\n");

        SensorDataAligned_t alignedStruct = {1, 1000, 2, 1234567890, 3.14f, 42};
        SensorDataPacked_t packedStruct = {1, 1000, 2, 1234567890, 3.14f, 42};
        SensorControlBits_t controlBits = {1, 5, 2, 3, 0, 2048, 1048575};

        // aligned struct
        printStructInfo("Aligned Struct", &alignedStruct, sizeof(alignedStruct));
        PRINT_FIELD(&alignedStruct, SensorDataAligned_t, mode)
        PRINT_FIELD(&alignedStruct, SensorDataAligned_t, threshold);
        PRINT_FIELD(&alignedStruct, SensorDataAligned_t, channel);
        PRINT_FIELD(&alignedStruct, SensorDataAligned_t, timestamp);
        PRINT_FIELD(&alignedStruct, SensorDataAligned_t, voltage);
        PRINT_FIELD(&alignedStruct, SensorDataAligned_t, id);

        // packed struct
        printStructInfo("Packed Struct", &packedStruct, sizeof(packedStruct));
        PRINT_FIELD(&packedStruct, SensorDataPacked_t, mode);
        PRINT_FIELD(&packedStruct, SensorDataPacked_t, threshold);
        PRINT_FIELD(&packedStruct, SensorDataPacked_t, channel);
        PRINT_FIELD(&packedStruct, SensorDataPacked_t, timestamp);
        PRINT_FIELD(&packedStruct, SensorDataPacked_t, voltage);
        PRINT_FIELD(&packedStruct, SensorDataPacked_t, id);
        // bitfield struct
        printStructInfo("Bitfield Struct", &controlBits, sizeof(controlBits));
        controlBits.enable = 1;
        controlBits.mode = 5;
        controlBits.priority = 3;
        controlBits.channel = 7;
        controlBits.reserved = 0;
        controlBits.threshold = 4095;
        controlBits.timestamp = 1048575;

        dumpBitfield(&controlBits);

        return 0;
    }