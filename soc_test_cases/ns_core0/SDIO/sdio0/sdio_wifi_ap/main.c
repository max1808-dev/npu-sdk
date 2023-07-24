#include "cjson.h"
#include "wifi.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void sys_check_timeouts(void);

uint32_t sys_time = 0;
#define CONF_BSP_TICKS_PER_SEC 1000

uint32_t sys_now(void) { return sys_time; }

uint8_t uart_send_json(uint8_t *func, uint8_t *operate, uint8_t *status,
                       uint8_t *para1, uint8_t *para2, uint8_t *para3,
                       uint8_t *para4, uint8_t *para5)
{
    uint8_t *wifi_status_string;
    cJSON *wifi_json_status = cJSON_CreateObject();

    cJSON_AddStringToObject(wifi_json_status, "FUNC", (const char *)func);
    cJSON_AddStringToObject(wifi_json_status, "OPERATE", (const char *)operate);
    cJSON_AddStringToObject(wifi_json_status, "STATUS", (const char *)status);

    if (para1)
        cJSON_AddStringToObject(wifi_json_status, "PARAM1",
                                (const char *)para1);
    if (para2)
        cJSON_AddStringToObject(wifi_json_status, "PARAM2",
                                (const char *)para2);
    if (para3)
        cJSON_AddStringToObject(wifi_json_status, "PARAM3",
                                (const char *)para3);
    if (para4)
        cJSON_AddStringToObject(wifi_json_status, "PARAM4",
                                (const char *)para4);
    if (para5)
        cJSON_AddStringToObject(wifi_json_status, "PARAM5",
                                (const char *)para5);
    wifi_status_string = (uint8_t *)cJSON_Print(wifi_json_status);

    printf("%s\n", wifi_status_string);
    cJSON_Delete(wifi_json_status);
    free(wifi_status_string);

    return 0;
}

static uint8_t wifi_init_status = 1; /* 0 -> success */
void wifi_init_result(uint8_t status)
{
    wifi_init_status = status;
    uart_send_json("WIFI", "WIFI_ON",
                   status == 0 ? (uint8_t *)"SUCCESS" : (uint8_t *)"FAIL", 0, 0,
                   0, 0, 0);
}
void wifi_scan_result(uint8_t *ssid, uint8_t rssi, uint8_t channel,
                      uint8_t *encryption_mode)
{
    uint8_t rssi_str[8] = {0};
    uint8_t channel_str[8] = {0};
    sprintf((char *)rssi_str, "%d", rssi);
    sprintf((char *)channel_str, "%d", channel);
    uart_send_json("WIFI", "WIFI_SCAN", "SUCCESS", ssid, rssi_str, channel_str,
                   encryption_mode, 0);
}

void wifi_connect_result(uint8_t status)
{
    uart_send_json("WIFI", "WIFI_CONNECT",
                   status == 0 ? (uint8_t *)"SUCCESS" : (uint8_t *)"FAIL", 0, 0,
                   0, 0, 0);
}

void wifi_start_ap_result(uint8_t status)
{
    uart_send_json("WIFI", "WIFI_START_AP",
                   status == 0 ? (uint8_t *)"SUCCESS" : (uint8_t *)"FAIL", 0, 0,
                   0, 0, 0);
}

void wifi_ap_connect_result(uint8_t *name, uint8_t *mac, uint8_t *ip)
{
    uint8_t mac_str[20] = {0};
    sprintf((char *)mac_str, "%02x:%02x:%02x:%02x:%02x:%02x", mac[0], mac[1],
            mac[2], mac[3], mac[4], mac[5]);
    printf("wifi_ap_connect_result\n");
    printf("name %s\n", name);
    printf("mac %s\n", mac_str);
    printf("ip %s\n", ip);

    uart_send_json("WIFI", "WIFI_AP_CON_IND", "SUCCESS", name, mac_str, ip, 0,
                   0);
}

void wifi_ap_disconnect_result(uint8_t *mac)
{
    uint8_t mac_str[20] = {0};

    printf("wifi_ap_disconnect_result\n");
    printf("mac %s\n", mac_str);
    sprintf((char *)mac_str, "%02x:%02x:%02x:%02x:%02x:%02x", mac[0], mac[1],
            mac[2], mac[3], mac[4], mac[5]);
    uart_send_json("WIFI", "WIFI_AP_DISCON_RET", "SUCCESS", mac_str, 0, 0, 0,
                   0);
}

static wifi_cb_t wifi_cb = {
    wifi_init_result,
    wifi_scan_result,
    wifi_connect_result,
    wifi_start_ap_result,
    NULL,
    wifi_ap_connect_result,
    wifi_ap_disconnect_result,
};

void sdio_config(void)
{
    SDIO_SetDateTimeout(SDIO0, 0xFFFFFFFF);
    SDIO_Clock_Set(SDIO0, 0x31);
    SDIO_StopClkEn(SDIO0, ENABLE);
    SDIO_DmaInterruptEn(SDIO0_DMA_SDIO0_P2M_IRQ, RX_FTRANS_IRQ_EN, ENABLE);
    SDIO_DmaInterruptEn(SDIO0_DMA_SDIO0_P2M_IRQ, TX_FTRANS_IRQ_EN, ENABLE);
}

#if CFG_SIMULATION
int main(){}
#else
int main()
{
#ifdef MISC_HAS_SDIO0_HAS_CLK
    sdio0_clk_en(ENABLE);
    sdio0_dma_clk_en(ENABLE);
#endif
#ifdef MISC_HAS_SDIO0_RST
    sdio0_set_rst(DISABLE);
    sdio0_set_rst(ENABLE);
    sdio0_dma_set_rst(DISABLE);
    sdio0_dma_set_rst(ENABLE);
#endif
    /* init sdio */
    sdio_config();
    /* enable host irq check */
    SDIO0->CR |= SDIO_CR_IRQ_PERIOD_CHECK_ENABLE;
    SDIO0->IE |= SDIO_IE_IRQ_CHECK_EN;
    hw_chip_reset();
    /*AP(WirelessAccessPoint) information
     * para1: WIFI name
     * para3: WIFI encryption mode
     * para2: WPA2 attributes
     * para4: WIFI externally visible properties
     */
    ap_info_t ap_info = {.ssid = "NUCLEI_TEST_WIFI",
                         .ssid_len = strlen("NUCLEI_TEST_WIFI"),
                         .security = WIFI_SECURITY_NONE,
                         .pwd = "123456789",
                         .pwd_len = strlen("123456789"),
                         .broadcast_ssid = 1};

    printf("nuclei mrvl8801 testing...\n");
    
    wifi_start(SDIO0, &wifi_cb);
    
    wifi_start_ap(&ap_info);

    while (1) {
        if ((SDIO0->STATUS & SDIO_STATUS_IRQ_CHECK) == SDIO_STATUS_IRQ_CHECK)
        {
            SDIO0->STATUS &= (~SDIO_STATUS_IRQ_CHECK);
            mrvl88w8801_process_packet();
        }
    }

    if (!wifi_init_status) {
        sys_check_timeouts();
    }
}
#endif
