#ifndef ELEMENT_H
#define ELEMENT_H

class Element{
    private:
        unsigned int value;
        int count;
    public:
        Element(unsigned int, int);
        unsigned int get_value();       
        int get_count();                
        void set_value(unsigned int);   
        void increment();               
        void decrement();                
        void decrement(int);
        void set_count(int);   
};

#endif