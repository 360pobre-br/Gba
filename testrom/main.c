/* ROM de teste propria do GBA Emulator (homebrew, dominio do projeto).
 * Roda autotestes e depois um mini jogo: pegue as moedas. */
#include "../core/font.h"

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
#define R16(a) (*(volatile u16*)(a))
#define R32(a) (*(volatile u32*)(a))
#define REG(o) R16(0x04000000 + (o))
#define PAL    ((volatile u16*)0x05000000)
#define VRAM   ((volatile u16*)0x06000000)
#define OAM    ((volatile u16*)0x07000000)
#define SRAM   ((volatile u8*)0x0E000000)

__attribute__((used)) const char save_tag[] = "SRAM_V113";

extern int arm_alu_test(void);

static int swi_div(int a, int b) {
    register int r0 asm("r0") = a; register int r1 asm("r1") = b;
    asm volatile("swi 6" : "+r"(r0), "+r"(r1) : : "r2", "r3", "memory");
    return r0;
}
static int swi_sqrt(int a) {
    register int r0 asm("r0") = a;
    asm volatile("swi 8" : "+r"(r0) : : "r1", "r2", "r3", "memory");
    return r0;
}
static void swi_copy(int n, const void* s, void* d, u32 c) {
    register const void* r0 asm("r0") = s; register void* r1 asm("r1") = d; register u32 r2 asm("r2") = c;
    if (n == 0x0B) asm volatile("swi 0x0B" : "+r"(r0), "+r"(r1), "+r"(r2) : : "r3", "memory");
    else           asm volatile("swi 0x11" : "+r"(r0), "+r"(r1), "+r"(r2) : : "r3", "memory");
}
static void vsync(void) { asm volatile("swi 5" : : : "r0", "r1", "r2", "r3", "memory"); }

static void text(int x, int y, const char* s) {
    volatile u16* map = (volatile u16*)0x0600F800;   /* screenblock 31 */
    for (; *s; s++, x++) map[y * 32 + x] = (u16)(*s - 32);
}
static void number(int x, int y, u32 v) {
    char b[7]; int i;
    b[6] = 0;
    for (i = 5; i >= 0; i--) { int q = swi_div((int)v, 10); b[i] = (char)('0' + (v - q * 10)); v = q; }
    text(x, y, b);
}

static void load_font(void) {
    volatile u32* tiles = (volatile u32*)0x06000000;
    int c, y, x;
    for (c = 0; c < 64; c++)
        for (y = 0; y < 8; y++) {
            u32 row = 0;
            for (x = 0; x < 5; x++)
                if (y < 7 && (font5x7[c][y] & (0x10 >> x))) row |= 1u << ((x + 1) * 4);
            tiles[c * 8 + y] = row;
        }
}

static const u8 lz_data[] __attribute__((aligned(4))) = { 0x10, 12, 0, 0, 0x10, 'A', 'B', 'C', 0x60, 0x02 };

static u32 selftest(void) {
    u32 fail = 0, i;
    static u32 src[4], dst[4];
    volatile u32 a = 1000, b = 7;
    if (arm_alu_test()) fail |= 1;
    if (a * b != 7000 || (int)(a - 2000) >> 3 != -125) fail |= 2;           /* THUMB */
    if (swi_div(-100, 7) != -14 || swi_sqrt(144 * 144) != 144) fail |= 4;   /* BIOS */
    for (i = 0; i < 4; i++) { src[i] = 0x1234 + i; dst[i] = 0; }
    R32(0x040000D4) = (u32)src; R32(0x040000D8) = (u32)dst; R32(0x040000DC) = 0x84000004;
    if (dst[3] != 0x1237) fail |= 8;                                        /* DMA */
    dst[3] = 0;
    swi_copy(0x0B, src, dst, 0x04000004);
    if (dst[3] != 0x1237) fail |= 16;                                       /* CpuSet */
    swi_copy(0x11, lz_data, dst, 0);
    if (dst[0] != 0x41434241u || dst[2] != 0x43424143u) fail |= 32;         /* LZ77 */
    REG(0x100) = 0; REG(0x102) = 0x80;
    REG(0x104) = 0; REG(0x106) = 0x84;
    for (i = 0; i < 20000; i++) asm volatile("");
    if (REG(0x104) < 1) fail |= 64;                                         /* timers */
    REG(0x102) = 0; REG(0x106) = 0;
    vsync(); i = REG(6); if (i < 160) fail |= 128;                          /* IRQ VBlank */
    SRAM[1] = 0x5A; if (SRAM[1] != 0x5A) fail |= 256;                       /* save */
    return fail;
}

static const u32 ball[8] = { 0x00111100, 0x01111110, 0x11211111, 0x12111111,
                             0x11111111, 0x11111111, 0x01111110, 0x00111100 };

int main(void) {
    u32 fail, score = 0, best, rnd = 12345;
    int x = 116, y = 90, cx = 180, cy = 90, i;

    PAL[0] = 0x2842; PAL[1] = 0x7FFF;
    PAL[257] = 0x02FF; PAL[258] = 0x7FFF;      /* jogador: amarelo */
    PAL[273] = 0x03E0; PAL[274] = 0x7FFF;      /* moeda: verde */
    load_font();
    for (i = 0; i < 1024; i++) ((volatile u16*)0x0600F800)[i] = 0;
    for (i = 0; i < 8; i++) ((volatile u32*)0x06010000)[i] = ball[i];
    for (i = 0; i < 128; i++) OAM[i * 4] = 0x0200;

    REG(0x008) = 31 << 8;
    REG(0x000) = 0x1140;                       /* modo 0, BG0, sprites 1D */
    REG(0x004) = 0x0008;
    REG(0x200) = 1; REG(0x208) = 1;

    REG(0x084) = 0x80; REG(0x080) = 0x2277; REG(0x082) = 2;

    fail = selftest();
    R32(0x02000000) = 0x600D0000u | fail;

    if (SRAM[0] == 0xFF) SRAM[0] = 0;
    best = SRAM[0];

    text(6, 1, "GBA EMULATOR TEST");
    {
        static const char* names[9] = { "ARM", "THUMB", "BIOS", "DMA", "CPUSET", "LZ77", "TIMER", "IRQ", "SAVE" };
        for (i = 0; i < 9; i++) {
            static const u8 cols[9] = { 0, 10, 20, 0, 10, 20, 0, 10, 20 };
            static const u8 rows[9] = { 3, 3, 3, 4, 4, 4, 5, 5, 5 };
            int col = cols[i], row = rows[i];
            text(col, row, names[i]);
            text(col + 7, row, (fail >> i) & 1 ? "X" : "OK");
        }
    }
    text(1, 17, "DIRECIONAL: ANDAR  A: SOM");
    text(1, 7, "PONTOS"); text(16, 7, "RECORDE");

    for (;;) {
        u16 k;
        int dx, dy;
        vsync();
        k = (u16)(~REG(0x130) & 0x3FF);
        if ((k & 16) && x < 232) x += 2;
        if ((k & 32) && x > 0) x -= 2;
        if ((k & 64) && y > 66) y -= 2;
        if ((k & 128) && y < 126) y += 2;
        dx = x - cx; dy = y - cy;
        rnd = rnd * 1103515245u + 12345u;
        if (dx > -8 && dx < 8 && dy > -8 && dy < 8) {
            score++;
            cx = 8 + ((rnd >> 16) & 127) + ((rnd >> 8) & 63);
            cy = 68 + ((rnd >> 20) & 31) + ((rnd >> 4) & 15);
            REG(0x068) = 0xF180; REG(0x06C) = 0x8000 | 1750;
            if (score > best && score < 255) { best = score; SRAM[0] = (u8)best; }
        }
        if (k & 1) { REG(0x068) = 0xF280; REG(0x06C) = 0x8000 | 1600; }
        OAM[0] = (u16)y; OAM[1] = (u16)x; OAM[2] = 0;
        OAM[4] = (u16)cy; OAM[5] = (u16)cx; OAM[6] = 0x1000;
        number(8, 7, score); number(24, 7, best);
        R32(0x02000004) = (u32)x;
    }
}
