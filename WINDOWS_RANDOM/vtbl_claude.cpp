#include <stdio.h>

// the object
typedef struct Calculator Calculator;

// vtable - just a struct of function pointers
typedef struct
{
    int (*sum)(Calculator* self, int a, int b);
    int (*mul)(Calculator* self, int a, int b);
} CalculatorVtbl;

// the actual object, first member is always the vtable pointer
struct Calculator
{
    CalculatorVtbl* lpVtbl;
    int last_result;   // object can have its own data too
};

// implementations
int Calculator_Sum(Calculator* self, int a, int b)
{
    self->last_result = a + b;   // can access object's own data via self
    return self->last_result;
}

int Calculator_Mul(Calculator* self, int a, int b)
{
    self->last_result = a * b;
    return self->last_result;
}

// the shared vtable - all Calculator instances point to this
CalculatorVtbl g_CalculatorVtbl =
{
    Calculator_Sum,
    Calculator_Mul,
};

Calculator NewCalculator(void)
{
    Calculator c;
    c.lpVtbl = &g_CalculatorVtbl;
    c.last_result = 0;
    return c;
}

int main(void)
{
    Calculator c = NewCalculator();

    // C style - explicit self
    int r1 = c.lpVtbl->sum(&c, 3, 4);
    int r2 = c.lpVtbl->mul(&c, 3, 4);
    int r3 = c.lpVtbl->mul(&c, 4, 4);

    printf("sum: %d\n", r1);            // 7
    printf("mul: %d\n", r2);            // 12
    printf("last: %d\n", c.last_result); // 12
}