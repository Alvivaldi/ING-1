#include"fonction.h"

int main(){
    printf("bonour");
    char c=to_lower('C');
    printf("%c",c);
    Session* s1=create_session("Bras",10,5);
    print_session(s1);

    Session* s2=create_session("Jambes",20,2);
    print_session(s2);
    
}