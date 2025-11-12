// params.h
#ifndef PARAMS_H
#define PARAMS_H

// Q และ N = ค่าพารามิเตอร์แบบง่าย ๆ สำหรับเดโม
// ยังไม่ใช่ค่าที่ปลอดภัยจริงในทางคริปโต แค่ใช้จำลองแนวคิด
#define Q 12289
#define N 16
#define NUM_METERS 5   // จำนวน Smart Meter ทั้งหมดในระบบ (เปลี่ยนทีหลังได้)
#define NUM_TIMESLOTS 5      // จำลองทั้งหมดกี่รอบเวลา (time slots)
#define THRESHOLD_KWH 10.0   // ค่าขีดจำกัดโหลดสูง (ใช้ทั้งระบบ)


// ฟังก์ชันสุ่มเลขจำนวนเต็มช่วง [min, max]
// เอาไว้ใช้สร้างค่าต่าง ๆ ในระบบ (เช่น key แบบง่าย ๆ)
int get_random_int(int min, int max);


#endif
