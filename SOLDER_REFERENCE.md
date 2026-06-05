````markdown
# Solder Pad Reference & Wiring Diagrams
## Generic ESP32-S3 Camera to TI-84 Plus Connection

---

## 🔴 CRITICAL: Know Your Pads BEFORE You Solder

**SOLDERING IN THE WRONG PLACE WILL DESTROY YOUR ESP32!**

Always test with a multimeter in continuity mode before soldering:
```
[Multimeter] → Set to Ω (Ohm symbol)
→ Touch red probe to pad
→ Touch black probe to ground (GND pad)
→ Should read 0Ω (continuity) for wires already on that pad
→ Should read ∞ (no continuity) for empty pads
```

---

## 📍 ESP32-S3 XIAO Pad Locations

### TOP VIEW (USB-C facing left)

```
    USB-C Port
    ↓
    ┌─────────────────────────────────┐
    │  ← TOP SIDE OF BOARD            │
    │                                 │
    │ Pin Layout (left side):         │
    │ □ 5V      □ GND (top)           │
    │ □ GND     □ D9 (ADC battery)    │
    │ □ D0 ◄─── SOLDER HERE (TIP)     │
    │ □ D1 ◄─── SOLDER HERE (RING)    │
    │ □ D2     □ D8                   │
    │ □ D3     □ D7                   │
    │ □ D4     □ D6                   │
    │ □ D5     □ GND (bottom)         │
    │                                 │
    │  Camera port ↓↓↓                │
    │ ┌────────────────────────────┐  │
    │ │     CSI Camera Port        │  │
    │ │  [Ribbon Connector Area]   │  │
    │ └────────────────────────────┘  │
    └─────────────────────────────────┘
```

### BOTTOM VIEW (USB-C facing left)

```
    ┌─────────────────────────────────┐
    │  ← BOTTOM SIDE OF BOARD         │
    │                                 │
    │ Battery JST Connector:          │
    │ ┌──────────────┐                │
    │ │ + (Red)      │  Battery (+)   │
    │ │ - (Black)    │  Battery (-)   │
    │ └──────────────┘                │
    │                                 │
    │ Power Pads:                     │
    │ □ 5V   ◄─── SOLDER HERE        │
    │ □ GND  ◄─── SOLDER HERE        │
    │                                 │
    └─────────────────────────────────┘
```

---

## 🎯 Three Wires: Where They Go

| Wire Color | Source Pad | Goes To | TI-84 Connection |
|-----------|-----------|---------|-----------------|
| **RED** | D0 | TI Link Cable TIP | Center pin (inner) |
| **YELLOW** | D1 | TI Link Cable RING | Outer ring |
| **BLACK** | GND | TI Link Cable SLEEVE | Ground/Outer shell |

---

## 🔌 TI-84 Plus Link Port Pinout

The 2.5mm jack on bottom of calculator (looking from outside):

```
        Outside view of TI-84 link port:
        
             ┌──────┐
             │OUTER │  ← RING (Yellow wire)
             │ ┌──┐ │
             │ │TI│ │  ← TIP (Red wire)
             │ └──┘ │
             │SHELL │  ← SLEEVE/GROUND (Black wire)
             └──────┘
             
        Electrical schematic:
        
        TIP (Center pin D0)    ↔  Data Line 1
        RING (Outer ring D1)   ↔  Data Line 2
        SLEEVE (Ground)        ↔  Ground
```

### How to Find These Pads

**INSIDE the TI-84 (you'll need to open it):**

1. **Unscrew the back** (5-6 Phillips head screws)
2. **Look at the PCB** (the main circuit board inside)
3. **Find the link port connector** - usually bottom-left or bottom-center
4. Look for **3 pads** labeled:
   - `TIP` (usually has a tiny label)
   - `RING` (usually has a tiny label)
   - `GND` or `SLEEVE` (usually has a tiny label)

If no labels are visible:
- The **center** pad is TIP (D0 / Red)
- The **outer ring** pad is RING (D1 / Yellow)
- The **outer shell** or nearby large pad is SLEEVE/GND (Black)

---

## 🔥 Solder Pad Sizes (Actual Measurements)

### ESP32-S3 Test Pads

```
ESP32 D0 Pad:
  ┌─────────────┐
  │   ~2mm      │  Width: ~2mm
  │   ×  2mm    │  Height: ~2mm
  └─────────────┘
  
  → This is SMALL! Use thin 22 AWG wire
  → Pad is roughly the size of a grain of rice
```

### TI-84 Link Port Pads

```
TI-84 TIP Pad:
  ┌──────────────┐
  │   ~3mm       │  Width: ~3mm
  │   ×  2mm     │  Height: ~2mm
  └──────────────┘
  
  → Slightly larger than ESP32 pads
  → Still requires precision
  
Ring & Sleeve pads are similar sizes
```

---

## 🔧 The Actual Soldering Process (Step-by-Step with Measurements)

### ✋ Setup Phase

1. **Gather materials**:
   - Soldering iron (25-40W, tip temperature ~350°C / 660°F)
   - Solder (60/40 tin/lead or lead-free)
   - Wire (22 AWG stranded, 1m total)
   - Heat shrink tubing (1/8" diameter)
   - Helping hands (3rd hand tool)
   - Wet sponge (for cleaning iron tip)

2. **Prepare wires** (per wire):
   - Cut 15cm length
   - Strip 5mm of plastic from each end
   - Twist the bare strands together tightly
   - Pre-tin if desired (coat with thin solder layer)

### 🔴 Soldering to ESP32-S3 D0 Pad (Red wire to TIP)

```
BEFORE:
  Bare pad on ESP32, no solder
  
  ┌──────────┐
  │ D0 Pad   │  ← Shiny copper color
  │ (empty)  │
  └──────────┘
  
STEP 1: Position the wire
  Iron tip
       ↓
  [Red wire] ──────→ [D0 Pad]
       ↓
     Iron goes under wire + on pad simultaneously

STEP 2: Apply heat (2-3 seconds)
  Touch BOTH the pad AND the wire with the iron tip
  
STEP 3: Feed solder (quarter-sized amount)
  Bring solder to the joint (NOT directly to iron)
  Watch it flow around the wire
  
STEP 4: Remove solder, then remove iron
  Order matters! Remove solder first, then iron
  
AFTER:
  ┌──────────┐
  │ D0 Pad   │  ← Shiny silver bump (solder)
  │ [wire]   │  ← Red wire sticking out
  └──────────┘
  
GOOD joint looks like:
  - Shiny (not dull/grainy)
  - Cone-shaped around the wire
  - ~2-3mm height
  
BAD joints:
  - Dull/grainy (cold solder)
  - Too much solder (giant blob)
  - Wire falls off when you touch it (not cooled)
```

### 🔴 Soldering to TI-84 Link Port (Yellow wire to RING)

The process is identical, but the pad is on the PCB INSIDE the calculator:

```
BEFORE (inside calculator):
  ┌────────────────────────────────┐
  │  Circuit Board (PCB)           │
  │                                │
  │  Visible pads:                 │
  │  [TIP] ← We just soldered here │
  │  [RING] ← We're soldering here │
  │  [GND]  ← Next                 │
  │                                │
  └────────────────────────────────┘
  
Location hint: Link port is usually at bottom-left
              of PCB, sticking downward
              
STEP-BY-STEP (same as ESP32):
  1. Heat BOTH pad and wire (2-3 sec)
  2. Feed solder to the joint
  3. Remove solder
  4. Remove iron
  5. Wait 5 seconds to cool
```

### 🔴 Soldering to Ground (Black wire)

Ground pads are usually larger, so this is easier:

```
GND Pad location: Usually has a large copper pad

TIPS:
  - Larger pads are forgiving
  - More heat capacity
  - Less likely to melt plastic nearby
  - Same soldering technique
```

---

## 🔥 Heat Shrink Tubing Installation

**What**: Plastic tube that shrinks when heated
**Why**: Protects solder joint from shorts and oxidation
**When**: After solder cools

### Installation

```
BEFORE soldering (ideal):
  [Wire] ────────────
         ↑
    Heat shrink tube
    (1-2cm length)
    
  Slide tube over bare wire BEFORE soldering
  
AFTER soldering:
  [Wire + Solder] ────────────
         ↑↑↑↑↑↑↑
    Heat shrink tube (still not shrunk)
    
Use heat gun or lighter:
  1. Aim heat at tube (not directly at solder)
  2. Tube shrinks inward around wire
  3. Stop when snug (3-5 seconds)
  
  ⚠️ Don't overheat - melts into wire
  
FINAL RESULT:
  [Wire] ──[shrunk tube]──────
  
  The tube now covers and protects the solder
```

---

## 🔌 Battery JST Connector Soldering (Alternative: Pre-Connectorized)

**SIMPLEST APPROACH**: Buy battery with pre-soldered JST connector

If soldering yourself:

```
JST-PH 2.0 Connector

  Positive pin (red):  [+]
  Negative pin (black):[−]
  
Solder to:
  ESP32 5V pad     ← Red wire/pin
  ESP32 GND pad    ← Black wire/pin
  
CAREFUL: JST connectors have small pins!
  - Use small solder amounts
  - Risk: Too much heat melts the connector plastic
  - Recommended: Pre-soldered battery packs from Adafruit
```

---

## 📊 Continuity Testing Checklist

After soldering ALL THREE WIRES, test with multimeter:

```
SETUP:
  Multimeter: Set to Ω (ohm/continuity mode)
  Turn on beeper if available

TEST 1: ESP32 D0 → TI-84 TIP
  Red probe: ESP32 D0 pad (the solder joint)
  Black probe: TI-84 TIP pad (the solder joint)
  Result: Should read 0Ω or beep (connected)

TEST 2: ESP32 D1 → TI-84 RING
  Red probe: ESP32 D1 pad
  Black probe: TI-84 RING pad
  Result: Should read 0Ω or beep (connected)

TEST 3: ESP32 GND → TI-84 GND
  Red probe: ESP32 GND pad
  Black probe: TI-84 GND/SLEEVE pad
  Result: Should read 0Ω or beep (connected)

TEST 4: No accidental shorts
  Red probe: ESP32 D0
  Black probe: ESP32 GND
  Result: Should read high (∞) or no beep
  
  Red probe: ESP32 D1
  Black probe: ESP32 GND
  Result: Should read high (∞) or no beep

WHAT IF TEST FAILS?

  ❌ 0Ω reading everywhere?
     → Solder bridged two pads
     → Use solder wick or desoldering pump to remove
  
  ❌ No continuity where expected?
     → Wire not fully seated in solder
     → Cold solder joint (dull appearance)
     → Re-heat the joint and feed fresh solder
  
  ❌ Accidental short (0Ω between D0-GND)?
     → Solder blob between pads
     → Use fine solder wick to remove
     → Clean with isopropyl alcohol
```

---

## 📸 Final Inspection Photo Checklist

After soldering, visually inspect each joint:

```
GOOD JOINT:
  ✓ Shiny (reflective silver)
  ✓ Smooth, cone-shaped
  ✓ Wire securely attached
  ✓ No whiskers or spikes
  ✓ Size: ~2-3mm height
  ✓ Complete coverage around wire
  
BAD JOINT:
  ✗ Dull/grainy (cold solder)
  ✗ Blobby (too much solder)
  ✗ Wire wiggles (not cooled)
  ✗ Whisker-like spikes (oxide)
  ✗ Only partially covering wire
  
REPAIR:
  Cold joint → Re-heat and add solder
  Blobby    → Remove with solder wick, re-do
  Whiskers  → Carefully scrape off, re-solder
```

---

## 🚨 Common Mistakes & Fixes

| Mistake | Cause | Fix |
|---------|-------|-----|
| Wire keeps falling off | Didn't wait for solder to cool | Re-heat, ensure full joint |
| Solder won't stick | Pad was oxidized | Clean with flux, try again |
| Giant solder blob | Too much solder used | Use solder wick to remove excess |
| Melted plastic nearby | Iron too hot or held too long | Lower temperature, use <3 seconds |
| Joint is shiny but wire moves | Not fully cooled | Let cool 10+ seconds, don't move |
| Accidentally shorted two pads | Solder bridge | Remove with desoldering pump/wick |
| Burnt pad (black/brown) | Way too hot | Check iron temperature, get new pad if damaged |

---

## 📋 Post-Soldering Checklist

- [ ] All three wires soldered (D0, D1, GND)
- [ ] Multimeter continuity test passes
- [ ] Heat shrink applied to all joints
- [ ] Visual inspection: No cold joints or bridges
- [ ] Wires are mechanically stable (don't wiggle)
- [ ] No solder bridges between pads
- [ ] No burnt areas on PCB or plastic nearby
- [ ] Camera ribbon cable fully inserted (CSI port)
- [ ] Battery JST connector connected to ESP32
- [ ] Calculator case can close with wires routed safely

---

## 🎓 Tips for Success

1. **Solder once, solder right**
   - Rushing leads to cold joints
   - Take your time (30 seconds per joint)

2. **Less is more with solder**
   - Start with a small amount
   - Add more if needed
   - Too much creates reliability issues

3. **Heat the pad, not the iron**
   - Iron heats the pad
   - Solder flows to the hot pad
   - Iron doesn't directly melt solder

4. **Know when it's cooled**
   - Wait 5-10 seconds per joint
   - Solder transitions from shiny wet to dull set
   - This is your signal it's safe to move

5. **Keep iron clean**
   - Wipe on wet sponge every 2-3 joints
   - Dirty iron tip transfers heat poorly
   - Cleaning takes 1 second and saves 10 re-dos

6. **Document your work**
   - Take photos before and after
   - Note which colors go where
   - Helps troubleshooting later

---

## 📞 Still Stuck?

Inspect your work:
1. **Continuity test**: Does multimeter show connections?
2. **Visual test**: Do joints look shiny and smooth?
3. **Physical test**: Are wires mechanically secure?

If all three pass and it STILL doesn't work:
- Check that D0/D1 are not swapped
- Verify ground connection is solid
- Test with a different multimeter
- See SETUP_GUIDE.md troubleshooting section
````
