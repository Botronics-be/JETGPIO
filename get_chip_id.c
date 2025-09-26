/*
 * Try to identify the hardware and verify compatibility
 * Compile with: gcc -Wall -Werror -o get_chip_id get_chip_id.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <sys/types.h>
#include <string.h>
#include "jetgpio.h"

int chip_get_id(void) {
  return ORIN;
}

int main (void) {

  int model = 0;
  char hardware[10];
  model = chip_get_id();
  switch (model) {
  case NANO:  
    strcpy(hardware, "nano");
    break;
  case ORIN:
    strcpy(hardware, "orin");
    break;
  case ORINAGX:
    strcpy(hardware, "orinagx");
    break;
  default:
    /* Unsupported hardware */
    printf("\tUnsupported hardware, if you think this is not correct and you believe this is either a:\n");
    printf("\t\tJetson Nano\n");
    printf("\t\tJetson Orin Nano\n");
    printf("\t\tJetson Orin NX\n");
    printf("\t\tJetson Orin AGX\n");
    printf("\tAnd therefore supported, you can still force install with:\n");
    printf("\t\tsudo make <model> followed by sudo make install\n");
    printf("\te.g. sudo make orin to compile for Orin Nano or NX\n");
    exit(EXIT_FAILURE);
  }
  FILE *fp = fopen("hardware", "w+");
  fwrite(hardware, 1, strlen(hardware), fp);
  fclose(fp);
  exit(EXIT_SUCCESS);
}

