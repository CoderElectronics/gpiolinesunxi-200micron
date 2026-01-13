build:
	echo "set SDK_DIR to path to buildroot sdk"
	$SDK_DIR/bin/arm-buildroot-linux-gnueabi-gcc -o gpiolinesunxi gpiolinesunxi.c

build-debug:
	gcc -o gpiolinesunxi-debug gpiolinesunxi.c
