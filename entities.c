// entities.c
#include "entities.h"
#include "params.h"
#include <stdio.h>

// ===== Smart Meter =====
void sm_init(SmartMeter *sm, int id, PublicKey *pk, SecretKey *sk) {
    sm->id = id;
    sm->pk = *pk;
    sm->sk = *sk;

    // สร้าง key สำหรับ signature แบบง่าย
    sm->sign_sk = get_random_int(1, Q - 1);
    sm->sign_pk = sm->sign_sk; // mock: pk = sk
}


double sm_measure_energy(SmartMeter *sm) {
    (void)sm;
    int val_int = get_random_int(0, 2000); // 0-2000 → 0.00-20.00 kWh
    double value = val_int / 100.0;
    return value;
}
Ciphertext sm_encrypt_reading(SmartMeter *sm, double value, double threshold) {
    int bit = (value > threshold) ? 1 : 0;
    Ciphertext ct = enc(&sm->pk, bit);

    // เซ็น ciphertext ด้วย secret key ของ SM
    sign_data(&ct, sm->sign_sk);

    printf("[SM %d] value=%.2f kWh -> bit=%d\n", sm->id, value, bit);
    return ct;
}

// ===== Fog Node =====
void fog_init(FogNode *fog) {
    fog->count = 0;
}

void fog_receive(FogNode *fog, Ciphertext ct, const SmartMeter *sm) {
    // ตรวจลายเซ็นก่อน
    int ok = verify_signature(&ct, sm->sign_pk);
    if (!ok) {
        printf("[Fog] INVALID signature from SM %d -> drop reading\n", sm->id);
        return;
    }

    if (fog->count < 100) {
        fog->ciphertexts[fog->count] = ct;
        fog->count++;
    }
}


// fog_aggregate() = ตอนนี้นับ high_load_meters จาก ct.m_bit (เก็บ plaintext ไว้)
// *** หมายเหตุ: การเก็บ plaintext ใน ciphertext เป็นแค่เพื่อ simulation/demo เท่านั้น ไม่ใช่ระบบปลอดภัยจริง ***
int fog_aggregate(FogNode *fog) {
    if (fog->count == 0) return -1;

    int sum_bits = 0;
    for (int i = 0; i < fog->count; i++) {
        sum_bits += fog->ciphertexts[i].m_bit;
    }

    printf("[Fog] aggregated %d ciphertexts, high_load_meters=%d\n",
           fog->count, sum_bits);

    return sum_bits;
}

// ===== Control Center =====
void cc_init(ControlCenter *cc, PublicKey *pk, SecretKey *sk) {
    cc->pk = *pk;
    cc->sk = *sk;
}

// cc_decrypt_agg() = แสดงผลรวมที่ได้จาก Fog
// ตอนนี้ c แทน "จำนวนมิเตอร์ที่โหลดสูง" โดยตรงแล้ว (high_count)
int cc_decrypt_agg(ControlCenter *cc, int high_count) {
    (void)cc; // ตอนนี้ยังไม่ใช้กุญแจจริง ๆ

    printf("[CC] High-load meters (value > 10 kWh) = %d\n", high_count);
    printf("[CC] Low-load  meters                = %d\n", NUM_METERS - high_count);
    return high_count;
}

