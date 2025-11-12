// blockchain.c
#include "blockchain.h"

// mod Q แบบง่าย ใช้ Q จาก params.h
static int mod_q_int(int x) {
    int r = x % Q;
    if (r < 0) r += Q;
    return r;
}

// คำนวณแฮช (mock) ของบล็อก = รวมค่าเลขง่าย ๆ mod Q
static int hash_block(const Block *b) {
    int h = b->index + b->prev_hash + b->tx_count;
    for (int i = 0; i < b->tx_count; i++) {
        const Transaction *t = &b->txs[i];
        h += t->slot + t->sm_id + t->type + t->value1 + t->value2 + t->sig;
    }
    return mod_q_int(h);
}

void chain_init(Chain *c) {
    c->block_count = 1;
    Block *gen = &c->blocks[0];
    gen->index = 0;
    gen->prev_hash = 0;
    gen->tx_count = 0;
    gen->hash = hash_block(gen);
    // พิมพ์เพื่อ debug
    printf("[BC] Genesis block created: index=%d, hash=%d\n", gen->index, gen->hash);
}

void chain_new_block(Chain *c) {
    if (c->block_count >= MAX_BLOCKS) return;
    Block *prev = &c->blocks[c->block_count - 1];
    Block *cur  = &c->blocks[c->block_count++];
    cur->index = prev->index + 1;
    cur->prev_hash = prev->hash;
    cur->tx_count = 0;
    cur->hash = hash_block(cur);
    printf("[BC] New block opened: index=%d, prev_hash=%d\n", cur->index, cur->prev_hash);
}

void chain_add_tx(Chain *c, Transaction tx) {
    Block *cur = &c->blocks[c->block_count - 1];

    // ถ้าบล็อกเต็มให้เปิดบล็อกใหม่
    if (cur->tx_count >= MAX_TX_PER_BLOCK) {
        chain_new_block(c);
        cur = &c->blocks[c->block_count - 1];
    }

    cur->txs[cur->tx_count++] = tx;
    cur->hash = hash_block(cur); // อัปเดต hash บล็อกทุกครั้งที่มี tx ใหม่

    // log สั้น ๆ
    printf("[BC] (+TX) block=%d type=%d slot=%d v1=%d v2=%d\n",
           cur->index, tx.type, tx.slot, tx.value1, tx.value2);
}

void chain_print(const Chain *c) {
    printf("\n=== Blockchain (mock) State ===\n");
    for (int i = 0; i < c->block_count; i++) {
        const Block *b = &c->blocks[i];
        printf("[Block %d] prev_hash=%d, tx_count=%d, hash=%d\n",
               b->index, b->prev_hash, b->tx_count, b->hash);
        for (int j = 0; j < b->tx_count; j++) {
            const Transaction *t = &b->txs[j];
            const char *typ = (t->type==TX_FOG_AGG)   ? "FOG_AGG" :
                              (t->type==TX_CC_READ)   ? "CC_READ" :
                              (t->type==TX_DATA_SHARE)? "DATA_SHARE" :
                              (t->type==TX_SM_UPLOAD) ? "SM_UPLOAD" :
                              (t->type==TX_POST_VALID)? "POST_VALID" : "UNKNOWN";
            printf("  - tx[%d]: type=%s slot=%d sm_id=%d v1=%d v2=%d\n",
                   j, typ, t->slot, t->sm_id, t->value1, t->value2);
        }
    }
    printf("=== End of Blockchain ===\n");
}
