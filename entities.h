#ifndef ENTITIES_H
#define ENTITIES_H

#include "crypto_core.h"

// Smart Meter
typedef struct {
    int id;
    PublicKey pk;
    SecretKey sk;
    int sign_sk;   // secret key สำหรับเซ็น
    int sign_pk;   // public key สำหรับตรวจ (mock: = sk)
} SmartMeter;

// Fog Node เก็บ Ciphertext แทน int
typedef struct {
    int count;
    Ciphertext ciphertexts[100];
} FogNode;

// Control Center
typedef struct {
    PublicKey pk;
    SecretKey sk;
} ControlCenter;

// Smart Meter
void   sm_init(SmartMeter *sm, int id, PublicKey *pk, SecretKey *sk);
double sm_measure_energy(SmartMeter *sm);
Ciphertext sm_encrypt_reading(SmartMeter *sm, double value, double threshold);

// Fog
void fog_init(FogNode *fog);
void fog_receive(FogNode *fog, Ciphertext ct, const SmartMeter *sm);
int  fog_aggregate(FogNode *fog);


// ฟังก์ชัน Control Center
void cc_init(ControlCenter *cc, PublicKey *pk, SecretKey *sk);
int  cc_decrypt_agg(ControlCenter *cc, int high_count);

#endif
