#ifndef ELEMENT_H
#define ELEMENT_H

class Element{
    private:
        int value = -1;
        int count = 0;
    public:
        Element(int, int);
        int get_value();
        int get_count();
        void set_value(int);
        void increment();
        int decrement(); 
};

#endif