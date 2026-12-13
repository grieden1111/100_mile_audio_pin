# 100 Mile Audio Pin

This is a wearable, pre-recorded audio playback device that someone can wear for a run! The purpose for this is for my best friend, who is running 100 miles. They will be alone for most of it, so having a voice they can lean on when they need it is the goal!

## Status

| Stage | What |
|---|---|
| **Working** | Button-controlled playback of WAV clips from on-board flash, with multiple albums. Circuit is soldered. |
| **In progress** | Enclosure and waterproofing. The MVP puts the electronics inside a Nuun electrolyte bottle. |
| **Planned** | Amp shutdown and deep sleep to save battery, plus an easier way for other people to load their own audio. See the [roadmap](#roadmap). |

## How it works

A **XIAO ESP32-S3** stores the audio files in its own flash (LittleFS) and plays them through a **MAX98357A** I2S amplifier into an 8 Ω speaker. A single button controls everything. Power comes from a 3.7 V, 350 mAh LiPo battery.

| Button action | Result |
|---|---|
| Short press (over 100 ms, under 1 s) | Play the next track. After the last track, it wraps back to `track01`. |
| Hold for 1 s or more | Switch to the next album. After the last album, it wraps back to `album01`. |
| Press while audio is playing | Ignored, so a clip is never interrupted. |

## Hardware

| Part | Notes |
|---|---|
| Seeed Studio XIAO ESP32-S3 | Microcontroller and storage for the audio files (8 MB flash) |
| MAX98357A I2S amp | SD and GAIN pins left unconnected. Works powered from the 3V3 pin. |
| 4/8 Ω speaker | Both wires go to the amp's output terminal, and neither may touch GND |
| Momentary button | One leg to the button pin, the other to GND |
| 3.7 V LiPo battery | 350 mAh |

### Wiring

| Signal | XIAO pin label | GPIO | Connects to |
|---|---|---|---|
| I2S bit clock | D8 | 7 | Amp `BCLK` |
| I2S word select | D3 | 4 | Amp `LRC` |
| I2S data | D1 | 2 | Amp `DIN` |
| Button | D4 | 5 | Button, other leg to GND (`INPUT_PULLUP`, so a press reads LOW) |
| Power | 3V3 | n/a | Amp `VIN` |
| Ground | GND | n/a | Amp `GND` and button |

The I2S pin choices come from TechTalkies' [Xiaozhi-for-XiaoESP32S3](https://github.com/TechTalkies/Xiaozhi-for-XiaoESP32S3), a project that uses the same board and amp.

## Getting started

### 1. Software setup

1. Install the Arduino IDE 2. On Debian with Flatpak: `flatpak run cc.arduino.IDE2`
2. In the Boards Manager, install **esp32 by Espressif Systems** ([arduino-esp32](https://github.com/espressif/arduino-esp32), tested with core 3.3.12). It already includes the LittleFS library. Select the **XIAO_ESP32S3** board.
3. In the Library Manager, install **ESP8266Audio** ([earlephilhower](https://github.com/earlephilhower/ESP8266Audio)).
4. My Arduino IDE 2 didn't come with a built-in LittleFS upload (I have seen youtube videos fixing this), but I installed the [arduino-littlefs-upload](https://github.com/earlephilhower/arduino-littlefs-upload) plugin:
   - Download the `.vsix` file from the releases page.
   - Move it to `~/.arduinoIDE/plugins/` (create the folder if needed).
   - Restart the Arduino IDE.

### 2. Prepare your audio (Audacity)

Record on a phone, send the file to a computer, and import it into Audacity. Trim and adjust as needed, then **File → Export Audio** with these settings:

- Format: **WAV (Microsoft)**
- Channels: **Mono**
- Sample rate: **16000 Hz**
- Encoding: **Signed 16-bit PCM**

Tip: if the library reports an "invalid RIFF header", the file is not a true WAV (Audacity can export other formats with a `.wav` name, such as NIST SPHERE). On Linux, `file audio.wav` should say `RIFF ... Microsoft PCM, 16 bit, mono 16000 Hz`.

Background reading: Audacity's [Digital Audio Fundamentals](https://manual.audacityteam.org/man/digital_audio.html).

### 3. Name and organize the files

Put your clips in a `data/` folder next to the sketch, using two-digit numbers that start at 01:

```
data/
  album01/
    track01.wav
    track02.wav
  album02/
    track01.wav
```

Keep the numbers consecutive. The player wraps back to the start at the first missing number.

**Space budget:** 16 kHz, 16-bit mono audio is about 32 KB per second, so a 10-second clip is about 320 KB. The default 8 MB partition scheme leaves roughly 1.5 MB for LittleFS, which is about four 10-second clips. The [partition resources](#resources) explain how to enlarge it.

### 4. Upload the audio, then the sketch

1. Close the Serial Monitor (it blocks the upload).
2. Press `Ctrl+Shift+P` in the IDE and run **Upload LittleFS to Pico/ESP8266/ESP32**.
3. Upload the sketch normally.

Each LittleFS upload **replaces the whole filesystem**, so keep every album in `data/` and upload them all together.

On a brand-new board, the first mount can fail with an `esp_littlefs: mount failed (-84)` error. Run once with `LittleFS.begin(true)`, which formats the partition, then switch back to `LittleFS.begin(false)` so a later mount error never erases your files.

## Troubleshooting and lessons learned

| Symptom | What fixed it |
|---|---|
| `ERROR: No port specified, check IDE menus` | Select the board under **Tools → Port**. Swapping to a different USB cable (a data cable) also worked. Restart Arduino IDE. |
| LittleFS upload can't detect or open the board | Close the Serial Monitor, Restart Arduino IDE, and replug the board. |
| `invalid RIFF header` | Re-export as WAV (Microsoft), as in step 2. |
| Static or crackling | A loose speaker wire at the amp's terminal. Wiggle-test the joints. |
| No sound or intermittent sound | Bad solder joints. A multimeter in continuity mode found them. |
| Crash and reboot after pressing the button | Always call `wav->stop()` before starting another clip. Calling `begin()` repeatedly runs out of I2S channels. |
| Button reads randomly | Use `INPUT_PULLUP` with the button wired to GND. A floating input gives false presses. I fried two boards by misunderstanding button wiring. See [this ESP32-S3 button tutorial](https://newbiely.com/tutorials/esp32-s3/esp32-s3-button). |

General lesson: wiring was the hardest part. Breadboard connections were unreliable, so I soldered most of them and checked each one with a multimeter.

## Enclosure and power

My original plan was a 3D-printed case with hydrophobic audio mesh around it. I'm not confident in my ability to make a waterproof case or a battery enclosure that would never fail, so the current approach is a **recycled GPS watch frame**. The frame is sturdy, I can learn how it protects the battery, and I only need to waterproof the spot where I open it. A perf board is out because the XIAO and amp would be too large to fit inside, so everything is wired point to point with through-hole solder joints.

For the MVP, the electronics go inside a Nuun electrolyte bottle.

## Roadmap

- [x] Single button press plays a track
- [x] Loop through multiple tracks, with albums on a long press
- [x] Solder the circuit
- [ ] Shut the amp down when idle using its SD pin
- [ ] Deep sleep with button wake, saving the album and track number across sleep
- [ ] Waterproof enclosure
- [ ] Simple way for other people to load their own audio
- [ ] Stretch: reuse the watch's built-in buttons so the frame stays intact, and maybe its screen

## Resources

**Hardware**
- XIAO ESP32-S3: [series introduction](https://wiki.seeedstudio.com/SeeedStudio_XIAO_Series_Introduction/), [getting started](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/), [pin multiplexing](https://wiki.seeedstudio.com/xiao_esp32s3_pin_multiplexing/)
- MAX98357A: [Adafruit guide](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/overview), [in-depth YouTube video](https://www.youtube.com/watch?v=HOoPKGAMr0I), [Cirkit Designer quick guide](https://docs.cirkitdesigner.com/component/3600f762-9978-4d93-b74b-f431e1fc831c/max98357a), [Makerguides](https://www.makerguides.com/playing-audio-with-esp32-and-max98357/)

**LittleFS partition size**
- [Espressif's partition tables guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-guides/partition-tables.html)
- [electricalflux, by Robert Kim](https://electricalflux.com/mcu-general/set-littlefs-partition-size-arduino-esp32)
- [Tony's Lab (YouTube)](https://www.youtube.com/watch?v=Qw5mQus-WwA)

**Libraries and tools**
- [arduino-esp32](https://github.com/espressif/arduino-esp32) (Espressif)
- [ESP8266Audio](https://github.com/earlephilhower/ESP8266Audio/tree/master) and [arduino-littlefs-upload](https://github.com/earlephilhower/arduino-littlefs-upload) (earlephilhower)
- [Xiaozhi-for-XiaoESP32S3](https://github.com/TechTalkies/Xiaozhi-for-XiaoESP32S3) (TechTalkies)

**Button logic and timing without `delay()`**
- [Using millis() for timing: a beginner's guide](https://forum.arduino.cc/t/using-millis-for-timing-a-beginners-guide/483573)
- [Example code for timing based on millis (StefanL38)](https://forum.arduino.cc/t/example-code-for-timing-based-on-millis-easier-to-understand-through-the-use-of-example-numbers-avoiding-delay/974017)
- [Button start/stop loop play audio (geekydrewbie)](https://forum.arduino.cc/t/button-start-stop-loop-play-audio/1148147)

**ESP-IDF route (explored, not used in the final build)**
- [ESP-IDF getting started](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/index.html) and [Debian setup](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/linux-setup.html#debian-based-linux-installation-via-apt)
- [ESP32-S3 + LittleFS + ESP-IDF demo project](https://github.com/alfredochac/ESP32-Projects_LittleFS/tree/main/ESP32S3_LittleFS_Demo)

<details>
<summary><strong>Earlier attempt: external SPI flash with an Arduino Uno (archived)</strong></summary>

I first tried storing audio in an external SPI flash chip, but could not get the MISO line working. Searching for a chip with onboard memory led me to the XIAO ESP32-S3, which was far more compact and a better fit, so this attempt is archived in case I revisit it.

**Hardware:** W25Q64JV flash on the [Adafruit SPI flash breakout](https://learn.adafruit.com/adafruit-spi-flash-breakouts/pinouts), a generic 4-channel logic level shifter, and an Arduino Uno R3.

**Wiring through the level shifter:**

| Uno pin | Shifter | Flash pin |
|---|---|---|
| 10 | HV4 → LV4 | CS |
| 11 | HV3 → LV3 | MOSI |
| 12 | HV2 → LV2 | MISO |
| 13 | HV1 → LV1 | SCK |

**Sources:**
- Storing audio in flash over SPI: [forum thread 1](https://forum.arduino.cc/t/how-to-upload-audio-file-in-external-flash-memory-using-arduino-ze) (link was cut off, please re-paste), [forum thread 2](https://forum.arduino.cc/t/using-external-flash-as-an-alternative-to-sd-card/1079126/10), [SerialFlash library](https://github.com/PaulStoffregen/SerialFlash)
- SPI basics: [Arduino SPI reference](https://docs.arduino.cc/language-reference/en/functions/communication/SPI/), [Circuit Basics](https://www.circuitbasics.com/how-to-set-up-spi-communication-for-arduino/), [electricalflux SPI wiring guide](https://electricalflux.com/mcu-coding/spi-for-arduino-beginner-sensor-wiring-guide) (source for the level shifter knowledge)
- Sending files from a computer to the Arduino: [UART guide](https://docs.arduino.cc/learn/communication/uart/)

</details>

<details>
<summary><strong>If you dont want the concise AI README.md, here is my unpolished and crude README.md that I had AI rewrite</strong><summary>
**100_mile_audio_pin**
This is a wearable, pre-recorded audio playback device that someone can wear for a run! The purpose for this is for my best friend, who is running 100 miles. They will be alone for most of it, so having a voic>

**Getting Arduino running (debain, flatpak)**
Run in the command line: flatpak run cc.arduino.E


**Plan for the audio pin!**
        I have gotten simple tests of the libraries I will be using for this project working! So here are the small and  big picture plans that I still want to accomplish
        - Finish working prototype on a breadboard:
                - Finish working with a single button press to play a single track
                - Figure out logic for looping through multiple tracks
        - Use a recycled gps watch to put all of the components inside:
                - Will not use a perf board due to size constraints (using a perf board would make the esp32 + amp too large to put inside gps watch frame)
                - Solder through-hole connections between the esp32, amp and speaker
                - Lazily attach a button to the system (I would like to use the built-in buttons on the gps watch frame, need to figure that out)
        - For fun:
                - Since I am using recycled watches with buttons/screens, I would like to use those built-in parts.
                - Learn how to work with built-in parts, so the frame is completely intact.
                - Potentially use the screen of the watch (might drain too much battery, but would be cool -> Maybe see how likely a hologram would be)

**Setting up LittleFS (Arduino)**
        LittleFS will be storing all audio files
        - Seems that the esp32 by espressif on arduino ide installed LittleFS already as part of its [libraries](https://github.com/espressif/arduino-esp32)
        Using LittleFs with ESP-IDF
        - [Step 1](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/index.html)
        - [Step 2](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/linux-setup.html#debian-based-linux-installation-via-apt)
        - Can go back to step 1, which shows you how to create your first project
                - Github page project with [ESP32-S3, LittleFS and ESP-IDF](https://github.com/alfredochac/ESP32-Projects_LittleFS/tree/main/ESP32S3_LittleFS_Demo)

**Issues I encountered with LittleFS, Arduino and Hardware**
        - My Arduino IDE did not have a 'Sketch Upload,' so checkout this [github](https://github.com/earlephilhower/arduino-littlefs-upload)
        - Download the .vsix file
        - In your CLI:
                - Go to ~/.arduinoIDE/plugins/ (might have to create 'plugins' directory
                - Move .vsix file into 'plugins' directory
        - Restart Arduino IDE and launch again
        - In the Arduino IDE, press CRTL + SHIFT + P and type LittleFS
        - Should have "Upload... LittleFS...", hit enter key

        - Hardware: Exchanging USB cables dealth with the error: "ERROR" No port specified, check IDE menus."
        - Fried 2 boards due to not understanding buttons. Good website for [ESP32S3](https://newbiely.com/tutorials/esp32-s3/esp32-s3-button)
        - When trying to flash data onto the esp32, boot the esp32, make sure no serial monitor is open. Trouble detecting board.
**Understanding Hardware**
        - XIAO ESP32-S3
                - https://wiki.seeedstudio.com/SeeedStudio_XIAO_Series_Introduction/
                - https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/
                - https://wiki.seeedstudio.com/xiao_esp32s3_pin_multiplexing/

        - LittleFS Partition
                - [Espressif's guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-guides/partition-tables.html)
                - electricalflux, from [Robert Kim](https://electricalflux.com/mcu-general/set-littlefs-partition-size-arduino-esp32)
                - [Tony's Lab](https://www.youtube.com/watch?v=Qw5mQus-WwA)

	- MAX98357 audio amp
                - [Adafruit's guide](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/overview)
                - [In-depth Youtube video](https://www.youtube.com/watch?v=HOoPKGAMr0I)
                - Cirkit Designer's [quick guide with project examples](https://docs.cirkitdesigner.com/component/3600f762-9978-4d93-b74b-f431e1fc831c/max98357a)
                - [Makerguides](https://www.makerguides.com/playing-audio-with-esp32-and-max98357/)

**Libraries I am using**
        - [Espressifs's arduino-esp32](https://github.com/espressif/arduino-esp32)
        - Earlephilhower's:
                - [ESP8266Audio](https://github.com/earlephilhower/ESP8266Audio/tree/master)
                - [arduino-littlfs-upload](https://github.com/earlephilhower/arduino-littlefs-upload)
        - TechTalkie's [Xiaozhi-for-XiaoESP32S3](https://github.com/TechTalkies/Xiaozhi-for-XiaoESP32S3)
        - Not a library, but Audacity's [Digital Audio Fundamentals](https://manual.audacityteam.org/man/digital_audio.html)
**Audio Encoding with Audacity**
        - I am recording my audio on my phone, then sending the file to my computer.
        - From my computer, import the audio file to audacity.
        - Edit/trim/adjust whatever you want from the file.
        - On the top bar -> File -> Export Audio -> save locally to computer(you can choose to also upload to cloud)
        - Create a file name and folder to save the file
        - (preliminary settings):
                - Format : WAV   
                - Channels : Mono
                - Sample Rate : 16000Hz
                - Encoding : Signed 16-bit PCM
        - Save audio!


**Issues I have encountered along the way**
        There have been many issues I have had, mainly hardware related.
        - Connections were not stable, so learned how to solder most connections
        - Wiring was an absolute pain. Luckily I own a multimeter, so I could sanity check connections.
        - The battery + waterproofing is a big issue for my friend and I. We both are not confident in my abilities to create \n a waterproof enclosure, as well as a battery that would not blow up.  So, this issue was remedied with using recylced gps watches!The frame would be plenty sturdy, I can learn how they kept the battery safe, and waterproofing would be less of an issue (since I would just need to waterproof where I opened up the enclosure).


**Guides/Posts/General Knowledge I found useful**
        I found these s2 posts helpful with understanding the difference between blocking and non-blocking code. Very useful when looking at the button logic:
                - [StefanL38](https://forum.arduino.cc/t/example-code-for-timing-based-on-millis-easier-to-understand-through-the-use-of-example-numbers-avoiding-delay/974017)
                - [geekydrewbie](https://forum.arduino.cc/t/button-start-stop-loop-play-audio/1148147)


**New Direction using XIAO ESP32-S3 chip**
        For some reason, I could not understand the MISO line in the SPI protocol. Fortunately, after searching
        for a chip that has onboard memory, the XIAO ESP32-S3 was incredibly compact and a better option overall!
        So yay for failing in understanding MISO, as I found a much better chip for the audio pin.

        New plan for audio pin:
        XIAO ESP32-S3 is the microcontroller and storage device for audio files. Will use the MAX 98357 amp
        to power a 8 ohm speaker. A 3.7 li-ion or LiPo battery will power the project. I will solder all together, and use
        hydrophobic audio mesh all around a 3D printed case to help ensure that any sweat/water will not take out the pin.   


**Previous attempt that failed for now**
        - Will maybe follow up with Flash Memory, but could not figure out why MISO pin was not working properly
        - (Will maybe revisit) Sources that I am using/found to help bring this project to life
                - Storing audio files into flash memory through SPI
                - https://forum.arduino.cc/t/how-to-upload-audio-file-in-external-flash-memory-using-arduino-ze>
                - https://forum.arduino.cc/t/using-external-flash-as-an-alternative-to-sd-card/1079126/10
                - https://github.com/PaulStoffregen/SerialFlash


        - (Will maybe revisit) Arduino + SPI pin stuff
                Helpful Links I am using:
                        - https://docs.arduino.cc/language-reference/en/functions/communication/SPI/
                        - https://www.circuitbasics.com/how-to-set-up-spi-communication-for-arduino/
                        - https://electricalflux.com/mcu-coding/spi-for-arduino-beginner-sensor-wiring-guide (very helpful, where i got level shifter knowledge from)   

                Hardware I am using:
                        - Flash memory(using W25Q64JV, only difference is more storage): https://learn.adafruit.com/adafruit-spi-flash-breakouts/pinouts
                        - Generic 4 way logic level shifter
                        - Arduino Uno R3

                I am using a level shifter in-between the flash memory and the arduino uno. 
                - Pin 10 -> HV4 -> LV4 -> CS
                - Pin 11 -> HV3 -> LV3 -> MOSI
                - Pin 12 -> HV2 -> LV2 -> MISO
                - Pin 13 -> HV1 -> LV1 -> SCK

                Going to start out with a basic transfer/seeing how this works.         

                UART tranfer (most likely the thing to help transfer files from comp to arduino
                        - https://docs.arduino.cc/learn/communication/uart/
</details>
