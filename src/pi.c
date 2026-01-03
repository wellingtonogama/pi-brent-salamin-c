/*
 *	gcc -o out/pi src/pi.c -I/opt/homebrew/include -L/opt/homebrew/lib -lgmp
 * 
*/
#include <gmp.h>
#include <math.h>
#include <stdio.h>

const int PREC = 5000; // precisão na base 10

int func() {
    int n = 1;
    int i = 1;
    while (n < PREC) {
        n = 2*n + 1;
        i += 1;
    }
    return i;
}

int main() {
	mpf_t a, b, p, t;

	mpf_set_default_prec(ceil(PREC * log2(10)));
	mpf_init_set_d(a, 1);
	mpf_init_set_d(b, 2);
	mpf_init_set_d(p, 1);
	mpf_init_set_d(t, 1);
	mpf_sqrt(b, b);	
	mpf_div(b, p, b);

	int n = func();
	for (int i = 0; i < n; i++) {
		mpf_t a1, c, tmp;
		mpf_init(a1);
		mpf_init(c);
		mpf_init(tmp);

		mpf_add(a1, a, b);
		mpf_div_ui(a1, a1, 2);

		mpf_mul(b, a, b);
		mpf_sqrt(b, b);

		mpf_set(a, a1);

		mpf_add(p, p, p);

		mpf_mul(c, a, a);
		mpf_mul(tmp, b, b);
		mpf_sub(c, c, tmp);
		mpf_mul(tmp, c, p);
		mpf_add(tmp, tmp, tmp);
		mpf_sub(t, t, tmp);

		mpf_clear(a1);
		mpf_clear(c);
		mpf_clear(tmp);
	}
	
	mpf_add(p, a, b);
	mpf_mul(p, p, p);
	mpf_div(p, p, t);

    gmp_printf("%.*Ff\n", PREC, p);

    mpf_clear(a);
	mpf_clear(b);
	mpf_clear(p);
	mpf_clear(t);
	return 0;
}
