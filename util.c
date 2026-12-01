#include <stdio.h>
#include "util.h"

void limpaBuffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
	}
}
