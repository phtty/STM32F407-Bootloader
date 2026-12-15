#ifndef DRIVERS_BSP_CONFIG_CONFIG_INFO_H
#define DRIVERS_BSP_CONFIG_CONFIG_INFO_H

#include "main.h"
#include <stdint.h>
#include <stdbool.h>

// #define DEBUG_MODE 1

// 地址与常量定义
#define ADDR_CONFIG_SECTOR 0x08004000
#define ADDR_RECOVERY_APP  0x08008000
#define ADDR_MAIN_APP      0x08040000

#define CONFIG_MAGIC       0x0d000721 /* 0x00 查询握手魔数（协议，与记录魔数分开） */
#define CONFIG_RECORD_MAGIC 0x0d000722 /* IAP 记录布局 v2：52 字节，含工厂配置 */

// 网络配置
__attribute__((aligned(4))) typedef struct {
    uint8_t ip[4];
    uint8_t mask[4];
    uint8_t gw[4];
    uint32_t port;
} NetConfig_t;

// main app信息
__attribute__((aligned(4))) typedef struct {
    uint32_t size;  // Main App的字节长度
    uint32_t crc32; // Main App的CRC32值
} FWInfo_t;

// 卡角色（main app 进 Recovery 前写入，Recovery 据此决定跑主卡还是从卡逻辑）
typedef enum {
    role_master = 0, // 主卡：接网口，收主机固件并转发从卡
    role_slave  = 1, // 从卡：只应答内部 485
} CardRole_t;

// 工厂协议配置（并入 IAP 记录，12 字节）
__attribute__((aligned(4))) typedef struct {
    char    program_code[10]; // 程序编码（10 个可见 ASCII）
    uint8_t max_brightness;   // 最大亮度 0~7
    uint8_t reserved;         // 对齐保留，固定为 0
} FactoryCfg_t;

// 应该定义在0x08004000，共 52 字节
__attribute__((aligned(4))) typedef struct {
    uint32_t magic;      // 魔数，判断配置区是否有效
    uint32_t update_sta; // 升级状态机
    FWInfo_t app_info;   // main_app状态（8 字节）
    NetConfig_t net_cfg; // 网络配置（16 字节）
    uint32_t role;       // 卡角色，取值见 CardRole_t
    FactoryCfg_t factory_cfg; // 工厂配置（12 字节）
    uint32_t config_crc; // 本结构体自身的校验
} SysInfo_t;

// 升级状态机
typedef enum {
    updated  = 0, // 升级成功
    updating = 1, // 升级中
    failed   = 2, // 升级失败
} UpdateSta_t;

bool Is_Config_Empty(volatile const SysInfo_t *info);
void Init_Config_Info(SysInfo_t *info);
void Edit_Config_Info(SysInfo_t *info);
HAL_StatusTypeDef EraseConfigInfo(void);
HAL_StatusTypeDef WriteConfigInfo(SysInfo_t *info);

#endif // !DRIVERS_BSP_CONFIG_CONFIG_INFO_H