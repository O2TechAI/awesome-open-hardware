/* Desk tree firmware. ATtiny402, 5 V, 10 MHz from the internal oscillator.
 * PA6 LED data, PA1 button to ground.
 * New board (blank EEPROM): red, green, blue, white, one second each, until the button is pressed.
 * Each press shows the next light color and keeps it: 1 warm, 2 red and green, 3 ice, 4 party, then 1 again. */
#define F_CPU 10000000UL
#include <avr/io.h>
#include <avr/eeprom.h>
#include <avr/wdt.h>
#include <util/delay.h>
#define N 14
#define DATA PIN6_bm
#define BUTTON PIN1_bm
typedef struct { uint8_t g, r, b; } rgb;                 /* the order the LEDs expect */
#define C(r, g, b) { g, r, b }
static const rgb warm[] = { C(100, 60, 18) }, candy[] = { C(110, 8, 4), C(6, 90, 14) }, ice[] = { C(30, 70, 110), C(70, 70, 70) },
  party[] = { C(110, 8, 4), C(95, 60, 4), C(6, 90, 14), C(6, 40, 110), C(70, 14, 110) }, test[] = { C(60, 0, 0), C(0, 60, 0), C(0, 0, 60), C(40, 40, 40) };
static const struct { const rgb *c; uint8_t n; } modes[] = { { warm, 1 }, { candy, 2 }, { ice, 2 }, { party, 5 } };
#define MODES 4
static rgb led[N + 1];                                   /* one spare: the sender reads one byte ahead */

/* Every bit takes 13 cycles, 1.3 us. 0: 300 ns high, 1000 ns low. 1: 700 ns high, 600 ns low. */
static void show(void) {
  uint8_t *p = (uint8_t *)led, n = N * 3, b, hi = VPORTA.OUT | DATA, lo = VPORTA.OUT & ~DATA;
  __asm__ volatile(
    "ld %[b], Z+\n"
    "1:\n"
    ".irp k,7,6,5,4,3,2,1,0\n"
    "out %[port], %[hi]\n nop\n sbrs %[b], \\k\n out %[port], %[lo]\n"
    ".if \\k\n nop\n .else\n dec %[n]\n .endif\n"
    "nop\n nop\n out %[port], %[lo]\n"
    ".if \\k\n nop\n nop\n nop\n nop\n nop\n .else\n ld %[b], Z+\n breq 3f\n rjmp 1b\n .endif\n"
    ".endr\n"
    "3:\n"
    : [b] "=&r"(b), [n] "+r"(n), "+z"(p) : [port] "I"(_SFR_IO_ADDR(VPORTA.OUT)), [hi] "r"(hi), [lo] "r"(lo) : "memory");
}
static uint8_t pressed(void) {                           /* once per press, after two equal readings 20 ms apart */
  static uint8_t h = 0xFF;
  h = (h << 1) | ((VPORTA.IN & BUTTON) ? 1 : 0);
  return (h & 7) == 4;
}
int main(void) {
  _PROTECTED_WRITE(CLKCTRL.MCLKCTRLB, CLKCTRL_PDIV_2X_gc | CLKCTRL_PEN_bm);
  PORTA.DIRSET = DATA;
  PORTA.PIN1CTRL = PORT_PULLUPEN_bm;
  PORTA.PIN2CTRL = PORTA.PIN3CTRL = PORTA.PIN7CTRL = PORT_ISC_INPUT_DISABLE_gc | PORT_PULLUPEN_bm;
  wdt_enable(WDT_PERIOD_1KCLK_gc);
  _delay_ms(50);
  uint8_t mode = eeprom_read_byte((uint8_t *)0), tick = 0, step = 0, phase[N];
  for (uint8_t i = 0; i < N; i++) phase[i] = i * 73;
  for (;;) {
    wdt_reset();
    if (pressed()) { mode = mode < MODES - 1 ? mode + 1 : 0; eeprom_update_byte((uint8_t *)0, mode); }
    for (uint8_t i = 0; i < N; i++) {
      if (mode >= MODES) { led[i] = test[step]; continue; }
      const rgb *c = &modes[mode].c[i % modes[mode].n];
      phase[i] += 1 + (i * 5 & 3);                       /* four speeds, so the lights never fall into step */
      uint8_t t = phase[i] < 128 ? phase[i] * 2 : (255 - phase[i]) * 2, k = 45 + (uint8_t)((uint16_t)t * t >> 8) * 210UL / 256;
      led[i].r = (uint16_t)c->r * k >> 8; led[i].g = (uint16_t)c->g * k >> 8; led[i].b = (uint16_t)c->b * k >> 8;
    }
    if (++tick == 50) { tick = 0; step = (step + 1) & 3; }
    show();
    _delay_ms(20);
  }
}
