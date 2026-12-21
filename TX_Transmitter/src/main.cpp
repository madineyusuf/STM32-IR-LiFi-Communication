#include <Arduino.h> 
#include <stdint.h>
#include <stdbool.h>
#define TX_LED_PIN        PA8     // IR LED surucu transistorunun (2N2222 / 2N7000) baglandigi pin 
#define TX_MAX_BYTES      140     // Maksimum paket boyutu (preamble + STX + metin + '\n')
#define TX_MAX_HALF_BITS  (TX_MAX_BYTES * 16)
// IEEE 802.3 Manchester: 
// '0' -> 1, 0 (High -> Low gecisi) 
//  '1' -> 0, 1 (Low -> High gecisi)
static volatile uint8_t tx_half_bits[TX_MAX_HALF_BITS]; 
static volatile uint16_t tx_total_hb = 0; 
static volatile uint16_t tx_index = 0; 
static volatile bool tx_busy = false;
HardwareTimer *txTimer = new HardwareTimer(TIM2);
// Tek bir byte'i MSB oncelikli olarak Manchester yarim bitlerine donusturup tampona ekler
static void encode_byte_manchester(uint8_t b, uint16_t &pos) {
   for (int i = 7; i >= 0; i--) {
    uint8_t bit = (b >> i) & 0x01;
    if (bit == 0) {
     tx_half_bits[pos++] = 1; // 1 -> 0
     tx_half_bits[pos++] = 0;
 } else {
   tx_half_bits[pos++] = 0; // 0 -> 1
    tx_half_bits[pos++] = 1;
 }
 }}
// 20 kHz Timer kesme fonksiyonu (her kesmede bir yarim bit gonderir -> 10 kbit/s veri hizi)
void tx_timer_callback() {   
   if (!tx_busy) {       
     digitalWrite(TX_LED_PIN, LOW); // Bosta iken IR LED kapali      
       return;    
      }    if (tx_index < tx_total_hb) {   
             digitalWrite(TX_LED_PIN, tx_half_bits[tx_index] ? HIGH : LOW);     
                tx_index++;   
               } else {      
                  digitalWrite(TX_LED_PIN, LOW);     
                     tx_busy = false;   
                     } 
  }

  // Protokol cercevesini hazirlar ve gonderimi baslatir: [0xAA, 0x55, 0x02, METIN..., '\n'] 
  static bool send_lifi_message(const String &msg) {    
    if (tx_busy) {        
      return false;    
    }    
    uint16_t pos = 0;    

    // 1. Preamble (senkronizasyon)    
    encode_byte_manchester(0xAA, pos);    
    encode_byte_manchester(0x55, pos);    
    // 2. Baslangic byte'i (STX)    
    encode_byte_manchester(0x02, pos);    
    // 3. Mesaj govdesi (ASCII)    
    for (unsigned int i = 0; i < msg.length(); i++) { 
      if (pos + 32 >= TX_MAX_HALF_BITS) {            
        break; // Tampon sinirini asmamak icin dur        
         }        
         encode_byte_manchester((uint8_t)msg[i], pos);   
         }
 // 4. Bitis karakteri ('\n')    
encode_byte_manchester('\n', pos);   
tx_total_hb = pos;    
tx_index = 0;    
tx_busy = true;    
return true; 
} 
void setup() {
      Serial.begin(115200);    
      pinMode(TX_LED_PIN, OUTPUT);

 digitalWrite(TX_LED_PIN, LOW);    
 // 20 kHz yarim bit hizi (10 kbit/s veri hizi)    
 txTimer->setOverflow(20000, HERTZ_FORMAT);    
 txTimer->attachInterrupt(tx_timer_callback);    
 txTimer->resume();    
 Serial.println("Li-Fi TX hazir. En az 10 karakterlik bir mesaj yazip Enter'a basin:"); 
}

void loop() {    
  if (!tx_busy && Serial.available() > 0) {        
    String input = Serial.readStringUntil('\n');       
    input.trim(); // Bastaki/sondaki \r veya bosluklari temizle        
    if (input.length() > 0) {            
      if (send_lifi_message(input)) {               
         Serial.print("Gonderiliyor: ");                
         Serial.println(input);            
        } else {                
          Serial.println("Verici mesgul, tekrar deneyin.");            
        }        }    } }




















