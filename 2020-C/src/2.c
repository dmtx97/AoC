#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <regex.h>
#include "fileHelper.h"

#define MAXCOUNT 5

typedef struct{
  char lowestOcurrence[2];
  char highestOcurrence[2];
  char charPolicy[1];
  char password[20];
} PasswordPolicy;

char* getMatch(char* src, char* end, char* result){
  while(src < end){
    size_t len = strcspn(src, " ");
    if(src + len > end){
      len = end - src;
      sprintf(result,"%.*s",(int)len, src);
      src+=len;
      src+= strcspn(src, " ");
    }
  }
}

char** getPasswordPolicy(char* unparsedPolicy, regmatch_t* rm){
  char** result = malloc(MAXCOUNT * sizeof(char*));
  for(int i = 1; i < MAXCOUNT; i++){
    char* src = unparsedPolicy + rm[i].rm_so;
    char* end = unparsedPolicy + rm[i].rm_so;
    result[i] = (char*) malloc(sizeof(char));
    result[i] = getMatch(src, end, result[i]);
  }

  free(result);
  return result;

}

int main(){
  int numLines   = 0;
  char** content = readFileAsCharArray("2.txt", &numLines);
  regex_t rx;
  regmatch_t rm[MAXCOUNT];

  int value = regcomp(&rx, "^([0-9]+)-([0-9]+) ([a-z]{1}): ([a-z]+)", REG_EXTENDED);

  if(value){
    fprintf(stderr, "Could not compilre regex\n");
  }

  char** test = malloc(sizeof(char*) * numLines);
  for(int i = 0; i < 10; i++){

    test[i] = content[i];
    value = regexec(&rx, test[i], MAXCOUNT, rm, 0);
    char** res = getPasswordPolicy(test[i], rm);

    printf(res[4]);
  }
}
