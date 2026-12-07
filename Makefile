BUILD:=./build

HD_IMG_NAME:="hd.img"

CFLAGS:= -m32 #32位程序
CFLAGS+= -masm=intel
CFLAGS+= -fno-builtin #不需要 gcc 内置函数
CFLAGS+= -nostdinc #不需要标准头文件
CFLAGS+= -fno-pic #不需要位置无关的代码
CFLAGS+= -fno-pie #不需要位置无关的可执行程序
CFLAGS+= -nostdlib #不需要标准库
CFLAGS+= -fno-stack-protector #不需要栈保护
CFLAGS+= -I os/include #自己的头文件目录
CFLAGS:=$(strip ${CFLAGS})

DEBUG:= -g

CFLAGS64:= -m64 #32位程序
CFLAGS64+= -masm=intel
CFLAGS64+= -fno-builtin #不需要 gcc 内置函数
CFLAGS64+= -nostdinc #不需要标准头文件
CFLAGS64+= -fno-pic #不需要位置无关的代码
CFLAGS64+= -fno-pie #不需要位置无关的可执行程序
CFLAGS64+= -nostdlib #不需要标准库
CFLAGS64+= -fno-stack-protector #不需要栈保护
CFLAGS64+= -I os/include #自己的头文件目录
CFLAGS64:=$(strip ${CFLAGS64})


# ---- 源文件清单 ----
# 引导扇区和 setup 是"扁平二进制"(nasm 默认格式),要单独处理
BOOT_OBJS:= ${BUILD}/boot/boot.o ${BUILD}/boot/setup.o

# 内核:编译成 ELF 目标文件
C_SRCS:= $(wildcard os/init/*.c) $(wildcard os/kernel/*.c) $(wildcard os/kernel/chr_drv/*.c) $(wildcard os/lib/*.c)
ASM_SRCS:= $(wildcard os/kernel/asm/*.asm) $(wildcard os/init/*.asm)
C64_SRCS:= $(wildcard x64os/init/*.c) $(wildcard x64os/kernel/*.c) $(wildcard x64os/kernel/chr_drv/*.c) $(wildcard x64os/lib/*.c)
ASM64_SRCS = $(wildcard x64os/kernel/asm/*.asm) $(wildcard x64os/init/*.asm)
# head.o 必须排第一:引导代码按 0x1200 跳转,_start 必须在 0x1200
KERNEL_OBJS:= ${BUILD}/boot/head.o $(patsubst os/%.c,${BUILD}/%.o,${C_SRCS}) $(patsubst os/%.asm,${BUILD}/%.o,${ASM_SRCS})
KERNEL64_OBJS:= ${BUILD}/kernel64/boot/head.o $(patsubst x64os/%.c,${BUILD}/kernel64/%.o,${C64_SRCS}) $(patsubst x64os/%.asm,${BUILD}/kernel64/%.o,${ASM64_SRCS})

all: ${BUILD}/$(HD_IMG_NAME)

${BUILD}/$(HD_IMG_NAME): ${BUILD}/system.bin ${BOOT_OBJS} ${BUILD}/kernel64/system.bin
	rm -rf ${BUILD}/$(HD_IMG_NAME)
	bximage -q -hd=16 -func=create -sectsize=512 -imgmode=flat ${BUILD}/$(HD_IMG_NAME)
	dd if=${BUILD}/boot/boot.o of=${BUILD}/$(HD_IMG_NAME) bs=512 seek=0 count=1 conv=notrunc
	dd if=${BUILD}/boot/setup.o of=${BUILD}/$(HD_IMG_NAME) bs=512 seek=1 count=2 conv=notrunc
	dd if=${BUILD}/system.bin of=${BUILD}/$(HD_IMG_NAME) bs=512 seek=3 count=30 conv=notrunc
	dd if=${BUILD}/kernel64/system.bin of=${BUILD}/$(HD_IMG_NAME) bs=512 seek=41 count=5000 conv=notrunc

${BUILD}/kernel64/system.bin: ${BUILD}/kernel64/kernel.bin
	objcopy -O binary $< $@
	nm $< | sort > ${BUILD}/kernel64/system.map

${BUILD}/kernel64/kernel.bin: ${KERNEL64_OBJS}
	ld -b elf64-x86-64 $^ -o $@ -Ttext 0x100000

${BUILD}/kernel64/%.o: x64os/%.c
	@mkdir -p $(dir $@)
	gcc ${CFLAGS64} ${DEBUG} -c $< -o $@

${BUILD}/kernel64/%.o: x64os/%.asm
	@mkdir -p $(dir $@)
	nasm -f elf64 -g $< -o $@

${BUILD}/system.bin: ${BUILD}/kernel.bin
	objcopy -O binary ${BUILD}/kernel.bin ${BUILD}/system.bin
	nm ${BUILD}/kernel.bin | sort > ${BUILD}/system.map

${BUILD}/kernel.bin: ${KERNEL_OBJS}
	ld -m elf_i386 $^ -o $@ -Ttext 0x1200

# C 文件:build/<原路径>.o  <-  <原路径>.c
${BUILD}/%.o: os/%.c
	@mkdir -p $(dir $@)
	gcc ${CFLAGS} ${DEBUG} -MMD -MP -c $< -o $@

# 内核里的汇编(ELF 格式)
${BUILD}/%.o: os/%.asm
	@mkdir -p $(dir $@)
	nasm -f elf32 -g $< -o $@

# 引导扇区和 setup(扁平二进制格式)
${BUILD}/boot/boot.o: os/boot/boot.asm
	@mkdir -p $(dir $@)
	nasm -g $< -o $@

${BUILD}/boot/setup.o: os/boot/setup.asm
	@mkdir -p $(dir $@)
	nasm -g -i os/boot/include $< -o $@

clean:
	rm -rf ${BUILD}

bochs: all
	bochs -q -f bochsrc

qemug: all
	qemu-system-x86_64 \
	-m 32M \
	-boot b \
	-hda ${BUILD}/$(HD_IMG_NAME) -S -s

# 另开一个终端:gdb build/kernel.bin 然后 target remote :1234
gdb: ${BUILD}/kernel.bin
	gdb ${BUILD}/kernel.bin

# 带 monitor socket 的 QEMU,配合 tools/qmon.py 看内核运行时状态
qmon: all
	qemu-system-x86_64 \
	-m 32M \
	-boot b \
	-hda ${BUILD}/$(HD_IMG_NAME) \
	-display none \
	-monitor unix:/tmp/qmon.sock,server,nowait

qemu: all
	qemu-system-x86_64 \
	-m 32M \
	-boot b \
	-hda ${BUILD}/$(HD_IMG_NAME)

vmdk: ${BUILD}/master.vmdk

${BUILD}/master.vmdk: ${BUILD}/$(HD_IMG_NAME)
	qemu-img convert -O vmdk $< $@

# 自动生成的依赖文件(改了头文件会自动重编)
-include $(KERNEL_OBJS:.o=.d)
