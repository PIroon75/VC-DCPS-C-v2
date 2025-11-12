// blockchain.h
#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include "params.h"   // ใช้ค่า Q
#include <stdio.h>

#define MAX_TX_PER_BLOCK 64
#define MAX_BLOCKS       128

// ประเภทธุรกรรม (type) บนเชนจำลอง
typedef enum {
    TX_SM_UPLOAD = 1,   // (ถ้าจะใช้ในอนาคต) SM อัปโหลดค่า
    TX_FOG_AGG   = 2,   // Fog รวมผลสำเร็จ
    TX_CC_READ   = 3,   // CC อ่านผลรวม
    TX_DATA_SHARE= 4,   // แชร์ข้อมูล (ReEnc) ไปยังผู้ใช้ภายนอก
    TX_POST_VALID= 5    // Post-validation (ไว้ Step 8)
} TxType;

// ธุรกรรม 1 รายการบนเชน (ทำให้เรียบง่าย ใช้ int ล้วน)
typedef struct {
    int slot;       // time slot ที่เกิดเหตุการณ์ (1..NUM_TIMESLOTS)
    int sm_id;      // id ของ SM (ถ้าเกี่ยวข้อง, ไม่งั้นใส่ -1)
    int type;       // TxType
    int value1;     // ค่าแนบ เช่น high_count / c'
    int value2;     // ค่าแนบเพิ่มเติม เช่น จำนวน SM ฯลฯ
    int sig;        // ช่องเผื่อ (ยังไม่ใช้) หรือ mock ลงนามธุรกรรม
} Transaction;

// บล็อก 1 ก้อน
typedef struct {
    int index;                         // เลขบล็อก
    int prev_hash;                     // แฮชของบล็อกก่อนหน้า
    int tx_count;                      // จำนวน tx ในบล็อกนี้
    Transaction txs[MAX_TX_PER_BLOCK]; // รายการ tx
    int hash;                          // แฮชบล็อก (mock)
} Block;

// ตัวเชน (โซ่ของบล็อก)
typedef struct {
    int block_count;             // จำนวนบล็อกที่ใช้งาน
    Block blocks[MAX_BLOCKS];    // ที่เก็บบล็อกทั้งหมด
} Chain;

// ฟังก์ชันหลักของเชนจำลอง
void chain_init(Chain *c);               // สร้าง genesis block
void chain_new_block(Chain *c);          // เปิดบล็อกใหม่ (เช่น จบ 1 slot)
void chain_add_tx(Chain *c, Transaction tx);  // เพิ่มธุรกรรม
void chain_print(const Chain *c);        // แสดงเนื้อหาเชน

#endif
