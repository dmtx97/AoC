#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "fileHelper.h"

int main(){
  int numLines = 0;
  int* sampleInput = readFileAsIntArray("1.txt", &numLines);

  for(int i = 0; i < numLines; i++){
    printf("%d\n", sampleInput[i]);
  }

  free(sampleInput);
}
