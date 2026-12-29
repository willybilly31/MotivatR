CXX = arm-none-eabi-g++
FLAGS = -mcpu=cortex-m0 -mthumb -std=c++17 -Os -ffreestanding -fno-exceptions -fno-rtti -nostdlib
.PHONY: all test
all: MotivatR-128x32.bin MotivatR-128x64.bin

MotivatR-128x%.bin: main.cpp stm32.ld
	$(CXX) $(FLAGS) -DHEIGHT=$* -T stm32.ld main.cpp -lgcc -o $@.elf
	arm-none-eabi-objcopy -O binary $@.elf $@

test:
	c++ -std=c++17 test.cpp -o test-host
	./test-host
