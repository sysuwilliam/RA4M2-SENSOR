#include <zephyr/kernel.h>
#include <math.h>
#include <stdio.h>

#define SLEEP_TIME_MS 10
#define PI 3.14159265358979323846f

int main(void)
{
	float t = 0.0f;

	while (1) {
		t += 0.1f;
		if (t >= 2.0f * PI) {
			t -= 2.0f * PI;
		}

		printf("sine: %.6f\r\n", (double)sinf(t));
		k_msleep(SLEEP_TIME_MS);
	}

	return 0;
}
