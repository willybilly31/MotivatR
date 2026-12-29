#define TEST
#include "main.cpp"
#include <assert.h>
#include <stdio.h>
int main(void) {
    Pet p={FOCUS_SECONDS,0,0,false,false,false};
    uint8_t frame[512];
    for(int i=0;i<8;i++) {
        assert(p.message==i);
        p.draw(frame,200);
        p.update(0,1);
    }
    assert(!p.message);
    p.update(100,2);
    p.update(1100,2);
    p.update(6100,0);
    assert(!p.running && p.seconds==1499);
    p.update(6100,2);
    for(unsigned i=1;i<=1499;i++) {
        unsigned beep=p.update(6100+i*1000,0);
        assert(p.seconds==1499-i && beep==(i==1499?450:0));
        p.draw(frame,i*1000);
    }
    assert(p.done && !p.running);
    p.update(1600000,2);
    assert(p.running && p.seconds==1500);
    p.update(1602000,4);
    assert(!p.running && !p.done && !p.started && p.seconds==1500);
    p.update(0xffffff00u,2);
    p.update(744,0);
    assert(p.seconds==1499);
    for(unsigned key=1;key<=4;key*=2) {
        Buttons buttons{};
        for(int j=0;j<10;j++) assert(!buttons.sample(key));
        assert(!buttons.sample(0));
        for(int j=0;j<24;j++) assert(!buttons.sample(key));
        assert(buttons.sample(key)==key);
        for(int j=0;j<500;j++) assert(!buttons.sample(key));
        for(int j=0;j<25;j++) assert(!buttons.sample(0));
    }
    puts("Tests passed");
}
