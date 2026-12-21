#include <Arduino.h>
#include <stdint.h>
#include <stdbool.h>

#define RX_ADC_PIN        PA1     // HPF cikisinin baglandigi analog pin
#define ADC_THRESHOLD     2048    // 12-bit ADC (0..4095) degerine gore ayarlayin
#define RX_BUF_SIZE       128     // Alinan metin tampon boyutu

static volatile char rx_line[RX_BUF_SIZE];   // Cozulen satir tamponu
static volatile uint16_t rx_line_pos = 0;    // Tampon yazma indeksi
static volatile bool rx_line_ready = false;  // Tam satir hazir mi bayragi

HardwareTimer *rxTimer = new HardwareTimer(TIM2);

static void process_half_bit(uint8_t hb) {
    static bool have_first_half = false;
    static uint8_t first_half = 0;

    static uint8_t current_byte = 0;
    static uint8_t bit_count = 0;
    static bool frame_started = false;

    if (!have_first_half) {
        first_half = hb;
        have_first_half = true;
        return;
    }

    have_first_half = false;
    uint8_t decoded_bit = 0xFF;

    if (first_half == 1 && hb == 0) {
        decoded_bit = 0; // 1 -> 0: mantiksal '0'
    } else if (first_half == 0 && hb == 1) {
        decoded_bit = 1; // 0 -> 1: mantiksal '1'
    } else {
        frame_started = false;
        bit_count = 0;
        current_byte = 0;
        return;
    }

    current_byte = (uint8_t)((current_byte << 1) | decoded_bit);
    bit_count++;

    if (bit_count == 8) {
        uint8_t byte = current_byte;
        bit_count = 0;
        current_byte = 0;

        if (!frame_started) {
            if (byte == 0x02) { // STX
                frame_started = true;
                rx_line_pos = 0;
            }
        } else {
            if (byte == '\n') {
                rx_line[rx_line_pos] = '\0';
                rx_line_ready = true;
                frame_started = false;
            } else if (rx_line_pos < RX_BUF_SIZE - 1) {
                rx_line[rx_line_pos++] = (char)byte;
            } else {
                frame_started = false;
                rx_line_pos = 0;
            }
        }
    }
}

void rx_timer_callback() {
    uint16_t adc_value = analogRead(RX_ADC_PIN);
    uint8_t sample = (adc_value >= ADC_THRESHOLD) ? 1 : 0;

    static uint8_t prev_sample = 0;
    static uint8_t tick_in_half_bit = 0;

    if (sample != prev_sample) {
        prev_sample = sample;
        tick_in_half_bit = 1;
        return;
    }

    tick_in_half_bit++;
    if (tick_in_half_bit >= 2) {
        tick_in_half_bit = 0;
        process_half_bit(sample);
    }
}

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);
    pinMode(RX_ADC_PIN, INPUT_ANALOG);

    rxTimer->setOverflow(40000, HERTZ_FORMAT);
    rxTimer->attachInterrupt(rx_timer_callback);
    rxTimer->resume();

    Serial.println("Li-Fi RX hazir. Sinyal bekleniyor...");
}

void loop() {
    if (rx_line_ready) {
        rx_line_ready = false;
        Serial.print("Alinan: ");
        Serial.println((const char *)rx_line);
    }
}
