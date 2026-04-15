#include <stdio.h>
#include <stdlib.h>

void valores(int *v, int *me, int *ma, int tam)
{

    *me = v[0];
    *ma = v[0];
    for (int i = 0; i < tam; i++)
    {
        if (v[i] < *me)
        {
            *me = v[i];
        }
        if (v[i] > *ma)
        {
            *ma = v[i];
        }
    }
    printf("Na função: menor: %d\tMaior: %d\n", *me, *ma);
}

int main()
{
    int valor = 10, menor, maior, vet[] = {50, 10, 500, 250, 25};
    int *p;
    p = &valor;

    printf("Valor: %d\n", *p);
    printf("Valor: %d\n", valor);

    valores(vet, &menor, &maior, 5);
    printf("Em main: Menor : %d\t Maior: %d\n", menor, maior);
    return 0;
}
