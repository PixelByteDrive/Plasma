/* The C half of main.blood. No headers: clang has no newlib sysroot here. */
typedef struct FILE FILE;
FILE *fopen(const char *, const char *);
int fprintf(FILE *, const char *, ...);
int fclose(FILE *);

/* One byte wide, as libctru's own enums are. */
typedef enum { KIND_NONE = 0, KIND_LAST = 200 } Kind;

static int beside(int lead, int tag, double f) { return lead == 5 && tag == 7 && f == 0.25; }

typedef struct { unsigned char a; } B1;
B1 abi3ds_c_b1(int lead, B1 v, int tag, double f, B1 w) {
    B1 r = { 0 };
    if (beside(lead, tag, f)) { r.a = v.a + w.a; }
    return r;
}
B1 abi3ds_b_b1(int, B1, int, double, B1);

typedef struct { unsigned char a; unsigned char b; unsigned char c; } B3;
B3 abi3ds_c_b3(int lead, B3 v, int tag, double f, B3 w) {
    B3 r = { 0 };
    if (beside(lead, tag, f)) { r.a = v.a + w.a; r.b = v.b + w.b; r.c = v.c + w.c; }
    return r;
}
B3 abi3ds_b_b3(int, B3, int, double, B3);

typedef struct { unsigned short x; unsigned short y; } Touch;
Touch abi3ds_c_touch(int lead, Touch v, int tag, double f, Touch w) {
    Touch r = { 0 };
    if (beside(lead, tag, f)) { r.x = v.x + w.x; r.y = v.y + w.y; }
    return r;
}
Touch abi3ds_b_touch(int, Touch, int, double, Touch);

typedef struct { int a; float b; } Mixed;
Mixed abi3ds_c_mixed(int lead, Mixed v, int tag, double f, Mixed w) {
    Mixed r = { 0 };
    if (beside(lead, tag, f)) { r.a = v.a + w.a; r.b = v.b + w.b; }
    return r;
}
Mixed abi3ds_b_mixed(int, Mixed, int, double, Mixed);

typedef struct { unsigned int a; unsigned int b; unsigned int c; } W3;
W3 abi3ds_c_w3(int lead, W3 v, int tag, double f, W3 w) {
    W3 r = { 0 };
    if (beside(lead, tag, f)) { r.a = v.a + w.a; r.b = v.b + w.b; r.c = v.c + w.c; }
    return r;
}
W3 abi3ds_b_w3(int, W3, int, double, W3);

typedef struct { unsigned long long a; unsigned int b; } Wide;
Wide abi3ds_c_wide(int lead, Wide v, int tag, double f, Wide w) {
    Wide r = { 0 };
    if (beside(lead, tag, f)) { r.a = v.a + w.a; r.b = v.b + w.b; }
    return r;
}
Wide abi3ds_b_wide(int, Wide, int, double, Wide);

typedef struct { unsigned char a[17]; } Odd17;
Odd17 abi3ds_c_odd17(int lead, Odd17 v, int tag, double f, Odd17 w) {
    Odd17 r = { 0 };
    if (beside(lead, tag, f)) { for (int i = 0; i < 17; i++) r.a[i] = v.a[i] + w.a[i]; }
    return r;
}
Odd17 abi3ds_b_odd17(int, Odd17, int, double, Odd17);

typedef struct { unsigned int a[16]; } W16;
W16 abi3ds_c_w16(int lead, W16 v, int tag, double f, W16 w) {
    W16 r = { 0 };
    if (beside(lead, tag, f)) { for (int i = 0; i < 16; i++) r.a[i] = v.a[i] + w.a[i]; }
    return r;
}
W16 abi3ds_b_w16(int, W16, int, double, W16);

typedef struct { unsigned int a[17]; } W17;
W17 abi3ds_c_w17(int lead, W17 v, int tag, double f, W17 w) {
    W17 r = { 0 };
    if (beside(lead, tag, f)) { for (int i = 0; i < 17; i++) r.a[i] = v.a[i] + w.a[i]; }
    return r;
}
W17 abi3ds_b_w17(int, W17, int, double, W17);

typedef struct { float x; } V1;
V1 abi3ds_c_v1(int lead, V1 v, int tag, double f, V1 w) {
    V1 r = { 0 };
    if (beside(lead, tag, f)) { r.x = v.x + w.x; }
    return r;
}
V1 abi3ds_b_v1(int, V1, int, double, V1);

typedef struct { float x; float y; float z; float w; } V4;
V4 abi3ds_c_v4(int lead, V4 v, int tag, double f, V4 w) {
    V4 r = { 0 };
    if (beside(lead, tag, f)) { r.x = v.x + w.x; r.y = v.y + w.y; r.z = v.z + w.z; r.w = v.w + w.w; }
    return r;
}
V4 abi3ds_b_v4(int, V4, int, double, V4);

typedef struct { float v[5]; } V5;
V5 abi3ds_c_v5(int lead, V5 v, int tag, double f, V5 w) {
    V5 r = { 0 };
    if (beside(lead, tag, f)) { for (int i = 0; i < 5; i++) r.v[i] = v.v[i] + w.v[i]; }
    return r;
}
V5 abi3ds_b_v5(int, V5, int, double, V5);

typedef struct { double x; double y; } D2;
D2 abi3ds_c_d2(int lead, D2 v, int tag, double f, D2 w) {
    D2 r = { 0 };
    if (beside(lead, tag, f)) { r.x = v.x + w.x; r.y = v.y + w.y; }
    return r;
}
D2 abi3ds_b_d2(int, D2, int, double, D2);

typedef struct { Kind k; unsigned char n; } Tagged;
Tagged abi3ds_c_tagged(int lead, Tagged v, int tag, double f, Tagged w) {
    Tagged r = { 0 };
    if (beside(lead, tag, f)) { r.k = v.k + w.k; r.n = v.n + w.n; }
    return r;
}
Tagged abi3ds_b_tagged(int, Tagged, int, double, Tagged);

/* One bit per shape, in declaration order, for each wrong answer from Blood. */
unsigned abi3ds_drive(void) {
    unsigned bad = 0;
    { B1 v = { 1 }, w = { 20 }, r = abi3ds_b_b1(5, v, 7, 0.25, w); if (!(r.a == 21)) bad |= 1u << 0; }
    { B3 v = { 1, 2, 3 }, w = { 20, 21, 22 }, r = abi3ds_b_b3(5, v, 7, 0.25, w); if (!(r.a == 21 && r.b == 23 && r.c == 25)) bad |= 1u << 1; }
    { Touch v = { 1, 2 }, w = { 20, 21 }, r = abi3ds_b_touch(5, v, 7, 0.25, w); if (!(r.x == 21 && r.y == 23)) bad |= 1u << 2; }
    { Mixed v = { 1, 2 }, w = { 20, 21 }, r = abi3ds_b_mixed(5, v, 7, 0.25, w); if (!(r.a == 21 && r.b == 23.0)) bad |= 1u << 3; }
    { W3 v = { 1, 2, 3 }, w = { 20, 21, 22 }, r = abi3ds_b_w3(5, v, 7, 0.25, w); if (!(r.a == 21 && r.b == 23 && r.c == 25)) bad |= 1u << 4; }
    { Wide v = { 1, 2 }, w = { 20, 21 }, r = abi3ds_b_wide(5, v, 7, 0.25, w); if (!(r.a == 21 && r.b == 23)) bad |= 1u << 5; }
    { Odd17 v = { { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 } }, w = { { 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36 } }, r = abi3ds_b_odd17(5, v, 7, 0.25, w); if (!(r.a[0] == 21 && r.a[1] == 23 && r.a[2] == 25 && r.a[3] == 27 && r.a[4] == 29 && r.a[5] == 31 && r.a[6] == 33 && r.a[7] == 35 && r.a[8] == 37 && r.a[9] == 39 && r.a[10] == 41 && r.a[11] == 43 && r.a[12] == 45 && r.a[13] == 47 && r.a[14] == 49 && r.a[15] == 51 && r.a[16] == 53)) bad |= 1u << 6; }
    { W16 v = { { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 } }, w = { { 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35 } }, r = abi3ds_b_w16(5, v, 7, 0.25, w); if (!(r.a[0] == 21 && r.a[1] == 23 && r.a[2] == 25 && r.a[3] == 27 && r.a[4] == 29 && r.a[5] == 31 && r.a[6] == 33 && r.a[7] == 35 && r.a[8] == 37 && r.a[9] == 39 && r.a[10] == 41 && r.a[11] == 43 && r.a[12] == 45 && r.a[13] == 47 && r.a[14] == 49 && r.a[15] == 51)) bad |= 1u << 7; }
    { W17 v = { { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 } }, w = { { 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36 } }, r = abi3ds_b_w17(5, v, 7, 0.25, w); if (!(r.a[0] == 21 && r.a[1] == 23 && r.a[2] == 25 && r.a[3] == 27 && r.a[4] == 29 && r.a[5] == 31 && r.a[6] == 33 && r.a[7] == 35 && r.a[8] == 37 && r.a[9] == 39 && r.a[10] == 41 && r.a[11] == 43 && r.a[12] == 45 && r.a[13] == 47 && r.a[14] == 49 && r.a[15] == 51 && r.a[16] == 53)) bad |= 1u << 8; }
    { V1 v = { 1 }, w = { 20 }, r = abi3ds_b_v1(5, v, 7, 0.25, w); if (!(r.x == 21.0)) bad |= 1u << 9; }
    { V4 v = { 1, 2, 3, 4 }, w = { 20, 21, 22, 23 }, r = abi3ds_b_v4(5, v, 7, 0.25, w); if (!(r.x == 21.0 && r.y == 23.0 && r.z == 25.0 && r.w == 27.0)) bad |= 1u << 10; }
    { V5 v = { { 1, 2, 3, 4, 5 } }, w = { { 20, 21, 22, 23, 24 } }, r = abi3ds_b_v5(5, v, 7, 0.25, w); if (!(r.v[0] == 21.0 && r.v[1] == 23.0 && r.v[2] == 25.0 && r.v[3] == 27.0 && r.v[4] == 29.0)) bad |= 1u << 11; }
    { D2 v = { 1, 2 }, w = { 20, 21 }, r = abi3ds_b_d2(5, v, 7, 0.25, w); if (!(r.x == 21.0 && r.y == 23.0)) bad |= 1u << 12; }
    { Tagged v = { 1, 2 }, w = { 20, 21 }, r = abi3ds_b_tagged(5, v, 7, 0.25, w); if (!(r.k == 21 && r.n == 23)) bad |= 1u << 13; }
    return bad;
}

/* Blood-to-C failures in the high half, C-to-Blood bits in the low half; 0 is a pass. */
void abi3ds_report(unsigned failures) {
    FILE *out = fopen("sdmc:/blood-result.txt", "w");
    if (!out) return;
    fprintf(out, "abi failures=%u\n", failures);
    fclose(out);
}
