#include "mmu.h"
#include "user.h"
#include "io.h"
#include "ctx.h"

Directory_Entry_s page_directory[PAGE_DIRECTORY_SIZE] __attribute__((aligned (PAGE_SIZE)));

Page_Entry_s kernel_page_table[PAGE_ENTRY_SIZE] __attribute__((aligned (PAGE_SIZE)));
Page_Entry_s user_page_table[PAGE_ENTRY_SIZE] __attribute__((aligned (PAGE_SIZE)));

int first_free_page;
int alloc[ALLOC_SIZE];
int total_stack_size = 0;
int idx_last_page_directory = 1;

void init_page_directory(Directory_Entry_s *page_dir) {
    for(int i=0;i<PAGE_DIRECTORY_SIZE;i++) {
        *((unsigned int*)&page_dir[i]) = 0;
        page_dir[i].entry_mode = 1;
    }
}

void setup_mmu() {
    init_page_directory(page_directory);
    page_directory[0].page_table = ((unsigned int) kernel_page_table) >> 12;
    page_directory[0].entry_mode = 1;
    page_directory[0].is_valid = 1;
    page_directory[0].entry_user = 1;

    for(int i=0;i<PAGE_ENTRY_SIZE;i++) {
        *((unsigned int*)&kernel_page_table[i]) = 0;
        kernel_page_table[i].physical_page = i;
        kernel_page_table[i].entry_user = 0;
        kernel_page_table[i].is_valid = 1;
        alloc[i] = -1;
        if((void*)&kernel_page_table[i] >= (void*)&begin_ro_kern && (void*)&kernel_page_table[i] <= (void*)&end_ro_kern) {
            kernel_page_table[i].entry_mode = 1;
        } else {
            kernel_page_table[i].entry_mode = 0;
        }
    }

    page_directory[1].page_table = ((unsigned int) user_page_table) >> 12;
    page_directory[1].entry_mode = 1;
    page_directory[1].entry_user = 1;
    page_directory[1].is_valid = 1;

    unsigned int start_user_page = addr_to_page(&_begin_of_user_space);
    unsigned int end_user_page = addr_to_page(&_end_of_user_space);

    for (int i = 0; i < 4; i++) {
        user_page_table[i].physical_page = i + PAGE_ENTRY_SIZE;
        user_page_table[i].entry_user = 0;
        user_page_table[i].is_valid = 1;
        alloc[i + PAGE_ENTRY_SIZE] = -1;
    }
    for(int i=4;i<PAGE_ENTRY_SIZE;i++) {
        *((unsigned int*)&user_page_table[i]) = 0;
        unsigned int physical_idx = i + PAGE_ENTRY_SIZE;
        
        user_page_table[i].physical_page = physical_idx;
        // user_page_table[i].entry_mode = 1;
         if((void*)&user_page_table[i] >= (void*)&begin_ro_user && (void*)&user_page_table[i] <= (void*)&end_ro_user) {
            user_page_table[i].entry_mode = 1;
        } else {
            user_page_table[i].entry_mode = 0;
        }
        user_page_table[i].entry_user = 1;
        if (physical_idx >= start_user_page && physical_idx <= end_user_page) {
            user_page_table[i].is_valid = 1;
            alloc[physical_idx] = -1;
        }
        else {
            user_page_table[i].is_valid = 0;
            if (physical_idx < ALLOC_SIZE) {
                alloc[physical_idx] = physical_idx + 1;
            }
        }
    }
    first_free_page = end_user_page + 1;
    alloc[ALLOC_SIZE - 1] = -1;
    
    asm volatile(
        "mov %0, %%cr3"
        :
        : "r"((unsigned int)page_directory)
    );
    start_mmu();
}

void start_mmu() {
    unsigned int cr0;
    asm volatile (
        "mov %%cr0, %0"
        : "=r"(cr0)
    );
    cr0 |= 0x80000000;
    asm volatile (
        "mov %0, %%cr0"
        :
        : "r"(cr0)
    );
}

void stop_mmu() {
    unsigned int cr0;
    asm volatile(
        "mov %%cr0, %0"
        : "=r"(cr0)
    );
    cr0 &= 0x7FFFFFFF;
    asm volatile(
        "mov %0, %%cr0"
        :
        : "r"(cr0)
    );
}

void *page_to_addr(int page) {
    return (void*) (page << 12);
}

int addr_to_page(void *addr) {
    return (unsigned int) addr >> 12;
}

void crash(int_regs_t *r, unsigned int cr2) {
    kputs(" for instruction at address : ");
    kputhex(r->eip);
    kputc('\n');
    for(;;);
}

void page_fault_handler(int_regs_t *r) {
    unsigned int cr2 = (unsigned int)get_cr2();
    unsigned int limit_stack_top = 0x800000;
  
    if (cr2 >= (unsigned int)&_end_of_user_space && cr2 < limit_stack_top) {
        if(current_ctx->stack_size >= 1024 * 1024) {
            kputs("Error : stack overflow at address : ");
            kputhex(cr2);
            crash(r, cr2);
        } else {
            Directory_Entry_s *current_pd = current_ctx->cr3;
            
            Page_Entry_s *current_pt = (Page_Entry_s *)(current_pd[1].page_table << 12);
            int page_idx = addr_to_page((void*)cr2) - PAGE_ENTRY_SIZE;
            
            if (current_pt[page_idx].is_valid == 0) {
                void *new_page_addr = alloc_page();
                if (!new_page_addr) {
                    kputs("Error : Out of Memory during stack allocation\n");
                    crash(r, cr2);
                }
                
                stop_mmu();
                current_pt[page_idx].physical_page = ((unsigned int)new_page_addr) >> 12;
                current_pt[page_idx].entry_user = 1;
                current_pt[page_idx].entry_mode = 1;
                current_pt[page_idx].is_valid = 1;
                start_mmu();
                
                current_ctx->stack_size += PAGE_SIZE;
                return;
            }
        }
    }
    kputs("Error : ");
    if(r->eax == -1) {
        kputs("Address range ");
        kputhex((int)r->ebx);
        kputs(" - ");
        kputhex(r->ebx + r->ecx);
        kputs(" not in process's space memory ");
        crash(r, cr2);
    } else if(r->eax == -2) {
        kputs("Unauthorized access to address : ");
        kputhex(r->ebx);
        crash(r, cr2);
    }
    kputs("page fault at address : ");
    kputhex(cr2);
    crash(r, cr2);
}

void *get_cr2() {
    unsigned int cr2;
    asm volatile (
        "mov %%cr2, %0"
        : "=r"(cr2) 
    );
    return (void *)cr2;
}

void *alloc_page() {
    if (first_free_page == -1) {
        return NULL;
    }
    int allocated = first_free_page;
    first_free_page = alloc[allocated];
    alloc[allocated] = -1;
    
    return page_to_addr(allocated);
}

void free_page(void *addr) {
    int page_idx = addr_to_page(addr);
    alloc[page_idx] = first_free_page;
    first_free_page = page_idx; 
}

void page_copy(char *pg_src, char *pg_dst) {
    stop_mmu();
    for(int i=0;i<PAGE_SIZE;i++) {
        pg_dst[i] = pg_src[i];
    }
    start_mmu();
}

Directory_Entry_s *clone_page_directory(Directory_Entry_s *src_pd) {
    Directory_Entry_s *new_pd = (Directory_Entry_s*) alloc_page();
    if (!new_pd) {
        return (void*)0;
    }
    stop_mmu();
    init_page_directory(new_pd);
    new_pd[0] = src_pd[0];
    start_mmu();

    Page_Entry_s *new_pt = (Page_Entry_s*) alloc_page();
    if (!new_pt) {
        free_page(new_pd);
        return (void*)0;
    }

    stop_mmu();
    for (int i=0;i<PAGE_ENTRY_SIZE;i++) {
        *((unsigned int*)&new_pt[i]) = 0;
    }
    new_pd[1].page_table = ((unsigned int) new_pt) >> 12;
    new_pd[1].entry_mode = 1;
    new_pd[1].entry_user = 1;
    new_pd[1].is_valid = 1;
    start_mmu();

    Page_Entry_s *src_pt = (Page_Entry_s*) page_to_addr(src_pd[1].page_table);
    for (int i=0;i<PAGE_ENTRY_SIZE;i++) {
        if (src_pt[i].is_valid == 1) {
            void *new_page = alloc_page();
            void *src_page = page_to_addr(src_pt[i].physical_page);
            page_copy((char*) src_page, (char*) new_page);

            stop_mmu();
            new_pt[i].physical_page = addr_to_page(new_page);
            new_pt[i].is_valid = 1;
            new_pt[i].entry_mode = src_pt[i].entry_mode;
            new_pt[i].entry_user = src_pt[i].entry_user;
            start_mmu();
        }
    }
    return new_pd;
}

void free_page_directory(Directory_Entry_s *src_pd) {
    if (src_pd == page_directory) {
        return;
    }

    if (src_pd[1].is_valid == 1) {
        Page_Entry_s *page_table_to_free = (Page_Entry_s*) page_to_addr(src_pd[1].page_table);

        for (int i=0;i<PAGE_ENTRY_SIZE;i++) {
            if (page_table_to_free[i].is_valid == 1) {
                free_page(page_to_addr(page_table_to_free[i].physical_page));
            }
        }
        free_page(page_table_to_free);
    }
    free_page(src_pd);
}

int change_read_write_policy_page(int writable, void *addr, int size) {
    if((int)addr < (int)&_begin_of_user_space && (int)addr + size > (int)&_end_of_user_space) {
        return -1;
    }
    stop_mmu();
    Directory_Entry_s *current_pd = current_ctx->cr3;
    if(current_pd->entry_user == 0) {
        start_mmu();
        return -2;
    }
    Page_Entry_s *current_pt = (Page_Entry_s *)(current_pd[1].page_table << 12);
    for(int i=(int)addr;i<(int)addr+size;i++) {
        int idx = addr_to_page((void*)i) - PAGE_ENTRY_SIZE;
        Page_Entry_s *page = &current_pt[idx];
        if(writable == 0) {
            page->entry_mode = 0;
        } else {
            page->entry_mode = 1;
        }
    }
    start_mmu();
    return 0;
}