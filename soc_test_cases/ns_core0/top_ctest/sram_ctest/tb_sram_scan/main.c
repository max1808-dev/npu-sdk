#include "ns.h"
#include "ns_sdk_hal.h"
#include <stdio.h>
#include "nuclei_sdk_hal.h"
#include "stdlib.h"
#include "stdint.h"
#include <stdarg.h>

int main()
{
    printf("tb sram scan test\n");
    delay_1ms(10);
    simulation_pass();
    return 0;
}
