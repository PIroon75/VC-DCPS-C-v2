// params.c
#include "params.h"
#include <stdlib.h>

// ฟังก์ชันสุ่มเลขจำนวนเต็มในช่วง [min, max]
// ใช้ rand() ของ C มาช่วย (seed จะไปทำใน setup() อีกที)
int get_random_int(int min, int max) {
    return min + rand() % (max - min + 1);
}
