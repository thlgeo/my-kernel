#ifndef MMU_H
#define MMU_H

#include "idt.h"

#define PAGE_DIRECTORY_SIZE 1024
#define PAGE_ENTRY_SIZE 1024
#define PAGE_SIZE 4096
#define ALLOC_SIZE 4096
#define START_USER_LAND_SECTION 0x400000

typedef struct Directory_Entry_s {
    unsigned int is_valid : 1;
    unsigned int entry_mode : 1;
    unsigned int entry_user : 1;
    unsigned int cache_management : 1;
    unsigned int desactivated_cache : 1;
    unsigned int used_entry : 1;
    unsigned int unused : 1;
    unsigned int page_size : 1;
    unsigned int unuseds : 4;
    unsigned int page_table : 20;
} Directory_Entry_s;

typedef struct Page_Entry_s {
    unsigned int is_valid : 1;
    unsigned int entry_mode : 1;
    unsigned int entry_user : 1;
    unsigned int cache_management : 1;
    unsigned int desactivated_cache : 1;
    unsigned int used_entry : 1;
    unsigned int dirty_bit : 1;
    unsigned int cache_management_unused : 1;
    unsigned int global_entry : 1;
    unsigned int unuseds : 3;
    unsigned int physical_page : 20;
} Page_Entry_s;

extern Directory_Entry_s page_directory[PAGE_DIRECTORY_SIZE] __attribute__((aligned (PAGE_SIZE)));

extern Page_Entry_s kernel_page_table[PAGE_ENTRY_SIZE] __attribute__((aligned (PAGE_SIZE)));
extern Page_Entry_s user_page_table[PAGE_ENTRY_SIZE] __attribute__((aligned (PAGE_SIZE)));
extern char _begin_of_user_space[];
extern char _end_of_user_space[];
extern int first_free_page;
extern char begin_ro_user[];
extern char begin_ro_kern[];
extern char end_ro_user[];
extern char end_ro_kern[];

void init_page_directory(Directory_Entry_s *page_dir);
void setup_mmu();
void *page_to_addr(int page);
int addr_to_page(void *addr);
void page_fault_handler(int_regs_t *r);
void *get_cr2();
void *alloc_page();
void free_page(void *addr);
void page_copy(char *pg_src, char *pg_dst);
void start_mmu();
void stop_mmu();
Directory_Entry_s *clone_page_directory(Directory_Entry_s *src_pd);
void free_page_directory(Directory_Entry_s *src_pd);
int change_read_write_policy_page(int writable, void *addr, int size);

#endif