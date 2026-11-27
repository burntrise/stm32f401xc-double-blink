#include <stdint.h>
#include <stm32f401xc.h>

static void led_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    (void)RCC->AHB1ENR;

    // pc13 is active-low, set it high before enabling output mode
    GPIOC->ODR |= (0b1u << 13);
    GPIOC->MODER &= ~(0b11u << 26);
    GPIOC->MODER |=  (0b01u << 26);
}

static void tim2_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    (void)RCC->APB1ENR;

    TIM2->CR1 = 0u;
    TIM2->PSC = 15999u; // one step per 1 ms at 16 MHz
    TIM2->ARR = 99u; // 100 steps per timer event

    // load the prescaler and clear the update flag before starting the counter
    TIM2->EGR = TIM_EGR_UG;
    while ((TIM2->SR & TIM_SR_UIF) == 0u)
    {
    }
    TIM2->SR = 0u;
    TIM2->CR1 |= TIM_CR1_CEN;
}

int main(void)
{
    led_init();
    uint32_t time_ms = 0u;

    // turn on the led for the first flash
    GPIOC->ODR &= ~(0b1u << 13);
    tim2_init();

    for (;;)
    {
        if ((TIM2->SR & TIM_SR_UIF) != 0u)
        {
            TIM2->SR = 0u; // clear UIF and handle one 100 ms step

            time_ms += 100u;
            if (time_ms == 1000u)
            {
                time_ms = 0u; // start the next cycle
            }

            // the led is on from 0 to 100 ms and from 200 to 300 ms
            if ((time_ms < 100u) || (time_ms >= 200u && time_ms < 300u))
            {
                GPIOC->ODR &= ~(0b1u << 13);
            }
            else
            {
                GPIOC->ODR |= (0b1u << 13);
            }
        }
    }
}
