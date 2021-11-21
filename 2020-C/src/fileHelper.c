#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "fileHelper.h"

char* filePath = "../input/";
FILE* getFile(char* name){

  char* fullPath = (char *) malloc(1 + strlen(filePath) + strlen(name));
  strcpy(fullPath, filePath);
  strcat(fullPath, name);
  FILE *myFile = fopen(fullPath, "r+");

  return myFile;
}

void getLineCount(int* numLines, FILE* myFile){
  int ch;
  do{
    ch = fgetc(myFile);
    if(ch == '\n'){
      (*numLines)++;
    }

  } while(ch != EOF);
}

int *readFileAsIntArray(char* name, int* numLines){
  FILE *file = getFile(name);

  getLineCount(numLines, file);
  rewind(file);

  int count = *numLines;
  int *lineArr = (int*) malloc(count * sizeof(int));

  for(int i = 0; i < count; i++){
    fscanf(file, "%d", &lineArr[i]);
  }

  fclose(file);
  return lineArr;
}
  
char **readFileAsCharArray(char* name, int* numLines){
  FILE *file = getFile(name);
  getLineCount(numLines, file);
  rewind(file);

  int count = *numLines;
  char **lineArr = (char**) malloc(count * sizeof(char*));

  size_t len = 0;
  for(int i = 0; i < count; i++){
    lineArr[i] = NULL;
    len=0;
    getline(&lineArr[i], &len, file);
  }
  fclose(file);
  return lineArr;
}
