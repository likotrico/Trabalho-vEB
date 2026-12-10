#include "../headers/Element.h"

Element::Element(unsigned int v, int c){
    value = v;
    count = c;
}

unsigned int Element::get_value(){
    return value;
}

int Element::get_count(){
    return count;
}

void Element::set_value(unsigned int x){
    value = x;
}

void Element::increment(){
    count++;
}

void Element::decrement(){
    count--;
}

void Element::decrement(int x){
    count -= x;
}

void Element::set_count(int x){
    count = x;
}