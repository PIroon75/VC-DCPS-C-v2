// crypto_core.c
#include "crypto_core.h"
#include "params.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ทำให้ x อยู่ในช่วง [0, Q-1]
static int mod_q(int x) {
    int r = x % Q;
    if (r < 0) r += Q;
    return r;
}

void setup() {
    srand((unsigned int)time(NULL));
    printf("[Setup] System initialized.\n");
}


void keygen(PublicKey *pk, SecretKey *sk) {
    // เลือก secret key s เป็นเลขเล็ก ๆ
    sk->s = get_random_int(-10, 10);

    // เลือก a แบบสุ่มเต็มช่วง mod Q
    pk->a = get_random_int(0, Q - 1);

    // noise e เล็ก ๆ
    int e = get_random_int(-5, 5);

    // b = a*s + e (mod Q)
    pk->b = mod_q(pk->a * sk->s + e);

    printf("[KeyGen] pk=(a=%d, b=%d), sk=(s=%d)\n", pk->a, pk->b, sk->s);
}



// Enc แบบ LWE: เข้ารหัส bit ∈ {0,1}
Ciphertext enc(const PublicKey *pk, int bit) {
    // เลือก r, noise e1,e2
    int r  = get_random_int(-5, 5);
    int e1 = get_random_int(-5, 5);
    int e2 = get_random_int(-5, 5);

    int m = (bit == 1) ? (Q / 2) : 0;  // เข้ารหัส 1 เป็น Q/2, 0 เป็น 0

    Ciphertext ct;
    ct.c1 = mod_q(pk->a * r + e1);
    ct.c2 = mod_q(pk->b * r + e2 + m);

    // เก็บ bit จริงไว้ใช้ aggregate/ตรวจตอน debug
    ct.m_bit = bit;
    ct.sig = 0;   // ยังไม่ได้เซ็น

    printf("[Enc] bit=%d -> (c1=%d, c2=%d)\n", bit, ct.c1, ct.c2);
    return ct;
}


int dec(const SecretKey *sk, Ciphertext ct) {
    // v = c2 - s*c1 (mod Q)
    int v = mod_q(ct.c2 - sk->s * ct.c1);

    // ถ้าใกล้ 0 => bit=0, ถ้าใกล้ Q/2 => bit=1
    int diff_to_0   = v;
    int diff_to_mid = (Q / 2) - v;
    if (diff_to_mid < 0) diff_to_mid = -diff_to_mid;

    int bit = (diff_to_mid < diff_to_0) ? 1 : 0;

    printf("[Dec] (c1=%d, c2=%d) -> v=%d -> bit=%d\n", ct.c1, ct.c2, v, bit);
    return bit;
}

// idgen() = จำลองการสร้าง ID ของ user / อุปกรณ์
// ในงานจริงจะผูกกับ blockchain แต่ที่นี่ทำแบบง่าย ๆ จากชื่อ
void idgen(const char *user_name, char *out_id, int out_size) {
    int i;
    for (i = 0; user_name[i] != '\0' && i < out_size - 1; i++) {
        out_id[i] = user_name[i];
    }
    out_id[i] = '\0';
    printf("[IDGen] generated id=\"%s\"\n", out_id);
}

void rekeygen(const SecretKey *sk_from, const PublicKey *pk_to, int *re_key) {
    // แค่ทำตัวเลข dummy จาก s และ a/b
    *re_key = sk_from->s + pk_to->a + pk_to->b;
    printf("[ReKeyGen] re_key=%d (from s=%d, to pk=(a=%d,b=%d))\n",
           *re_key, sk_from->s, pk_to->a, pk_to->b);
}

int reenc(int ciphertext, int re_key) {
    int c2 = ciphertext + re_key;
    printf("[ReEnc] c=%d, re_key=%d -> c'=%d\n", ciphertext, re_key, c2);
    return c2;
}

// ===== Digital Signature (mock) =====
// ใช้ sk_sign / pk_sign เป็นค่า int ธรรมดา
// เลขจริง ๆ = (c1 + c2 + m_bit + key) mod Q

void sign_data(Ciphertext *ct, int sk_sign) {
    ct->sig = mod_q(ct->c1 + ct->c2 + ct->m_bit + sk_sign);
    printf("[Sign] sig=%d\n", ct->sig);
}

int verify_signature(const Ciphertext *ct, int pk_sign) {
    int expected = mod_q(ct->c1 + ct->c2 + ct->m_bit + pk_sign);
    int ok = (expected == ct->sig);
    printf("[Verify] expected=%d, sig=%d -> %s\n",
           expected, ct->sig, ok ? "OK" : "FAIL");
    return ok;
}





