OUTPUT_FORMAT("elf32-i386")
ENTRY(start)
phys = 0x00100000;
SECTIONS
{
    user_land 0x400000 :
    {
        . = . + 0x4000;
        _kernel_stack = .;
        
        _begin_of_user_space = .;
        begin_ro_user = .;
        src/user.o (.text .rodata)
        . = ALIGN(4096);
        end_ro_user = .;
        src/user.o (.data .bss)
        . = ALIGN(4096);
        _end_of_user_space = .;
    }
    .text phys : AT(phys)
    {
        begin_ro_kern = .;
        code = .; _code = .; __code = .;
        *(.text)
        . = ALIGN(4096);
    }
    .rodata :
    {
        *(.rodata)
        . = ALIGN(4096);
        end_ro_kern = .;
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
	end = .; _end = .; __end = .;
}
