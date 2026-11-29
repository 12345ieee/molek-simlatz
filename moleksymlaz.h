#ifndef MOLEKSYMLAZ_H
#define MOLEKSYMLAZ_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct moleksymlaz moleksymlaz;

moleksymlaz* moleksymlaz_create(const char* solution, size_t length);
void moleksymlaz_destroy(moleksymlaz* sim);

bool moleksymlaz_simulate(moleksymlaz* sim, uint32_t cycle_limit);

uint64_t moleksymlaz_get_cycles(const moleksymlaz* sim);
uint8_t moleksymlaz_get_modules(const moleksymlaz* sim);
uint8_t moleksymlaz_get_symbols(const moleksymlaz* sim);
/* Returns an empty string when there is no error; valid until the next API call. */
const char* moleksymlaz_get_error(const moleksymlaz* sim);

#ifdef __cplusplus
}
#endif

#endif
