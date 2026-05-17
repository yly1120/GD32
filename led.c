#include "led.h"
#include "gd32f4xx_it.h"

/**
 * @brief  获取 LED 的非点亮有效电平
 * @param  hled: LED 句柄指针
 * @retval led_level_t
 *         - LED_LEVEL_HIGH
 *         - LED_LEVEL_LOW
 * @note
 *         本函数返回与 active_level 相反的电平，用于 LED_Off() 控制。
 */
static led_level_t LED_GetInactiveLevel(const led_handle_t *hled)
{
    if (hled == 0)
    {
        return LED_LEVEL_LOW;
    }

    return (hled->active_level == LED_LEVEL_HIGH) ? LED_LEVEL_LOW : LED_LEVEL_HIGH;
}

/**
 * @brief  初始化 LED 软件句柄
 * @param  hled: LED 句柄指针
 * @param  port: GPIO 端口基地址，例如 GPIOD
 * @param  pin: GPIO 引脚掩码，例如 GPIO_PIN_1
 * @param  active_level: LED 点亮有效电平
 *         - LED_LEVEL_HIGH: 高电平点亮
 *         - LED_LEVEL_LOW : 低电平点亮
 * @retval None
 * @note
 *         1. 本函数只初始化 LED 控制参数，不负责 GPIO 外设初始化。
 *         2. 调用前应确保对应 GPIO 已配置为推挽输出模式。
 *         3. 本函数会记录当前毫秒时基，用于 LED_Toggle() 的非阻塞翻转。
 *         4. 调用前应确保 BSP_GetTickMs() 已可正常返回系统毫秒计数。
 */
void LED_InitHandle(led_handle_t *hled,
                    uint32_t port,
                    uint32_t pin,
                    led_level_t active_level)
{
    if ((hled == 0) || (pin == 0U))
    {
        return;
    }

    hled->port = port;
    hled->pin = pin;
    hled->active_level = active_level;
    hled->last_toggle_tick = BSP_GetTickMs();
}

/**
 * @brief  点亮指定 LED
 * @param  hled: LED 句柄指针
 * @retval None
 * @note
 *         1. 本函数根据 active_level 自动输出点亮电平。
 *         2. 若 LED 为高电平点亮，则输出高电平。
 *         3. 若 LED 为低电平点亮，则输出低电平。
 *         4. 调用前应确保 GPIO 已完成初始化。
 */
void LED_On(led_handle_t *hled)
{
    if (hled == 0)
    {
        return;
    }

    if (hled->active_level == LED_LEVEL_HIGH)
    {
        gpio_bit_set(hled->port, hled->pin);
    }
    else
    {
        gpio_bit_reset(hled->port, hled->pin);
    }
}

/**
 * @brief  熄灭指定 LED
 * @param  hled: LED 句柄指针
 * @retval None
 * @note
 *         1. 本函数根据 active_level 自动输出非点亮电平。
 *         2. 若 LED 为高电平点亮，则熄灭时输出低电平。
 *         3. 若 LED 为低电平点亮，则熄灭时输出高电平。
 *         4. 调用前应确保 GPIO 已完成初始化。
 */
void LED_Off(led_handle_t *hled)
{
    if (hled == 0)
    {
        return;
    }

    if (LED_GetInactiveLevel(hled) == LED_LEVEL_HIGH)
    {
        gpio_bit_set(hled->port, hled->pin);
    }
    else
    {
        gpio_bit_reset(hled->port, hled->pin);
    }
}

/**
 * @brief  按指定周期非阻塞翻转 LED
 * @param  hled: LED 句柄指针
 * @param  interval_ms: 翻转周期，单位 ms
 * @retval None
 * @note
 *         1. 本函数基于 BSP_GetTickMs() 实现软件定时，不会阻塞 CPU。
 *         2. 适合在主循环或周期任务中重复调用。
 *         3. 当当前时间与上次翻转时间之差大于等于 interval_ms 时，执行一次翻转。
 *         4. interval_ms 不能为 0，否则函数直接返回。
 *         5. 若在中断和主循环中同时操作同一个 LED 句柄，需要自行做好并发保护。
 */
void LED_Toggle(led_handle_t *hled, uint32_t interval_ms)
{
    uint32_t now_tick;

    if ((hled == 0) || (interval_ms == 0U))
    {
        return;
    }

    now_tick = BSP_GetTickMs();

    if ((uint32_t)(now_tick - hled->last_toggle_tick) >= interval_ms)
    {
        gpio_bit_toggle(hled->port, hled->pin);
        hled->last_toggle_tick = now_tick;
    }
}
