#include "a.cpp"
#include "a.cpp"
#define ABC 1 // макрос
#undef ABC

#if defined(ABC)
#define VALUE 5
#else
#define VALUE 6
#endif

int main()
{
    int a = VALUE;
    f();
}