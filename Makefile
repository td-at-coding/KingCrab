# $@ = target file
# $< = first dependency
# $^ = all dependencies
CFLAGS= -g \
    -fno-exceptions \
    -fno-rtti \
    -fno-stack-protector \
    -fno-pic \
    -fno-pie \
    -nostdlib \

CCFLAGS = -g \
    -fno-exceptions \
    -fno-stack-protector \
    -fno-pic \
    -fno-pie \

BUILD=iso/boot

CPP_SOURCES = $(wildcard kernel/*.cpp drivers/*.cpp cpu/*.cpp libc++/*.cpp gui/*.cpp gui/*.c)
HEADERS = $(wildcard kernel/*.h drivers/*.h cpu/*.h libc++/*.h gui/*.h)

CPP_CLEAN_FILES1 = ${CPP_SOURCES:kernel/%=%}
CPP_CLEAN_FILES2 = ${CPP_CLEAN_FILES1:drivers/%=%}
CPP_CLEAN_FILES3 = ${CPP_CLEAN_FILES2:cpu/%=%}
CPP_CLEAN_FILES4 = ${CPP_CLEAN_FILES3:libc++/%=%}
CPP_CLEAN_FILES5 = ${CPP_CLEAN_FILES4:gui/%=%}

ALL_OBJ = ${CPP_CLEAN_FILES5:.cpp=.o} 
ALL_OBJ := ${ALL_OBJ:.c=.o}

OBJ = $(addprefix $(BUILD)/, $(ALL_OBJ)) ${BUILD}/interrupt.o
$(warning OBJ is $(OBJ))

# First rule is the one executed when no parameters are fed to the Makefile
all: run

# Notice how dependencies are built as needed
# ${BUILD}/kernel.bin: ${BUILD}/kernel_entry.o ${OBJ}
# 	ld -m elf_i386 -o $@ -Ttext 0x1000 $^ --oformat binary

# Rule to disassemble the kernel - may be useful to debug
${BUILD}/kernel.dis: ${BUILD}/kernel.bin
	ndisasm -b 32 $< > $@

${BUILD}/kernel.elf:  ${BUILD}/multiboot.o  ${BUILD}/kernel_entry.o ${OBJ}
	ld -m elf_i386 -T linker.ld -o $@ $^

# ${BUILD}/os-image.img: ${BUILD}/multiboot.img ${BUILD}/kernel.img
# 	@mkdir -p ${BUILD}
# 	cat $^ > $@

kingcrab.iso: ${BUILD}/kernel.elf iso/boot/grub/grub.cfg
	grub-mkrescue -o kingcrab.iso iso

run: kingcrab.iso
	@mkdir -p ${BUILD}
	qemu-system-i386 -cdrom $< -boot d -m 256M -no-reboot -no-shutdown

# debug: ${BUILD}/os-image.bin ${BUILD}/kernel.elf
# 	qemu-system-x86_64 -drive format=raw,file=$< -s -S

${BUILD}/%.o: drivers/%.cpp ${HEADERS}
	@mkdir -p ${BUILD}
	g++ -m32 ${CFLAGS} -ffreestanding -c $< -o $@

${BUILD}/%.o: kernel/%.cpp ${HEADERS}
	@mkdir -p ${BUILD}
	g++ -m32 ${CFLAGS} -ffreestanding -c $< -o $@

${BUILD}/%.o: cpu/%.cpp ${HEADERS}
	@mkdir -p ${BUILD}
	g++ -m32 ${CFLAGS} -ffreestanding -c $< -o $@

${BUILD}/%.o: libc++/%.cpp ${HEADERS}
	@mkdir -p ${BUILD}
	g++ -m32 ${CFLAGS} -ffreestanding -c $< -o $@


${BUILD}/%.o: gui/%.cpp ${HEADERS}
	@mkdir -p ${BUILD}
	g++ -m32 ${CFLAGS} -ffreestanding -c $< -o $@

${BUILD}/%.o: gui/%.c ${HEADERS}
	@mkdir -p ${BUILD}
	gcc -m32 -nostdinc -fno-builtin ${CCFLAGS} -ffreestanding -c $< -o $@

${BUILD}/%.o: %.asm
	@mkdir -p ${BUILD}
	nasm $< -f elf -o $@

${BUILD}/%.o: cpu/%.asm
	@mkdir -p ${BUILD}
	nasm $< -f elf -o $@

${BUILD}/kernel_entry.o: boot/kernel_entry.asm
	@mkdir -p ${BUILD}
	nasm $< -f elf -o $@

${BUILD}/multiboot.o: boot/multiboot.asm
	@mkdir -p ${BUILD}
	nasm $< -f elf -o $@

# ${BUILD}/%.bin: %.asm
# 	nasm $< -f bin -o $@

clean:
	rm ${BUILD}/*.img ${BUILD}/*.o *.iso ${BUILD}/*.elf