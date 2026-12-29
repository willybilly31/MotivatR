// MotivatR, STM32F072CBT6. Uses the 8 MHz reset clock.
#include <stdint.h>

constexpr unsigned FOCUS_SECONDS = 25 * 60;
#ifndef HEIGHT
#define HEIGHT 32
#endif
static_assert(HEIGHT == 32 || HEIGHT == 64);
constexpr char messages[][16] = {
    "ONE SMALL STEP", "YOU GOT THIS", "START MESSY", "TRY ONE IDEA",
    "MAKE A THING", "KEEP GOING", "TAKE A BREATH", "PROGRESS COUNTS"
};
namespace {
struct Pet {
    unsigned seconds, last, message;
    bool running, done, started;
    unsigned update(unsigned now, unsigned keys);
    void draw(uint8_t *buf, unsigned now) const;
};

// One event per debounced press. Return the beep duration in milliseconds.
unsigned Pet::update(unsigned now, unsigned keys) {
    unsigned beep = 0;
    if (running) {
        while (now - last >= 1000) {
            last += 1000;
            if (--seconds == 0) {
                running = false;
                done = true;
                return 450;
            }
        }
    }
    if (keys & 4) {
        running = done = started = false;
        seconds = FOCUS_SECONDS;
    } else if (keys & 2) {
        if (done) seconds = FOCUS_SECONDS;
        done = false;
        started = true; running = !running;
        last = now;
        beep = 50;
    } else if (keys & 1) {
        if (++message == sizeof messages / sizeof messages[0]) message = 0;
        done = false;
        if (!seconds) {seconds = FOCUS_SECONDS; started = false;}
    }
    return beep;
}

// Five columns per character, A-Z, 0-9 and colon.
static const uint8_t font[][5] = {
 {126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
 {127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
 {65,65,127,65,65},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
 {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
 {62,65,81,33,94},{127,9,25,41,70},{70,73,73,73,49},{1,1,127,1,1},
 {63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
 {3,4,120,4,3},{97,81,73,69,67},
 {62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},
 {24,20,18,127,16},{39,69,69,69,57},{60,74,73,73,48},{1,113,9,5,3},
 {54,73,73,73,54},{6,73,73,41,30},{0,54,54,0,0}
};
static void label(uint8_t *out, const char *s) {
    unsigned n=0;
    while(s[n]) n++;
    out += 80 - 3*n;
    for (; *s; s++,out+=6) {
        if (*s==' ') continue;
        unsigned i = *s >= 'A' ? *s-'A' : 26+*s-'0';
        for(int c=0;c<5;c++) out[c]=font[i][c];
    }
}
void Pet::draw(uint8_t *buf, unsigned now) const {
    for (int i=0;i<512;i++) buf[i]=0;
    // Little pixel ghost with a scalloped hem.
    for (int x=3;x<=28;x++) {
        int d=x<16?15-x:x-16;
        int top=3+(d>6?2:0)+(d>9?3:0)+(d>11?4:0);
        int end=29-((x/4)&1)*3;
        for(int y=top;y<end;y++) {
            if ((x==9 || x==10 || x==21 || x==22) &&
                y>=11 && y<=15 && ((now&4095)>150 || y==14)) continue;
            if (x>=13 && x<=18 && y==((x==13||x==18)?18:19)) continue;
            buf[128*(y/8)+x] |= 1u<<(y&7);
        }
    }
    label(buf,done?"NICE WORK":messages[message]);
    label(buf+256,done?"ALL DONE":running?"FOCUS":!started?"READY":"PAUSED");
    volatile unsigned sec=seconds, min=0;
    while(sec>=60){min++;sec-=60;}
    char time[]="00:00";
    while(min>=10){time[0]++;min-=10;}
    while(sec>=10){time[3]++;sec-=10;}
    time[1]+=min; time[4]+=sec;
    label(buf+384,time);
}

// Sample every millisecond, including while the OLED is being written.
struct Buttons {
    unsigned raw, stable, elapsed;
    __attribute__((always_inline)) unsigned sample(unsigned value) {
        if (raw != value) { raw=value; elapsed=0; }
        if (elapsed < 25) ++elapsed;
        if (elapsed < 25) return 0;
        unsigned pressed = raw & ~stable;
        stable = raw;
        return pressed;
    }
};

#ifndef TEST
#define REG(a) (*(volatile uint32_t *)(a))
#define PB 0x48000400u
#define PA 0x48000000u
#define SCL (1u<<8)
#define SDA (1u<<7)
static volatile unsigned ticks, sound, pending;
static Buttons buttons;
static void tick(void) {
    ticks++;
    if ((ticks & 3u)==0) pending |= buttons.sample(~REG(PB+0x10) & 7u);
    if(sound) {
        sound--;
        REG(PA+0x18) = (sound&1) ? 1u<<6 : 1u<<22;
    }
}
static void wait_us_step(void) {
    for(volatile int i=0;i<5;i++) {}
}
// Open-drain software I2C for the OLED.
static void line(unsigned mask, bool high) {
    REG(PB+0x18)=high?mask:mask<<16;
    wait_us_step();
}
static bool send_byte(uint8_t value) {
    for(int i=7;i>=0;i--) {
        line(SDA,value & (1<<i));
        line(SCL,true); line(SCL,false);
    }
    line(SDA,true); line(SCL,true);
    bool ack=!(REG(PB+0x10)&SDA);
    line(SCL,false);
    return ack;
}
static bool write_oled(unsigned addr, unsigned mode, const uint8_t *data, unsigned n) {
    line(SDA,false); line(SCL,false);
    bool ok=send_byte(addr<<1) && send_byte(mode);
    while(ok && n--) ok=send_byte(*data++);
    line(SDA,false); line(SCL,true); line(SDA,true);
    return ok;
}
static unsigned start_display(void) {
    static const uint8_t init[]={
        0xae,0xd5,0x80,0xa8,HEIGHT-1,0xd3,0,0x40,0x8d,0x14,0x20,0,
        0xa1,0xc8,0xda,HEIGHT==32?2:18,0x81,0x70,0xd9,0xf1,0xdb,0x40,
        0xa4,0xa6,0x21,0,127,0x22,0,HEIGHT/8-1,0xaf
    };
    for(unsigned addr=0x3c;addr<=0x3d;addr++)
        if(write_oled(addr,0,init,sizeof init)) return addr;
    return 0;
}
static void reset(void) {
    ticks=0; sound=0; pending=0;
    buttons.raw=buttons.stable=buttons.elapsed=0;
    REG(0x40021014u) |= 3u<<17; // GPIOA and GPIOB
    REG(PA)=(REG(PA)&~(3u<<12))|(1u<<12);
    REG(PB+0x18)=SCL|SDA;
    REG(PB+4)|=SCL|SDA;
    REG(PB+12)=0x14015; // pull up PB0,1,2,7,8
    REG(PB)=0x14000;
    REG(0xe000e014u)=1999; // SysTick at 4 kHz
    REG(0xe000e018u)=0;
    REG(0xe000e010u)=7;
    while(ticks<400) {}
    Pet pet={FOCUS_SECONDS,0,0,false,false,false};
    uint8_t frame[128*HEIGHT/8];
    for(volatile unsigned i=0;i<sizeof frame;i++) frame[i]=0;
    unsigned addr=0, prior=0, now=0;
    bool blink=false, dirty=true;
    for(;;) {
        unsigned current=ticks;
        now+=(current-prior)>>2;
        prior+=(current-prior)&~3u;
        unsigned press=0;
        if (pending) {
            __asm volatile("cpsid i" ::: "memory");
            press=pending;
            pending=0;
            __asm volatile("cpsie i" ::: "memory");
        }
        unsigned before=pet.seconds;
        unsigned beep=pet.update(now,press);
        if(beep) sound=beep*4;
        bool shut=(now&4095)<=150;
        if(dirty || press || before!=pet.seconds || blink!=shut) {
            blink=shut;
            if(!addr) addr=start_display();
            pet.draw(frame+(HEIGHT-32)*8,now);
            if(addr && !write_oled(addr,0x40,frame,sizeof frame)) addr=0;
            dirty=false;
        }
    }
}
static void fault(void){for(;;){}}
__attribute__((section(".vectors"),used))
static const uintptr_t vectors[48]={
    0x20004000,(uintptr_t)reset,(uintptr_t)fault,(uintptr_t)fault,
    0,0,0,0,0,0,0,0,0,0,0, (uintptr_t)tick  // SysTick, vector 15
};
#endif
}
