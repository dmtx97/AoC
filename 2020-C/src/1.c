#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "fileHelper.h"

int part1(int* content, int count){
  for(int i = 0; i < count; i++){
    for(int j = i + 1; j < count; j++){
      if(content[i] + content[j] == 2020)
        return content[i] * content[j];
    }
  }
}

int part2(int* content, int count){
  for(int i = 0; i < count; i++){
    for(int j = i + 1; j < count; j++){
      for(int k = j + 1; k < count; k++){
        if(content[i] + content[j] + content[k]  == 2020)
          return content[i] * content[j] * content[k];
      }
    }
  }
}

int main(){
  int numLines = 0;
  int* content = readFileAsIntArray("1.txt", &numLines);

  printf("%d\n", part1(content, numLines));
  printf("%d", part2(content, numLines));

  free(content);
  return 0;
}
