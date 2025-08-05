#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main() {
    printf("=== Exact-width integer types ===\n");
    
    // 64-bit types
    printf("int64_t:  value = %" PRId64 ",  size = %zu bytes\n", (int64_t)9223372036854775807LL, sizeof(int64_t));
    printf("uint64_t: value = %" PRIu64 ", size = %zu bytes\n", (uint64_t)18446744073709551615ULL, sizeof(uint64_t));
    
    // 32-bit types
    printf("int32_t:  value = %" PRId32 ",  size = %zu bytes\n", (int32_t)2147483647, sizeof(int32_t));
    printf("uint32_t: value = %" PRIu32 ", size = %zu bytes\n", (uint32_t)4294967295U, sizeof(uint32_t));
    
    // 16-bit types
    printf("int16_t:  value = %" PRId16 ",  size = %zu bytes\n", (int16_t)32767, sizeof(int16_t));
    printf("uint16_t: value = %" PRIu16 ", size = %zu bytes\n", (uint16_t)65535U, sizeof(uint16_t));
    
    // 8-bit types
    printf("int8_t:   value = %" PRId8 ",  size = %zu bytes\n", (int8_t)127, sizeof(int8_t));
    printf("uint8_t:  value = %" PRIu8 ", size = %zu bytes\n", (uint8_t)255U, sizeof(uint8_t));
    
    printf("\n=== Minimum-width integer types ===\n");
    
    // 64-bit minimum-width types
    printf("int_least64_t:  value = %" PRIdLEAST64 ",  size = %zu bytes\n", (int_least64_t)9223372036854775807LL, sizeof(int_least64_t));
    printf("uint_least64_t: value = %" PRIuLEAST64 ", size = %zu bytes\n", (uint_least64_t)18446744073709551615ULL, sizeof(uint_least64_t));
    
    // 32-bit minimum-width types
    printf("int_least32_t:  value = %" PRIdLEAST32 ",  size = %zu bytes\n", (int_least32_t)2147483647, sizeof(int_least32_t));
    printf("uint_least32_t: value = %" PRIuLEAST32 ", size = %zu bytes\n", (uint_least32_t)4294967295U, sizeof(uint_least32_t));
    
    // 16-bit minimum-width types
    printf("int_least16_t:  value = %" PRIdLEAST16 ",  size = %zu bytes\n", (int_least16_t)32767, sizeof(int_least16_t));
    printf("uint_least16_t: value = %" PRIuLEAST16 ", size = %zu bytes\n", (uint_least16_t)65535U, sizeof(uint_least16_t));
    
    // 8-bit minimum-width types
    printf("int_least8_t:   value = %" PRIdLEAST8 ",  size = %zu bytes\n", (int_least8_t)127, sizeof(int_least8_t));
    printf("uint_least8_t:  value = %" PRIuLEAST8 ", size = %zu bytes\n", (uint_least8_t)255U, sizeof(uint_least8_t));
    
    printf("\n=== Fastest minimum-width integer types ===\n");
    
    // 64-bit fastest minimum-width types
    printf("int_fast64_t:  value = %" PRIdFAST64 ",  size = %zu bytes\n", (int_fast64_t)9223372036854775807LL, sizeof(int_fast64_t));
    printf("uint_fast64_t: value = %" PRIuFAST64 ", size = %zu bytes\n", (uint_fast64_t)18446744073709551615ULL, sizeof(uint_fast64_t));
    
    // 32-bit fastest minimum-width types
    printf("int_fast32_t:  value = %" PRIdFAST32 ",  size = %zu bytes\n", (int_fast32_t)2147483647, sizeof(int_fast32_t));
    printf("uint_fast32_t: value = %" PRIuFAST32 ", size = %zu bytes\n", (uint_fast32_t)4294967295U, sizeof(uint_fast32_t));
    
    // 16-bit fastest minimum-width types
    printf("int_fast16_t:  value = %" PRIdFAST16 ",  size = %zu bytes\n", (int_fast16_t)32767, sizeof(int_fast16_t));
    printf("uint_fast16_t: value = %" PRIuFAST16 ", size = %zu bytes\n", (uint_fast16_t)65535U, sizeof(uint_fast16_t));
    
    // 8-bit fastest minimum-width types
    printf("int_fast8_t:   value = %" PRIdFAST8 ",  size = %zu bytes\n", (int_fast8_t)127, sizeof(int_fast8_t));
    printf("uint_fast8_t:  value = %" PRIuFAST8 ", size = %zu bytes\n", (uint_fast8_t)255U, sizeof(uint_fast8_t));
    
    printf("\n=== Other integer types ===\n");
    
    // Pointer-sized types
    printf("intptr_t:  value = %" PRIdPTR ",  size = %zu bytes\n", (intptr_t)9223372036854775807LL, sizeof(intptr_t));
    printf("uintptr_t: value = %" PRIuPTR ", size = %zu bytes\n", (uintptr_t)18446744073709551615ULL, sizeof(uintptr_t));
    
    // Maximum width types
    printf("intmax_t:  value = %" PRIdMAX ",  size = %zu bytes\n", (intmax_t)9223372036854775807LL, sizeof(intmax_t));
    printf("uintmax_t: value = %" PRIuMAX ", size = %zu bytes\n", (uintmax_t)18446744073709551615ULL, sizeof(uintmax_t));
    
    return 0;
}