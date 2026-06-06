/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_filex.c
  * @author  MCD Application Team
  * @brief   FileX applicative file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "app_filex.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "main.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */


/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DEFAULT_SECTOR_SIZE     512
#define FX_CACHE_SIZE           4096  /* Allocate enough room for the cluster data */

FX_MEDIA sd_disk;
FX_FILE  fx_file;

ALIGN_32BYTES(uint32_t media_memory[FX_CACHE_SIZE / sizeof(uint32_t)]);

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */
/**
  * @brief  Application FileX Initialization.
  * @param  None
  * @retval int
  */
UINT MX_FileX_Init(void)
{
  UINT ret = FX_SUCCESS;
  /* USER CODE BEGIN MX_FileX_Init */

  /* USER CODE END MX_FileX_Init */

  /* Initialize FileX.  */
  fx_system_initialize();

  /* USER CODE BEGIN MX_FileX_Init 1*/

  /* USER CODE END MX_FileX_Init 1*/

  return ret;
}

/* USER CODE BEGIN 1 */
VOID MX_FileX_Process(void)
{
  UINT status;
  ULONG bytes_read;
  ALIGN_32BYTES(CHAR read_buffer[32]);
  ALIGN_32BYTES(CHAR data[]) = "This is FileX working on STM32";

  /* Start application */
  printf("FileX SD Card Standalone Application Start.\n");

  /* * NOTE: DO NOT format the SD card on every startup unless explicitly required.
   * If you need to force-format an uninitialized card, use fx_media_format 
   * with 'fx_stm32_sd_driver' before trying to open it.
   */
   //HAL_ICACHE_Disable(); //--- test fix

  /* Open the SD Card driver. */
  status =  fx_media_open(&sd_disk, 
                        "STM32_SD_DISK", 
                        fx_stm32_sd_driver, 
                        (VOID *)FX_NULL, 
                        (VOID *)media_memory, 
                        FX_CACHE_SIZE); // Pass 4096 bytes here


  /* Check the media open status. */
  if (status != FX_SUCCESS)
  {
    printf("Error: Failed to open SD Card. (Status: 0x%02X)\n", status);
    Error_Handler();
  }

  printf("SD Card successfully detected and opened.\n");

  /* Create a file called STM32.TXT in the root directory. */
  status =  fx_file_create(&sd_disk, "STM32.TXT");

  /* Check the create status. */
  if (status != FX_SUCCESS)
  {
    /* If the file already exists, we can proceed to open/overwrite it */
    if (status != FX_ALREADY_CREATED)
    {
      printf("Error creating file.\n");
      Error_Handler();
    }
  }
  
 
  /* Open the test file. */
  status =  fx_file_open(&sd_disk, &fx_file, "STM32.TXT", FX_OPEN_FOR_WRITE);
  if (status != FX_SUCCESS) 
  { 
      printf("--> fx_file_open failed! Status Code: 0x%02X\n", status);
      Error_Handler(); 
  }



  /* Seek to the beginning of the file. */
  status =  fx_file_seek(&fx_file, 0);
  if (status != FX_SUCCESS) { Error_Handler(); }

  printf("Writing data into the file...\n");

  /* Write the string data to the file. */
  status =  fx_file_write(&fx_file, data, sizeof(data));
  if (status != FX_SUCCESS) { Error_Handler(); }

  /* Close the test file. */
  status =  fx_file_close(&fx_file);
  if (status != FX_SUCCESS) { Error_Handler(); }

  /* Flush the physical media to ensure data leaves cache/buffers and writes to NAND */
  status = fx_media_flush(&sd_disk);
  if (status != FX_SUCCESS) { Error_Handler(); }

  /* --- Read back validation --- */
  status =  fx_file_open(&sd_disk, &fx_file, "STM32.TXT", FX_OPEN_FOR_READ);
  if (status != FX_SUCCESS) { Error_Handler(); }

  status =  fx_file_seek(&fx_file, 0);
  if (status != FX_SUCCESS) { Error_Handler(); }



  HAL_ICACHE_Invalidate();

  /* Read the data back */
  status =  fx_file_read(&fx_file, read_buffer, sizeof(data), &bytes_read);
  if ((status != FX_SUCCESS) || (bytes_read != sizeof(data)))
  {
    printf("Error reading file or mismatch in bytes read.\n");
    Error_Handler();
  }

  /* Close the test file. */
  status =  fx_file_close(&fx_file);
  if (status != FX_SUCCESS) { Error_Handler(); }

  /* Close the media. */
  status =  fx_media_close(&sd_disk);
  if (status != FX_SUCCESS) { Error_Handler(); }

  printf("Data successfully verified and written to SD card.\n");

  /* Infinite loop */
  while (1)
  {
    /* Idling */
  }
}

/* USER CODE END 1 */
