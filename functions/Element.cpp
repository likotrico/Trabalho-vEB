class Element{
    private:
        int value;
        int count;
    public:
        Element(int, int);
        int get_value();
        int get_count();
        void set_value();
        void increment();
        int decrement(); 
};

Element::Element(int v, int c){
    value = v;
    count = c;
}