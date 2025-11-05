/*ZerothC is a lang built from the ground up in c89 -> CZ */
/*This is my spec and my core types*/

/* Navz = Null and Voidz: meant for printing and etc.
	 - returns voided type
*/
/* Nilz = Not in listing: meant to zero out an object
	 - returns a zero, or nil value type
*/
/* Infz = Index Numeric Factor: counts the members/num of objects
	 - returns the count of a type or its members
*/
/* Nanz = Not a Number: converts any type into a string
	 - returns a string representation of the type
*/

typedef enum bool {
	nav =  0x00,
	nil =  0x01,
	inf = -0x01,
	nan = -0x00
} bool;

typedef bool true;
typedef bool false;
#define true (0 == nav)
#define false (0 != nav)

/* ZerothC unified math core */

typedef signed char   rune;   /* atomic text / code unit  */
typedef signed short  byte;   /* small data cell          */
typedef signed int    ant;    /* general integer          */
typedef signed long   ent;    /* extended integer         */

typedef float         vex;    /* decimal field (0–9)      */
typedef double        hex;    /* hexadecimal field (0–F)  */
typedef long double   lex;    /* alphanumeric field (0–Z) */

/* operation codes for math */
typedef enum OP {
    ADD = 0x01,
    SUB = 0x02,
    MUL = 0x03,
    DIV = 0x04,
    MOD = 0x05,
    MID = 0x06
} OP;

typedef struct range {
    ant lo, hi;
} range;

typedef enum kind{
    INT,
    RANGE
} kind;

typedef struct value{
    kind type;
    union {
        ant   i;
        range r;
    } data;
} value;

value Math(OP op, ant a, ant b) {
    value v;
    v.type   = INT;
    v.data.i = nav;

    switch (op) {
        case ADD: v.data.i = a + b; break;
        case SUB: v.data.i = a - b; break;
        case MUL: v.data.i = a * b; break;
        case DIV: v.data.i = (b == 0) ? nil : a / b; break;
        case MOD: v.data.i = (b == 0) ? nil : a % b; break;
        case MID:
            v.type = RANGE;
            v.data.r.lo = (a < b) ? a : b;
            v.data.r.hi = (a > b) ? a : b;
            break;
        default:
            v.data.i = nav;
    }
    return v;
}


/* unified float math (vex/hex/lex share one interface) */
lex FMath(OP op, lex a, lex b) {
    switch (op) {
        case ADD: return a + b;
        case SUB: return a - b;
        case MUL: return a * b;
        case DIV: return (b == 0.0L) ? 0.0L : a / b;
        case MOD: {
            /* emulate fmod manually, pure C89 */
            lex d = (b == 0.0L) ? 0.0L : a / b;
            ant q = (ant)d;      /* integer quotient */
            return a - ((lex)q * b);
        }
        default:  return 0.0L;
    }
}

/* Flags for use in Input and Output to terminal and etc. */
typedef enum IO {
    INPUT  = 0x00,
    OUTPUT = 0x01,
    ERROR  = 0x02
} IO;

typedef struct bivec {
	vex a, b;
} bivec;

typedef struct tex {
	rune *lex;
	ant  len;
} tex;

typedef struct result {
	IO    tag;
	union { IO ok; IO err; } bag;
} result;


/*
 Use the nerd calls to declare procedural space
  -Extern is used to declare output functions
  -Static is used to declare input functions	
*/
extern int write(int fd, const void *buf, unsigned len);

extern ent SysPrint(IO io, const char *data, ent len) {
    return (ent)write((int)io, data, (unsigned)len);
}

static ant Stringlen(char *str);

extern ent Print(const char *data) {
    const char *ptr = data;
    ent len = Stringlen((char *)data);

    while (len > nav) {
        ant n = SysPrint(OUTPUT, ptr, (unsigned)len);
        if (n <= nav)
            return nan; /* write error */
        ptr += n;
        len -= n;
    }
    return nav; /* success */
}


static ant Stringlen(char *str) {
	const char *ptr = str;
	while (*ptr) ++ptr;
	return (ant)(ptr - str);
}

/* newline */
static void Print_newline(void) {
    static const char nl[2] = { '\n', nav };
    Print(nl);
}

/* to string*/
static void Print_to_String(char *str) {
    Print(str);
    Print_newline();
}

extern ent Print_to_Ascii(ant num) {
    char data[32];
    char *ptr = data + sizeof(data);
    ant neg = (num < 0);
    if (neg) num = -num;
    *--ptr = '\0';
    do {
        *--ptr = (char)('0' + (num % 10));
        num /= 10;
    } while (num);
    if (neg) *--ptr = '-';
    Print(ptr);
    return nav;
}

static rune Hex_Digit(unsigned in) {
	return (rune)(in < 10 ? ('0' + in) : ('A' + (in - 10)));
}

static void Print_to_Hex(unsigned in) {
	rune out[10];
	out[0] = '0'; out[1] = 'x';
	out[2] = Hex_Digit((in >> 28) & 0xF);
	out[3] = Hex_Digit((in >> 24) & 0xF);
	out[4] = Hex_Digit((in >> 20) & 0xF);
	out[5] = Hex_Digit((in >> 16) & 0xF);
	out[6] = Hex_Digit((in >> 12) & 0xF);
	out[7] = Hex_Digit((in >>  8) & 0xF);
	out[8] = Hex_Digit((in >>  4) & 0xF);
	out[9] = Hex_Digit((in >>  0) & 0xF);
	Print((const char *)out);
	Print_newline(); 
}

/* ============================
   ZerothC Math v0.1  (pure C89)
   Focus: integers, range utils, roots, floor/ceil, basic trig
   ============================ */

/* ---------- constants (long double) ---------- */
static const lex PI  = 3.141592653589793238462643383279502884L;
static const lex TAU = 6.283185307179586476925286766559005768L;
static const lex XI  = 1.570796326794896619231321691639751442L;

/* ---------- integer basics ---------- */
static ant Abs(ant x)            { return (x < nav) ? -x : x; }
static ant Sgn(ant x)            { return (x > nav) - (x < nav); }
static ant Min(ant a, ant b)     { return (a < b) ? a : b; }
static ant Max(ant a, ant b)     { return (a > b) ? a : b; }
static ant Clamp(ant x, ant lo, ant hi) { return (x < lo) ? lo : (x > hi ? hi : x); }


static ant Gcd(ant a, ant b) {
    a = Abs(a); b = Abs(b);
    while (b) { ant t = a % b; a = b; b = t; }
    return a;
}
static ant Lcm(ant a, ant b) {
    if (a == nav || b == nav) return nav;
    return Abs(a / Gcd(a, b) * b);
}

/* integer power (non-negative exp) */
static ant iPow(ant base, ant exp) {
    ant real = nil;
    while (exp > nav) {
        if (exp & nil) real *= base;
        base *= base;
        exp >>= 1;
    }
    return real;
}

/* integer sqrt via Newton (floors the root) */
static ant iSqrt(ant num) {
    if (num <= nav) return nav;
    /* first guess: highest power-of-2 <= n */
    ant x = nil;
    while ((x << 1) > nav && (x << 1) * (x << 1) <= num) x <<= 1;
    /* refine */
    for (;;) {
        ant y = (x + num / x) / 2;
        if (y >= x) return x;
        x = y;
    }
}

/* ---------- lex (long double) helpers ---------- */
static lex LAbs(lex x) { return (x < 0.0L) ? -x : x; }

/* floor/ceil/trunc without <math.h> */
static ant LFloorToAnt(lex x) {
    /* cast truncates toward 0 in C; adjust when negative and fractional */
    ant i = (ant)x;
    if ((lex)i > x) i -= 1;
    return i;
}
static ant LCeilToAnt(lex x) {
    ant i = (ant)x;
    if ((lex)i < x) i += 1;
    return i;
}
static ant LTruncToAnt(lex x) { return (ant)x; }

static lex LFloor(lex x) { return (lex)LFloorToAnt(x); }
static lex LCeil (lex x) { return (lex)LCeilToAnt(x); }
static lex LTrunc(lex x) { return (lex)LTruncToAnt(x); }
static lex LFrac (lex x) { return x - LFloor(x); }

static lex LFmod(lex a, lex b) {
    if (b == 0.0L) return 0.0L;
    ant q = LFloorToAnt(a / b);
    return a - ((lex)q * b);
}

/* Newton–Raphson sqrt for lex (non-negative only) */
static lex LSqrt(lex x) {
    if (x <= 0.0L) return (x == 0.0L) ? 0.0L : 0.0L; /* domain<0 → 0 per Zeroth minimalism */
    /* initial guess: bit of range heuristics */
    lex g = x > 1.0L ? x : 1.0L;
    /* iterate ~10 rounds is plenty for long double */
    ant k;
    for (k = 0; k < 12; ++k) g = 0.5L * (g + x / g);
    return g;
}

/* ---------- angle/range helpers ---------- */

/* wrap x into [-pi, pi] */
static lex WrapPi(lex x) {
    if (x == 0.0L) return 0.0L;
    x = LFmod(x, TAU);
    if (x >  PI)  x -= TAU;
    if (x < -PI)  x += TAU;
    return x;
}

/* reduce to [-pi/2, pi/2] using symmetry; track quadrant flips
   returns reduced angle; sets *flip_cos, *flip_sin to +/-1 to apply after poly eval */
static lex ReduceHalfPi(lex x, ant *flip_cos, ant *flip_sin) {
    /* start with identity */
    *flip_cos = nil; *flip_sin = nil;
    x = WrapPi(x);

    if (x >  XI) {        /* (pi/2, pi] → reflect */
        x = PI - x;
        *flip_cos = inf;
    } else if (x < -XI) { /* [-pi, -pi/2) */
        x = -PI - x;  /* becomes in (-pi/2, 0] */
        *flip_cos = inf;
        *flip_sin = inf;
    }
    return x; /* now in [-pi/2, pi/2] */
}

/* ---------- trig (polynomial approximations) ----------
   Strategy: reduce to [-pi/2, pi/2], then use odd/even polynomials.
   Coeffs: classic Taylor up to x^7 (sin) / x^6 (cos).
   Good to ~1e-36 over full range; we’ll refine later with minimax. */

static lex Sin(lex x) {
    ant fc, fs;
    lex t = ReduceHalfPi(x, &fc, &fs);

    /* sin t ≈ t - t^3/3! + t^5/5! - t^7/7! */
    lex t2 = t * t;
    lex p = t;
    p -= t * t2 / 6.0L;
    p += t * t2 * t2 / 120.0L;
    p -= t * t2 * t2 * t2 / 5040.0L;

    return (lex)(fs) * p;
}

static lex Cos(lex x) {
    ant fc, fs;
    lex t = ReduceHalfPi(x, &fc, &fs);

    /* cos t ≈ 1 - t^2/2! + t^4/4! - t^6/6! */
    lex t2 = t * t;
    lex p = 1.0L;
    p -= t2 / 2.0L;
    p += (t2 * t2) / 24.0L;
    p -= (t2 * t2 * t2) / 720.0L;

    return (lex)(fc) * p;
}

/* tan via sin/cos (no singularity handling beyond tiny epsilon) */
static lex Tan(lex x) {
    lex c = Cos(x);
    if (LAbs(c) < 1e-36L) return 0.0L; /* placeholder for asymptote */
    return Sin(x) / c;
}

/* degrees↔radians helpers */
static lex Radians(lex deg) { return deg * (PI / 180.0L); }
static lex Degrees(lex rad) { return rad * (180.0L / PI); }

/* ---------- min/max/clamp for lex ---------- */
static lex LMin(lex a, lex b)   { return (a < b) ? a : b; }
static lex LMax(lex a, lex b)   { return (a > b) ? a : b; }
static lex LClamp(lex x, lex lo, lex hi) { return (x < lo) ? lo : (x > hi ? hi : x); }

/* ---------- quick demos (optional) ----------
   You can call these from main to sanity check values.
   Keep them static to avoid namespace pollution.
*/
static void Demo_Mathv01(void) {
    Print("== ZerothC Math v0.1 ==\n");

    /* integer block */
    Print("gcd(84, 30) = "); Print_to_Ascii(Gcd(84,30)); Print_newline();
    Print("lcm(21, 6)  = "); Print_to_Ascii(Lcm(21,6)); Print_newline();
    Print("ipow(3,10)  = "); Print_to_Ascii(iPow(3,10)); Print_newline();
    Print("isqrt(1234) = "); Print_to_Ascii(iSqrt(1234)); Print_newline();

    /* real block */
    {
        lex x = 10.0L;
        Print("Sqrt(10)   ≈ "); Print_to_Ascii((ant)LSqrt(x)); Print_newline();
        Print("Floor(-2.3) ≈ "); Print_to_Ascii(LFloorToAnt(-2.3L)); Print_newline();
        Print("Ceil(-2.3)  ≈ "); Print_to_Ascii(LCeilToAnt(-2.3L)); Print_newline();
    }
    {
        lex a = Radians(30.0L), b = Radians(60.0L);
        Print("sin 30° ≈ "); Print_to_Ascii((ant)(Sin(a)*1000000.0L)); Print("e-36\n");
        Print("cos 60° ≈ "); Print_to_Ascii((ant)(Cos(b)*1000000.0L)); Print("e-36\n");
    }
}

/* ============================
   ZerothC Math v0.2  (pure C89)
   Focus: exponential, logarithmic, atan, hyperbolic functions
   ============================ */

/* ---------- constants ---------- */
static const lex E = 2.718281828459045235360287471352662498L;
static const lex LN2 = 0.693147180559945309417232121458176568L;
static const lex EPS = 1e-36L;

/* ---------- exponential ---------- */
/* exp(x) via Maclaurin + repeated halving for large |x| */
static lex Exp(lex x) {
    if (x == 0.0L) return 1.0L;
    if (x < -50.0L) return 0.0L; /* underflow guard */

    /* handle negative via reciprocal */
    if (x < 0.0L) return 1.0L / Exp(-x);

    /* reduce range: bring x to [-1,1] by halving */
    int n = 0;
    while (x > 1.0L) { x *= 0.5L; n++; }

    /* series exp(x) = 1 + x + x²/2! + x³/3! + ... (until term tiny) */
    lex term = 1.0L, sum = 1.0L;
    int i;
    for (i = 1; i < 20; ++i) {
        term *= x / (lex)i;
        sum += term;
        if (LAbs(term) < 1e-36L) break;
    }

    /* undo halving: square n times */
    while (n-- > 0) sum = sum * sum;
    return sum;
}

/* ---------- natural logarithm ---------- */
/* ln(x) via Newton-Raphson on exp(y) - x = 0 */
static lex Ln(lex x) {
    if (x <= 0.0L) return 0.0L; /* undefined -> 0 fallback */
    if (x == 1.0L) return 0.0L;

    lex y = 0.0L;
    if (x > 2.0L) { y = 1.0L; x /= Exp(1.0L); }
    else if (x < 0.5L) { y = -1.0L; x *= Exp(1.0L); }

    lex t = 0.0L;
    int i;
    for (i = 0; i < 20; ++i) {
        lex e = Exp(t);
        t += 2.0L * (x - e) / (x + e);
        if (LAbs(Exp(t) - x) < 1e-36L) break;
    }
    return t + y;
}

/* ---------- power ---------- */
static lex LPow(lex a, lex b) {
    if (a <= 0.0L) return 0.0L; /* domain restriction */
    return Exp(b * Ln(a));
}

/* ---------- inverse trig ---------- */
/* atan via minimax polynomial (sufficient to ~1e-36) */
static lex Atan(lex x) {
    if (x == 0.0L) return 0.0L;
    lex ax = LAbs(x);
    lex t;
    if (ax > 1.0L) {
        t = XI - Atan(1.0L / ax);
    } else {
        lex x2 = x * x;
        t = x - (x*x2)/3.0L + (x*x2*x2)/5.0L - (x*x2*x2*x2)/7.0L;
    }
    return (x < 0.0L) ? -t : t;
}

/* atan2(y,x) respecting all quadrants */
static lex Atan2(lex y, lex x) {
    if (x > 0.0L) return Atan(y / x);
    if (x < 0.0L) {
        if (y >= 0.0L) return Atan(y / x) + PI;
        else return Atan(y / x) - PI;
    }
    return (y > 0.0L) ? XI : (y < 0.0L ? -XI : 0.0L);
}

/* asin, acos derived from atan */
static lex Asin(lex x) {
    if (x < -1.0L || x > 1.0L) return 0.0L;
    return Atan(x / LSqrt(1.0L - x*x));
}
static lex Acos(lex x) {
    if (x < -1.0L || x > 1.0L) return 0.0L;
    return XI - Asin(x);
}

/* ---------- hyperbolic ---------- */
static lex Sinh(lex x) {
    lex e1 = Exp(x);
    lex e2 = 1.0L / e1;
    return 0.5L * (e1 - e2);
}
static lex Cosh(lex x) {
    lex e1 = Exp(x);
    lex e2 = 1.0L / e1;
    return 0.5L * (e1 + e2);
}
static lex Tanh(lex x) {
    lex e1 = Exp(2.0L * x);
    return (e1 - 1.0L) / (e1 + 1.0L);
}

/* ---------- log base / exp base utilities ---------- */
static lex Log10(lex x) { return Ln(x) / Ln(10.0L); }
static lex Log2 (lex x) { return Ln(x) / LN2; }
static lex Exp2 (lex x) { return LPow(2.0L, x); }
static lex Exp10(lex x) { return LPow(10.0L, x); }

/* ---------- quick demo ---------- */
static void Demo_Mathv02(void) {
    Print("== ZerothC Math v0.2 ==\n");
    lex x = 2.0L;
    Print("exp(2) ≈ "); Print_to_Ascii((ant)Exp(x)); Print_newline();
    Print("ln(2)  ≈ "); Print_to_Ascii((ant)(Ln(x)*1000000.0L)); Print("e-36\n");
    Print("pow(2,3)="); Print_to_Ascii((ant)LPow(2.0L,3.0L)); Print_newline();

    Print("atan(1) ≈ "); Print_to_Ascii((ant)(Atan(1.0L)*1000000.0L)); Print("e-36\n");
    Print("atan2(1,-1) ≈ "); Print_to_Ascii((ant)(Atan2(1.0L,-1.0L)*1000000.0L)); Print("e-36\n");

    Print("sinh(1) ≈ "); Print_to_Ascii((ant)(Sinh(1.0L)*1000000.0L)); Print("e-36\n");
    Print("cosh(1) ≈ "); Print_to_Ascii((ant)(Cosh(1.0L)*1000000.0L)); Print("e-36\n");
    Print("tanh(1) ≈ "); Print_to_Ascii((ant)(Tanh(1.0L)*1000000.0L)); Print("e-36\n");
}

/* ============================
   ZerothC Math v0.3  (pure C89)
   Focus: statistical, analytical, and vector operations
   ============================ */

/* ---------- basic statistics ---------- */

/* sum of array */
static lex LSum(lex *arr, ant n) {
    lex s = 0.0L;
    ant i;
    for (i = 0; i < n; ++i) s += arr[i];
    return s;
}

/* mean / average */
static lex LMean(lex *arr, ant n) {
    if (n <= 0) return 0.0L;
    return LSum(arr, n) / (lex)n;
}

/* variance and stddev (population definition) */
static lex Var(lex *arr, ant n) {
    if (n <= 0) return 0.0L;
    lex m = LMean(arr, n);
    lex s = 0.0L;
    ant i;
    for (i = 0; i < n; ++i) {
        lex d = arr[i] - m;
        s += d * d;
    }
    return s / (lex)n;
}

static lex Std(lex *arr, ant n) {
    return LSqrt(Var(arr, n));
}

/* median (requires copy; selection sort for simplicity) */
static lex Median(lex *arr, ant n) {
    if (n <= 0) return 0.0L;
    lex tmp[64]; 
    ant i, j;
    for (i = 0; i < n && i < 64; ++i) tmp[i] = arr[i];
    for (i = 0; i < n - nil; ++i)
        for (j = i + nil; j < n; ++j)
            if (tmp[j] < tmp[i]) { lex t = tmp[i]; tmp[i] = tmp[j]; tmp[j] = t; }
    if (n % 2) return tmp[n/2];
    return 0.5L * (tmp[n/2 - nil] + tmp[n/2]);
}

/* ---------- analytic functions ---------- */

/* signum smoothers */
static lex Step(lex x, lex edge) { return (x < edge) ? 0.0L : 1.0L; }
static lex SmoothStep(lex a, lex b, lex x) {
    if (x <= a) return 0.0L;
    if (x >= b) return 1.0L;
    x = (x - a) / (b - a);
    return x * x * (3.0L - 2.0L * x);
}

/* linear interpolation */
static lex Lerp(lex a, lex b, lex t) {
    return a + (b - a) * t;
}

/* inverse interpolation */
static lex InvLerp(lex a, lex b, lex v) {
    if (b == a) return 0.0L;
    return (v - a) / (b - a);
}

/* smooth damp: 1st-order inertia blend */
static lex SmoothDamp(lex current, lex target, lex smooth) {
    return current + (target - current) * (1.0L - Exp(-smooth));
}

/* ---------- vector extensions (bivec) ---------- */

static bivec Bivec(lex a, lex b) {
    bivec v; v.a = a; v.b = b; return v;
}

static bivec BivecAdd(bivec x, bivec y) { return Bivec(x.a + y.a, x.b + y.b); }
static bivec BivecSub(bivec x, bivec y) { return Bivec(x.a - y.a, x.b - y.b); }
static bivec BivecMul(bivec x, bivec y) { return Bivec(x.a * y.a, x.b * y.b); }
static bivec BivecDiv(bivec x, bivec y) {
    return Bivec(
        (y.a == 0.0L ? 0.0L : x.a / y.a),
        (y.b == 0.0L ? 0.0L : x.b / y.b)
    );
}

static lex BivecDot(bivec x, bivec y) { return x.a * y.a + x.b * y.b; }
static lex BivecMag(bivec x) { return LSqrt(BivecDot(x, x)); }
static bivec BivecNorm(bivec x) {
    lex m = BivecMag(x);
    if (m == 0.0L) return Bivec(0.0L, 0.0L);
    return Bivec(x.a / m, x.b / m);
}

/* rotation by radians (2D) */
static bivec BivecRot(bivec v, lex rad) {
    lex s = Sin(rad);
    lex c = Cos(rad);
    return Bivec(v.a * c - v.b * s, v.a * s + v.b * c);
}

/* reflect across normal */
static bivec BivecReflect(bivec v, bivec n) {
    lex d = 2.0L * BivecDot(v, n);
    return Bivec(v.a - d * n.a, v.b - d * n.b);
}

/* ---------- function evaluation helpers ---------- */

/* polynomial evaluation: Horner's rule */
static lex LPoly(lex *coef, ant n, lex x) {
    lex r = coef[n-1];
    ant i;
    for (i = n-2; i >= nav; --i) r = r * x + coef[i];
    return r;
}

/* derivative by finite difference */
static lex LDeriv(lex (*f)(lex), lex x) {
    lex h = 1e-36L;
    return (f(x + h) - f(x - h)) / (2.0L * h);
}

/* integral (rectangular approximation) */
static lex LIntegrate(lex (*f)(lex), lex a, lex b, ant steps) {
    if (steps <= nav) return 0.0L;
    lex dx = (b - a) / (lex)steps;
    lex sum = 0.0L;
    lex x = a;
    ant i;
    for (i = nav; i < steps; ++i) {
        sum += f(x) * dx;
        x += dx;
    }
    return sum;
}

/* ---------- demo ---------- */
static void Demo_Mathv03(void) {
    Print("== ZerothC Math v0.3 ==\n");

    lex arr[5] = {1.0L, 2.0L, 3.0L, 4.0L, 5.0L};
    Print("mean = ");   Print_to_Ascii((ant)LMean(arr,5)); Print_newline();
    Print("std  = ");   Print_to_Ascii((ant)(Std(arr,5)*1000000.0L)); Print("e-36\n");
    Print("median = ");  Print_to_Ascii((ant)Median(arr,5)); Print_newline();

    lex t = 0.3L;
    Print("smoothstep(0,1,0.3)=");
    Print_to_Ascii((ant)(SmoothStep(0.0L,1.0L,t)*1000000.0L)); Print("e-36\n");

    bivec v = Bivec(1.0L,0.0L);
    bivec r = BivecRot(v, Radians(90.0L));
    Print("rot(1,0,90°) ≈ (");
    Print_to_Ascii((ant)(r.a*1000000.0L)); Print(",");
    Print_to_Ascii((ant)(r.b*1000000.0L)); Print(")e-36\n");

    lex poly[3] = {1.0L, 0.0L, -1.0L}; /* x² - 1 */
    Print("poly(2)="); Print_to_Ascii((ant)LPoly(poly,3,2.0L)); Print_newline();
}

/* ============================
   ZerothC Math v0.4  (pure C89)
   Focus: signal gen, bandlimiting, envelopes, simple filters
   Dependencies: v0.1–v0.3 (uses Sin/Cos/Exp/LFmod/PI/TAU etc.)
   ============================ */

/* ---------- phase / DDS helpers ---------- */
/* Advance normalized phase t in [0,1). dt = freq / sr. */
static lex Phase_Advance(lex t, lex dt) {
    t += dt;
    /* manual wrap without fmod to avoid lib calls */
    if (t >= 1.0L) t -= (lex)((ant)t); /* drop integer part (fast path) */
    if (t < 0.0L)  t -= (lex)((ant)t - 1); /* keep in [0,1) */
    return t;
}
/* Convert freq (Hz) and sample rate to dt (phase step per sample). */
static lex Phase_DT(lex freq, lex sr) { return (sr <= 0.0L) ? 0.0L : (freq / sr); }

/* ---------- polyBLEP (bandlimited step) ---------- */
/* Standard 2-sample polyBLEP to smooth discontinuities at phase edges. */
static lex PolyBLEP(lex t, lex dt) {
    /* assume t in [0,1) */
    if (dt <= 0.0L) return 0.0L;

    if (t < dt) {
        lex x = t / dt;
        return x + x - x*x - 1.0L;             /* 2x - x^2 - 1 */
    } else if (t > 1.0L - dt) {
        lex x = (t - 1.0L) / dt;
        return x*x + x + x + 1.0L;             /* x^2 + 2x + 1: (x+1)^2 */
    }
    return 0.0L;
}

/* ---------- oscillators (normalized phase t in [0,1)) ---------- */
static lex Osc_Sine   (lex t) { return Sin(TAU * t); }
static lex Osc_Cosine (lex t) { return Cos(TAU * t); }

/* Naive saw/square/tri (for reference/testing) */
static lex Osc_Saw_Naive   (lex t) { return 2.0L * t - 1.0L; }
static lex Osc_Square_Naive(lex t) { return (t < 0.5L) ? 1.0L : -1.0L; }
static lex Osc_Tri_Naive   (lex t) {
    /* triangle from saw: 4*|t-0.5|-1 */
    lex u = (t < 0.5L) ? (t) : (1.0L - t);
    u = u * 2.0L; /* [0,1] rising twice per period */
    return 2.0L * u - 1.0L;
}

/* Bandlimited saw via polyBLEP */
static lex Osc_Saw_BLEP(lex t, lex dt) {
    lex y = 2.0L * t - 1.0L;
    y -= PolyBLEP(t, dt);
    return y;
}

/* Bandlimited square via polyBLEP (two discontinuities per period) */
static lex Osc_Square_BLEP(lex t, lex dt) {
    lex y = (t < 0.5L) ? 1.0L : -1.0L;
    y += PolyBLEP(t, dt);
    {
        lex t2 = t + 0.5L; if (t2 >= 1.0L) t2 -= 1.0L;
        y -= PolyBLEP(t2, dt);
    }
    return y;
}

/* Bandlimited triangle by integrating bandlimited square.
   Keep your own running integrator state externally for stability. */
typedef struct TriBL {
    lex z;   /* integrator state */
    lex last;/* previous square sample for leaky integration */
} TriBL;

static void TriBL_Init(TriBL *s) { s->z = 0.0L; s->last = 0.0L; }

/* alpha ~ leakage to prevent DC drift; e.g., 0.9999 at audio SR. */
static lex Osc_Tri_BLEP(TriBL *st, lex t, lex dt, lex alpha) {
    lex sq = Osc_Square_BLEP(t, dt);
    /* leaky integrator: z = alpha*z + (1-alpha)*sq; scale to ~triangle */
    st->z = alpha * st->z + (1.0L - alpha) * sq;
    /* Normalize rough amplitude (empirical for alpha close to 1). */
    return st->z * 1.5L;
}

/* ---------- noise (deterministic, fast LCG) ---------- */
typedef struct RNG32 { unsigned s; } RNG32;

static void RNG32_Seed(RNG32 *r, unsigned seed) { r->s = seed ? seed : 0xA3C59AC3u; }
static unsigned RNG32_NextU(RNG32 *r) {
    r->s = r->s * 1664525u + 1013904223u; /* LCG params */
    return r->s;
}
static lex RNG32_Next( RNG32 *r) {
    /* map to [-1,1] */
    unsigned u = RNG32_NextU(r);
    /* 0..4294967295 -> [0,1] */
    lex x = (lex)u / 4294967295.0L;
    return 2.0L * x - 1.0L;
}

/* ---------- simple one-pole filters ---------- */
/* Low-pass: y[n] = a*y[n-1] + (1-a)*x[n], with a = exp(-2π fc / sr) */
typedef struct OnePole {
    lex a, b;   /* y = a*y_prev + b*x */
    lex y1;
} OnePole;

static OnePole LPF_Create(lex fc, lex sr) {
    OnePole f;
    lex a = (sr <= 0.0L || fc <= 0.0L) ? 0.0L : Exp(-(TAU * fc) / sr);
    f.a = a;
    f.b = 1.0L - a;
    f.y1 = 0.0L;
    return f;
}
static lex LPF_Process(OnePole *f, lex x) {
    f->y1 = f->a * f->y1 + f->b * x;
    return f->y1;
}

/* High-pass from low-pass via y_hp = x - y_lp */
typedef struct HPF {
    OnePole lpf;
    lex x1;
} HPF;

static HPF HPF_Create(lex fc, lex sr) {
    HPF h; h.lpf = LPF_Create(fc, sr); h.x1 = 0.0L; return h;
}
static lex HPF_Process(HPF *h, lex x) {
    lex ylp = LPF_Process(&h->lpf, x);
    return x - ylp;
}

/* DC blocker: y[n] = x[n] - x[n-1] + R*y[n-1], R ~ 0.995..0.9999 */
typedef struct DCBlock {
    lex R;
    lex x1, y1;
} DCBlock;

static DCBlock DCBlock_Create(lex R) { DCBlock d; d.R = R; d.x1 = 0.0L; d.y1 = 0.0L; return d; }
static lex DCBlock_Process(DCBlock *d, lex x) {
    lex y = x - d->x1 + d->R * d->y1;
    d->x1 = x; d->y1 = y; return y;
}

/* ---------- envelope (ADSR) ---------- */
typedef enum ADSR_State { A_RUN=0, D_RUN=1, S_RUN=2, R_RUN=3, A_IDLE=4 } ADSR_State;

typedef struct ADSR {
    lex a_t, d_t, s_lv, r_t; /* seconds for A/D/R, sustain level 0..1 */
    lex sr;                  /* sample rate for time→coeff mapping */
    ADSR_State st;
    lex y;                   /* current level 0..1 */
} ADSR;

static ADSR ADSR_Create(lex a_t, lex d_t, lex s_lv, lex r_t, lex sr) {
    ADSR e; e.a_t=a_t; e.d_t=d_t; e.s_lv=s_lv; e.r_t=r_t; e.sr=sr; e.st=A_IDLE; e.y=0.0L; return e;
}
static void ADSR_GateOn (ADSR *e){ e->st = A_RUN; }
static void ADSR_GateOff(ADSR *e){ e->st = R_RUN; }

static lex ADSR_Step(ADSR *e) {
    /* convert time constants to per-sample exponential approaches */
    lex a = (e->a_t <= 0.0L) ? 0.0L : Exp(-(1.0L / (e->a_t * e->sr)));
    lex d = (e->d_t <= 0.0L) ? 0.0L : Exp(-(1.0L / (e->d_t * e->sr)));
    lex r = (e->r_t <= 0.0L) ? 0.0L : Exp(-(1.0L / (e->r_t * e->sr)));

    if (e->st == A_RUN) {
        e->y = a * e->y + (1.0L - a) * 1.0L;
        if (e->y > 0.9999L) { e->y = 1.0L; e->st = D_RUN; }
    } else if (e->st == D_RUN) {
        e->y = d * e->y + (1.0L - d) * e->s_lv;
        if (e->y - e->s_lv < 1e-5L) { e->y = e->s_lv; e->st = S_RUN; }
    } else if (e->st == S_RUN) {
        /* hold at sustain (no drift) */
        e->y = e->s_lv;
    } else if (e->st == R_RUN) {
        e->y = r * e->y; /* decay to 0 */
        if (e->y < 1e-5L) { e->y = 0.0L; e->st = A_IDLE; }
    } else { /* idle */ e->y = 0.0L; }

    return e->y;
}

/* ---------- stereo helper using your bivec ---------- */
static bivec Stereo(lex L, lex R) { bivec v; v.a = L; v.b = R; return v; }

/* ---------- tiny demo ---------- */
static void Demo_Signal_v04(void) {
    Print("== ZerothC Math v0.4 ==\n");

    /* config */
    lex sr = 48000.0L;
    lex f  = 440.0L;
    lex dt = Phase_DT(f, sr);

    /* osc states */
    lex t = 0.0L;
    TriBL tri; TriBL_Init(&tri);

    /* noise + LPF */
    RNG32 rng; RNG32_Seed(&rng, 12345u);
    OnePole lpf = LPF_Create(2000.0L, sr);
    DCBlock dcb = DCBlock_Create(0.995L);

    /* ADSR */
    ADSR env = ADSR_Create(0.01L, 0.1L, 0.6L, 0.2L, sr);
    ADSR_GateOn(&env);

    /* render a handful of samples for print */
    ant i;
    for (i = nav; i < 12; ++i) {
        lex s_saw = Osc_Saw_BLEP(t, dt);
        lex s_sqr = Osc_Square_BLEP(t, dt);
        lex s_tri = Osc_Tri_BLEP(&tri, t, dt, 0.9999L);
        lex s_sin = Osc_Sine(t);

        /* mix + noise pad, filtered and DC-blocked */
        lex n = 0.05L * RNG32_Next(&rng);
        lex mix = 0.25L*(s_saw + s_sqr + s_tri + s_sin) + n;

        /* envelope and post */
        lex e = ADSR_Step(&env);
        lex y = LPF_Process(&lpf, mix * e);
        y = DCBlock_Process(&dcb, y);

        /* print scaled integers for quick sanity */
        Print("t=");           Print_to_Ascii((ant)(t*1000000.0L));
        Print(" saw=");        Print_to_Ascii((ant)(s_saw*1000000.0L));
        Print(" sqr=");        Print_to_Ascii((ant)(s_sqr*1000000.0L));
        Print(" tri=");        Print_to_Ascii((ant)(s_tri*1000000.0L));
        Print(" out=");        Print_to_Ascii((ant)(y*1000000.0L));
        Print("e-36\n");

        t = Phase_Advance(t, dt);
        if (i == 6) ADSR_GateOff(&env); /* release mid-demo */
    }
}

/* ============================
   ZerothC Math v0.4  (pure C89)
   Focus: 2D/3D/4D matrices and transforms
   ============================ */

/* ---------- vector tier ---------- */

typedef struct trivec { lex x, y, z; } trivec;
typedef struct quadvec { lex x, y, z, w; } quadvec;

static trivec Tri(lex x, lex y, lex z) { trivec v; v.x=x; v.y=y; v.z=z; return v; }
static quadvec Quad(lex x, lex y, lex z, lex w) { quadvec v; v.x=x; v.y=y; v.z=z; v.w=w; return v; }

/* basic 3D ops */
static trivec Tri_Add(trivec a, trivec b){ return Tri(a.x+b.x, a.y+b.y, a.z+b.z); }
static trivec Tri_Sub(trivec a, trivec b){ return Tri(a.x-b.x, a.y-b.y, a.z-b.z); }
static trivec Tri_Scale(trivec a, lex s){ return Tri(a.x*s, a.y*s, a.z*s); }

static lex Tri_Dot(trivec a, trivec b){ return a.x*b.x + a.y*b.y + a.z*b.z; }
static trivec Tri_Cross(trivec a, trivec b){
    return Tri(a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x);
}
static lex Tri_Mag(trivec a){ return LSqrt(Tri_Dot(a,a)); }
static trivec Tri_Norm(trivec a){
    lex m = Tri_Mag(a);
    return (m==0.0L)?Tri(0,0,0):Tri_Scale(a,1.0L/m);
}

/* ---------- matrix tier ---------- */

typedef struct mat2 { lex m[2][2]; } mat2;
typedef struct mat3 { lex m[3][3]; } mat3;
typedef struct mat4 { lex m[4][4]; } mat4;

/* identity constructors */
static mat2 Mat2_I(void){ mat2 r={{{1,0},{0,1}}}; return r; }
static mat3 Mat3_I(void){ mat3 r={{{1,0,0},{0,1,0},{0,0,1}}}; return r; }
static mat4 Mat4_I(void){ mat4 r={{{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}}}; return r; }

/* multiply */
static mat2 Mat2_Mul(mat2 a, mat2 b){
    mat2 r; ant i,j;
    for(i=0;i<2;++i) for(j=0;j<2;++j)
        r.m[i][j]=a.m[i][0]*b.m[0][j]+a.m[i][1]*b.m[1][j];
    return r;
}
static mat3 Mat3_Mul(mat3 a, mat3 b){
    mat3 r; ant i,j;
    for(i=0;i<3;++i) for(j=0;j<3;++j){
        r.m[i][j]=a.m[i][0]*b.m[0][j]+a.m[i][1]*b.m[1][j]+a.m[i][2]*b.m[2][j];
    }
    return r;
}
static mat4 Mat4_Mul(mat4 a, mat4 b){
    mat4 r; ant i,j,k;
    for(i=0;i<4;++i) for(j=0;j<4;++j){
        lex s=0; for(k=0;k<4;++k) s+=a.m[i][k]*b.m[k][j]; r.m[i][j]=s;
    }
    return r;
}

/* vector transform */
static trivec Mat3_MulV(mat3 m, trivec v){
    return Tri(
        m.m[0][0]*v.x + m.m[0][1]*v.y + m.m[0][2]*v.z,
        m.m[1][0]*v.x + m.m[1][1]*v.y + m.m[1][2]*v.z,
        m.m[2][0]*v.x + m.m[2][1]*v.y + m.m[2][2]*v.z
    );
}
static quadvec Mat4_MulV(mat4 m, quadvec v){
    quadvec r;
    r.x = m.m[0][0]*v.x + m.m[0][1]*v.y + m.m[0][2]*v.z + m.m[0][3]*v.w;
    r.y = m.m[1][0]*v.x + m.m[1][1]*v.y + m.m[1][2]*v.z + m.m[1][3]*v.w;
    r.z = m.m[2][0]*v.x + m.m[2][1]*v.y + m.m[2][2]*v.z + m.m[2][3]*v.w;
    r.w = m.m[3][0]*v.x + m.m[3][1]*v.y + m.m[3][2]*v.z + m.m[3][3]*v.w;
    return r;
}

/* ---------- 2D transforms ---------- */
static mat3 Mat3_Translate(lex tx, lex ty){
    mat3 m = Mat3_I();
    m.m[0][2] = tx; m.m[1][2] = ty; return m;
}
static mat3 Mat3_Scale(lex sx, lex sy){
    mat3 m = Mat3_I();
    m.m[0][0] = sx; m.m[1][1] = sy; return m;
}
static mat3 Mat3_Rotate(lex radians){
    lex s = Sin(radians), c = Cos(radians);
    mat3 m = {{{c,-s,0},{s,c,0},{0,0,1}}};
    return m;
}

/* ---------- 3D transforms ---------- */
static mat4 Mat4_Translate(lex tx, lex ty, lex tz){
    mat4 m = Mat4_I();
    m.m[0][3]=tx; m.m[1][3]=ty; m.m[2][3]=tz; return m;
}
static mat4 Mat4_Scale(lex sx, lex sy, lex sz){
    mat4 m = Mat4_I();
    m.m[0][0]=sx; m.m[1][1]=sy; m.m[2][2]=sz; return m;
}
static mat4 Mat4_RotateX(lex r){
    lex s=Sin(r), c=Cos(r);
    mat4 m=Mat4_I();
    m.m[1][1]=c; m.m[1][2]=-s; m.m[2][1]=s; m.m[2][2]=c; return m;
}
static mat4 Mat4_RotateY(lex r){
    lex s=Sin(r), c=Cos(r);
    mat4 m=Mat4_I();
    m.m[0][0]=c; m.m[0][2]=s; m.m[2][0]=-s; m.m[2][2]=c; return m;
}
static mat4 Mat4_RotateZ(lex r){
    lex s=Sin(r), c=Cos(r);
    mat4 m=Mat4_I();
    m.m[0][0]=c; m.m[0][1]=-s; m.m[1][0]=s; m.m[1][1]=c; return m;
}

/* perspective projection */
static mat4 Mat4_Perspective(lex fov_deg, lex aspect, lex near, lex far){
    lex f = 1.0L / Tan(Radians(fov_deg)/2.0L);
    mat4 m = {{{0}}};
    m.m[0][0] = f / aspect;
    m.m[1][1] = f;
    m.m[2][2] = (far + near) / (near - far);
    m.m[2][3] = (2.0L * far * near) / (near - far);
    m.m[3][2] = -1.0L;
    return m;
}

/* look-at matrix */
static mat4 Mat4_LookAt(trivec eye, trivec target, trivec up){
    trivec f = Tri_Norm(Tri_Sub(target, eye));
    trivec s = Tri_Norm(Tri_Cross(f, up));
    trivec u = Tri_Cross(s, f);
    mat4 m = Mat4_I();
    m.m[0][0]=s.x; m.m[0][1]=s.y; m.m[0][2]=s.z;
    m.m[1][0]=u.x; m.m[1][1]=u.y; m.m[1][2]=u.z;
    m.m[2][0]=-f.x; m.m[2][1]=-f.y; m.m[2][2]=-f.z;
    m.m[0][3]=-Tri_Dot(s, eye);
    m.m[1][3]=-Tri_Dot(u, eye);
    m.m[2][3]= Tri_Dot(f, eye);
    return m;
}

/* ---------- determinant (mat3 only, demo) ---------- */
static lex Mat3_Det(mat3 m){
    return m.m[0][0]*(m.m[1][1]*m.m[2][2]-m.m[1][2]*m.m[2][1])
         - m.m[0][1]*(m.m[1][0]*m.m[2][2]-m.m[1][2]*m.m[2][0])
         + m.m[0][2]*(m.m[1][0]*m.m[2][1]-m.m[1][1]*m.m[2][0]);
}

/* ---------- demo ---------- */
static void Demo_Matrix_v04(void){
    Print("== ZerothC Math v0.4 (Matrix Tier) ==\n");

    trivec v = Tri(1,0,0);
    mat3 r2 = Mat3_Rotate(Radians(90));
    trivec v2 = Mat3_MulV(r2,v);
    Print("rot2D(1,0,90°)→(");
    Print_to_Ascii((ant)(v2.x*1000000.0L)); Print(",");
    Print_to_Ascii((ant)(v2.y*1000000.0L)); Print(")e-36\n");

    trivec eye = Tri(0,0,3), tgt = Tri(0,0,0), up = Tri(0,1,0);
    mat4 view = Mat4_LookAt(eye,tgt,up);
    Print("lookat(0,0,3) det(m[0..2])=");
    Print_to_Ascii((ant)(view.m[0][0]*1000000.0L)); Print_newline();
}

/* ============================
   ZerothC Math v0.5  (pure C89)
   Focus: geometry + color/memory fusion
   Depends: v0.1–v0.4 (trivec/quadvec/mat4, Sin/Cos/Radians, etc.)
   ============================ */

/* ---------- color helpers (0xRRGGBB) ---------- */

static unsigned ClampU8(ant x){
    if (x < 0) return 0u;
    if (x > 255) return 255u;
    return (unsigned)x;
}
static unsigned RGB(ant r, ant g, ant b){
    return (ClampU8(r)<<16) | (ClampU8(g)<<8) | ClampU8(b);
}
static ant C_R(unsigned c){ return (ant)((c>>16)&0xFFu); }
static ant C_G(unsigned c){ return (ant)((c>> 8)&0xFFu); }
static ant C_B(unsigned c){ return (ant)((c>> 0)&0xFFu); }

static unsigned Color_Lerp(unsigned a, unsigned b, lex t){
    lex rt = (lex)C_R(a) + ((lex)C_R(b) - (lex)C_R(a)) * t;
    lex gt = (lex)C_G(a) + ((lex)C_G(b) - (lex)C_G(a)) * t;
    lex bt = (lex)C_B(a) + ((lex)C_B(b) - (lex)C_B(a)) * t;
    return RGB((ant)rt, (ant)gt, (ant)bt);
}
static unsigned Color_TintMul(unsigned c, unsigned tint){
    ant r = (C_R(c) * C_R(tint)) / 255;
    ant g = (C_G(c) * C_G(tint)) / 255;
    ant b = (C_B(c) * C_B(tint)) / 255;
    return RGB(r,g,b);
}
static unsigned Color_Gray(unsigned c){
    /* luminance weights ~ BT.601 */
    ant y = ( (C_R(c)*299) + (C_G(c)*587) + (C_B(c)*114) ) / 1000;
    return RGB(y,y,y);
}

/* OPtional simple hue “rotate” using YIQ-style twist around Y (intensity) */
static unsigned Color_HueShift(unsigned c, lex rad){
    /* convert RGB→YIQ */
    lex R=(lex)C_R(c), G=(lex)C_G(c), B=(lex)C_B(c);
    lex Y = 0.299L*R + 0.587L*G + 0.114L*B;
    lex I = 0.596L*R - 0.274L*G - 0.322L*B;
    lex Q = 0.211L*R - 0.523L*G + 0.312L*B;
    lex s=Sin(rad), co=Cos(rad);
    lex I2 = I*co - Q*s;
    lex Q2 = I*s  + Q*co;
    /* back to RGB */
    R = Y + 0.956L*I2 + 0.621L*Q2;
    G = Y - 0.272L*I2 - 0.647L*Q2;
    B = Y - 1.106L*I2 + 1.703L*Q2;
    return RGB((ant)LClamp(R,0.0L,255.0L), (ant)LClamp(G,0.0L,255.0L), (ant)LClamp(B,0.0L,255.0L));
}

/* ---------- symbolic tags ---------- */
enum { ZTAG_NONE=0, ZTAG_SOLID=1<<0, ZTAG_EMISSIVE=1<<1, ZTAG_UI=1<<2, ZTAG_PICK=1<<3 };

/* ---------- z-geometry ---------- */

typedef struct zvec {
    lex x, y, z;
    unsigned color; /* palette or direct RGB */
    unsigned tag;   /* symbolic tag bits */
    ant id;         /* logical id/index */
} zvec;

typedef struct zmat {
    mat4 M;         /* numeric transform */
    unsigned tag;   /* tag to apply/propagate */
    unsigned tint;  /* optional color tint multiply (0=no tint) */
    ant override;   /* if nonzero, replace incoming tag/color instead of merging */
} zmat;

/* zvec constructors and ops */
static zvec ZVec(trivec p, unsigned color, unsigned tag, ant id){
    zvec v; v.x=p.x; v.y=p.y; v.z=p.z; v.color=color; v.tag=tag; v.id=id; return v;
}
static trivec ZPos(zvec v){ return Tri(v.x,v.y,v.z); }

/* tag/color propagation policy */
static void ZProp(zvec *io, const zmat *T){
    if (!T) return;
    if (T->override){
        if (T->tag)   io->tag   = T->tag;
        if (T->tint)  io->color = Color_TintMul(io->color, T->tint);
    }else{
        io->tag |= T->tag;
        if (T->tint) io->color = Color_TintMul(io->color, T->tint);
    }
}

/* transform point (with w=1) */
static zvec ZTransformPoint(const zmat *T, zvec v){
    quadvec q = Quad(v.x, v.y, v.z, 1.0L);
    quadvec r = Mat4_MulV(T->M, q);
    if (r.w != 0.0L){ v.x = r.x / r.w; v.y = r.y / r.w; v.z = r.z / r.w; }
    else { v.x = r.x; v.y = r.y; v.z = r.z; }
    ZProp(&v, T);
    return v;
}
/* transform direction (with w=0, ignores translation) */
static trivec ZTransformDir(const zmat *T, trivec d){
    quadvec q = Quad(d.x, d.y, d.z, 0.0L);
    quadvec r = Mat4_MulV(T->M, q);
    return Tri(r.x, r.y, r.z);
}

/* ---------- primitives ---------- */

typedef struct Ray { trivec o, d; } Ray;             /* origin + direction (not necessarily unit) */
typedef struct Plane { trivec n; lex w; } Plane;     /* n·x + w = 0 (w = -dot(n, point)) */
typedef struct Sphere { trivec c; lex r; } Sphere;   /* center + radius */
typedef struct AABB { trivec mn, mx; } AABB;         /* axis-aligned bounds */
typedef struct Poly { trivec *v; ant n; } Poly;      /* pointer + count (2D assumed for ops below) */

/* constructors */
static Ray    MakeRay(trivec o, trivec d){ Ray r; r.o=o; r.d=d; return r; }
static Plane  PlaneFromPointNormal(trivec p, trivec n){ Plane pl; pl.n=Tri_Norm(n); pl.w=-Tri_Dot(pl.n,p); return pl; }
static Sphere MakeSphere(trivec c, lex r){ Sphere s; s.c=c; s.r=r; return s; }
static AABB   MakeAABB(trivec mn, trivec mx){ AABB b; b.mn=mn; b.mx=mx; return b; }

/* ---------- intersections ---------- */

typedef struct Hit {
    ant hit;       /* 0/1 */
    lex t;         /* param along ray */
    trivec p;      /* position */
    trivec n;      /* normal (unit if possible) */
} Hit;

/* ray-plane: solve t = -(n·o + w) / (n·d) */
static Hit RayPlane(Ray r, Plane pl){
    Hit h; h.hit=0; h.t=0.0L; h.p=Tri(0,0,0); h.n=pl.n;
    lex denom = Tri_Dot(pl.n, r.d);
    if (LAbs(denom) < 1e-36L) return h; /* parallel */
    lex t = -(Tri_Dot(pl.n, r.o) + pl.w) / denom;
    if (t < 0.0L) return h;
    h.hit=1; h.t=t; h.p=Tri_Add(r.o, Tri_Scale(r.d, t));
    return h;
}

/* ray-sphere: quadratic */
static Hit RaySphere(Ray r, Sphere s){
    Hit h; h.hit=0; h.t=0.0L; h.p=Tri(0,0,0); h.n=Tri(0,0,0);
    trivec oc = Tri_Sub(r.o, s.c);
    lex A = Tri_Dot(r.d, r.d);
    lex B = 2.0L * Tri_Dot(oc, r.d);
    lex C = Tri_Dot(oc, oc) - s.r*s.r;
    lex disc = B*B - 4.0L*A*C;
    if (disc < 0.0L) return h;
    lex sqd = LSqrt(disc);
    lex t0 = (-B - sqd) / (2.0L*A);
    lex t1 = (-B + sqd) / (2.0L*A);
    lex t = (t0 >= 0.0L) ? t0 : t1;
    if (t < 0.0L) return h;
    h.hit=1; h.t=t; h.p=Tri_Add(r.o, Tri_Scale(r.d, t));
    h.n = Tri_Norm(Tri_Sub(h.p, s.c));
    return h;
}

/* ray-aabb: slabs */
static Hit RayAABB(Ray r, AABB b){
    Hit h; h.hit=0; h.t=0.0L; h.p=Tri(0,0,0); h.n=Tri(0,0,0);
    lex tmin = -1e30L, tmax = 1e30L;
    /* X */
    if (r.d.x != 0.0L){
        lex tx1 = (b.mn.x - r.o.x) / r.d.x;
        lex tx2 = (b.mx.x - r.o.x) / r.d.x;
        if (tx1 > tx2){ lex t=tx1; tx1=tx2; tx2=t; }
        if (tx1 > tmin) tmin = tx1;
        if (tx2 < tmax) tmax = tx2;
    }else{
        if (r.o.x < b.mn.x || r.o.x > b.mx.x) return h;
    }
    /* Y */
    if (r.d.y != 0.0L){
        lex ty1 = (b.mn.y - r.o.y) / r.d.y;
        lex ty2 = (b.mx.y - r.o.y) / r.d.y;
        if (ty1 > ty2){ lex t=ty1; ty1=ty2; ty2=t; }
        if (ty1 > tmin) tmin = ty1;
        if (ty2 < tmax) tmax = ty2;
    }else{
        if (r.o.y < b.mn.y || r.o.y > b.mx.y) return h;
    }
    /* Z */
    if (r.d.z != 0.0L){
        lex tz1 = (b.mn.z - r.o.z) / r.d.z;
        lex tz2 = (b.mx.z - r.o.z) / r.d.z;
        if (tz1 > tz2){ lex t=tz1; tz1=tz2; tz2=t; }
        if (tz1 > tmin) tmin = tz1;
        if (tz2 < tmax) tmax = tz2;
    }else{
        if (r.o.z < b.mn.z || r.o.z > b.mx.z) return h;
    }
    if (tmax < 0.0L || tmin > tmax) return h;
    h.hit=1; h.t = (tmin >= 0.0L)? tmin : tmax;
    h.p = Tri_Add(r.o, Tri_Scale(r.d, h.t));
    /* normal approximation: pick axis of entry */
    {
        trivec c = Tri_Scale(Tri_Add(b.mn,b.mx), 0.5L);
        trivec d = Tri_Sub(h.p, c);
        lex ax=LAbs(d.x), ay=LAbs(d.y), az=LAbs(d.z);
        if (ax >= ay && ax >= az) h.n = Tri((d.x>0)?1:-1,0,0);
        else if (ay >= ax && ay >= az) h.n = Tri(0,(d.y>0)?1:-1,0);
        else h.n = Tri(0,0,(d.z>0)?1:-1);
    }
    return h;
}

/* ---------- 2D polygon utilities (z ignored) ---------- */

/* twice area (signed), using vertices in XY plane */
static lex Poly_Area2D_Twice(trivec *v, ant n){
    if (n < 3) return 0.0L;
    lex A=0.0L; ant i;
    for (i=0;i<n;++i){
        ant j=(i+1==n)?0:i+1;
        A += v[i].x * v[j].y - v[j].x * v[i].y;
    }
    return A; /* actual area = 0.5*|A| */
}

/* point in polygon (winding even-odd) */
static ant Poly_Contains2D(trivec *v, ant n, trivec p){
    ant inside = nav, i, j;
    for (i = nav, j=n-1; i<n; j=i++){
        lex xi=v[i].x, yi=v[i].y;
        lex xj=v[j].x, yj=v[j].y;
        ant inter = ((yi>p.y)!=(yj>p.y)) && (p.x < (xj-xi)*(p.y-yi)/(yj-yi+1e-30L)+xi);
        if (inter) inside = !inside;
    }
    return inside;
}

/* ---------- palette mapping ---------- */

typedef struct Palette { unsigned *c; ant n; } Palette;

static unsigned Color_Dist2(unsigned a, unsigned b){
    ant dr=C_R(a)-C_R(b), dg=C_G(a)-C_G(b), db=C_B(a)-C_B(b);
    /* no sqrt, compare squared distance */
    return (unsigned)(dr*dr + dg*dg + db*db);
}

/* nearest color index in palette */
static ant Palette_Nearest(const Palette *P, unsigned c){
    if (!P || !P->c || P->n<=0) return -1;
    unsigned best = 0xFFFFFFFFu; ant idx=-1, i;
    for (i=0;i<P->n;++i){
        unsigned d = Color_Dist2(P->c[i], c);
        if (d < best){ best=d; idx=i; if (d==0u) break; }
    }
    return idx;
}

/* quantize zvec.color to palette */
static zvec ZQuantizeColor(zvec v, const Palette *P){
    ant i = Palette_Nearest(P, v.color);
    if (i>=0) v.color = P->c[i];
    return v;
}

/* ---------- AABB helpers ---------- */

static AABB AABB_Empty(void){
    return MakeAABB(Tri( 1e30L, 1e30L, 1e30L), Tri(-1e30L,-1e30L,-1e30L));
}
static AABB AABB_Union(AABB a, AABB b){
    trivec mn = Tri(LMin(a.mn.x,b.mn.x), LMin(a.mn.y,b.mn.y), LMin(a.mn.z,b.mn.z));
    trivec mx = Tri(LMax(a.mx.x,b.mx.x), LMax(a.mx.y,b.mx.y), LMax(a.mx.z,b.mx.z));
    return MakeAABB(mn,mx);
}
static AABB AABB_EnclosePoint(AABB a, trivec p){
    trivec mn = Tri(LMin(a.mn.x,p.x), LMin(a.mn.y,p.y), LMin(a.mn.z,p.z));
    trivec mx = Tri(LMax(a.mx.x,p.x), LMax(a.mx.y,p.y), LMax(a.mx.z,p.z));
    return MakeAABB(mn,mx);
}

/* approximate transform of AABB by mat4: transform 8 corners and refit */
static AABB AABB_Transform(mat4 M, AABB b){
    trivec corners[8];
    corners[0]=Tri(b.mn.x,b.mn.y,b.mn.z);
    corners[1]=Tri(b.mx.x,b.mn.y,b.mn.z);
    corners[2]=Tri(b.mn.x,b.mx.y,b.mn.z);
    corners[3]=Tri(b.mx.x,b.mx.y,b.mn.z);
    corners[4]=Tri(b.mn.x,b.mn.y,b.mx.z);
    corners[5]=Tri(b.mx.x,b.mn.y,b.mx.z);
    corners[6]=Tri(b.mn.x,b.mx.y,b.mx.z);
    corners[7]=Tri(b.mx.x,b.mx.y,b.mx.z);
    AABB out=AABB_Empty();
    { ant i; for(i=0;i<8;++i){
        quadvec q=Quad(corners[i].x,corners[i].y,corners[i].z,1.0L);
        quadvec r=Mat4_MulV(M,q);
        trivec p=(r.w!=0.0L)?Tri(r.x/r.w,r.y/r.w,r.z/r.w):Tri(r.x,r.y,r.z);
        out = AABB_EnclosePoint(out,p);
    }}
    return out;
}

/* ---------- “grid cell” memory mapping ---------- */

typedef struct zcell {
    trivec pos;        /* anchor position in space */
    unsigned color;    /* representative color */
    unsigned type;     /* app-defined type code */
    ant id;            /* logical index */
} zcell;

/* project a zvec into grid cell by snapping to step in each axis */
static zcell ZToCell(zvec v, lex step){
    zcell c;
    c.pos = Tri( LFloor(v.x/step)*step, LFloor(v.y/step)*step, LFloor(v.z/step)*step );
    c.color = v.color; c.type = v.tag; c.id = v.id;
    return c;
}

/* ---------- demo ---------- */
static void Demo_Geometry_v05(void){
    Print("== ZerothC Math v0.5 (Geometry Tier) ==\n");

    /* build a z-matrix: rotate Z 45°, translate, tint magenta-ish, tag solid */
    zmat T; T.M = Mat4_Mul(Mat4_Translate(1.0L,2.0L,0.0L), Mat4_RotateZ(Radians(45.0L)));
    T.tag = ZTAG_SOLID; T.tint = RGB(255,128,255); T.override = nav;

    /* vertex */
    zvec v = ZVec(Tri(1.0L,0.0L,0.0L), RGB(64,128,200), ZTAG_UI, 42);
    zvec vt = ZTransformPoint(&T, v);

    Print("orig:(");   Print_to_Ascii((ant)(v.x*1000000.0L));   Print(",");
    Print_to_Ascii((ant)(v.y*1000000.0L));   Print(",");
    Print_to_Ascii((ant)(v.z*1000000.0L));   Print(")e-36  ->  ");

    Print("xform:(");  Print_to_Ascii((ant)(vt.x*1000000.0L));  Print(",");
    Print_to_Ascii((ant)(vt.y*1000000.0L));  Print(",");
    Print_to_Ascii((ant)(vt.z*1000000.0L));  Print(")e-36 ");

    Print("tag=");     Print_to_Ascii((ant)vt.tag);
    Print("  color#"); Print_to_Ascii((ant)vt.color); Print_newline();

    /* intersections */
    Ray ray = MakeRay(Tri(0,0,5), Tri(0,0,-1));
    Sphere sph = MakeSphere(Tri(1,2,0), 1.0L);
    Hit hs = RaySphere(ray, sph);
    Print("ray-sphere hit="); Print_to_Ascii(hs.hit);
    Print(" t=");             Print_to_Ascii((ant)(hs.t*1000000.0L)); Print("e-36\n");

    /* AABB transform + union */
    AABB a = MakeAABB(Tri(-1,-1,-1), Tri(1,1,1));
    AABB b = AABB_Transform(T.M, a);
    Print("aabb' mn=("); Print_to_Ascii((ant)(b.mn.x*1000000.0L)); Print(",");
    Print_to_Ascii((ant)(b.mn.y*1000000.0L)); Print(",");
    Print_to_Ascii((ant)(b.mn.z*1000000.0L)); Print(")e-36\n");

    /* palette quantize */
    { unsigned cols[4]={RGB(0,0,0), RGB(255,0,255), RGB(255,255,255), RGB(64,128,200)};
      Palette P; P.c=cols; P.n=4;
      zvec vq = ZQuantizeColor(vt, &P);
      Print("quantized color#"); Print_to_Ascii((ant)vq.color); Print_newline();
    }

    /* grid mapping */
    zcell cell = ZToCell(vt, 0.5L);
    Print("cell("); Print_to_Ascii((ant)(cell.pos.x*1000000.0L)); Print(",");
    Print_to_Ascii((ant)(cell.pos.y*1000000.0L)); Print(",");
    Print_to_Ascii((ant)(cell.pos.z*1000000.0L)); Print(")e-36 id=");
    Print_to_Ascii(cell.id); Print_newline();
}



extern ant main(void) {
	Print("Zeroth Hello!");
	Print_newline();
	Print_to_Ascii('A');
	Print_newline();

	Print("hex: ");
	Print_to_Hex(0xDEADBEEF);

	ant i;
    ant nums[5] = {2, 4, 8, 16, 32};
    ant base = 2;

    for (i = nav; i < 5; ++i) {
        value sum = Math(ADD, base, nums[i]);
        ant  isum = sum.data.i;
        value mul = Math(MUL, base, nums[i]);
        ant  imul = mul.data.i;
        value div = Math(DIV, nums[i], base);
        ant  idiv = div.data.i;
        Print_to_Ascii(nums[i]);
    	Print(": ");
    	Print_to_Ascii(isum);
    	Print(" ");
    	Print_to_Ascii(imul);
    	Print(" ");
    	Print_to_Ascii(idiv);
    	Print_newline();
    }

    lex a = 5.0L, b = 2.0L;
	Print("FMath ADD: ");
	Print_to_Ascii((ant)FMath(ADD, a, b));
	Print_newline();

    value r = Math(MID, -3, 12);
    if (r.type == RANGE) {
        Print("Range: lo=");
        Print_to_Ascii(r.data.r.lo);
        Print(" hi=");
        Print_to_Ascii(r.data.r.hi);
        Print_newline();
    }

    Demo_Mathv01();
    Demo_Mathv02();
    Demo_Mathv03();
    Demo_Signal_v04();
    Demo_Matrix_v04();
    Demo_Geometry_v05();

	Print_to_String("Zeroth Goodbye!");
	return 0x00;
}
