#ifndef __FLEXSPI_NOR_BOOT_H__
#define __FLEXSPI_NOR_BOOT_H__

#include <stdint.h>
#include <stdbool.h>

#include "fsl_common.h"

/* FLEXSPI内存配置块相关定义 */
#define FLEXSPI_CFG_BLK_TAG (0x42464346UL)     // ASCII "FCFB" 大端序
#define FLEXSPI_CFG_BLK_VERSION (0x56010400UL) // 版本号 V1.4.0
#define FLEXSPI_CFG_BLK_SIZE (512)             // 配置块大小

/* FLEXSPI特性相关定义 */
#define FLEXSPI_FEATURE_HAS_PARALLEL_MODE 1    // 支持并行模式

/* 查找表相关定义 */
#define CMD_INDEX_READ 0           // 读取命令索引
#define CMD_INDEX_READSTATUS 1      // 读取状态命令索引
#define CMD_INDEX_WRITEENABLE 2     // 写使能命令索引
#define CMD_INDEX_WRITE 4           // 写入命令索引

#define CMD_LUT_SEQ_IDX_READ 0      // 读取命令的LUT序列索引
#define CMD_LUT_SEQ_IDX_READSTATUS 1 // 读取状态命令的LUT序列索引
#define CMD_LUT_SEQ_IDX_WRITEENABLE 3 // 写使能命令的LUT序列索引
#define CMD_LUT_SEQ_IDX_WRITE 9     // 写入命令的LUT序列索引

/* 命令操作码定义 */
#define CMD_SDR 0x01                // 单数据率命令
#define CMD_DDR 0x21                // 双数据率命令
#define RADDR_SDR 0x02              // 单数据率读取地址
#define RADDR_DDR 0x22              // 双数据率读取地址
#define CADDR_SDR 0x03              // 单数据率列地址
#define CADDR_DDR 0x23              // 双数据率列地址
#define MODE1_SDR 0x04              // 模式1单数据率
#define MODE1_DDR 0x24              // 模式1双数据率
#define MODE2_SDR 0x05              // 模式2单数据率
#define MODE2_DDR 0x25              // 模式2双数据率
#define MODE4_SDR 0x06              // 模式4单数据率
#define MODE4_DDR 0x26              // 模式4双数据率
#define MODE8_SDR 0x07              // 模式8单数据率
#define MODE8_DDR 0x27              // 模式8双数据率
#define WRITE_SDR 0x08              // 单数据率写入
#define WRITE_DDR 0x28              // 双数据率写入
#define READ_SDR 0x09               // 单数据率读取
#define READ_DDR 0x29               // 双数据率读取
#define LEARN_SDR 0x0A              // 单数据率学习模式
#define LEARN_DDR 0x2A              // 双数据率学习模式
#define DATSZ_SDR 0x0B              // 单数据率数据大小
#define DATSZ_DDR 0x2B              // 双数据率数据大小
#define DUMMY_SDR 0x0C              // 单数据率空周期
#define DUMMY_DDR 0x2C              // 双数据率空周期
#define DUMMY_RWDS_SDR 0x0D         // 单数据率RWDS空周期
#define DUMMY_RWDS_DDR 0x2D         // 双数据率RWDS空周期
#define JMP_ON_CS 0x1F              // 片选跳转
#define STOP 0                      // 停止

/* 数据线宽度定义 */
#define FLEXSPI_1PAD 0              // 1线模式
#define FLEXSPI_2PAD 1              // 2线模式
#define FLEXSPI_4PAD 2              // 4线模式
#define FLEXSPI_8PAD 3              // 8线模式

/* 定义LUT序列宏 */
#define FLEXSPI_LUT_SEQ(cmd0, pad0, op0, cmd1, pad1, op1)                                                              \
    (FLEXSPI_LUT_OPERAND0(op0) | FLEXSPI_LUT_NUM_PADS0(pad0) | FLEXSPI_LUT_OPCODE0(cmd0) | FLEXSPI_LUT_OPERAND1(op1) | \
     FLEXSPI_LUT_NUM_PADS1(pad1) | FLEXSPI_LUT_OPCODE1(cmd1))

//!@brief FlexSPI串行时钟频率定义
typedef enum _FlexSpiSerialClockFreq
{
    kFlexSpiSerialClk_30MHz = 1,  // 30MHz时钟
    kFlexSpiSerialClk_50MHz = 2,  // 50MHz时钟
    kFlexSpiSerialClk_60MHz = 3,  // 60MHz时钟
    kFlexSpiSerialClk_75MHz = 4,  // 75MHz时钟
    kFlexSpiSerialClk_80MHz = 5,  // 80MHz时钟
    kFlexSpiSerialClk_100MHz = 6, // 100MHz时钟
    kFlexSpiSerialClk_133MHz = 7, // 133MHz时钟
    kFlexSpiSerialClk_166MHz = 8, // 166MHz时钟
    kFlexSpiSerialClk_200MHz = 9, // 200MHz时钟
} flexspi_serial_clk_freq_t;

//!@brief FlexSPI时钟配置类型
enum
{
    kFlexSpiClk_SDR, // SDR模式时钟配置
    kFlexSpiClk_DDR, // DDR模式时钟配置
};

//!@brief FlexSPI读取采样时钟源定义
typedef enum _FlashReadSampleClkSource
{
    kFlexSPIReadSampleClk_LoopbackInternally = 0,    // 内部环回时钟
    kFlexSPIReadSampleClk_LoopbackFromDqsPad = 1,   // 从DQS引脚环回时钟
    kFlexSPIReadSampleClk_LoopbackFromSckPad = 2,   // 从SCK引脚环回时钟
    kFlexSPIReadSampleClk_ExternalInputFromDqsPad = 3, // 从DQS引脚外部输入时钟
} flexspi_read_sample_clk_t;

//!@brief 杂项特性位定义
enum
{
    kFlexSpiMiscOffset_DiffClkEnable = 0,            // 差分时钟使能位
    kFlexSpiMiscOffset_Ck2Enable = 1,                // CK2使能位
    kFlexSpiMiscOffset_ParallelEnable = 2,           // 并行模式使能位
    kFlexSpiMiscOffset_WordAddressableEnable = 3,    // 字寻址使能位
    kFlexSpiMiscOffset_SafeConfigFreqEnable = 4,     // 安全配置频率使能位
    kFlexSpiMiscOffset_PadSettingOverrideEnable = 5, // 引脚设置覆盖使能位
    kFlexSpiMiscOffset_DdrModeEnable = 6,            // DDR模式使能位
};

//!@brief 闪存类型定义
enum
{
    kFlexSpiDeviceType_SerialNOR = 1,       // 串行NOR闪存
    kFlexSpiDeviceType_SerialNAND = 2,      // 串行NAND闪存
    kFlexSpiDeviceType_SerialRAM = 3,       // 串行RAM/HyperFLASH
    kFlexSpiDeviceType_MCP_NOR_NAND = 0x12, // MCP设备,A1是串行NOR,A2是串行NAND
    kFlexSpiDeviceType_MCP_NOR_RAM = 0x13,  // MCP设备,A1是串行NOR,A2是串行RAM
};

//!@brief 闪存数据线宽度定义
enum
{
    kSerialFlash_1Pad = 1,  // 1线模式
    kSerialFlash_2Pads = 2, // 2线模式
    kSerialFlash_4Pads = 4, // 4线模式
    kSerialFlash_8Pads = 8, // 8线模式
};

//!@brief FlexSPI LUT序列结构体
typedef struct _lut_sequence
{
    uint8_t seqNum;   // 序列号,有效值:1-16
    uint8_t seqId;    // 序列索引,有效值:0-15
    uint16_t reserved; // 保留
} flexspi_lut_seq_t;

//!@brief 闪存配置命令类型
enum
{
    kDeviceConfigCmdType_Generic,    // 通用命令,例如配置空周期、驱动强度等
    kDeviceConfigCmdType_QuadEnable, // Quad使能命令
    kDeviceConfigCmdType_Spi2Xpi,    // 从SPI切换到DPI/QPI/OPI模式
    kDeviceConfigCmdType_Xpi2Spi,    // 从DPI/QPI/OPI切换到SPI模式
    kDeviceConfigCmdType_Spi2NoCmd,  // 切换到0-4-4/0-8-8模式
    kDeviceConfigCmdType_Reset,      // 设备复位命令
};

//!@brief FlexSPI内存配置块结构体
typedef struct _FlexSPIConfig
{
    uint32_t tag;               // [0x000-0x003] 标签,固定值0x42464346UL
    uint32_t version;           // [0x004-0x007] 版本号,[31:24]-'V', [23:16]-主版本, [15:8]-次版本, [7:0]-修订版本
    uint32_t reserved0;         // [0x008-0x00b] 保留
    uint8_t readSampleClkSrc;   // [0x00c-0x00c] 读取采样时钟源,有效值:0/1/3
    uint8_t csHoldTime;         // [0x00d-0x00d] CS保持时间,默认值:3
    uint8_t csSetupTime;        // [0x00e-0x00e] CS建立时间,默认值:3
    uint8_t columnAddressWidth; // [0x00f-0x00f] 列地址宽度,HyperBus协议固定为3,串行NAND需参考数据手册
    
    uint8_t deviceModeCfgEnable; // [0x010-0x010] 设备模式配置使能标志,1-使能,0-禁用
    uint8_t deviceModeType;      // [0x011-0x011] 配置命令类型:Quad使能、DPI/QPI/OPI切换、通用配置等
    uint16_t waitTimeCfgCommands; // [0x012-0x013] 所有配置命令的等待时间,单位:100us,用于DPI/QPI/OPI切换或复位命令
    
    flexspi_lut_seq_t deviceModeSeq; // [0x014-0x017] 设备模式序列信息
    uint32_t deviceModeArg;          // [0x018-0x01b] 设备配置参数
    
    uint8_t configCmdEnable;         // [0x01c-0x01c] 配置命令使能标志,1-使能,0-禁用
    uint8_t configModeType[3];       // [0x01d-0x01f] 配置模式类型,类似deviceModeType
    flexspi_lut_seq_t configCmdSeqs[3]; // [0x020-0x02b] 设备配置命令序列信息
    uint32_t reserved1;              // [0x02c-0x02f] 保留
    
    uint32_t configCmdArgs[3];       // [0x030-0x03b] 设备配置命令参数
    uint32_t reserved2;              // [0x03c-0x03f] 保留
    uint32_t controllerMiscOption;   // [0x040-0x043] 控制器杂项选项
    
    uint8_t deviceType;              // [0x044-0x044] 设备类型
    uint8_t sflashPadType;           // [0x045-0x045] 串行闪存数据线宽度
    uint8_t serialClkFreq;           // [0x046-0x046] 串行闪存时钟频率
    uint8_t lutCustomSeqEnable;      // [0x047-0x047] LUT自定义序列使能
    
    uint32_t reserved3[2];           // [0x048-0x04f] 保留
    uint32_t sflashA1Size;           // [0x050-0x053] A1连接的闪存大小
    uint32_t sflashA2Size;           // [0x054-0x057] A2连接的闪存大小
    uint32_t sflashB1Size;           // [0x058-0x05b] B1连接的闪存大小
    uint32_t sflashB2Size;           // [0x05c-0x05f] B2连接的闪存大小
    
    uint32_t csPadSettingOverride;   // [0x060-0x063] CS引脚设置覆盖值
    uint32_t sclkPadSettingOverride; // [0x064-0x067] SCK引脚设置覆盖值
    uint32_t dataPadSettingOverride; // [0x068-0x06b] 数据引脚设置覆盖值
    uint32_t dqsPadSettingOverride;  // [0x06c-0x06f] DQS引脚设置覆盖值
    
    uint32_t timeoutInMs;            // [0x070-0x073] 读取状态命令超时阈值
    uint32_t commandInterval;        // [0x074-0x077] 两个命令之间的CS取消选择间隔
    
    uint16_t dataValidTime[2];       // [0x078-0x07b] PORT A和PORT B的时钟边沿到数据有效时间,单位:0.1ns
    uint16_t busyOffset;             // [0x07c-0x07d] 忙状态偏移位,有效值:0-31
    uint16_t busyBitPolarity;        // [0x07e-0x07f] 忙状态极性,0-忙时为1,1-忙时为0
    
    uint32_t lookupTable[64];        // [0x080-0x17f] 闪存命令序列查找表
    flexspi_lut_seq_t lutCustomSeq[12]; // [0x180-0x1af] 自定义LUT序列
    uint32_t reserved4[4];           // [0x1b0-0x1bf] 保留
} flexspi_mem_config_t;

/* NOR闪存命令索引 */
#define NOR_CMD_INDEX_READ CMD_INDEX_READ               // 读取命令索引
#define NOR_CMD_INDEX_READSTATUS CMD_INDEX_READSTATUS   // 读取状态命令索引
#define NOR_CMD_INDEX_WRITEENABLE CMD_INDEX_WRITEENABLE // 写使能命令索引
#define NOR_CMD_INDEX_ERASESECTOR 3                     // 擦除扇区命令索引
#define NOR_CMD_INDEX_PAGEPROGRAM CMD_INDEX_WRITE       // 页编程命令索引
#define NOR_CMD_INDEX_CHIPERASE 5                       // 整片擦除命令索引
#define NOR_CMD_INDEX_DUMMY 6                           // 空命令索引
#define NOR_CMD_INDEX_ERASEBLOCK 7                      // 擦除块命令索引

/* NOR闪存LUT序列索引 */
#define NOR_CMD_LUT_SEQ_IDX_READ CMD_LUT_SEQ_IDX_READ // 读取命令的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_READSTATUS \
    CMD_LUT_SEQ_IDX_READSTATUS // 读取状态命令的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_READSTATUS_XPI \
    2 // DPI/QPI/OPI模式下读取状态的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_WRITEENABLE \
    CMD_LUT_SEQ_IDX_WRITEENABLE // 写使能命令的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_WRITEENABLE_XPI \
    4 // DPI/QPI/OPI模式下写使能的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_ERASESECTOR 5 // 擦除扇区的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_ERASEBLOCK 8  // 擦除块的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_PAGEPROGRAM \
    CMD_LUT_SEQ_IDX_WRITE                // 页编程的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_CHIPERASE 11 // 整片擦除的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_READ_SFDP 13 // 读取SFDP的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_RESTORE_NOCMD \
    14 // 恢复0-4-4/0-8-8模式的LUT序列索引
#define NOR_CMD_LUT_SEQ_IDX_EXIT_NOCMD \
    15 // 退出0-4-4/0-8-8模式的LUT序列索引

/*
 * 串行NOR配置块
 */
typedef struct _flexspi_nor_config
{
    flexspi_mem_config_t memConfig; // 通过FlexSPI的通用内存配置信息
    uint32_t pageSize;              // 串行NOR的页大小
    uint32_t sectorSize;            // 串行NOR的扇区大小
    uint8_t ipcmdSerialClkFreq;     // IP命令的时钟频率
    uint8_t isUniformBlockSize;     // 扇区/块大小是否相同
    uint8_t reserved0[2];           // 保留
    uint8_t serialNorType;          // 串行NOR闪存类型:0/1/2/3
    uint8_t needExitNoCmdMode;      // 执行其他IP命令前是否需要退出NoCmd模式
    uint8_t halfClkForNonReadCmd;   // 非读取命令是否使用半时钟频率
    uint8_t needRestoreNoCmdMode;   // IP命令执行后是否需要恢复NoCmd模式
    uint32_t blockSize;             // 块大小
    uint32_t reserve2[11];          // 保留
} flexspi_nor_config_t;

/************************************* 
 *  中断向量表(IVT)数据结构 
 *************************************/
typedef struct _ivt_ {
    /** IVT头部信息,包含HAB标签、长度和版本号 */
    uint32_t hdr;
    /** 镜像中第一条要执行指令的绝对地址 */
    uint32_t entry;
    /** 保留字段,当前HAB版本应为NULL */
    uint32_t reserved1;
    /** 设备配置数据(DCD)的绝对地址,可为NULL */
    uint32_t dcd;
    /** 启动数据的绝对地址,可为NULL,HAB不会进一步解析 */
    uint32_t boot_data;
    /** IVT自身的绝对地址 */
    uint32_t self;
    /** 命令序列文件(CSF)的绝对地址 */
    uint32_t csf;
    /** 保留字段,当前HAB版本应为0 */
    uint32_t reserved2;
} ivt;

/* IVT版本号定义 */
#define IVT_MAJOR_VERSION           0x4     /* 主版本号 */
#define IVT_MAJOR_VERSION_SHIFT     0x4     /* 主版本号位移 */
#define IVT_MAJOR_VERSION_MASK      0xF     /* 主版本号掩码 */
#define IVT_MINOR_VERSION           0x1     /* 次版本号 */
#define IVT_MINOR_VERSION_SHIFT     0x0     /* 次版本号位移 */
#define IVT_MINOR_VERSION_MASK      0xF     /* 次版本号掩码 */

/* 组合主次版本号 */
#define IVT_VERSION(major, minor)   \
  ((((major) & IVT_MAJOR_VERSION_MASK) << IVT_MAJOR_VERSION_SHIFT) |  \
  (((minor) & IVT_MINOR_VERSION_MASK) << IVT_MINOR_VERSION_SHIFT))

/* IVT头部定义 */  
#define IVT_TAG_HEADER        0xD1       /* 图像向量表标签 */
#define IVT_SIZE              0x2000     /* IVT大小 */
#define IVT_PAR               IVT_VERSION(IVT_MAJOR_VERSION, IVT_MINOR_VERSION) /* 版本参数 */
#define IVT_HEADER           (IVT_TAG_HEADER | (IVT_SIZE << 8) | (IVT_PAR << 24)) /* 完整IVT头部 */

/* 设置程序入口地址 - 根据不同编译器做适配 */
#if defined(__CC_ARM)
    extern uint32_t __Vectors[];
    extern uint32_t Image$$RW_m_config_text$$Base[];
#define IMAGE_ENTRY_ADDRESS ((uint32_t)__Vectors)  /* 向量表地址 */
#define FLASH_BASE ((uint32_t)Image$$RW_m_config_text$$Base)   /* Flash基地址 */
#elif defined(__MCUXPRESSO)
    extern uint32_t __Vectors[];
    extern uint32_t __boot_hdr_start__[];
#define IMAGE_ENTRY_ADDRESS ((uint32_t)__Vectors)  /* 向量表地址 */
#define FLASH_BASE          ((uint32_t)__boot_hdr_start__) /* Flash基地址 */
#elif defined(__ICCARM__)
    extern uint32_t __VECTOR_TABLE[];
    extern uint32_t m_boot_hdr_conf_start[];
#define IMAGE_ENTRY_ADDRESS ((uint32_t)__VECTOR_TABLE)    /* 向量表地址 */
#define FLASH_BASE ((uint32_t)m_boot_hdr_conf_start)   /* Flash基地址 */
#elif defined(__GNUC__)
    extern uint32_t __VECTOR_TABLE[];
    extern uint32_t __FLASH_BASE[];
#define IMAGE_ENTRY_ADDRESS ((uint32_t)__VECTOR_TABLE)     /* 向量表地址 */
#define FLASH_BASE ((uint32_t)__FLASH_BASE)   /* Flash基地址 */
#endif

/* 其他地址定义 */
#define DCD_ADDRESS           dcd_data        /* DCD数据地址 */
#define BOOT_DATA_ADDRESS     &boot_data      /* 启动数据地址 */
#define CSF_ADDRESS           0               /* CSF地址(暂未使用) */
#define IVT_RSVD             (uint32_t)(0x00000000) /* 保留字段 */

/************************************* 
 *  启动数据结构定义 
 *************************************/
typedef struct _boot_data_ {
  uint32_t start;           /* 启动起始地址 */
  uint32_t size;            /* 镜像大小 */
  uint32_t plugin;          /* 插件标志 - 1表示下载的应用是插件 */
  uint32_t placeholder;     /* 占位符,使结构体大小为0x10 */
}BOOT_DATA_T;

/* Flash相关参数 */
#define FLASH_SIZE            0x2000000U        /* Flash总大小 */
#define PLUGIN_FLAG           (uint32_t)0       /* 插件标志默认值 */

/* 外部变量声明 */
const BOOT_DATA_T boot_data;         /* 启动数据实例 */
extern const uint8_t dcd_data[];     /* DCD数据 */

#endif /* __FLEXSPI_NOR_BOOT_H__ */

