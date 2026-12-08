#define EXCLUDE_UNIVERSAL_PROTOCOLS
#define DECODE_DENON        // Includes Sharp - requires around 250 bytes of program memory on ATmega328
#define DECODE_JVC          // ~ 200 bytes
#define DECODE_KASEIKYO     // Includes Panasonic ~ 300 bytes
#define DECODE_LG           // ~ 400 bytes
#define DECODE_NEC          // Includes Apple and Onkyo ~ 250 bytes
#define DECODE_SAMSUNG      // ~ 300 bytes
#define DECODE_SONY         // ~ 175 bytes
#define DECODE_RC5          // RC5 + MARANTZ: ~ 425 bytes
#define DECODE_RC6          // ~ 375 bytes
#define DECODE_DISTANCE_WIDTH
#define USE_THRESHOLD_DECODER
#include <IRremote.hpp>

#define MAXPAUSE 200

void setup()
{
  Serial.begin(115200);
  IrReceiver.begin(2, USE_DEFAULT_FEEDBACK_LED_PIN, ENABLE_LED_FEEDBACK); // Pin 2 is IR signal input
  IrReceiver.printActiveIRProtocols(&Serial);
  Serial.print("\n");
}

char const * hex = "0123456789ABCDEF";
char longhexbuf[9] = {};
void longhex(long x)
{
  for (char * c = longhexbuf + 7; c >= longhexbuf;) {
    *c-- = hex[x & 0xf];
    x >>= 4;
  }
}
void printProtocol() {
  Serial.print(F("Protocol="));
  Serial.print(IrReceiver.getProtocolString());
  Serial.print(F(" ("));
  Serial.print(IrReceiver.decodedIRData.protocol);
}

void loop()
{
  //  static long now = millis();
  static long rep = 0;
  if (IrReceiver.decode()) {

    struct IRData * d = &IrReceiver.decodedIRData;
    auto flags = d->flags;
    if (flags & ( IRDATA_FLAGS_IS_AUTO_REPEAT
                  | IRDATA_FLAGS_PARITY_FAILED
                  | IRDATA_FLAGS_WAS_OVERFLOW)
        | d->rawlen < 4)
      goto _resume;


    //    long dt = millis() - now;
    //    now = now + dt;
    //    if (dt > MAXPAUSE)
    //      rep = 0;

    switch (d->protocol) {
      case UNKNOWN:
        if (d->rawlen == 4) {
          Serial.print(F("REPEAT"));
        } else {
          if (0) {
            Serial.print(F(") bits="));
            Serial.print(d->numberOfBits);
            Serial.print(F(" rawlen="));
            Serial.print(d->rawlen);
            Serial.print(F(" Hash=0x"));
            Serial.print(d->decodedRawData, HEX);
            Serial.print("\n");
            IrReceiver.printIRResultRawFormatted(&Serial);
            Serial.print("\n");
          } else {
            goto _resume;
          }
        }
        break;
      case PULSE_DISTANCE:
      case PULSE_WIDTH: {
          if (!(flags & IRDATA_FLAGS_IS_REPEAT)) {
            rep = 0;
          }
          printProtocol();
          Serial.print(F(") bits="));
          Serial.print(d->numberOfBits);
          Serial.print(F(" data=0x"));
          auto nibbles = (d->numberOfBits + 3) >> 2;
          auto *x = d->decodedRawDataArray + (nibbles / 8);
          while (nibbles > 0) {
            longhex(*(x--));
            auto n = nibbles & 7;
            if (!n) n = 8;
            Serial.print(longhexbuf + 8 - n);
            nibbles -= n;
          }
          Serial.print(F(" hMark="));
          Serial.print(d->DistanceWidthTimingInfo.HeaderMarkMicros);
          Serial.print(F(" hSpace="));
          Serial.print(d->DistanceWidthTimingInfo.HeaderSpaceMicros);
          Serial.print(F(" 1Mark="));
          Serial.print(d->DistanceWidthTimingInfo.OneMarkMicros);
          Serial.print(F(" 1Space="));
          Serial.print(d->DistanceWidthTimingInfo.OneSpaceMicros);
          Serial.print(F(" 0Mark="));
          Serial.print(d->DistanceWidthTimingInfo.ZeroMarkMicros);
          Serial.print(F(" 0Space="));
          Serial.print(d->DistanceWidthTimingInfo.ZeroSpaceMicros);
          //IrReceiver.printIRResultRawFormatted(&Serial);
        }; break;
      default:
        if (!(flags & IRDATA_FLAGS_IS_REPEAT)) {
          rep = 0;
        }
        printProtocol();
        Serial.print(F(") Address=0x"));
        Serial.print(d->address, HEX);
        Serial.print(F(" Command=0x"));
        Serial.print(d->command, HEX);
    }

    Serial.print(F(" rep="));
    Serial.print(rep++);
    Serial.print("\n");

_resume:
    IrReceiver.resume(); // Enable receiving of the next IR frame
  }
}
