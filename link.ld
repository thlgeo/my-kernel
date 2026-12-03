OUTPUT_FORMAT("elf32-i386")
ENTRY(start)
phys = 0x00100000;
SECTIONS
{
	.user 0x400000 :
	{
		src/user.o (.text* .data .rodata .bss)
	}

	.text phys : AT(phys)
	{
		code = .; _code = .; __code = .;
		*(.text)
		. = ALIGN(4096);
	}
	.data :
	{
		data = .; _data = .; __data = .;
		*(.data)
		*(.rodata)
		. = ALIGN(4096);
	}
	.bss :
	{
		bss = .; _bss = .; __bss = .;
		*(.bss)
		. = ALIGN(4096);
	}
	.stack :
	{
		stack = .; _stack = .; __stack = .;
		*(.stack)
		. = ALIGN(4096);
	}


	end = .; _end = .; __end = .;
}
