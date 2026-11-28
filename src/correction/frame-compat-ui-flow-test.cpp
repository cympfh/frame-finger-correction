#include "frame-compat-ui-flow.hpp"
#include <cassert>
using frame_compat_ui::Command;
int main(){
    frame_compat_ui::Flow savedOn;
    assert(savedOn.next("waiting",true)==Command::None);
    assert(savedOn.next("structurally_compatible",true)==Command::Observe);
    assert(savedOn.next("structurally_compatible",true)==Command::None);
    assert(savedOn.next("observing",true)==Command::None);
    assert(savedOn.next("verified",false)==Command::None);
    assert(savedOn.next("verified",true)==Command::Activate);
    assert(savedOn.next("verified",true)==Command::None);
    assert(savedOn.next("active",false)==Command::None);
    assert(savedOn.next("active",true)==Command::None);
    frame_compat_ui::Flow stale;
    assert(stale.next("verified",true)==Command::None);
    frame_compat_ui::Flow off;
    for(auto state:{"waiting","structurally_compatible","verified","active"})
        assert(off.next(state,false)==Command::None);
    for(auto state:{"","rejected","restore_failed","stopped","known"})
        assert(off.next(state,true)==Command::None);
    assert(off.next("structurally_compatible",true)==Command::Observe);
    off.failed();
    assert(off.next("verified",true)==Command::None);
    assert(off.next("structurally_compatible",true)==Command::None);
    // Re-arm after the driver restored the slot and offers attaching again.
    frame_compat_ui::Flow again;
    assert(again.next("structurally_compatible",true)==Command::Observe);
    assert(again.next("observing",true)==Command::None);
    assert(again.next("verified",true)==Command::Activate);
    assert(again.next("active",true)==Command::None);
    assert(again.next("structurally_compatible",true)==Command::Observe);
    assert(again.next("structurally_compatible",true)==Command::None);
    assert(again.next("verified",true)==Command::Activate);
    for(unsigned i=1;i<frame_compat_ui::Flow::maxRearms;++i){
        assert(again.next("active",true)==Command::None);
        assert(again.next("structurally_compatible",true)==Command::Observe);
    }
    assert(again.next("active",true)==Command::None);
    assert(again.next("structurally_compatible",true)==Command::None); // budget used
    // Controller sleep: active -> restore -> waiting -> back -> attach again.
    frame_compat_ui::Flow sleep;
    assert(sleep.next("structurally_compatible",true)==Command::Observe);
    assert(sleep.next("verified",true)==Command::Activate);
    assert(sleep.next("active",true)==Command::None);
    assert(sleep.next("structurally_compatible",true)==Command::Observe); // restored, offered again
    assert(sleep.next("waiting",true)==Command::None);                    // finger missing
    assert(sleep.next("waiting",true)==Command::None);
    assert(sleep.next("structurally_compatible",true)==Command::Observe); // controllers back
    assert(sleep.next("observing",true)==Command::None);
    assert(sleep.next("verified",true)==Command::Activate);
    assert(sleep.next("active",true)==Command::None);
    // Whole Frame suspended while active (observed 2026-11-22 13:17 -> 22:08):
    // after resume the app first reads a stale (empty) status, then the
    // driver's fresh offer. It must still attach again.
    frame_compat_ui::Flow suspend;
    assert(suspend.next("structurally_compatible",true)==Command::Observe);
    assert(suspend.next("verified",true)==Command::Activate);
    assert(suspend.next("active",true)==Command::None);
    assert(suspend.next("",true)==Command::None);                           // stale file after resume
    assert(suspend.next("",true)==Command::None);
    assert(suspend.next("structurally_compatible",true)==Command::Observe); // offered again
    assert(suspend.next("verified",true)==Command::Activate);
    // A request the driver never took up is sent again after a few polls.
    frame_compat_ui::Flow lost;
    assert(lost.next("structurally_compatible",true)==Command::Observe);
    assert(lost.next("structurally_compatible",true)==Command::None);
    assert(lost.next("structurally_compatible",true)==Command::None);
    assert(lost.next("structurally_compatible",true)==Command::Observe);   // re-sent
    assert(lost.next("observing",true)==Command::None);
    // Final states still never re-arm.
    frame_compat_ui::Flow final;
    assert(final.next("structurally_compatible",true)==Command::Observe);
    for(int i=0;i<10;++i)assert(final.next("rejected",true)==Command::None);
    assert(final.retry()==Command::None); // still rejected, no offer to answer

    // Restart button: stuck on an unanswered offer (after a system suspend).
    frame_compat_ui::Flow stuck;
    assert(stuck.next("structurally_compatible",true)==Command::Observe);
    assert(stuck.next("structurally_compatible",true)==Command::None);
    assert(stuck.retry()==Command::Observe); // same offer, answered again
    assert(stuck.next("verified",true)==Command::Activate);
    assert(stuck.next("active",true)==Command::None);

    // Restart while already correcting: stop first (driver goes back to
    // structurally_compatible), then the next offer is answered.
    frame_compat_ui::Flow running;
    assert(running.next("structurally_compatible",true)==Command::Observe);
    assert(running.next("verified",true)==Command::Activate);
    assert(running.next("active",true)==Command::None);
    assert(running.retry()==Command::None);
    assert(running.next("structurally_compatible",true)==Command::Observe);
    assert(running.next("verified",true)==Command::Activate);
    assert(running.next("active",true)==Command::None);
}
