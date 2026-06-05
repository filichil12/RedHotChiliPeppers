#pragma once
#include "Arduino.h"

enum Song {
  FUR_ELISE,
  NOCTURNE_OP9
};

class BuzzerPlayer {
public:
  BuzzerPlayer(int pinRight, int pinLeft);
  void play(Song song);
  void stop();
  bool isPlaying();

private:
  int _pinRight;
  int _pinLeft;
  volatile bool _playing;
  volatile uint32_t _startTime;
  TaskHandle_t _rhTask;
  TaskHandle_t _lhTask;

  struct Note {
    uint32_t time_ms;
    uint16_t freq;
    uint16_t dur_ms;
  };

  struct HandParams {
    const Note*        notes;
    int                len;
    int                pin;
    volatile bool*     playing;
    volatile uint32_t* startTime;
  };

  HandParams _rhParams;
  HandParams _lhParams;

  static void playHandTask(void* pvParams);

  // Für Elise
  static const Note _furElise_RH[];
  static const int  _furElise_RH_len;
  static const Note _furElise_LH[];
  static const int  _furElise_LH_len;

  // Air on the G String
  static const Note _nocturne_RH[];
  static const int  _nocturne_RH_len;
  static const Note _nocturne_LH[];
  static const int  _nocturne_LH_len;


  static const int NOTE_GAP_MS = 8;
  static const int LEDC_RES    = 8;
  static const int LEDC_FREQ   = 2000;
  static const int DUTY_50     = 128;
};
