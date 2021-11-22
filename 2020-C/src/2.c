#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <regex.h>
#include "fileHelper.h"

int main(){
  int numLines   = 0;
  char** content = readFileAsCharArray("2.txt", &numLines);
  regex_t rx;
  regmatch_t rm[5];

  int value = regcomp(&rx, "^([0-9]{1})-([0-9]) ([a-z]{1}): ([a-z]+)", REG_EXTENDED);

  if(value){
    fprintf(stderr, "Could not compilre regex\n");
  }

  char* test = "1-3 a: abcde";
  value = regexec(&rx, test, 5, rm, 0);

  char lowestOcurrence[2];
  char highestOcurrence[2];
  char charPolicy[1];
  char password[20]
  
  if(!value){
    char* src = test + rm[4].rm_so;
    char* end = test + rm[4].rm_eo;

    while(src < end){
      size_t len = strcspn(src, " ");
      if(src + len > end)
        len = end - src;
        sprintf(range1,"%.*s",(int)len, src);
        src+=len;
        src+= strcspn(src, " ");
    }
  }
  else if(value = REG_NOMATCH){
    puts("No match!");
  }

  regfree(&rx);

}
