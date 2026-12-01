#include "Buzzer.h"
#include <Arduino.h>
#include "esp_arduino_version.h"

#if ESP_ARDUINO_VERSION_MAJOR >= 3
  #include "driver/dac_cosine.h"
  #include "driver/dac_oneshot.h"
  static dac_cosine_handle_t s_cos = NULL;
  static dac_oneshot_handle_t s_dc = NULL;
#else
  #include "driver/dac.h"
#endif

Buzzer::Buzzer(int pin, int channel)
: _pin(pin), _channel(channel) {
  if (pin == 25) _dacChannel = 0;
  else if (pin == 26) _dacChannel = 1;
}

void Buzzer::begin() {
  if (_dacChannel >= 0) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    dac_oneshot_config_t dc = { .chan_id = (dac_channel_t)_dacChannel };
    dac_oneshot_new_channel(&dc, &s_dc);
    dac_oneshot_output_voltage(s_dc, 128);      // Ruhepegel in der Mitte -> weniger Knacken
#else
    dac_channel_t ch = (_dacChannel == 0) ? DAC_CHANNEL_1 : DAC_CHANNEL_2;
    dac_output_enable(ch);
    dac_output_voltage(ch, 128);                // Ruhepegel in der Mitte -> weniger Knacken
#endif
    return;
  }
  // Testaufbau: Piezo-Buzzer per PWM
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(_pin, 2000, 8);
  ledcWrite(_pin, 0);
#else
  ledcSetup(_channel, 2000, 8);   // 2 kHz, 8-Bit
  ledcAttachPin(_pin, _channel);
  ledcWrite(_channel, 0);
#endif
}

void Buzzer::setVolume(int vol) {
  if (vol < 0) vol = 0;
  if (vol > 255) vol = 255;
  _volume = vol;
}

// Ton mit Frequenz freq für ms Millisekunden (blockierend, wie vorher)
void Buzzer::beep(uint16_t freq, int ms) {
  if (_volume <= 0) return;

  if (_dacChannel >= 0) {
    // Lautstärke 1..255 -> Amplitude 1/8, 1/4, 1/2, 1/1 (mehr Stufen hat der Generator nicht)
    int stufe = (_volume >= 192) ? 0 : (_volume >= 128) ? 1 : (_volume >= 64) ? 2 : 3;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    if (s_dc) { dac_oneshot_del_channel(s_dc); s_dc = NULL; }   // Pin für den Generator freigeben
    dac_cosine_config_t cfg = {};
    cfg.chan_id = (dac_channel_t)_dacChannel;
    cfg.freq_hz = freq;
    cfg.clk_src = DAC_COSINE_CLK_SRC_DEFAULT;
    cfg.atten = (dac_cosine_atten_t)stufe;     // 0 dB, -6, -12, -18
    cfg.phase = DAC_COSINE_PHASE_0;
    cfg.offset = 0;
    cfg.flags.force_set_freq = true;
    if (dac_cosine_new_channel(&cfg, &s_cos) == ESP_OK) {
      dac_cosine_start(s_cos);
      delay(ms);
      dac_cosine_stop(s_cos);
      dac_cosine_del_channel(s_cos); s_cos = NULL;
    }
    dac_oneshot_config_t dc = { .chan_id = (dac_channel_t)_dacChannel };
    dac_oneshot_new_channel(&dc, &s_dc);
    dac_oneshot_output_voltage(s_dc, 128);
#else
    dac_channel_t ch = (_dacChannel == 0) ? DAC_CHANNEL_1 : DAC_CHANNEL_2;
    dac_cw_config_t cw;
    cw.en_ch  = ch;
    cw.scale  = (dac_cw_scale_t)stufe;         // DAC_CW_SCALE_1 .. DAC_CW_SCALE_8
    cw.phase  = DAC_CW_PHASE_0;
    cw.freq   = freq;                          // 130 Hz .. 55 kHz, Raster ca. 122 Hz
    cw.offset = 0;
    dac_cw_generator_config(&cw);
    dac_cw_generator_enable();
    delay(ms);
    dac_cw_generator_disable();
    dac_output_voltage(ch, 128);               // zurück auf Ruhepegel
#endif
    return;
  }

  // Testaufbau (PWM): Ein Piezo ist bei 50 % Tastverhältnis am lautesten,
  // deshalb Lautstärke 0–255 auf 0–128 abbilden (8 Bit)
  int duty = map(_volume, 0, 255, 0, 128);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWriteTone(_pin, freq);
  ledcWrite(_pin, duty);
  delay(ms);
  ledcWrite(_pin, 0);
#else
  ledcWriteTone(_channel, freq);
  ledcWrite(_channel, duty);
  delay(ms);
  ledcWrite(_channel, 0);
#endif
}

void Buzzer::playEat() {
  beep(2000, 60);     // vorher 40 ms – so kurz klingt es am Lautsprecher nur wie ein Klick
}

void Buzzer::playStart() {
  beep(523, 90); delay(30);
  beep(784, 90); delay(30);
  beep(1047, 160);
}

void Buzzer::playDie() {
  beep(400, 150);     // tiefer als beim Fressen, damit das Spielende hörbar anders ist
}
