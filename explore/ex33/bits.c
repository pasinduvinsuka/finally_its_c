#include <stdint.h>
#include <stdio.h>

// 1. Return a number with only bit n set.
uint32_t bit(int n) {
  uint32_t number = 1u << n;
  return number;
}

// 2. Return x with all the mask bits set to 1.
uint32_t set_bits(uint32_t x, uint32_t mask) { return x | mask; }

// 3. Return x with all the mask bits cleared to 0.
uint32_t clear_bits(uint32_t x, uint32_t mask) { return x & ~mask; }

// 4. Return the 2-bit field of a key (0 to 3). AD is bit 2k, WD is bit 2k+1.
uint32_t get_field(uint32_t pkru, int key) {
  int ad_bit = 2 * key;
  int wd_bit = 2 * key + 1;
  uint32_t bit_mask = (1u << ad_bit | 1u << wd_bit);
  return (pkru & bit_mask) >> 2 * key; // right shift
}

// 5. Return the mask that covers both bits of a key.
uint32_t key_mask(int key) {
  int ad_index = 2 * key;
  int wd_index = 2 * key + 1;
  return 1u << ad_index | 1u << wd_index;
}

// 6. Return the mask that covers both bits of every key in the array.
uint32_t all_keys_mask(const int *keys, int n) {
  uint32_t bit_mask = 0u;
  for (int i = 0; i < n; i++) {
    int ad_index = 2 * keys[i];
    int wd_index = 2 * keys[i] + 1;
    bit_mask |= 1u << ad_index | 1u << wd_index;
  }
  return bit_mask;
}

// 7. Replace the 2-bit field of a key with value (0 to 3).
uint32_t set_field(uint32_t pkru, int key, uint32_t value) {
  // lets assume the given key is 2
  //                                                         pkru = 10 10 10 10
  //                                                         [key3,key2, key1,
  //                                                         key0]
  //                                                 given value is 00 00 00 01
  int ad_index = 2 * key;
  int wd_index = 2 * key + 1;
  uint32_t bit_selection_mask = 1u << ad_index | 1u << wd_index; // 00 11 00 00
  // clear the selected bit while keeping the rest
  uint32_t cleared_selected = pkru & ~bit_selection_mask; //        10 00 10 10
  uint32_t shifted_value_mask = value << 2 * key;         // 00 01 00 00
  uint32_t final_val = shifted_value_mask | cleared_selected;

  return final_val;
}

// 8. Return 1 if addr is a multiple of 4096, else 0. Do not use % or /.
// an address is page aligned if the last 12 bits are 0 ( 2^12 = 4096 )
int is_page_aligned(uintptr_t addr) {

  uint32_t bit_mask = 0xfff; // 0000 0000 0000 0000 0000 1111 1111 1111
  uint32_t selected_bits = addr & bit_mask;

  return selected_bits == 0 ? 1 : 0;
}

// ---- tests: do not change below this line ----

static int failed = 0;

static void print_low_byte(uint64_t v) {
  for (int i = 7; i >= 0; i--) {
    putchar(((v >> i) & 1) ? '1' : '0');
    if (i == 4)
      putchar(' ');
  }
}

static void check(const char *name, uint64_t got, uint64_t want) {
  int ok = got == want;
  printf("%s %-28s got %08llx (..", ok ? "PASS" : "FAIL", name,
         (unsigned long long)got);
  print_low_byte(got);
  printf(")");
  if (!ok) {
    printf("  want %08llx (..", (unsigned long long)want);
    print_low_byte(want);
    printf(")");
    failed++;
  }
  printf("\n");
}

int main(void) {
  int keys[] = {1, 2, 3};

  check("1 bit(0)", bit(0), 0x1);
  check("1 bit(4)", bit(4), 0x10);
  check("1 bit(31)", bit(31), 0x80000000u);

  check("2 set: close all", set_bits(0x555555a8, 0x54), 0x555555fc);
  check("2 set: already set", set_bits(0x555555fc, 0x54), 0x555555fc);

  check("3 clear: open key 1", clear_bits(0x555555fc, 0x0c), 0x555555f0);
  check("3 clear: already clear", clear_bits(0x555555f0, 0x0c), 0x555555f0);

  check("4 field of key 1 in c4", get_field(0x555555c4, 1), 1);
  check("4 field of key 2 in c4", get_field(0x555555c4, 2), 0);
  check("4 field of key 3 in c4", get_field(0x555555c4, 3), 3);

  check("5 mask of key 0", key_mask(0), 0x3);
  check("5 mask of key 2", key_mask(2), 0x30);
  check("5 mask of key 15", key_mask(15), 0xc0000000u);

  check("6 mask of keys 1,2,3", all_keys_mask(keys, 3), 0xfc);
  check("6 mask of keys 1,2", all_keys_mask(keys, 2), 0x3c);

  check("7 key 2 read-only", set_field(0x55555554, 2, 2), 0x55555564);
  check("7 key 3 from 11 to 01", set_field(0x555555c4, 3, 1), 0x55555544);
  check("7 key 1 fully open", set_field(0x555555fc, 1, 0), 0x555555f0);

  check("8 your fault address", is_page_aligned(0x7fcc7f6cd000), 1);
  check("8 one byte later", is_page_aligned(0x7fcc7f6cd001), 0);
  check("8 only 64-byte aligned", is_page_aligned(0x7fcc7f6cd040), 0);

  printf("\n%s (%d failed)\n", failed ? "NOT DONE" : "ALL PASS", failed);
  return failed != 0;
}