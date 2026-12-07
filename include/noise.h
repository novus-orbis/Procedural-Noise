#ifndef NOISE_H
#define NOISE_H

#include <float.h>
#include <math.h>
#include <stdint.h>

#define HASH_SCALE (1.0F / 4294967296.0F)

typedef struct {
    float x;
    float y;
} FVec2;

typedef struct {
    int32_t x;
    int32_t y;
} IVec2;

typedef struct {
    uint32_t x;
    uint32_t y;
} UVec2;

typedef struct {
    float x;
    float y;
    float z;
} FVec3;

typedef struct {
    int32_t x;
    int32_t y;
    int32_t z;
} IVec3;

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t z;
} UVec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} FVec4;

typedef struct {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
} IVec4;

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
} UVec4;

static const FVec2 gradients2[] = {
    {         1.0F,          0.0F},
    { 0.923879504F,  0.382683426F},
    { 0.707106769F,  0.707106769F},
    { 0.382683426F,  0.923879504F},
    {         0.0F,          1.0F},
    {-0.382683426F,  0.923879504F},
    {-0.707106769F,  0.707106769F},
    {-0.923879504F,  0.382683426F},
    {        -1.0F,          0.0F},
    {-0.923879504F, -0.382683426F},
    {-0.707106769F, -0.707106769F},
    {-0.382683426F, -0.923879504F},
    {        -0.0F,         -1.0F},
    { 0.382683426F, -0.923879504F},
    { 0.707106769F, -0.707106769F},
    { 0.923879504F, -0.382683426F}
};

static const FVec3 gradients3[] = {
    {          0.0F,           1.0F,          0.0F},
    { -0.260563582F,   0.935483873F,  0.238697588F},
    { 0.0429557748F,   0.870967746F, -0.489458889F},
    {   0.35976994F,   0.806451619F,  0.469256192F},
    { -0.660222113F,   0.741935492F, -0.116783999F},
    {  0.620663881F,   0.677419364F, -0.394815564F},
    { -0.205128416F,   0.612903237F,  0.763067484F},
    { -0.385421783F,    0.54838711F, -0.742106199F},
    {  0.822037041F,   0.483870953F,  0.300206602F},
    { -0.839141607F,   0.419354826F,  0.346385449F},
    {  0.396265298F,   0.354838699F, -0.846795917F},
    {  0.286393374F,   0.290322572F,  0.913067162F},
    { -0.842864692F,   0.225806445F, -0.488457322F},
    {  0.963888168F,   0.161290318F, -0.211908102F},
    { -0.572429955F,  0.0967741907F,  0.814222753F},
    { -0.128443807F,  0.0322580636F, -0.991191983F},
    {  0.764251053F, -0.0322580636F,  0.644111574F},
    {  -0.99445641F, -0.0967741907F, 0.0411238968F},
    {  0.699548721F,  -0.161290318F, -0.696144402F},
    {-0.0449984223F,  -0.225806445F,  0.973132372F},
    { -0.613113046F,  -0.290322572F, -0.734714329F},
    {  0.926578104F,  -0.354838699F,  0.124669768F},
    { -0.745193601F,  -0.419354826F,  0.518486261F},
    {  0.192076787F,  -0.483870953F, -0.853800535F},
    {  0.415754884F,   -0.54838711F,  0.725547731F},
    { -0.752777815F,  -0.612903237F, -0.240156651F},
    {  0.667768478F,  -0.677419364F,  -0.30852598F},
    { -0.258842856F,  -0.741935492F,  0.618491828F},
    { -0.200126857F,  -0.806451619F, -0.556403637F},
    {  0.434929162F,  -0.870967746F,  0.228586569F},
    { -0.341697603F,  -0.935483873F, 0.0900703892F},
    {          0.0F,          -1.0F,         -0.0F}
};

static const FVec4 gradients4[] = {
    { -0.356758714F,  -0.166043326F,   0.515945315F,  -0.760889769F},
    {  0.377225906F,   0.212977737F,  -0.532163262F,   0.727422416F},
    { -0.110554375F,  -0.903578103F,   0.147080943F,   0.386899859F},
    { -0.346090794F,   0.430371195F,    0.64934206F,   0.522835255F},
    {  -0.60970217F,  0.0925798342F,  -0.747365594F,  -0.247258812F},
    {  0.862530589F,  0.0313860252F,   0.499282897F, -0.0759769157F},
    {  0.120678261F,   0.909251571F, -0.0333647095F,  -0.396969974F},
    {  0.482421577F,   -0.49923712F,  -0.519576252F,  -0.498068541F},
    { -0.657603323F,   -0.12344604F,  -0.185957536F,   0.719540656F},
    { -0.900052667F,   0.359706789F,   0.163222328F,  -0.184050724F},
    { 0.0421645679F,  -0.306391776F,   0.950899124F,  0.0117060421F},
    {  0.353664964F,   0.408368379F,  -0.818467379F,   -0.19562082F},
    {  0.444537342F, -0.0622173548F,   0.402345866F,   0.797893047F},
    { -0.380151004F,   0.721930861F,  -0.438583374F,   0.376756757F},
    { -0.496560663F,  -0.735697865F,  -0.285050005F,   -0.36183241F},
    {-0.0045762416F,  -0.588019013F,  -0.739542961F,   0.327549845F},
    {-0.0306771379F,   0.142425269F,  -0.340151906F,  -0.929015934F},
    {  0.767436683F,  -0.491336942F,  -0.215968668F,   0.350694299F},
    {  0.381446868F,   0.782013237F,   0.178168342F,   0.459575474F},
    {  0.383594543F,  -0.781789243F,   0.351150662F,  -0.344026208F},
    { -0.758274138F,  -0.422757685F,    0.47441569F,   0.145691574F},
    {  0.195992678F,   0.415839553F,   0.762512624F,  -0.455234975F},
    {  0.760384619F,   0.292073518F,  -0.156679645F,  -0.558533609F},
    {  0.430151105F,  -0.140812859F,   0.351077855F,  -0.819686592F},
    {  0.899440408F,   0.292099655F,  -0.232396856F,   0.227324471F},
    { 0.0447437316F,  -0.451934665F,  -0.196126044F,   0.869072855F},
    { -0.254013777F,  -0.334753752F,   0.510820568F,   0.749986172F},
    { -0.120496675F,    0.14396517F,  -0.936068118F,   0.297541678F},
    {-0.0495807044F,   0.408362329F,  0.0289247762F,   0.911013365F},
    { -0.307925612F,   0.793714225F,   0.504504979F,  -0.143785551F},
    { -0.571318984F,   0.143291771F,   0.789509058F,  -0.172445878F},
    {  0.374537796F,   0.304288805F,   0.817490339F,   0.314387202F},
    { -0.406288445F,   0.560301781F,   0.121151812F,  -0.711557329F},
    { 0.0228670835F,  -0.569939315F, -0.0626133904F,  -0.818978548F},
    { -0.655198932F,  -0.103405163F,  -0.179450005F,  -0.726511836F},
    {  0.514949739F,  -0.596280038F,   0.515198767F,   0.337412268F},
    { -0.336244106F,  -0.793187737F,   0.419244826F,  -0.286403298F},
    { -0.255810916F,   0.685189784F,  -0.608840823F,  -0.307227194F},
    {-0.0171505511F,  -0.239174604F,  -0.910597086F,  -0.336621821F},
    {  0.556225955F,  -0.179679736F,  -0.801423371F,   0.126682445F},
    {  0.645607829F,   0.671776891F,   0.325921774F,  -0.160253987F},
    { -0.814758837F,  -0.366820812F,  -0.432450712F,   0.120817885F},
    {  0.306179076F,   0.755853653F,  -0.489055216F,   0.309458524F},
    {   0.85973078F,  -0.399313658F,  0.0165963005F,  -0.318019122F},
    {  0.267786741F,  -0.924733937F,  -0.256654263F, -0.0853580609F},
    { -0.784347117F,     0.3916668F,   0.117687307F,   0.466418684F},
    { -0.746752143F,   0.218789428F,  -0.539643645F,   0.321367621F},
    {  0.346735775F,   0.503738165F,   0.242032647F,  -0.753287673F},
    {  -0.24488616F,    0.23397623F,  -0.505218863F,   0.793750465F},
    { -0.464503258F,  -0.693352818F,  -0.287829578F,   0.469736844F},
    { -0.232828215F,   0.860917866F,   0.233889848F,   0.387178212F},
    { -0.404070646F,   0.902622938F, -0.0998079628F,  -0.109713711F},
    { -0.822702944F,  -0.392837286F,   0.170522675F,  -0.373845845F},
    {  0.783735275F,   0.292174488F,   0.308020055F,   0.453339517F},
    {  0.655455768F,   0.671187699F,  -0.314964771F,  -0.143812418F},
    {  0.402751058F,  0.0459246784F,  -0.664708793F,   -0.62757051F},
    {  0.393779278F,  -0.238204554F,   0.783612192F,  -0.417310923F},
    {  0.201713294F,   0.570630074F,  -0.469976455F,  -0.642506957F},
    {  0.844879448F, -0.0825018734F,  -0.464186251F,  -0.252791017F},
    { -0.441045105F, -0.0908542722F,   0.816200137F,   0.361997366F},
    { -0.112762317F,   0.445592284F,   0.888018608F,  0.0124525512F},
    { -0.971695304F, -0.0789825991F,  0.0189693328F,   0.221833736F},
    { -0.739495099F,   0.543334305F,  -0.380016357F,  -0.116286062F},
    { -0.402042985F,  -0.250956208F,  -0.702983558F,   0.530279636F}
};

static inline FVec2 floorfrac2(FVec2 pos, IVec2* ipos) {
    FVec2 floored = (FVec2){floorf(pos.x), floorf(pos.y)};
    *ipos = (IVec2){floored.x, floored.y};
    return (FVec2){pos.x - floored.x, pos.y - floored.y};
}

static inline FVec3 floorfrac3(FVec3 pos, IVec3* ipos) {
    FVec3 floored = (FVec3){floorf(pos.x), floorf(pos.y), floorf(pos.z)};
    *ipos = (IVec3){floored.x, floored.y, floored.z};
    return (FVec3){pos.x - floored.x, pos.y - floored.y, pos.z - floored.z};
}

static inline FVec4 floorfrac4(FVec4 pos, IVec4* ipos) {
    FVec4 floored = (FVec4){floorf(pos.x), floorf(pos.y), floorf(pos.z), floorf(pos.w)};
    *ipos = (IVec4){floored.x, floored.y, floored.z, floored.w};
    return (FVec4){pos.x - floored.x, pos.y - floored.y, pos.z - floored.z, pos.w - floored.w};
}

static inline float smootherstep(float x) {
    return x * x * x * (x * (6.0F * x - 15.0F) + 10.0F);
}

static inline float bilerp(float v00, float v10, float v01, float v11, FVec2 fac) {
    float t0 = v00 + fac.x * (v10 - v00);
    float t1 = v01 + fac.x * (v11 - v01);
    return t0 + fac.y * (t1 - t0);
}

static inline float trilerp(float v000, float v100, float v010, float v110, float v001, float v101, float v011,
                            float v111, FVec3 fac) {
    float t0 = v000 + fac.x * (v100 - v000);
    float t1 = v010 + fac.x * (v110 - v010);
    float t2 = t0 + fac.y * (t1 - t0);

    float t3 = v001 + fac.x * (v101 - v001);
    float t4 = v011 + fac.x * (v111 - v011);
    float t5 = t3 + fac.y * (t4 - t3);

    return t2 + fac.z * (t5 - t2);
}

static inline float quadlerp(float v0000, float v1000, float v0100, float v1100, float v0010, float v1010, float v0110,
                             float v1110, float v0001, float v1001, float v0101, float v1101, float v0011, float v1011,
                             float v0111, float v1111, FVec4 fac) {
    float t0 = trilerp(v0000, v1000, v0100, v1100, v0010, v1010, v0110, v1110, (FVec3){fac.x, fac.y, fac.z});
    float t1 = trilerp(v0001, v1001, v0101, v1101, v0011, v1011, v0111, v1111, (FVec3){fac.x, fac.y, fac.z});
    return t0 + fac.w * (t1 - t0);
}

// hash from https://github.com/skeeto/hash-prospector
static inline uint32_t hash11(uint32_t x) {
    x ^= x >> 16U;
    x *= 0x21F0AAADU;
    x ^= x >> 15U;
    x *= 0xD35A297U;
    x ^= x >> 15U;
    return x;
}

static inline uint32_t hash21(UVec2 pos) {
    return hash11(hash11(pos.x) + pos.y);
}

static inline uint32_t hash31(UVec3 pos) {
    return hash11(hash11(hash11(pos.x) + pos.y) + pos.z);
}

static inline uint32_t hash41(UVec4 pos) {
    return hash11(hash11(hash11(hash11(pos.x) + pos.y) + pos.z) + pos.w);
}

// hash from https://jcgt.org/published/0009/03/02/
static inline UVec2 hash22(UVec2 pos) {
    pos.x = pos.x * 1664525U + 1013904223U;
    pos.y = pos.y * 1664525U + 1013904223U;

    pos.x += pos.y * 1664525U;
    pos.y += pos.x * 1664525U;

    pos.x ^= pos.x >> 16U;
    pos.y ^= pos.y >> 16U;

    pos.x += pos.y * 1664525U;
    pos.y += pos.x * 1664525U;

    pos.x ^= pos.x >> 16U;
    pos.y ^= pos.y >> 16U;

    return pos;
}

// hash from https://jcgt.org/published/0009/03/02/
static inline UVec3 hash33(UVec3 pos) {
    pos.x = pos.x * 1664525U + 1013904223U;
    pos.y = pos.y * 1664525U + 1013904223U;
    pos.z = pos.z * 1664525U + 1013904223U;

    pos.x += pos.y * pos.z;
    pos.y += pos.z * pos.x;
    pos.z += pos.x * pos.y;

    pos.x ^= pos.x >> 16U;
    pos.y ^= pos.y >> 16U;
    pos.z ^= pos.z >> 16U;

    pos.x += pos.y * pos.z;
    pos.y += pos.z * pos.x;
    pos.z += pos.x * pos.y;

    return pos;
}

// hash from https://jcgt.org/published/0009/03/02/
static inline UVec4 hash44(UVec4 pos) {
    pos.x = pos.x * 1664525U + 1013904223U;
    pos.y = pos.y * 1664525U + 1013904223U;
    pos.z = pos.z * 1664525U + 1013904223U;
    pos.w = pos.w * 1664525U + 1013904223U;

    pos.x += pos.y * pos.w;
    pos.y += pos.z * pos.x;
    pos.z += pos.x * pos.y;
    pos.w += pos.y * pos.z;

    pos.x ^= pos.x >> 16U;
    pos.y ^= pos.y >> 16U;
    pos.z ^= pos.z >> 16U;
    pos.w ^= pos.w >> 16U;

    pos.x += pos.y * pos.w;
    pos.y += pos.z * pos.x;
    pos.z += pos.x * pos.y;
    pos.w += pos.y * pos.z;

    return pos;
}

static inline float value2(FVec2 pos) {
    IVec2 ipos;
    FVec2 fpos = floorfrac2(pos, &ipos);

    float v00 = hash21((UVec2){ipos.x, ipos.y}) * HASH_SCALE;
    float v10 = hash21((UVec2){ipos.x + 1, ipos.y}) * HASH_SCALE;
    float v01 = hash21((UVec2){ipos.x, ipos.y + 1}) * HASH_SCALE;
    float v11 = hash21((UVec2){ipos.x + 1, ipos.y + 1}) * HASH_SCALE;

    FVec2 fac = {smootherstep(fpos.x), smootherstep(fpos.y)};

    return bilerp(v00, v10, v01, v11, fac);
}

static inline float value3(FVec3 pos) {
    IVec3 ipos;
    FVec3 fpos = floorfrac3(pos, &ipos);

    float v000 = hash31((UVec3){ipos.x, ipos.y, ipos.z}) * HASH_SCALE;
    float v100 = hash31((UVec3){ipos.x + 1, ipos.y, ipos.z}) * HASH_SCALE;
    float v010 = hash31((UVec3){ipos.x, ipos.y + 1, ipos.z}) * HASH_SCALE;
    float v110 = hash31((UVec3){ipos.x + 1, ipos.y + 1, ipos.z}) * HASH_SCALE;
    float v001 = hash31((UVec3){ipos.x, ipos.y, ipos.z + 1}) * HASH_SCALE;
    float v101 = hash31((UVec3){ipos.x + 1, ipos.y, ipos.z + 1}) * HASH_SCALE;
    float v011 = hash31((UVec3){ipos.x, ipos.y + 1, ipos.z + 1}) * HASH_SCALE;
    float v111 = hash31((UVec3){ipos.x + 1, ipos.y + 1, ipos.z + 1}) * HASH_SCALE;

    FVec3 fac = {smootherstep(fpos.x), smootherstep(fpos.y), smootherstep(fpos.z)};

    return trilerp(v000, v100, v010, v110, v001, v101, v011, v111, fac);
}

static inline float value4(FVec4 pos) {
    IVec4 ipos;
    FVec4 fpos = floorfrac4(pos, &ipos);

    float v0000 = hash41((UVec4){ipos.x, ipos.y, ipos.z, ipos.w}) * HASH_SCALE;
    float v1000 = hash41((UVec4){ipos.x + 1, ipos.y, ipos.z, ipos.w}) * HASH_SCALE;
    float v0100 = hash41((UVec4){ipos.x, ipos.y + 1, ipos.z, ipos.w}) * HASH_SCALE;
    float v1100 = hash41((UVec4){ipos.x + 1, ipos.y + 1, ipos.z, ipos.w}) * HASH_SCALE;
    float v0010 = hash41((UVec4){ipos.x, ipos.y, ipos.z + 1, ipos.w}) * HASH_SCALE;
    float v1010 = hash41((UVec4){ipos.x + 1, ipos.y, ipos.z + 1, ipos.w}) * HASH_SCALE;
    float v0110 = hash41((UVec4){ipos.x, ipos.y + 1, ipos.z + 1, ipos.w}) * HASH_SCALE;
    float v1110 = hash41((UVec4){ipos.x + 1, ipos.y + 1, ipos.z + 1, ipos.w}) * HASH_SCALE;
    float v0001 = hash41((UVec4){ipos.x, ipos.y, ipos.z, ipos.w + 1}) * HASH_SCALE;
    float v1001 = hash41((UVec4){ipos.x + 1, ipos.y, ipos.z, ipos.w + 1}) * HASH_SCALE;
    float v0101 = hash41((UVec4){ipos.x, ipos.y + 1, ipos.z, ipos.w + 1}) * HASH_SCALE;
    float v1101 = hash41((UVec4){ipos.x + 1, ipos.y + 1, ipos.z, ipos.w + 1}) * HASH_SCALE;
    float v0011 = hash41((UVec4){ipos.x, ipos.y, ipos.z + 1, ipos.w + 1}) * HASH_SCALE;
    float v1011 = hash41((UVec4){ipos.x + 1, ipos.y, ipos.z + 1, ipos.w + 1}) * HASH_SCALE;
    float v0111 = hash41((UVec4){ipos.x, ipos.y + 1, ipos.z + 1, ipos.w + 1}) * HASH_SCALE;
    float v1111 = hash41((UVec4){ipos.x + 1, ipos.y + 1, ipos.z + 1, ipos.w + 1}) * HASH_SCALE;

    FVec4 fac = {smootherstep(fpos.x), smootherstep(fpos.y), smootherstep(fpos.z), smootherstep(fpos.w)};

    return quadlerp(v0000, v1000, v0100, v1100, v0010, v1010, v0110, v1110, v0001, v1001, v0101, v1101, v0011, v1011,
                    v0111, v1111, fac);
}

static inline float grad2(uint32_t hash, FVec2 pos) {
    FVec2 grad = gradients2[hash & 15];
    return pos.x * grad.x + pos.y * grad.y;
}

static inline float grad3(uint32_t hash, FVec3 pos) {
    FVec3 grad = gradients3[hash & 31];
    return pos.x * grad.x + pos.y * grad.y + pos.z * grad.z;
}

static inline float grad4(uint32_t hash, FVec4 pos) {
    FVec4 grad = gradients4[hash & 63];
    return pos.x * grad.x + pos.y * grad.y + pos.z * grad.z + pos.w * grad.w;
}

static inline float perlin2(FVec2 pos) {
    IVec2 ipos;
    FVec2 fpos = floorfrac2(pos, &ipos);

    uint32_t h0 = hash21((UVec2){ipos.x, ipos.y});
    uint32_t h1 = hash21((UVec2){ipos.x + 1, ipos.y});
    uint32_t h2 = hash21((UVec2){ipos.x, ipos.y + 1});
    uint32_t h3 = hash21((UVec2){ipos.x + 1, ipos.y + 1});

    float v00 = grad2(h0, (FVec2){fpos.x, fpos.y});
    float v10 = grad2(h1, (FVec2){fpos.x - 1.0F, fpos.y});
    float v01 = grad2(h2, (FVec2){fpos.x, fpos.y - 1.0F});
    float v11 = grad2(h3, (FVec2){fpos.x - 1.0F, fpos.y - 1.0F});

    FVec2 fac = {smootherstep(fpos.x), smootherstep(fpos.y)};

    return bilerp(v00, v10, v01, v11, fac);
}

static inline float perlin3(FVec3 pos) {
    IVec3 ipos;
    FVec3 fpos = floorfrac3(pos, &ipos);

    uint32_t h0 = hash31((UVec3){ipos.x, ipos.y, ipos.z});
    uint32_t h1 = hash31((UVec3){ipos.x + 1, ipos.y, ipos.z});
    uint32_t h2 = hash31((UVec3){ipos.x, ipos.y + 1, ipos.z});
    uint32_t h3 = hash31((UVec3){ipos.x + 1, ipos.y + 1, ipos.z});
    uint32_t h4 = hash31((UVec3){ipos.x, ipos.y, ipos.z + 1});
    uint32_t h5 = hash31((UVec3){ipos.x + 1, ipos.y, ipos.z + 1});
    uint32_t h6 = hash31((UVec3){ipos.x, ipos.y + 1, ipos.z + 1});
    uint32_t h7 = hash31((UVec3){ipos.x + 1, ipos.y + 1, ipos.z + 1});

    float v000 = grad3(h0, (FVec3){fpos.x, fpos.y, fpos.z});
    float v100 = grad3(h1, (FVec3){fpos.x - 1.0F, fpos.y, fpos.z});
    float v010 = grad3(h2, (FVec3){fpos.x, fpos.y - 1.0F, fpos.z});
    float v110 = grad3(h3, (FVec3){fpos.x - 1.0F, fpos.y - 1.0F, fpos.z});
    float v001 = grad3(h4, (FVec3){fpos.x, fpos.y, fpos.z - 1.0F});
    float v101 = grad3(h5, (FVec3){fpos.x - 1.0F, fpos.y, fpos.z - 1.0F});
    float v011 = grad3(h6, (FVec3){fpos.x, fpos.y - 1.0F, fpos.z - 1.0F});
    float v111 = grad3(h7, (FVec3){fpos.x - 1.0F, fpos.y - 1.0F, fpos.z - 1.0F});

    FVec3 fac = {smootherstep(fpos.x), smootherstep(fpos.y), smootherstep(fpos.z)};

    return trilerp(v000, v100, v010, v110, v001, v101, v011, v111, fac);
}

static inline float perlin4(FVec4 pos) {
    IVec4 ipos;
    FVec4 fpos = floorfrac4(pos, &ipos);

    uint32_t h0 = hash41((UVec4){ipos.x, ipos.y, ipos.z, ipos.w});
    uint32_t h1 = hash41((UVec4){ipos.x + 1, ipos.y, ipos.z, ipos.w});
    uint32_t h2 = hash41((UVec4){ipos.x, ipos.y + 1, ipos.z, ipos.w});
    uint32_t h3 = hash41((UVec4){ipos.x + 1, ipos.y + 1, ipos.z, ipos.w});
    uint32_t h4 = hash41((UVec4){ipos.x, ipos.y, ipos.z + 1, ipos.w});
    uint32_t h5 = hash41((UVec4){ipos.x + 1, ipos.y, ipos.z + 1, ipos.w});
    uint32_t h6 = hash41((UVec4){ipos.x, ipos.y + 1, ipos.z + 1, ipos.w});
    uint32_t h7 = hash41((UVec4){ipos.x + 1, ipos.y + 1, ipos.z + 1, ipos.w});
    uint32_t h8 = hash41((UVec4){ipos.x, ipos.y, ipos.z, ipos.w + 1});
    uint32_t h9 = hash41((UVec4){ipos.x + 1, ipos.y, ipos.z, ipos.w + 1});
    uint32_t h10 = hash41((UVec4){ipos.x, ipos.y + 1, ipos.z, ipos.w + 1});
    uint32_t h11 = hash41((UVec4){ipos.x + 1, ipos.y + 1, ipos.z, ipos.w + 1});
    uint32_t h12 = hash41((UVec4){ipos.x, ipos.y, ipos.z + 1, ipos.w + 1});
    uint32_t h13 = hash41((UVec4){ipos.x + 1, ipos.y, ipos.z + 1, ipos.w + 1});
    uint32_t h14 = hash41((UVec4){ipos.x, ipos.y + 1, ipos.z + 1, ipos.w + 1});
    uint32_t h15 = hash41((UVec4){ipos.x + 1, ipos.y + 1, ipos.z + 1, ipos.w + 1});

    float v0000 = grad4(h0, (FVec4){fpos.x, fpos.y, fpos.z, fpos.w});
    float v1000 = grad4(h1, (FVec4){fpos.x - 1.0F, fpos.y, fpos.z, fpos.w});
    float v0100 = grad4(h2, (FVec4){fpos.x, fpos.y - 1.0F, fpos.z, fpos.w});
    float v1100 = grad4(h3, (FVec4){fpos.x - 1.0F, fpos.y - 1.0F, fpos.z, fpos.w});
    float v0010 = grad4(h4, (FVec4){fpos.x, fpos.y, fpos.z - 1.0F, fpos.w});
    float v1010 = grad4(h5, (FVec4){fpos.x - 1.0F, fpos.y, fpos.z - 1.0F, fpos.w});
    float v0110 = grad4(h6, (FVec4){fpos.x, fpos.y - 1.0F, fpos.z - 1.0F, fpos.w});
    float v1110 = grad4(h7, (FVec4){fpos.x - 1.0F, fpos.y - 1.0F, fpos.z - 1.0F, fpos.w});
    float v0001 = grad4(h8, (FVec4){fpos.x, fpos.y, fpos.z, fpos.w - 1.0F});
    float v1001 = grad4(h9, (FVec4){fpos.x - 1.0F, fpos.y, fpos.z, fpos.w - 1.0F});
    float v0101 = grad4(h10, (FVec4){fpos.x, fpos.y - 1.0F, fpos.z, fpos.w - 1.0F});
    float v1101 = grad4(h11, (FVec4){fpos.x - 1.0F, fpos.y - 1.0F, fpos.z, fpos.w - 1.0F});
    float v0011 = grad4(h12, (FVec4){fpos.x, fpos.y, fpos.z - 1.0F, fpos.w - 1.0F});
    float v1011 = grad4(h13, (FVec4){fpos.x - 1.0F, fpos.y, fpos.z - 1.0F, fpos.w - 1.0F});
    float v0111 = grad4(h14, (FVec4){fpos.x, fpos.y - 1.0F, fpos.z - 1.0F, fpos.w - 1.0F});
    float v1111 = grad4(h15, (FVec4){fpos.x - 1.0F, fpos.y - 1.0F, fpos.z - 1.0F, fpos.w - 1.0F});

    FVec4 fac = {smootherstep(fpos.x), smootherstep(fpos.y), smootherstep(fpos.z), smootherstep(fpos.w)};

    return quadlerp(v0000, v1000, v0100, v1100, v0010, v1010, v0110, v1110, v0001, v1001, v0101, v1101, v0011, v1011,
                    v0111, v1111, fac);
}

static inline float simplex2(FVec2 pos) {
#define SKEW_FACTOR 0.366025388F
#define INV_SKEW_FACTOR 0.211324871F
    FVec2 skewed_pos = {pos.x + (pos.x + pos.y) * SKEW_FACTOR, pos.y + (pos.x + pos.y) * SKEW_FACTOR};

    IVec2 vert0;
    FVec2 fpos = floorfrac2(skewed_pos, &vert0);

    IVec2 vert1 = vert0;
    (fpos.x > fpos.y) ? ++vert1.x : ++vert1.y;

    IVec2 vert2 = {vert0.x + 1, vert0.y + 1};

    FVec2 disp0 = {pos.x - (vert0.x - (vert0.x + vert0.y) * INV_SKEW_FACTOR),
                   pos.y - (vert0.y - (vert0.x + vert0.y) * INV_SKEW_FACTOR)};

    FVec2 disp1 = {pos.x - (vert1.x - (vert1.x + vert1.y) * INV_SKEW_FACTOR),
                   pos.y - (vert1.y - (vert1.x + vert1.y) * INV_SKEW_FACTOR)};

    FVec2 disp2 = {pos.x - (vert2.x - (vert2.x + vert2.y) * INV_SKEW_FACTOR),
                   pos.y - (vert2.y - (vert2.x + vert2.y) * INV_SKEW_FACTOR)};

    float t0 = 0.5F - (disp0.x * disp0.x + disp0.y * disp0.y);
    float t1 = 0.5F - (disp1.x * disp1.x + disp1.y * disp1.y);
    float t2 = 0.5F - (disp2.x * disp2.x + disp2.y * disp2.y);

    float contrib0 = (t0 > 0.0F) ? t0 * t0 * t0 * t0 * grad2(hash21((UVec2){vert0.x, vert0.y}), disp0) : 0.0F;
    float contrib1 = (t1 > 0.0F) ? t1 * t1 * t1 * t1 * grad2(hash21((UVec2){vert1.x, vert1.y}), disp1) : 0.0F;
    float contrib2 = (t2 > 0.0F) ? t2 * t2 * t2 * t2 * grad2(hash21((UVec2){vert2.x, vert2.y}), disp2) : 0.0F;

    return 99.0F * (contrib0 + contrib1 + contrib2);
#undef SKEW_FACTOR
#undef INV_SKEW_FACTOR
}

static inline float simplex3(FVec3 pos) {
#define SKEW_FACTOR (1.0F / 3.0F)
#define INV_SKEW_FACTOR (1.0F / 6.0F)
    FVec3 skewed_pos = {pos.x + (pos.x + pos.y + pos.z) * SKEW_FACTOR, pos.y + (pos.x + pos.y + pos.z) * SKEW_FACTOR,
                        pos.z + (pos.x + pos.y + pos.z) * SKEW_FACTOR};

    IVec3 vert0;
    FVec3 fpos = floorfrac3(skewed_pos, &vert0);

    IVec3 vert1;
    IVec3 vert2;
    if (fpos.x > fpos.y) {
        if (fpos.x > fpos.z) {
            vert1 = (IVec3){vert0.x + 1, vert0.y, vert0.z};
            if (fpos.y > fpos.z) {
                vert2 = (IVec3){vert0.x + 1, vert0.y + 1, vert0.z};
            } else {
                vert2 = (IVec3){vert0.x + 1, vert0.y, vert0.z + 1};
            }
        } else {
            vert1 = (IVec3){vert0.x, vert0.y, vert0.z + 1};
            vert2 = (IVec3){vert0.x + 1, vert0.y, vert0.z + 1};
        }
    } else if (fpos.y > fpos.z) {
        vert1 = (IVec3){vert0.x, vert0.y + 1, vert0.z};
        if (fpos.x > fpos.z) {
            vert2 = (IVec3){vert0.x + 1, vert0.y + 1, vert0.z};
        } else {
            vert2 = (IVec3){vert0.x, vert0.y + 1, vert0.z + 1};
        }
    } else {
        vert1 = (IVec3){vert0.x, vert0.y, vert0.z + 1};
        vert2 = (IVec3){vert0.x, vert0.y + 1, vert0.z + 1};
    }

    IVec3 vert3 = {vert0.x + 1, vert0.y + 1, vert0.z + 1};

    FVec3 disp0 = {pos.x - (vert0.x - (vert0.x + vert0.y + vert0.z) * INV_SKEW_FACTOR),
                   pos.y - (vert0.y - (vert0.x + vert0.y + vert0.z) * INV_SKEW_FACTOR),
                   pos.z - (vert0.z - (vert0.x + vert0.y + vert0.z) * INV_SKEW_FACTOR)};

    FVec3 disp1 = {pos.x - (vert1.x - (vert1.x + vert1.y + vert1.z) * INV_SKEW_FACTOR),
                   pos.y - (vert1.y - (vert1.x + vert1.y + vert1.z) * INV_SKEW_FACTOR),
                   pos.z - (vert1.z - (vert1.x + vert1.y + vert1.z) * INV_SKEW_FACTOR)};

    FVec3 disp2 = {pos.x - (vert2.x - (vert2.x + vert2.y + vert2.z) * INV_SKEW_FACTOR),
                   pos.y - (vert2.y - (vert2.x + vert2.y + vert2.z) * INV_SKEW_FACTOR),
                   pos.z - (vert2.z - (vert2.x + vert2.y + vert2.z) * INV_SKEW_FACTOR)};

    FVec3 disp3 = {pos.x - (vert3.x - (vert3.x + vert3.y + vert3.z) * INV_SKEW_FACTOR),
                   pos.y - (vert3.y - (vert3.x + vert3.y + vert3.z) * INV_SKEW_FACTOR),
                   pos.z - (vert3.z - (vert3.x + vert3.y + vert3.z) * INV_SKEW_FACTOR)};

    float t0 = 0.5F - (disp0.x * disp0.x + disp0.y * disp0.y + disp0.z * disp0.z);
    float t1 = 0.5F - (disp1.x * disp1.x + disp1.y * disp1.y + disp1.z * disp1.z);
    float t2 = 0.5F - (disp2.x * disp2.x + disp2.y * disp2.y + disp2.z * disp2.z);
    float t3 = 0.5F - (disp3.x * disp3.x + disp3.y * disp3.y + disp3.z * disp3.z);

    float contrib0 = (t0 > 0.0F) ? t0 * t0 * t0 * t0 * grad3(hash31((UVec3){vert0.x, vert0.y, vert0.z}), disp0) : 0.0F;
    float contrib1 = (t1 > 0.0F) ? t1 * t1 * t1 * t1 * grad3(hash31((UVec3){vert1.x, vert1.y, vert1.z}), disp1) : 0.0F;
    float contrib2 = (t2 > 0.0F) ? t2 * t2 * t2 * t2 * grad3(hash31((UVec3){vert2.x, vert2.y, vert2.z}), disp2) : 0.0F;
    float contrib3 = (t3 > 0.0F) ? t3 * t3 * t3 * t3 * grad3(hash31((UVec3){vert3.x, vert3.y, vert3.z}), disp3) : 0.0F;

    return 108.0F * (contrib0 + contrib1 + contrib2 + contrib3);
#undef SKEW_FACTOR
#undef INV_SKEW_FACTOR
}

static inline float simplex4(FVec4 pos) {
#define SKEW_FACTOR 0.309017003F
#define INV_SKEW_FACTOR 0.138196602F
    FVec4 skewed_pos = {
        pos.x + (pos.x + pos.y + pos.z + pos.w) * SKEW_FACTOR, pos.y + (pos.x + pos.y + pos.z + pos.w) * SKEW_FACTOR,
        pos.z + (pos.x + pos.y + pos.z + pos.w) * SKEW_FACTOR, pos.w + (pos.x + pos.y + pos.z + pos.w) * SKEW_FACTOR};

    IVec4 vert0;
    FVec4 fpos = floorfrac4(skewed_pos, &vert0);

    int rank_x = fpos.x > fpos.w;
    int rank_y = fpos.y > fpos.w;
    int rank_z = fpos.z > fpos.w;

    (fpos.x > fpos.y) ? ++rank_x : ++rank_y;
    (fpos.x > fpos.z) ? ++rank_x : ++rank_z;
    (fpos.y > fpos.z) ? ++rank_y : ++rank_z;

    IVec4 vert1 = vert0;
    if (rank_x == 3) {
        ++vert1.x;
    } else if (rank_y == 3) {
        ++vert1.y;
    } else if (rank_z == 3) {
        ++vert1.z;
    } else {
        ++vert1.w;
    }

    IVec4 vert2 = vert1;
    if (rank_x == 2) {
        ++vert2.x;
    } else if (rank_y == 2) {
        ++vert2.y;
    } else if (rank_z == 2) {
        ++vert2.z;
    } else {
        ++vert2.w;
    }

    IVec4 vert3 = vert2;
    if (rank_x == 1) {
        ++vert3.x;
    } else if (rank_y == 1) {
        ++vert3.y;
    } else if (rank_z == 1) {
        ++vert3.z;
    } else {
        ++vert3.w;
    }

    IVec4 vert4 = {vert0.x + 1, vert0.y + 1, vert0.z + 1, vert0.w + 1};

    FVec4 disp0 = {pos.x - (vert0.x - (vert0.x + vert0.y + vert0.z + vert0.w) * INV_SKEW_FACTOR),
                   pos.y - (vert0.y - (vert0.x + vert0.y + vert0.z + vert0.w) * INV_SKEW_FACTOR),
                   pos.z - (vert0.z - (vert0.x + vert0.y + vert0.z + vert0.w) * INV_SKEW_FACTOR),
                   pos.w - (vert0.w - (vert0.x + vert0.y + vert0.z + vert0.w) * INV_SKEW_FACTOR)};

    FVec4 disp1 = {pos.x - (vert1.x - (vert1.x + vert1.y + vert1.z + vert1.w) * INV_SKEW_FACTOR),
                   pos.y - (vert1.y - (vert1.x + vert1.y + vert1.z + vert1.w) * INV_SKEW_FACTOR),
                   pos.z - (vert1.z - (vert1.x + vert1.y + vert1.z + vert1.w) * INV_SKEW_FACTOR),
                   pos.w - (vert1.w - (vert1.x + vert1.y + vert1.z + vert1.w) * INV_SKEW_FACTOR)};

    FVec4 disp2 = {pos.x - (vert2.x - (vert2.x + vert2.y + vert2.z + vert2.w) * INV_SKEW_FACTOR),
                   pos.y - (vert2.y - (vert2.x + vert2.y + vert2.z + vert2.w) * INV_SKEW_FACTOR),
                   pos.z - (vert2.z - (vert2.x + vert2.y + vert2.z + vert2.w) * INV_SKEW_FACTOR),
                   pos.w - (vert2.w - (vert2.x + vert2.y + vert2.z + vert2.w) * INV_SKEW_FACTOR)};

    FVec4 disp3 = {pos.x - (vert3.x - (vert3.x + vert3.y + vert3.z + vert3.w) * INV_SKEW_FACTOR),
                   pos.y - (vert3.y - (vert3.x + vert3.y + vert3.z + vert3.w) * INV_SKEW_FACTOR),
                   pos.z - (vert3.z - (vert3.x + vert3.y + vert3.z + vert3.w) * INV_SKEW_FACTOR),
                   pos.w - (vert3.w - (vert3.x + vert3.y + vert3.z + vert3.w) * INV_SKEW_FACTOR)};

    FVec4 disp4 = {pos.x - (vert4.x - (vert4.x + vert4.y + vert4.z + vert4.w) * INV_SKEW_FACTOR),
                   pos.y - (vert4.y - (vert4.x + vert4.y + vert4.z + vert4.w) * INV_SKEW_FACTOR),
                   pos.z - (vert4.z - (vert4.x + vert4.y + vert4.z + vert4.w) * INV_SKEW_FACTOR),
                   pos.w - (vert4.w - (vert4.x + vert4.y + vert4.z + vert4.w) * INV_SKEW_FACTOR)};

    float t0 = 0.5F - (disp0.x * disp0.x + disp0.y * disp0.y + disp0.z * disp0.z + disp0.w * disp0.w);
    float t1 = 0.5F - (disp1.x * disp1.x + disp1.y * disp1.y + disp1.z * disp1.z + disp1.w * disp1.w);
    float t2 = 0.5F - (disp2.x * disp2.x + disp2.y * disp2.y + disp2.z * disp2.z + disp2.w * disp2.w);
    float t3 = 0.5F - (disp3.x * disp3.x + disp3.y * disp3.y + disp3.z * disp3.z + disp3.w * disp3.w);
    float t4 = 0.5F - (disp4.x * disp4.x + disp4.y * disp4.y + disp4.z * disp4.z + disp4.w * disp4.w);

    float contrib0 =
        (t0 > 0.0F) ? t0 * t0 * t0 * t0 * grad4(hash41((UVec4){vert0.x, vert0.y, vert0.z, vert0.w}), disp0) : 0.0F;
    float contrib1 =
        (t1 > 0.0F) ? t1 * t1 * t1 * t1 * grad4(hash41((UVec4){vert1.x, vert1.y, vert1.z, vert1.w}), disp1) : 0.0F;
    float contrib2 =
        (t2 > 0.0F) ? t2 * t2 * t2 * t2 * grad4(hash41((UVec4){vert2.x, vert2.y, vert2.z, vert2.w}), disp2) : 0.0F;
    float contrib3 =
        (t3 > 0.0F) ? t3 * t3 * t3 * t3 * grad4(hash41((UVec4){vert3.x, vert3.y, vert3.z, vert3.w}), disp3) : 0.0F;
    float contrib4 =
        (t4 > 0.0F) ? t4 * t4 * t4 * t4 * grad4(hash41((UVec4){vert4.x, vert4.y, vert4.z, vert4.w}), disp4) : 0.0F;

    return 109.0F * (contrib0 + contrib1 + contrib2 + contrib3 + contrib4);
#undef SKEW_FACTOR
#undef INV_SKEW_FACTOR
}

typedef enum { METRIC_EUCLIDEAN, METRIC_SQUARED_EUCLIDEAN, METRIC_TAXICAB, METRIC_CHEBYSHEV } worley_metric;

typedef struct {
    struct {
        float dist;
        float id;
        FVec2 pos;
    } f1;
    struct {
        float dist;
        float id;
        FVec2 pos;
    } f2;
} WorleyResult2;

typedef struct {
    struct {
        float dist;
        float id;
        FVec3 pos;
    } f1;
    struct {
        float dist;
        float id;
        FVec3 pos;
    } f2;
} WorleyResult3;

typedef struct {
    struct {
        float dist;
        float id;
        FVec4 pos;
    } f1;
    struct {
        float dist;
        float id;
        FVec4 pos;
    } f2;
} WorleyResult4;

static inline WorleyResult2 worley2(FVec2 pos, float randomness, worley_metric metric) {
    IVec2 ipos;
    FVec2 fpos = floorfrac2(pos, &ipos);

    WorleyResult2 output = {.f1.dist = FLT_MAX, .f2.dist = FLT_MAX};

    const float scale = randomness * HASH_SCALE;

    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            UVec2 hash = hash22((UVec2){ipos.x + i, ipos.y + j});

            FVec2 feature_pos = {i + hash.x * scale, j + hash.y * scale};

            float dx = feature_pos.x - fpos.x;
            float dy = feature_pos.y - fpos.y;
            float dist;

            switch (metric) {
            case METRIC_EUCLIDEAN:
            case METRIC_SQUARED_EUCLIDEAN:
                dist = dx * dx + dy * dy;
                break;
            case METRIC_TAXICAB:
                dist = fabsf(dx) + fabsf(dy);
                break;
            case METRIC_CHEBYSHEV:
                dist = fmaxf(fabsf(dx), fabsf(dy));
                break;
            }

            if (dist < output.f1.dist) {
                output.f2.dist = output.f1.dist;
                output.f2.id = output.f1.id;
                output.f2.pos = output.f1.pos;

                output.f1.dist = dist;
                output.f1.id = hash.x * HASH_SCALE;
                output.f1.pos = feature_pos;
            } else if (dist < output.f2.dist) {
                output.f2.dist = dist;
                output.f2.id = hash.x * HASH_SCALE;
                output.f2.pos = feature_pos;
            }
        }
    }

    if (metric == METRIC_EUCLIDEAN) {
        output.f1.dist = sqrtf(output.f1.dist);
        output.f2.dist = sqrtf(output.f2.dist);
    }

    output.f1.pos.x += ipos.x;
    output.f1.pos.y += ipos.y;

    output.f2.pos.x += ipos.x;
    output.f2.pos.y += ipos.y;

    return output;
}

static inline WorleyResult3 worley3(FVec3 pos, float randomness, worley_metric metric) {
    IVec3 ipos;
    FVec3 fpos = floorfrac3(pos, &ipos);

    WorleyResult3 output = {.f1.dist = FLT_MAX, .f2.dist = FLT_MAX};

    const float scale = randomness * HASH_SCALE;

    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            for (int k = -1; k <= 1; ++k) {
                UVec3 hash = hash33((UVec3){ipos.x + i, ipos.y + j, ipos.z + k});

                FVec3 feature_pos = {i + hash.x * scale, j + hash.y * scale, k + hash.z * scale};

                float dx = feature_pos.x - fpos.x;
                float dy = feature_pos.y - fpos.y;
                float dz = feature_pos.z - fpos.z;
                float dist;

                switch (metric) {
                case METRIC_EUCLIDEAN:
                case METRIC_SQUARED_EUCLIDEAN:
                    dist = dx * dx + dy * dy + dz * dz;
                    break;
                case METRIC_TAXICAB:
                    dist = fabsf(dx) + fabsf(dy) + fabsf(dz);
                    break;
                case METRIC_CHEBYSHEV:
                    dist = fmaxf(fmaxf(fabsf(dx), fabsf(dy)), fabsf(dz));
                    break;
                }

                if (dist < output.f1.dist) {
                    output.f2.dist = output.f1.dist;
                    output.f2.id = output.f1.id;
                    output.f2.pos = output.f1.pos;

                    output.f1.dist = dist;
                    output.f1.id = hash.x * HASH_SCALE;
                    output.f1.pos = feature_pos;
                } else if (dist < output.f2.dist) {
                    output.f2.dist = dist;
                    output.f2.id = hash.x * HASH_SCALE;
                    output.f2.pos = feature_pos;
                }
            }
        }
    }

    if (metric == METRIC_EUCLIDEAN) {
        output.f1.dist = sqrtf(output.f1.dist);
        output.f2.dist = sqrtf(output.f2.dist);
    }

    output.f1.pos.x += ipos.x;
    output.f1.pos.y += ipos.y;
    output.f1.pos.z += ipos.z;

    output.f2.pos.x += ipos.x;
    output.f2.pos.y += ipos.y;
    output.f2.pos.z += ipos.z;

    return output;
}

static inline WorleyResult4 worley4(FVec4 pos, float randomness, worley_metric metric) {
    IVec4 ipos;
    FVec4 fpos = floorfrac4(pos, &ipos);

    WorleyResult4 output = {.f1.dist = FLT_MAX, .f2.dist = FLT_MAX};

    const float scale = randomness * HASH_SCALE;

    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            for (int k = -1; k <= 1; ++k) {
                for (int l = -1; l <= 1; ++l) {
                    UVec4 hash = hash44((UVec4){ipos.x + i, ipos.y + j, ipos.z + k, ipos.w + l});

                    FVec4 feature_pos = {i + hash.x * scale, j + hash.y * scale, k + hash.z * scale,
                                         l + hash.w * scale};

                    float dx = feature_pos.x - fpos.x;
                    float dy = feature_pos.y - fpos.y;
                    float dz = feature_pos.z - fpos.z;
                    float dw = feature_pos.w - fpos.w;
                    float dist;

                    switch (metric) {
                    case METRIC_EUCLIDEAN:
                    case METRIC_SQUARED_EUCLIDEAN:
                        dist = dx * dx + dy * dy + dz * dz + dw * dw;
                        break;
                    case METRIC_TAXICAB:
                        dist = fabsf(dx) + fabsf(dy) + fabsf(dz) + fabsf(dw);
                        break;
                    case METRIC_CHEBYSHEV:
                        dist = fmaxf(fmaxf(fabsf(dx), fabsf(dy)), fmaxf(fabsf(dz), fabsf(dw)));
                        break;
                    }

                    if (dist < output.f1.dist) {
                        output.f2.dist = output.f1.dist;
                        output.f2.id = output.f1.id;
                        output.f2.pos = output.f1.pos;

                        output.f1.dist = dist;
                        output.f1.id = hash.x * HASH_SCALE;
                        output.f1.pos = feature_pos;
                    } else if (dist < output.f2.dist) {
                        output.f2.dist = dist;
                        output.f2.id = hash.x * HASH_SCALE;
                        output.f2.pos = feature_pos;
                    }
                }
            }
        }
    }

    if (metric == METRIC_EUCLIDEAN) {
        output.f1.dist = sqrtf(output.f1.dist);
        output.f2.dist = sqrtf(output.f2.dist);
    }

    output.f1.pos.x += ipos.x;
    output.f1.pos.y += ipos.y;
    output.f1.pos.z += ipos.z;
    output.f1.pos.w += ipos.w;

    output.f2.pos.x += ipos.x;
    output.f2.pos.y += ipos.y;
    output.f2.pos.z += ipos.z;
    output.f2.pos.w += ipos.w;

    return output;
}

typedef float (*Noise2)(FVec2);
typedef float (*Noise3)(FVec3);
typedef float (*Noise4)(FVec4);

static inline float fbm2(FVec2 pos, int octaves, float lacunarity, float persistence, Noise2 noise2) {
    float result = 0.0F;
    float total_amp = 0.0F;
    float current_amp = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        result += noise2(pos) * current_amp;

        pos.x *= lacunarity;
        pos.y *= lacunarity;

        total_amp += current_amp;
        current_amp *= persistence;
    }

    return result / total_amp;
}

static inline float fbm3(FVec3 pos, int octaves, float lacunarity, float persistence, Noise3 noise3) {
    float result = 0.0F;
    float total_amp = 0.0F;
    float current_amp = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        result += noise3(pos) * current_amp;

        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;

        total_amp += current_amp;
        current_amp *= persistence;
    }

    return result / total_amp;
}

static inline float fbm4(FVec4 pos, int octaves, float lacunarity, float persistence, Noise4 noise4) {
    float result = 0.0F;
    float total_amp = 0.0F;
    float current_amp = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        result += noise4(pos) * current_amp;

        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;
        pos.w *= lacunarity;

        total_amp += current_amp;
        current_amp *= persistence;
    }

    return result / total_amp;
}

static inline float turbulent2(FVec2 pos, int octaves, float lacunarity, float persistence, Noise2 noise2) {
    float result = 0.0F;
    float total_amp = 0.0F;
    float current_amp = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        result += fabsf(noise2(pos)) * current_amp;

        pos.x *= lacunarity;
        pos.y *= lacunarity;

        total_amp += current_amp;
        current_amp *= persistence;
    }

    return result / total_amp;
}

static inline float turbulent3(FVec3 pos, int octaves, float lacunarity, float persistence, Noise3 noise3) {
    float result = 0.0F;
    float total_amp = 0.0F;
    float current_amp = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        result += fabsf(noise3(pos)) * current_amp;

        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;

        total_amp += current_amp;
        current_amp *= persistence;
    }

    return result / total_amp;
}

static inline float turbulent4(FVec4 pos, int octaves, float lacunarity, float persistence, Noise4 noise4) {
    float result = 0.0F;
    float total_amp = 0.0F;
    float current_amp = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        result += fabsf(noise4(pos)) * current_amp;

        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;
        pos.w *= lacunarity;

        total_amp += current_amp;
        current_amp *= persistence;
    }

    return result / total_amp;
}

static inline float hetero_terrain2(FVec2 pos, int octaves, float lacunarity, float persistence, float offset,
                                    Noise2 noise2) {
    float result = noise2(pos) + offset;
    float amplitude = persistence;

    for (int i = 1; i < octaves; ++i) {
        pos.x *= lacunarity;
        pos.y *= lacunarity;

        result += (noise2(pos) + offset) * amplitude * result;

        amplitude *= persistence;
    }

    return result;
}

static inline float hetero_terrain3(FVec3 pos, int octaves, float lacunarity, float persistence, float offset,
                                    Noise3 noise3) {
    float result = noise3(pos) + offset;
    float amplitude = persistence;

    for (int i = 1; i < octaves; ++i) {
        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;

        result += (noise3(pos) + offset) * amplitude * result;

        amplitude *= persistence;
    }

    return result;
}

static inline float hetero_terrain4(FVec4 pos, int octaves, float lacunarity, float persistence, float offset,
                                    Noise4 noise4) {
    float result = noise4(pos) + offset;
    float amplitude = persistence;

    for (int i = 1; i < octaves; ++i) {
        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;
        pos.w *= lacunarity;

        result += (noise4(pos) + offset) * amplitude * result;

        amplitude *= persistence;
    }

    return result;
}

static inline float hybrid_multifract2(FVec2 pos, int octaves, float lacunarity, float persistence, float offset,
                                       Noise2 noise2) {
    float result = 0.0F;
    float weight = 1.0F;
    float amplitude = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        float octave = (noise2(pos) + offset) * amplitude;
        result += octave * weight;

        pos.x *= lacunarity;
        pos.y *= lacunarity;

        weight = fminf(weight * octave, 1.0F);
        amplitude *= persistence;
    }

    return result;
}

static inline float hybrid_multifract3(FVec3 pos, int octaves, float lacunarity, float persistence, float offset,
                                       Noise3 noise3) {
    float result = 0.0F;
    float weight = 1.0F;
    float amplitude = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        float octave = (noise3(pos) + offset) * amplitude;
        result += octave * weight;

        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;

        weight = fminf(weight * octave, 1.0F);
        amplitude *= persistence;
    }

    return result;
}

static inline float hybrid_multifract4(FVec4 pos, int octaves, float lacunarity, float persistence, float offset,
                                       Noise4 noise4) {
    float result = 0.0F;
    float weight = 1.0F;
    float amplitude = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        float octave = (noise4(pos) + offset) * amplitude;
        result += octave * weight;

        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;
        pos.w *= lacunarity;

        weight = fminf(weight * octave, 1.0F);
        amplitude *= persistence;
    }

    return result;
}

static inline float ridged_multi2(FVec2 pos, int octaves, float lacunarity, float persistence, float offset, float gain,
                                  Noise2 noise2) {
    float result = 0.0F;
    float weight = 1.0F;
    float amplitude = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        float octave = offset - fabsf(noise2(pos));
        octave *= octave;
        result += octave * weight * amplitude;

        pos.x *= lacunarity;
        pos.y *= lacunarity;

        weight = fminf(fmaxf(octave * gain, 0.0F), 1.0F);
        amplitude *= persistence;
    }

    return result;
}

static inline float ridged_multi3(FVec3 pos, int octaves, float lacunarity, float persistence, float offset, float gain,
                                  Noise3 noise3) {
    float result = 0.0F;
    float weight = 1.0F;
    float amplitude = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        float octave = offset - fabsf(noise3(pos));
        octave *= octave;
        result += octave * weight * amplitude;

        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;

        weight = fminf(fmaxf(octave * gain, 0.0F), 1.0F);
        amplitude *= persistence;
    }

    return result;
}

static inline float ridged_multi4(FVec4 pos, int octaves, float lacunarity, float persistence, float offset, float gain,
                                  Noise4 noise4) {
    float result = 0.0F;
    float weight = 1.0F;
    float amplitude = 1.0F;

    for (int i = 0; i < octaves; ++i) {
        float octave = offset - fabsf(noise4(pos));
        octave *= octave;
        result += octave * weight * amplitude;

        pos.x *= lacunarity;
        pos.y *= lacunarity;
        pos.z *= lacunarity;
        pos.w *= lacunarity;

        weight = fminf(fmaxf(octave * gain, 0.0F), 1.0F);
        amplitude *= persistence;
    }

    return result;
}

#undef HASH_SCALE

#endif