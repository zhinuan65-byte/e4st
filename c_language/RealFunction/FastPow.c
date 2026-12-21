long long FastPowMod(long long base, long long power, long long mod) {
  if (power == 0) return 1;
  long long res = FastPowMod(base, power/2, mod);
  if (power % 2) return res * res % mod * base % mod;
  else return res * res % mod;
}

long long  FastPow(long long base, long long power){
  if(power==0) return 1;
  long long res =FastPow(base, power/2);
  if(power%2) return res * res * base;
  else return res * res;
}