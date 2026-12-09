#ifndef ELEMENT_H
#define ELEMENT_H

class Element{
    private:
        unsigned int value;
        int count;
    public:
        Element(int, int);              //OK
        unsigned int get_value();       //OK
        int get_count();                //OK
        void set_value(unsigned int);   //OK
        void increment();               //OK
        int decrement();                //OK
        void set_count(int);   //TESTAR
};

#endif