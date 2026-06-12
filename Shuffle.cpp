#include "List.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
void shuffle( List& L) {
  
L.moveFront();

 List current;
  List current2;
  //std::cout << "List contents: " << L.to_string() << std::endl;
  int total=L.length();
if(total==1){
  current2.insertAfter(L.peekNext());
}
else{
  for (int i=0;i<L.length()/2;i++){
    //int horse=L.peekNext();
    //printf("wow %d\n",horse);
    current.insertAfter(L.peekNext());
    current.moveNext();
    L.moveNext();
  }
 
  while(L.position()<L.length()){
    current2.insertAfter(L.peekNext());
    current2.moveNext();
    L.moveNext();
  }
}

//std::cout << "List contents: " << current.to_string() << std::endl;
//std::cout << "List contents: " << current2.to_string() << std::endl;
if(current.length()>0){
  current.moveFront();
}
  if(current2.length()>0){
  current2.moveFront();
  }
 // printf("confusion");
  L.clear();
for(int i=0;i<total;i++){
  
  if(i%2==0){
      L.insertAfter(current2.peekNext());
      L.moveNext();
      
      current2.moveNext();
  }
  
  if(i%2>0){
      L.insertAfter(current.peekNext());
      L.moveNext();
      current.moveNext();
  }
}
//printf("near end \n");
  L.moveFront();
  
}
int main(int argc, char *argv[]) {
 
int n = atoi(argv[1]);


  printf("deck size       shuffle count\n------------------------------\n");
  
  for (int f=1;f<=n;f++){
    List List1;

List Example;
    int count =0;
    for (int i=0;i<f;i++){
      Example.insertAfter(i);
      
      List1.insertAfter(i);
      List1.moveNext();
      Example.moveNext();
    }
   
   
shuffle(List1);
count++;
while(List1.equals(Example)==false){
  shuffle(List1);
count++;
}
printf("%-10d%-10d\n", f, count);

}


  return 0;
}
