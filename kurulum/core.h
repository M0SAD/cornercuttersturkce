#include <stdint.h>
#include <stdlib.h>
#include <string.h>
/* ---------- Unity SerializedFile (sürüm 22+) ---------- */
static uint32_t be32(const unsigned char *p) { return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3]; }
static void wbe64(unsigned char *p, uint64_t v) { for (int i = 7; i >= 0; i--) { p[i] = (unsigned char)v; v >>= 8; } }
static int32_t  le32(const unsigned char *p) { int32_t v; memcpy(&v, p, 4); return v; }
static int64_t  le64(const unsigned char *p) { int64_t v; memcpy(&v, p, 8); return v; }

typedef struct { int64_t pid, start; uint32_t size; int cls; size_t tab; } obj_t;
typedef struct { uint64_t doff; int count; obj_t *o; } sfile_t;

static int sf_parse(const buf_t *b, sfile_t *f) {
    const unsigned char *d = b->p;
    if (b->n < 64) return 0;
    uint32_t ver = be32(d + 8);
    if (ver < 22 || ver > 40 || d[16] != 0) return 0;
    uint64_t doff = 0; for (int i = 0; i < 8; i++) doff = (doff << 8) | d[32 + i];
    size_t p = 48;
    while (p < b->n && d[p]) p++;
    p++;              /* unity sürümü */
    p += 4;           /* platform */
    int ett = d[p++]; /* type tree */
    int tc = le32(d + p); p += 4;
    if (tc < 0 || tc > 100000) return 0;
    int *cls = (int *)malloc(sizeof(int) * (tc ? tc : 1));
    for (int i = 0; i < tc; i++) {
        if (p + 40 > b->n) { free(cls); return 0; }
        int cid = le32(d + p); p += 4;
        p += 1 + 2;
        if (cid == 114) p += 16;
        p += 16;
        if (ett) {   /* type tree içeren dosya: blob atla */
            p += 16;
            int32_t ts = le32(d + p); p += 4;
            if (ts) {
                int32_t nodes = le32(d + p), strs = le32(d + p + 4);
                p += 8 + (size_t)nodes * 32 + (size_t)strs;
            }
            int32_t dep = le32(d + p); p += 4 + (size_t)dep * 4;
        }
        cls[i] = cid;
    }
    int oc = le32(d + p); p += 4;
    if (oc <= 0 || oc > 10000000) { free(cls); return 0; }
    f->o = (obj_t *)calloc(oc, sizeof(obj_t));
    for (int i = 0; i < oc; i++) {
        p = (p + 3) & ~(size_t)3;
        if (p + 24 > b->n) { free(cls); free(f->o); return 0; }
        f->o[i].pid = le64(d + p);
        f->o[i].start = le64(d + p + 8);
        f->o[i].size = (uint32_t)le32(d + p + 16);
        int ti = le32(d + p + 20);
        f->o[i].cls = (ti >= 0 && ti < tc) ? cls[ti] : -1;
        f->o[i].tab = p + 8;
        if (doff + f->o[i].start + f->o[i].size > b->n) { free(cls); free(f->o); return 0; }
        p += 24;
    }
    free(cls);
    f->doff = doff; f->count = oc;
    return 1;
}
static obj_t *sf_find(sfile_t *f, int64_t pid) {
    for (int i = 0; i < f->count; i++) if (f->o[i].pid == pid) return &f->o[i];
    return NULL;
}

/* ResourceManager (sınıf 147) içinden "apex/loc/it/<ad>" -> pathID */
typedef struct { char name[64]; int64_t pid; } locent_t;
static int read_container(const buf_t *g, locent_t *ents, int cap) {
    sfile_t f;
    if (!sf_parse(g, &f)) return -1;
    int n = 0;
    for (int i = 0; i < f.count; i++) {
        if (f.o[i].cls != 147) continue;
        const unsigned char *d = g->p + f.doff + f.o[i].start;
        size_t sz = f.o[i].size, p = 4;
        int cnt = le32(d);
        for (int k = 0; k < cnt && p + 4 <= sz; k++) {
            int L = le32(d + p); p += 4;
            if (L < 0 || p + L > sz) break;
            const char *s = (const char *)d + p;
            p = (p + L + 3) & ~(size_t)3;
            int64_t pid = le64(d + p + 4); p += 12;
            if (L > 12 && !memcmp(s, "apex/loc/it/", 12) && L - 12 < 63 && n < cap) {
                memcpy(ents[n].name, s + 12, L - 12); ents[n].name[L - 12] = 0;
                ents[n].pid = pid; n++;
            }
        }
        break;
    }
    free(f.o);
    return n;
}
static int cmp_start(const void *a, const void *b) {
    const obj_t *x = *(const obj_t * const *)a, *y = *(const obj_t * const *)b;
    return x->start < y->start ? -1 : x->start > y->start;
}
/* TextAsset ham verisi: m_Name + m_Script (her biri uzunluk + bayt + 4'e hizalama) */
static size_t ta_size(const char *name, size_t textlen) {
    size_t a = strlen(name), r = 4 + a + ((4 - a % 4) % 4);
    return r + 4 + textlen + ((4 - textlen % 4) % 4);
}
static unsigned char *ta_write(unsigned char *o, const char *name, const unsigned char *t, size_t tl) {
    int32_t a = (int32_t)strlen(name);
    memcpy(o, &a, 4); o += 4; memcpy(o, name, a); o += a;
    while (a % 4) { *o++ = 0; a++; }
    int32_t b = (int32_t)tl;
    memcpy(o, &b, 4); o += 4; memcpy(o, t, tl); o += tl;
    while (b % 4) { *o++ = 0; b++; }
    return o;
}

/* ---------- global-metadata.dat: dil adı ---------- */
/* durum: 1 = İtalyanca (yamasız), 2 = Türkçe (yamalı), 0 = tanınmadı */
static int meta_patch(buf_t *m, int apply) {
    unsigned char *d = m->p;
    if (m->n < 64 || le32(d) != (int32_t)0xFAB11BAF) return 0;
    uint32_t to = (uint32_t)le32(d + 8), cnt = (uint32_t)le32(d + 16), dofs = (uint32_t)le32(d + 20);
    if ((uint64_t)to + (uint64_t)cnt * 4 > m->n || cnt < 2 || dofs >= m->n) return 0;
    const char *A1 = "Italiano", *B1 = "T\xC3\xBCrk\xC3\xA7" "e";   /* ikisi de 8 bayt */
    const char *A2 = "italian",  *B2 = "turkish";                  /* ikisi de 7 bayt */
    int has_it = 0, has_tr = 0;
    for (uint32_t i = 0; i + 1 < cnt; i++) {
        uint32_t s = (uint32_t)le32(d + to + i * 4), e = (uint32_t)le32(d + to + (i + 1) * 4);
        if (e < s || (uint64_t)dofs + e > m->n) continue;
        unsigned char *lit = d + dofs + s; uint32_t L = e - s;
        if (L == 8 && !memcmp(lit, A1, 8)) { has_it = 1; if (apply) memcpy(lit, B1, 8); }
        else if (L == 8 && !memcmp(lit, B1, 8)) has_tr = 1;
        else if (L == 7 && !memcmp(lit, A2, 7)) { if (apply) memcpy(lit, B2, 7); }
    }
    if (has_it) return 1;
    if (has_tr) return 2;
    return 0;
}


/* yamalı resources.assets içeriğini üretir. dönüş: eşleşen dosya sayısı (<=0 hata) */
static int build_resources(const buf_t *ra_, const buf_t *gg_, unsigned char **out_nb, size_t *out_total) {
    buf_t ra = *ra_, gg = *gg_;
    locent_t ents[128];
    int ne = read_container(&gg, ents, 128);
    sfile_t f;
    if (ne <= 0 || !sf_parse(&ra, &f)) return -1;
    int *map = (int *)malloc(sizeof(int) * f.count);
    for (int i = 0; i < f.count; i++) map[i] = -1;
    int matched = 0;
    for (int k = 0; k < PAYLOAD_COUNT; k++)
        for (int e = 0; e < ne; e++) {
            if (strcmp(ents[e].name, PAYLOAD[k].name)) continue;
            obj_t *o = sf_find(&f, ents[e].pid);
            if (o && o->cls == 49) { map[o - f.o] = k; matched++; }
        }
    if (matched == 0) { free(map); free(f.o); return 0; }
    size_t cap = (size_t)f.doff;
    for (int i = 0; i < f.count; i++)
        cap += (map[i] >= 0 ? ta_size(PAYLOAD[map[i]].name, PAYLOAD[map[i]].size) : f.o[i].size) + 8;
    unsigned char *nb = (unsigned char *)calloc(1, cap);
    if (!nb) { free(map); free(f.o); return -2; }
    memcpy(nb, ra.p, (size_t)f.doff);
    obj_t **ord = (obj_t **)malloc(sizeof(obj_t *) * f.count);
    for (int i = 0; i < f.count; i++) ord[i] = &f.o[i];
    qsort(ord, f.count, sizeof *ord, cmp_start);
    size_t pos = 0;
    unsigned char *base = nb + f.doff;
    for (int j = 0; j < f.count; j++) {
        obj_t *o = ord[j];
        int k = map[o - f.o];
        while (pos % 8) base[pos++] = 0;
        size_t s;
        if (k >= 0) {
            unsigned char *e = ta_write(base + pos, PAYLOAD[k].name, PAYLOAD[k].data, PAYLOAD[k].size);
            s = (size_t)(e - (base + pos));
        } else {
            s = o->size;
            memcpy(base + pos, ra.p + f.doff + o->start, s);
        }
        int64_t st = (int64_t)pos; uint32_t sz32 = (uint32_t)s;
        memcpy(nb + o->tab, &st, 8);
        memcpy(nb + o->tab + 8, &sz32, 4);
        pos += s;
    }
    *out_total = (size_t)f.doff + pos;
    wbe64(nb + 24, (uint64_t)*out_total);
    free(ord); free(map); free(f.o);
    *out_nb = nb;
    return matched;
}
