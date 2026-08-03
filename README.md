# FREAK OS
A 32 bit gaming OS
## 🗞️ ABOUT FREAK OS
FREAK OS is a 32 bit OS for the x86 archetecture using BIOS bootloader. This OS is dedicated for gaming.
## 🎮 Games
FREAK OS currently has two games (currently being version 1.0.0) these games are Snake and Brick Breaker
### 🐍 Snake
This is the classic snake game you move around trying to eat food to grow bigger, just make sure you dont crash.
### 🧱 Brick Breaker
This game is a mix of the real brick breaker game and pong the ball bounces like in brick breaker but you try to hit the ball back so it doesnt cross your side.
## 🏃 How to run
You can build the code using make assuming you have gcc i686 and nasm installed you may need to adjust the makefile to work with your system. There are two ways to run this either with a virtual machine or with a physical computer (be carefull on running this on a physical computer as it will wipe all data from the computer on installation just like when you download any other operating system).
### 💻 Run with virtual machine
This may be different depending on your virtual machine of choise as long as it follow the x86 archetecture and allow bios boot. if you downloaded the source code and have QEMU virtual machine installed you can simply use the command ```make run```  to emulate with QEMU. If you are using a different virtual machine like virtual box you will have to find the steps for that platform, just remember to use FREAKOS.img file as the floppy disk image.
### 🖥️ Run on physical hardware
#### WARNING doing this on a physical device WILL wipe the device !!!
To run this on a physical device the device must meat all the following requirements:
  1. The device is either x86 32 bit or x86 64 bit
  2. The device have a BIOS or BIOS equivalent firmware (most x86 devices have this)
  3. The device must accept legacy BIOS bootloaders
  4. Your device must accept BIOS boot from whichever drive you are using
The next steps depened on your device but you normally need to flash the FREAKOS.img onto some sort of drive and connect that to your device.
