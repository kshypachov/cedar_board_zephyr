//
// Created by Kirill Shypachov on 09.02.2026.
//
//
// Created by Kirill Shypachov on 09.02.2026.
//
#define DT_DRV_COMPAT st_stm32_ospi_psram_v2

#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/pinctrl.h>
#include <stm32u5xx_hal.h>
#include <errno.h>
#include <soc.h>
#include <zephyr/device.h>
#include <zephyr/drivers/clock_control.h>
#include <zephyr/drivers/clock_control/stm32_clock_control.h>
#include <zephyr/drivers/pinctrl.h>
#include <zephyr/logging/log.h>
#include <zephyr/multi_heap/shared_multi_heap.h>


LOG_MODULE_REGISTER(psram_v2, CONFIG_MEMC_LOG_LEVEL);

#define STM32_OSPI_NODE DT_INST_PARENT(0)

struct psram_stm_config {
    OCTOSPI_TypeDef *regs;
    uint32_t size;
    const struct pinctrl_dev_config *pcfg;
};

// Контейнер для HAL объекта (нужен для работы функций HAL)
struct psram_stm_data {
    OSPI_HandleTypeDef hospi;
};

#define READ_CMD          0xEB  // Fast Read Quad (стандарт для QSPI)
#define WRITE_CMD         0x38  // Quad Write (иногда 0x02, проверьте даташит)
#define ENTER_QPI         0x35
#define DUMMY_CYCLES_READ 6
#define DUMMY_CLOCK_CYCLES_READ 6
#define DUMMY_CLOCK_CYCLES_WRITE  0
/* USER CODE END 0 */


static uint32_t HAL_RCC_OSPIM_CLK_ENABLED=0;

void HAL_OSPI_MspInit(OSPI_HandleTypeDef* ospiHandle)
{

  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  if(ospiHandle->Instance==OCTOSPI2)
  {
  /* USER CODE BEGIN OCTOSPI1_MspInit 0 */

  /* USER CODE END OCTOSPI1_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_OSPI;
    PeriphClkInit.OspiClockSelection = RCC_OSPICLKSOURCE_PLL2;

    PeriphClkInit.PLL2.PLL2Source = RCC_PLLSOURCE_MSI; // Или RCC_PLLSOURCE_HSE
	PeriphClkInit.PLL2.PLL2M = 1;
	PeriphClkInit.PLL2.PLL2N = 50; // 4MHz * 40 = 160MHz
	PeriphClkInit.PLL2.PLL2P = 2;
	PeriphClkInit.PLL2.PLL2Q = 1; // Частота для OSPI идет с выхода Q
	PeriphClkInit.PLL2.PLL2R = 2;
	PeriphClkInit.PLL2.PLL2RGE = RCC_PLLVCIRANGE_0;
	PeriphClkInit.PLL2.PLL2FRACN = 0;
	PeriphClkInit.PLL2.PLL2ClockOut = RCC_PLL2_DIVQ;

    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      return;
    }

    /* OCTOSPI1 clock enable */
    HAL_RCC_OSPIM_CLK_ENABLED++;
    if(HAL_RCC_OSPIM_CLK_ENABLED==1){
      __HAL_RCC_OSPIM_CLK_ENABLE();
    }
    __HAL_RCC_OSPI1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

  }
  else if(ospiHandle->Instance==OCTOSPI2)
  {
  /* USER CODE BEGIN OCTOSPI2_MspInit 0 */

  /* USER CODE END OCTOSPI2_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_OSPI;
    PeriphClkInit.OspiClockSelection = RCC_OSPICLKSOURCE_PLL2;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      return;
    }

    /* OCTOSPI2 clock enable */
    HAL_RCC_OSPIM_CLK_ENABLED++;
    if(HAL_RCC_OSPIM_CLK_ENABLED==1){
      __HAL_RCC_OSPIM_CLK_ENABLE();
    }
    __HAL_RCC_OSPI2_CLK_ENABLE();


  /* USER CODE BEGIN OCTOSPI2_MspInit 1 */

  /* USER CODE END OCTOSPI2_MspInit 1 */
  }
}


OSPI_HandleTypeDef hospi1;

void MX_OCTOSPI1_Init(void)
{

    /* USER CODE BEGIN OCTOSPI1_Init 0 */

    /* USER CODE END OCTOSPI1_Init 0 */

    OSPIM_CfgTypeDef sOspiManagerCfg = {0};

    /* USER CODE BEGIN OCTOSPI1_Init 1 */

    /* USER CODE END OCTOSPI1_Init 1 */
    hospi1.Instance = OCTOSPI1;
    hospi1.Init.FifoThreshold = 1;
    hospi1.Init.DualQuad = HAL_OSPI_DUALQUAD_DISABLE;
    hospi1.Init.MemoryType = HAL_OSPI_MEMTYPE_MICRON;
    hospi1.Init.DeviceSize = 24;
    hospi1.Init.ChipSelectHighTime = 1;
    hospi1.Init.FreeRunningClock = HAL_OSPI_FREERUNCLK_DISABLE;
    hospi1.Init.ClockMode = HAL_OSPI_CLOCK_MODE_0;
    hospi1.Init.WrapSize = HAL_OSPI_WRAP_NOT_SUPPORTED;
    hospi1.Init.ClockPrescaler = 5;
    hospi1.Init.SampleShifting = HAL_OSPI_SAMPLE_SHIFTING_NONE;
    hospi1.Init.DelayHoldQuarterCycle = HAL_OSPI_DHQC_ENABLE;
    hospi1.Init.ChipSelectBoundary = 4;
    hospi1.Init.DelayBlockBypass = HAL_OSPI_DELAY_BLOCK_USED;
    hospi1.Init.MaxTran = 0;
    hospi1.Init.Refresh = 256;


    if (HAL_OSPI_Init(&hospi1) != HAL_OK)
    {
        LOG_ERR("Err");
        return;
    }
    sOspiManagerCfg.ClkPort = 1;
    sOspiManagerCfg.NCSPort = 1;
    sOspiManagerCfg.IOLowPort = HAL_OSPIM_IOPORT_1_LOW;
    sOspiManagerCfg.Req2AckTime = 1;

    if (HAL_OSPIM_Config(&hospi1, &sOspiManagerCfg, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
    {
        LOG_ERR("Err");
        return;
    }
    /* USER CODE BEGIN OCTOSPI1_Init 2 */

    /* USER CODE END OCTOSPI1_Init 2 */

}

void PSRAM_EnableMemoryMapped(OSPI_HandleTypeDef *hospi)
{
	//EnableCompensationCell();
	HAL_OSPI_DLYB_CfgTypeDef dlyb_cfg, dlyb_cfg_test;

	  if (HAL_OSPI_DLYB_GetClockPeriod(&hospi1,&dlyb_cfg) != HAL_OK)
	  {
		  return;
	  }

	  /*when DTR, PhaseSel is divided by 4 (emperic value)*/
	  dlyb_cfg.PhaseSel /= 4;	//4

	  /* save the present configuration for check*/
	  dlyb_cfg_test = dlyb_cfg;


	  /*set delay block configuration*/
	  HAL_OSPI_DLYB_SetConfig(hospi, &dlyb_cfg);

	  /*check the set value*/
	  HAL_OSPI_DLYB_GetConfig(hospi, &dlyb_cfg);
	  if ((dlyb_cfg.PhaseSel != dlyb_cfg_test.PhaseSel) || (dlyb_cfg.Units != dlyb_cfg_test.Units))
	  {
		  return;
	  }

    OSPI_RegularCmdTypeDef sCommand = {0};
    OSPI_MemoryMappedTypeDef sMemMappedCfg = {0};

    // 1. Команда переключения в QSPI режим (1-1-1 -> 4-4-4)
	  sCommand.OperationType      = HAL_OSPI_OPTYPE_COMMON_CFG;	//HAL_OSPI_OPTYPE_WRITE_CFG;
	  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
	  sCommand.Instruction        = ENTER_QPI;
	  sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_1_LINE;
	  sCommand.InstructionSize    = HAL_OSPI_INSTRUCTION_8_BITS;
	  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
	  sCommand.AddressMode        = HAL_OSPI_ADDRESS_NONE;
	  sCommand.AddressSize        = HAL_OSPI_ADDRESS_32_BITS;
	  sCommand.AddressDtrMode     = HAL_OSPI_ADDRESS_DTR_DISABLE;
	  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
	  sCommand.DataMode           = HAL_OSPI_DATA_NONE;
	  sCommand.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
	  sCommand.DummyCycles        = DUMMY_CLOCK_CYCLES_WRITE;
	  sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
	  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;
	  if (HAL_OSPI_Command(&hospi1, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	  {
		  return;
	  }

	  /*Configure Memory Mapped mode*/
	  sCommand.OperationType      = HAL_OSPI_OPTYPE_WRITE_CFG;
	  sCommand.FlashId            = HAL_OSPI_FLASH_ID_1;
	  sCommand.Instruction        = WRITE_CMD;
	  sCommand.InstructionMode    = HAL_OSPI_INSTRUCTION_4_LINES;
	  sCommand.InstructionSize    = HAL_OSPI_INSTRUCTION_8_BITS;
	  sCommand.InstructionDtrMode = HAL_OSPI_INSTRUCTION_DTR_DISABLE;
	  sCommand.AddressMode        = HAL_OSPI_ADDRESS_4_LINES;
	  sCommand.AddressSize        = HAL_OSPI_ADDRESS_24_BITS;
	  sCommand.Address			  = 0x0;
	  sCommand.AddressDtrMode     = HAL_OSPI_ADDRESS_DTR_DISABLE;
	  sCommand.AlternateBytesMode = HAL_OSPI_ALTERNATE_BYTES_NONE;
	  sCommand.DataMode           = HAL_OSPI_DATA_4_LINES;
	  sCommand.DataDtrMode        = HAL_OSPI_DATA_DTR_DISABLE;
	  sCommand.DummyCycles        = DUMMY_CLOCK_CYCLES_WRITE;
	  ////sCommand.DQSMode            = HAL_OSPI_DQS_DISABLE;
	  /* VERY IMPORTANT! */
	  sCommand.DQSMode       	  = HAL_OSPI_DQS_ENABLE;			//ERRATA: ENABLE should fix - but it does not!
	  	  	  	  	  	  	  	  	  	  	  	  	  	  			//the debugger is disconnected and program even do not proceed!
	  sCommand.SIOOMode           = HAL_OSPI_SIOO_INST_EVERY_CMD;

	  if (HAL_OSPI_Command(&hospi1, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	  {
	    return ;
	  }

	  sCommand.OperationType = HAL_OSPI_OPTYPE_READ_CFG;
	  sCommand.Instruction   = READ_CMD;
	  sCommand.DummyCycles   = DUMMY_CLOCK_CYCLES_READ;
	  sCommand.DQSMode       = HAL_OSPI_DQS_DISABLE;
	  /* Remark: if you disable here DQSMode - the debugger will disconnect! */

	  if (HAL_OSPI_Command(&hospi1, &sCommand, HAL_OSPI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	  {
	    return ;
	  }

    // 4. Активация Memory Mapped режима
	  sMemMappedCfg.TimeOutActivation = HAL_OSPI_TIMEOUT_COUNTER_ENABLE;
	  sMemMappedCfg.TimeOutPeriod     = 0x34;

	  if (HAL_OSPI_MemoryMapped(&hospi1, &sMemMappedCfg) != HAL_OK)
	  {
		  int i = 5 / 0;
	  }
}

static int psram_stm32_init(const struct device *dev)
{
    const struct psram_stm_config *config = dev->config;
    struct psram_stm_data *data = dev->data;
    int ret;

    // // 1. Применяем настройки пинов (pinctrl)
    ret = pinctrl_apply_state(config->pcfg, PINCTRL_STATE_DEFAULT);
	if (ret < 0) {
		LOG_ERR("OSPI pinctrl setup failed (%d)", ret);
		return ret;
	}

//	__HAL_RCC_OSPI1_CLK_ENABLE();
//	__HAL_RCC_OSPI1_FORCE_RESET();
//	__HAL_RCC_OSPI1_RELEASE_RESET();

    MX_OCTOSPI1_Init();
	PSRAM_EnableMemoryMapped(&hospi1);



    return 0;
}

#define PSRAM_STM32_INIT(inst)                                        \
/* Генерируем конфиг пинов, беря их у родителя (octospi) */       \
PINCTRL_DT_DEFINE(DT_INST_PARENT(inst));                          \
\
static const struct psram_stm_config psram_stm32_config_##inst = { \
.regs = (OCTOSPI_TypeDef *)DT_REG_ADDR(DT_INST_PARENT(inst)), \
.size = DT_INST_PROP(inst, size),                             \
/* Получаем указатель на конфиг пинов родителя */              \
.pcfg = PINCTRL_DT_DEV_CONFIG_GET(DT_INST_PARENT(inst)),      \
};                                                                \
static struct psram_stm_data psram_stm32_data_##inst;             \
\
DEVICE_DT_INST_DEFINE(inst,                                       \
psram_stm32_init,                           \
NULL,                                       \
&psram_stm32_data_##inst,                   \
&psram_stm32_config_##inst,                 \
POST_KERNEL,                                \
CONFIG_KERNEL_INIT_PRIORITY_DEVICE,         \
NULL);

DT_INST_FOREACH_STATUS_OKAY(PSRAM_STM32_INIT)