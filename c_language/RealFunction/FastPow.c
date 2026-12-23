long long FastPowMod(long long base, long long power, long long mod) {
  if (power == 0) return 1;
  long long res = FastPowMod(base, power/2, mod);
  if (power&1) return res * res % mod * base % mod;
  else return res * res % mod;
}

long long  FastPow(long long base, long long power){
  if(power==0) return 1;
  long long res =FastPow(base, power/2);
  if(power&1) return res * res * base;
  else return res * res;
}

void mul(long long A[4][4], long long B[4][4]) {
    long long C[4][4] = {0};
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            for(int k=0;k<4;k++)
                C[i][j] += A[i][k] * B[k][j];
    memcpy(A, C, sizeof(C));
}

void pow(long long A[4][4], long long p) {
    long long res[4][4] = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}}; // 单位矩阵
    while(p) {
        if(p & 1) mul(res, A);
        mul(A, A);
        p >>= 1;
    }
    memcpy(A, res, sizeof(res));
}