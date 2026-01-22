all: bin/main bin/make_font

bin/main: src/main/main.s src/main/main.inc src/main/efi.inc
	fasm src/main/main.s $@
# 	cp $@ esp/efi/bootx64.efi

bin/make_font: src/make_font/main.s src/make_font/main.inc
	fasm src/make_font/main.s $@