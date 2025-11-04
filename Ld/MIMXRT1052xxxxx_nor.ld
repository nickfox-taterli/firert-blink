/*
 * i.MX RT1050 GNU LD 脚本
 */

/* 入口符号 */
ENTRY(Reset_Handler)

/* 堆/栈默认 1KB,可按需求调整.若使用 FreeRTOS(独立堆) 或无 malloc,可将 HEAP_SIZE 设为 0. */
HEAP_SIZE  = DEFINED(__heap_size__)  ? __heap_size__  : 0x0;
STACK_SIZE = DEFINED(__stack_size__) ? __stack_size__ : 0x0400;

MEMORY
{
  m_flash_config        (RX)  : ORIGIN = 0x60000000, LENGTH = 0x00001000  /* ROM 读取的 FlexSPI 配置区 */
  m_ivt                 (RX)  : ORIGIN = 0x60001000, LENGTH = 0x00001000  /* IVT/BootData/DCD */
  m_interrupts          (RX)  : ORIGIN = 0x60002000, LENGTH = 0x00000400  /* 复位后初始向量表位置 */
  m_text                (RX)  : ORIGIN = 0x60002400, LENGTH = 0x03FFDC00  /* 代码/常量(FLASH) */
  m_qacode              (RX)  : ORIGIN = 0x00000000, LENGTH = 0x00020000  /* ITCM 128KB,快速代码区 */
  m_data                (RW)  : ORIGIN = 0x20000000, LENGTH = 0x00020000  /* DTCM 128KB,数据/栈 */
  m_data2               (RW)  : ORIGIN = 0x20200000, LENGTH = 0x00040000  /* OCRAM 256KB,适合放 DMA 缓冲 */
}

SECTIONS
{
  /* FlexSPI 配置块(BootROM 读取).调试在 SRAM 运行可去掉并把 .text 改到 SRAM. */
  .flash_config :
  {
    . = ALIGN(4);
    __FLASH_BASE = .;
    KEEP(* (.boot_hdr.conf))
    . = ALIGN(4);
  } > m_flash_config

  /* IVT/BootData/DCD 放在固定偏移处 */
  ivt_begin = ORIGIN(m_flash_config) + LENGTH(m_flash_config);

  .ivt : AT(ivt_begin)
  {
    . = ALIGN(4);
    KEEP(* (.boot_hdr.ivt))           /* ivt section */
    KEEP(* (.boot_hdr.boot_data))     /* boot section */
    KEEP(* (.boot_hdr.dcd_data))      /* DCD section */
    . = ALIGN(4);
  } > m_ivt

  /* 初始向量表在 FLASH */
  .interrupts :
  {
    __VECTOR_TABLE = .;
    __Vectors = .;
    . = ALIGN(4);
    KEEP(*(.isr_vector))     /* 启动向量 */
    . = ALIGN(4);
  } > m_interrupts

  /* 代码与常量 */
  .text :
  {
    . = ALIGN(4);
    *(.text)
    *(.text*)
    *(.rodata)
    *(.rodata*)
    *(.glue_7)
    *(.glue_7t)
    *(.eh_frame)
    KEEP (*(.init))
    KEEP (*(.fini))
    . = ALIGN(4);
  } > m_text

  /* 异常处理表 */
  .ARM.extab :
  {
    *(.ARM.extab* .gnu.linkonce.armextab.*)
  } > m_text

  .ARM :
  {
    __exidx_start = .;
    *(.ARM.exidx*)
    __exidx_end = .;
  } > m_text

 /* C++ 构造/析构与数组钩子. */
 .ctors :
  {
    __CTOR_LIST__ = .;
    KEEP (*crtbegin.o(.ctors))
    KEEP (*crtbegin?.o(.ctors))
    KEEP (*(EXCLUDE_FILE(*crtend?.o *crtend.o) .ctors))
    KEEP (*(SORT(.ctors.*)))
    KEEP (*(.ctors))
    __CTOR_END__ = .;
  } > m_text

  .dtors :
  {
    __DTOR_LIST__ = .;
    KEEP (*crtbegin.o(.dtors))
    KEEP (*crtbegin?.o(.dtors))
    KEEP (*(EXCLUDE_FILE(*crtend?.o *crtend.o) .dtors))
    KEEP (*(SORT(.dtors.*)))
    KEEP (*(.dtors))
    __DTOR_END__ = .;
  } > m_text

  .preinit_array :
  {
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array*))
    PROVIDE_HIDDEN (__preinit_array_end = .);
  } > m_text

  .init_array :
  {
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT(.init_array.*)))
    KEEP (*(.init_array*))
    PROVIDE_HIDDEN (__init_array_end = .);
  } > m_text

  .fini_array :
  {
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP (*(SORT(.fini_array.*)))
    KEEP (*(.fini_array*))
    PROVIDE_HIDDEN (__fini_array_end = .);
  } > m_text

  __etext = .;    /* 代码结束符号 */
  __DATA_ROM = .; /* .data 的加载地址 */

  .data : AT(__DATA_ROM)
  {
    . = ALIGN(4);
    __DATA_RAM = .;
    __data_start__ = .;
    *(.data)
    *(.data*)
    *(DataQuickAccess)
    . = ALIGN(4);
    __data_end__ = .;
  } > m_data

  __ram_function_flash_start = __DATA_ROM + (__data_end__ - __data_start__);
  .ram_function : AT(__ram_function_flash_start)
  {
    . = ALIGN(32);
    __ram_function_start__ = .;
    *(CodeQuickAccess)
    . = ALIGN(128);
    __ram_function_end__ = .;
  } > m_qacode

  /* 未初始化数据(BSS) */
  .bss :
  {
    . = ALIGN(4);
    __START_BSS = .;
    __bss_start__ = .;
    *(.bss)
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    __bss_end__ = .;
    __END_BSS = .;
  } > m_data

  /* 堆:若不使用 malloc/newlib _sbrk(或 RTOS 自有堆),可把 HEAP_SIZE 设为 0;甚至可删除该段. */
  .heap :
  {
    . = ALIGN(8);
    __end__ = .;
    PROVIDE(end = .);
    __HeapBase = .;
    . += HEAP_SIZE;
    __HeapLimit = .;
    __heap_limit = .; /* for _sbrk */
  } > m_data

  /* 栈 */
  .stack :
  {
    . = ALIGN(8);
    . += STACK_SIZE;
  } > m_data

  /* 栈界符号与溢出检查 */
  __StackTop   = ORIGIN(m_data) + LENGTH(m_data);
  __StackLimit = __StackTop - STACK_SIZE;
  PROVIDE(__stack = __StackTop);

  /* ARM 属性节:元数据 */
  .ARM.attributes 0 : { *(.ARM.attributes) }

  ASSERT(__StackLimit >= __HeapLimit, "region m_data overflowed with stack and heap")
}
