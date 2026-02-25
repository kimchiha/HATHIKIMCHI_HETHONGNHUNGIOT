
/**********************************************************************************/
/* INCLUDE FILES                                  */
/**********************************************************************************/
#include <stdio.h>               // [cite: 26]
#include <stdint.h>              // [cite: 27]
#include <stm32f401re.h>         // [cite: 28]
#include <stm32f401re_rcc.h>     // Thư viện quản lý Clock [cite: 29]
#include <stm32f401re_gpio.h>    // Thư viện quản lý GPIO [cite: 30]

/**********************************************************************************/
/* PRIVATE TYPES and DEFINITIONS                         */
/**********************************************************************************/
#define BUTTON_PRESS              0  // Trạng thái nút được nhấn [cite: 51, 52]
#define BUTTON_RELEASE            1  // Trạng thái nút được nhả [cite: 53, 54]

// Định nghĩa cho LED GREEN
#define LED_GPIO_PORT             GPIOA                // [cite: 56, 64]
#define LED_GPIO_PIN              GPIO_Pin_0           // [cite: 57, 65]
#define LED_GPIO_CLOCK_EN         RCC_AHB1Periph_GPIOA // [cite: 58, 66]

// Định nghĩa cho Buzzer (Còi)
#define BUZZER_GPIO_PORT          GPIOC                // [cite: 60, 67]
#define BUZZER_GPIO_PIN           GPIO_Pin_9           // [cite: 68]
#define BUZZER_GPIO_CLOCK_EN      RCC_AHB1Periph_GPIOC // [cite: 69]

// Định nghĩa cho Nút nhấn B2
#define BUTTON_GPIO_PORT          GPIOB                // [cite: 62, 70]
#define BUTTON_GPIO_PIN           GPIO_Pin_3           // [cite: 71]
#define BUTTON_GPIO_CLOCK_EN      RCC_AHB1Periph_GPIOB // [cite: 63, 72]

/**********************************************************************************/
/* PRIVATE FUNCTIONS PROTOTYPES                       */
/**********************************************************************************/
static void mainInit(void);      // [cite: 209]
static void led_Init(void);      // [cite: 209]
static void buzzer_Init(void);   // [cite: 210]
static void buttonB2_Init(void); // [cite: 210]

/**********************************************************************************/
/* MAIN FUNCTION                                  */
/**********************************************************************************/
int main(void)
{
    // Bước 1: Khởi tạo tất cả các ngoại vi
    mainInit(); // [cite: 186]

    while(1) // Vòng lặp vô tận [cite: 187]
    {
        // Kiểm tra xem nút B2 có được nhấn hay không [cite: 189, 190]
        if(GPIO_ReadInputDataBit(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == BUTTON_PRESS)
        {
            // Nếu nhấn: Bật LED và Bật Còi [cite: 191]
            GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN);    // [cite: 192, 193]
            GPIO_SetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN); // [cite: 194, 195]
        }
        else
        {
            // Nếu nhả: Tắt LED và Tắt Còi [cite: 196, 197]
            GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PIN);    // [cite: 198, 199]
            GPIO_ResetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN); // [cite: 203]
        }
    }
}

/**********************************************************************************/
/* PRIVATE FUNCTIONS                                */
/**********************************************************************************/

/**
 * @brief Khởi tạo hệ thống
 */
static void mainInit(void)
{
    led_Init();
    buzzer_Init();
    buttonB2_Init();
}

/**
 * @brief Cấu hình chân PA0 cho LED GREEN ở chế độ Output [cite: 76, 77]
 */
static void led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure; // [cite: 98]

    // Cấp xung Clock cho Port A [cite: 99, 100]
    RCC_AHB1PeriphClockCmd(LED_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;       // [cite: 102]
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;     // Chế độ Output [cite: 103]
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // Tốc độ 50MHz [cite: 104]
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;    // Đẩy kéo Push-Pull [cite: 105]
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;      // Trạng thái kéo lên [cite: 106]

    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);    // Khởi tạo [cite: 107]
}

/**
 * @brief Cấu hình chân PC9 cho Buzzer ở chế độ Output [cite: 111, 112]
 */
static void buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure; // [cite: 132]

    // Cấp xung Clock cho Port C [cite: 133]
    RCC_AHB1PeriphClockCmd(BUZZER_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin = BUZZER_GPIO_PIN;    // [cite: 134]
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;     // [cite: 135]
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // [cite: 136]
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;    // [cite: 137]
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;      // [cite: 138]

    GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure); // [cite: 139]
}

/**
 * @brief Cấu hình chân PB3 cho nút nhấn B2 ở chế độ Input [cite: 144, 145]
 */
static void buttonB2_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure; // [cite: 164]

    // Cấp xung Clock cho Port B [cite: 165, 166]
    RCC_AHB1PeriphClockCmd(BUTTON_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin = BUTTON_GPIO_PIN;    // [cite: 169]
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;      // Chế độ Input [cite: 171]
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;      // Trạng thái kéo lên nguồn [cite: 172, 173]

    GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure); // [cite: 175]
}
