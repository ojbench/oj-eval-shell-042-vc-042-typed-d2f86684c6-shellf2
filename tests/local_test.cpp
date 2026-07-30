#include <iostream>
#include "solution.h"
int main(){
    std::vector<int> bounds{10,20,30,40,50,60,70,80,90,97};
    SpeedCircularLinkedList<int, 97> s(bounds);
    s.print();
    return 0;
}
