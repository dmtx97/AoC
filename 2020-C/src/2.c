#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <regex.h>
#include "fileHelper.h"

#define MAXCOUNT 5

typedef struct{
  char lowestOcurrence[20];
  char highestOcurrence[20];
  char charPolicy[10];
  char password[50];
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
  char** result = malloc((MAXCOUNT + 1) * sizeof(char*));
  char* src = malloc(sizeof(char*) * 1024);
  char* end = malloc(sizeof(char*) * 1024);
  for(int i = 1; i < MAXCOUNT; i++){
    src = unparsedPolicy + rm[i].rm_so;
    // this is causing memory issues...
    end = unparsedPolicy + rm[i].rm_eo;
    result[i] = getMatch(src, end, result[i]);
  }

  /* PasswordPolicy policy; */
  /* strcpy(policy.lowestOcurrence,result[1]); */
  /* strcpy(policy.highestOcurrence,result[2]); */
  /* strcpy(policy.charPolicy,result[3]); */
  /* strcpy(policy.password,result[4]); */

  free(result);
  return result;

}

int main(){
  int numLines   = 0;
  char** fileContent = readFileAsCharArray("2.txt", &numLines);
  regex_t rx;
  regmatch_t rm[MAXCOUNT];

  int value = regcomp(&rx, "^([0-9]+)-([0-9]+) ([a-z]{1}): ([a-z]+)", REG_EXTENDED);

  if(value){
    fprintf(stderr, "Could not compilre regex\n");
  }

  for(int i = 0; i < 10; i++){
    value = regexec(&rx, fileContent[i], MAXCOUNT, rm, 0);
    /* char** res = getPasswordPolicy(fileContent[i], rm); */
    char** pol = getPasswordPolicy(fileContent[i], rm);

    /* printf(res[4]); */
  }

  regfree(&rx);
}
