# 100_mile_audio_pin
This is a wearable, pre-recorded audio playback device that someone can wear for a run! The purpose for this is for my best friend, who is running 100 miles. They will be alone for most of it, so having a voice they can lean on when they need it is the goal!

## Getting Arduino running (debain, flatpak)
Run in the command line: flatpak run cc.arduino.E


## Plan for the audio pin!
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

## Setting up LittleFS (Arduino)
	LittleFS will be storing all audio files
	- Seems that the esp32 by espressif on arduino ide installed LittleFS already as part of its [libraries](https://github.com/espressif/arduino-esp32)
	Using LittleFs with ESP-IDF
	- [Step 1](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/index.html)
	- [Step 2](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/linux-setup.html#debian-based-linux-installation-via-apt)
	- Can go back to step 1, which shows you how to create your first project 
		- Github page project with [ESP32-S3, LittleFS and ESP-IDF](https://github.com/alfredochac/ESP32-Projects_LittleFS/tree/main/ESP32S3_LittleFS_Demo)

### Issues I encountered with LittleFS, Arduino and Hardware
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
## Understanding Hardware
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

### Libraries I am using
	- [Espressifs's arduino-esp32](https://github.com/espressif/arduino-esp32)
	- Earlephilhower's:
		- [ESP8266Audio](https://github.com/earlephilhower/ESP8266Audio/tree/master)
		- [arduino-littlfs-upload](https://github.com/earlephilhower/arduino-littlefs-upload)
	- TechTalkie's [Xiaozhi-for-XiaoESP32S3](https://github.com/TechTalkies/Xiaozhi-for-XiaoESP32S3)
	- Not a library, but Audacity's [Digital Audio Fundamentals](https://manual.audacityteam.org/man/digital_audio.html)
## Audio Encoding with Audacity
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


## Issues I have encountered along the way
	There have been many issues I have had, mainly hardware related.
	- Connections were not stable, so learned how to solder most connections
	- Wiring was an absolute pain. Luckily I own a multimeter, so I could sanity check connections.
	- The battery + waterproofing is a big issue for my friend and I. We both are not confident in my abilities to create \n a waterproof enclosure, as well as a battery that would not blow up. So, this issue was remedied with using recylced gps watches! The frame would be plenty sturdy, I can learn how they kept the battery safe, and waterproofing would be less of an issue (since I would just need to waterproof where I opened up the enclosure).


## Guides/Posts/General Knowledge I found useful
	I found these s2 posts helpful with understanding the difference between blocking and non-blocking code. Very useful when looking at the button logic:
		- [StefanL38](https://forum.arduino.cc/t/example-code-for-timing-based-on-millis-easier-to-understand-through-the-use-of-example-numbers-avoiding-delay/974017?_gl=1*1h5s1ta*_up*MQ..*_ga*NzY3ODUxMjYuMTc5NTg3OTg4MA..*_ga_NEXN8H46L5*czE3OTU4Nzk4NzkkbzEkZzEkdDE3OTU4ODAwNjkkajYwJGwwJGg1ODgzMjM0NzM.)
		- [geekydrewbie](https://forum.arduino.cc/t/button-start-stop-loop-play-audio/1148147)


## New Direction using XIAO ESP32-S3 chip
        For some reason, I could not understand the MISO line in the SPI protocol. Fortunately, after searching
        for a chip that has onboard memory, the XIAO ESP32-S3 was incredibly compact and a better option overall!
        So yay for failing in understanding MISO, as I found a much better chip for the audio pin.

        New plan for audio pin:
        XIAO ESP32-S3 is the microcontroller and storage device for audio files. Will use the MAX 98357 amp
        to power a 8 ohm speaker. A 3.7 li-ion or LiPo battery will power the project. I will solder all together, and use
        hydrophobic audio mesh all around a 3D printed case to help ensure that any sweat/water will not take out the pin.   


## Previous attempt that failed for now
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
