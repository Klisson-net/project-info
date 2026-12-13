#include <math.h>
#include <stdio.h>
#include <time.h>
static double now(void) { struct timespec t; timespec_get(&t, TIME_UTC); return t.tv_sec + t.tv_nsec * 1e-9; }
int main(void) {
  volatile long double a = 1.0000001L, b = 0.9999999L; long double acc = 0;
  double t0 = now();
  for (int i = 0; i < 1000000; i++) { acc = acc * a + b; }
  double t1 = now();
  volatile double da = 1.0000001, db = 0.9999999; double dacc = 0;
  for (int i = 0; i < 1000000; i++) { dacc = dacc * da + db; }
  double t2 = now();
  double s = 0; for (int i = 0; i < 1000000; i++) s += sin(i * 1e-6);
  double t3 = now();
  long double sl = 0; for (int i = 0; i < 100000; i++) sl += sinl(i * 1e-6L);
  double t4 = now();
  double se = 0; for (int i = 0; i < 1000000; i++) se += fma(i * 1e-6, 1.0000001, 0.5);
  double t5 = now();
  long double ss = 0; for (int i = 0; i < 100000; i++) ss += sqrtl(i * 1e-6L);
  double t6 = now();
  printf("ld mul+add: %.1f ns, d mul+add: %.1f ns, sin: %.1f ns, sinl: %.1f ns, fma: %.1f ns, sqrtl %.1f ns (%Lg %g %g %Lg %g %Lg)\n",
    (t1-t0)*1e3, (t2-t1)*1e3, (t3-t2)*1e3, (t4-t3)*1e4, (t5-t4)*1e3, (t6-t5)*1e4, acc, dacc, s, sl, se, ss);
  return 0;
}
