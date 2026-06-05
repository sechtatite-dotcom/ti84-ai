````markdown
# TI-84 AI - Complete Hardware & Software Setup Guide
## Generic ESP32-S3 Camera Integration with Gemini AI & Battery Support

---

## 📋 TABLE OF CONTENTS

1. **Hardware Overview & Components**
2. **Understanding Soldering & Connections**
3. **Step-by-Step Wiring Guide with Diagrams**
4. **Getting Your Gemini API Key (FREE)**
5. **Flashing the ESP32-S3**
6. **Calculator Setup**
7. **Deep Sleep Battery Management**
8. **Troubleshooting**

---

## 1️⃣ HARDWARE OVERVIEW

### What You'll Need

| Component | Purpose | Where to Buy |
|-----------|---------|--------------|
| **Seeed Studio XIAO ESP32-S3 Sense** | Main microcontroller with camera port | Seeed Studio, Amazon |
| **OV5640 Camera Module** | Takes photos for AI analysis | Amazon, AliExpress |
| **USB-C Cable** | Flashing firmware to ESP32 | Any USB-C cable |
| **TI-84 Plus (Non-CE)** | Your calculator | You probably have this |
| **2.5mm TI Link Cable** OR **Dupont Wires** | Connects ESP32 to calculator | Amazon or salvage from old cable |
| **Micro Lipo Battery (3.7V, ~1000mAh)** | Powers everything | Amazon, Adafruit, SparkFun |
| **JST Connector** | Plugs battery in safely | SparkFun, Adafruit |
| **Soldering Iron + Solder** | Connects wires to test pads | Any hardware store |
| **Small screwdriver (Phillips)** | Opens TI-84 case | Standard tool |
| **Multimeter** | Tests connections (optional but helpful) | Harbor Freight, Amazon |

---

## 2️⃣ UNDERSTANDING SOLDERING & CONNECTIONS

### What is Soldering?

**Soldering** is joining two pieces of metal (like a wire and a circuit board pad) by melting a third metal (solder) between them. Think of it like welding, but at much lower temperatures.

#### Key Soldering Terms:

- **Solder**: A metal alloy (usually tin + lead or lead-free) that melts at ~180-200°C
- **Flux**: A chemical that helps solder flow smoothly (usually in the solder)
- **Test Pad**: Small metal circles on circuit boards where wires connect
- **Ring**: The outer sleeve of the TI link connector (one data line)
- **Tip**: The inner pin of the TI link connector (other data line)
- **JST Connector**: Standardized two-pin connector for batteries (polarized - can't plug in backwards)

### Soldering to Test Pads (The Slip Sleeve Method)

**What's a slip sleeve?** It's a tiny plastic tube that slides onto a component lead or wire. When you solder:

1. **Position the wire** onto the test pad
2. **Apply solder** to both the pad and wire simultaneously
3. The solder melts and creates a bond between them
4. **Slip a tiny plastic tube** (heat shrink) over the connection for insulation

This prevents accidental shorts and keeps connections stable.

---

## 3️⃣ STEP-BY-STEP WIRING GUIDE

### ESP32-S3 Pinout

```
                    USB-C
                      |
        ┌─────────────────────┐
        │  XIAO ESP32-S3      │
      P │                     │ D
      O │  D0         D9      │ 0
      W │  D1         D8      │ 
      E │  D2         D7      │
      R │  D3         D6      │
        │  D4         D5      │
        │  3V3        GND     │
        │  GND        5V (NC) │
        └─────────────────────┘
        Camera Port Below
```

### Calculator TI Link Port (2.5mm Jack)

```
        Viewed from Outside
        
        ┌─────────────────┐
        │      RING       │  ← Outer ring (D1)
        │   ┌─────────┐   │
        │   │   TIP   │   │  ← Center pin (D0)
        │   └─────────┘   │
        └─────────────────┘
```

### The Wiring (What Connects to What)

| ESP32 Pin | Goes To | Calculator Pin | Wire Color (Suggested) |
|-----------|---------|-----------------|----------------------|
| D0 | TI Link Tip | Tip | **Red** |
| D1 | TI Link Ring | Ring | **Yellow** |
| GND | TI Link Sleeve | Ground | **Black** |
| 5V | Battery+ via JST | Positive | **Red** |
| GND | Battery- via JST | Negative | **Black** |

### Complete Connection Diagram

```
    ┌─────────────────────────────────────────────┐
    │                                             │
    │     XIAO ESP32-S3                          │
    │  ┌─────────────────────────┐               │
    │  │ USB-C (for flashing)    │               │
    │  │ D0────┐                 │               │
    │  │ D1────┼─────────────────────→ To TI-84  │
    │  │ GND───┼─────────────────────→ To TI-84  │
    │  │ 5V────┼──→ JST Battery       │          │
    │  │ GND───┼──→ JST Battery       │          │
    │  │        │                 │   │          │
    │  │  Camera Port (CSI)    │   │          │
    │  │  Connect OV5640 here  │   │          │
    │  └─────────────────────────────┘          │
    │                                             │
    └─────────────────────────────────────────────┘
            │              │            │
            ↓              ↓            ↓
        [USB-C]      [TI-84 Link]   [Battery JST]
```

---

## 4️⃣ PHYSICAL WIRING - THE DETAILED STEPS

### Step 1: Prepare Your Wires

1. Get 3 wires (22 AWG recommended - thin but sturdy):
   - 1 red wire (for positive/data)
   - 1 yellow wire (for data)
   - 1 black wire (for ground)

2. Cut them to ~15cm each

3. **Strip both ends**: Remove ~5mm of plastic coating from each end
   - Use wire strippers or carefully use a knife
   - Don't cut the wire itself - just the plastic!

### Step 2: Identify the ESP32 Test Pads

Looking at your XIAO ESP32-S3:

```
        TOP VIEW (USB on left)
        
        USB-C    ←  ← This way
        
    D0  [Pad]
    D1  [Pad]  ← These are the pins we use
    GND [Pad]
    
    5V  [Pad]
    GND [Pad]  ← For battery
```

### Step 3: Solder Wires to ESP32-S3

**Safety First:**
- Use a soldering iron (25-40W recommended)
- Work in a ventilated area
- Let the iron heat up for 1-2 minutes
- Wear safety glasses

**Process for each wire:**

1. **Tin the pad** (optional but helps):
   - Touch hot iron to test pad for 2 seconds
   - Touch a tiny bit of solder to the pad
   - Remove iron (the solder should stick to the pad)

2. **Position the wire**:
   - Hold wire against the pad (use helping hands or tape)
   - Hold it steady - don't move it!

3. **Solder the connection**:
   - Touch the hot iron to BOTH the wire and pad (at the same time)
   - Hold for 2-3 seconds
   - Bring solder to the joint (not directly to the iron)
   - Let the solder flow around the wire (you'll see it melt and fill in)
   - Remove solder, then remove iron
   - **Don't move the wire for 5 seconds** - let it cool

4. **Result**: You should see a shiny cone of solder around the wire

**Bad solder joints look like:**
- ❌ Dull/grainy (not shiny) - **too cold**
- ❌ Giant blob - **too much solder**
- ❌ Wire moves when you touch it - **not cooled, or cold joint**
- ✅ Shiny, smooth cone - **perfect!**

### Step 4: Use Heat Shrink Tubing

1. Before soldering, slide a tiny piece of heat shrink over the wire (if you forget, you can slide it after)
2. After solder cools, use a heat gun or lighter to shrink it over the connection
3. This insulates the solder joint and prevents shorts

### Step 5: Mount the OV5640 Camera

The XIAO ESP32-S3 Sense has a **CSI camera port** (small ribbon cable port) on the bottom.

1. **Gently lift the black latch** on the camera port
2. **Slide the camera ribbon cable** in (shiny side faces up)
3. **Push the latch down** to lock it
4. If camera doesn't focus, **loosen the lens** slightly (rotate counter-clockwise)

---

## 5️⃣ GETTING YOUR GEMINI API KEY (FREE!)

### Why Gemini? It's FREE! 

Google's Gemini 1.5 Flash model:
- **No credit card required for testing**
- **60 requests per minute** (plenty for a calculator!)
- **Free tier gives you tokens for learning**

### How to Get It:

1. **Go to**: https://ai.google.dev/
2. **Click**: "Get API Key"
3. **Sign in** with your Google account (or create one)
4. **Create new API key** for "Gemini API"
5. **Copy the key** (looks like: `AIza...XyZ123...`)
6. **Keep it safe!** This key lets you use Gemini

### Important Security Notes:

- ⚠️ **Never share your API key** on GitHub or in public code
- ⚠️ **Never commit it to version control** 
- The firmware stores it in encrypted flash memory on the ESP32
- If you lose it, you can regenerate it in your Google Cloud console

---

## 6️⃣ FLASHING THE ESP32-S3

### What is "Flashing"?

**Flashing** = uploading the firmware (program code) to the ESP32's memory. Think of it like putting a new operating system on your computer.

### Prerequisites:

1. **Python 3** - https://www.python.org/downloads/
2. **Git** - https://git-scm.com/
3. **VS Code** - https://code.visualstudio.com/
4. **PlatformIO IDE Extension** (install from VS Code extensions)

### Step 1: Clone the Repository

```bash
git clone https://github.com/sechtatite-dotcom/ti84-ai.git
cd ti84-ai
git checkout gemini-battery-support
```

### Step 2: Install PlatformIO

In VS Code:
1. Go to Extensions (left sidebar, square icon)
2. Search for "PlatformIO"
3. Click Install (by PlatformIO)
4. Restart VS Code

### Step 3: Connect ESP32 to Computer

1. Plug ESP32 into your computer with USB-C cable
2. Your computer should recognize it as a serial port

### Step 4: Build the Firmware

```bash
# Open terminal in VS Code (Ctrl+` on Windows/Linux, Cmd+` on Mac)
platformio run
```

This compiles the code. It takes 1-2 minutes. You should see:
```
✓ BUILD SUCCEEDED
```

### Step 5: Flash to ESP32

```bash
platformio run --target upload
```

Watch the output:
```
Uploading .pio/build/xiao_esp32s3/firmware.bin
[====== 50% ] Writing at 0x00010000...
[====== 100%] Finished successfully
```

### Step 6: Verify It Worked

```bash
platformio device monitor --baud 115200
```

You should see:
```
=== TI-84 AI Firmware ===
PIN_TIP=D0, PIN_RING=D1
Loading credentials...
Ready. Waiting for calculator...
```

If you see errors, check:
- USB cable is plugged in
- COM port is correct
- ESP32 is properly powered

---

## 7️⃣ CALCULATOR SETUP

### Step 1: Open the TI-84

1. **Unscrew** the back of your TI-84 (usually 5-6 screws)
2. **Carefully open** the calculator
3. Your battery compartment is on the right side

### Step 2: Install the Wiring Inside

1. **Route the three wires** (Red/Yellow/Black) from the ESP32 to the link port
2. **The link port** is typically on the bottom of the calculator's PCB (circuit board)
3. **Solder the wires** to the link port:
   - **Red wire** → Link Port **TIP** (center pin)
   - **Yellow wire** → Link Port **RING** (outer ring)
   - **Black wire** → Link Port **SLEEVE** (ground)

### Step 3: Install Battery

1. **Connect the battery to ESP32**:
   - Plug the micro Lipo battery into the JST connector on the ESP32
   - The connector is polarized - it only plugs in one way

2. **Position battery** in the calculator case (usually near the bottom)

3. **Secure with double-sided tape** (don't use hot glue - it's hard to remove!)

### Step 4: Close Calculator

1. **Route wires carefully** so nothing pinches
2. **Close the back cover**
3. **Screw it back together**

### Step 5: First Time Setup on Calculator

1. **Turn on calculator** (Power button - if it doesn't turn on, your battery isn't connected!)

2. **On home screen**, type:
   ```
   Send({1})
   ```
   (To find Send: Press 2ND → CATALOG → L → scroll to "Send(")

3. **Press ENTER**
   - This sends the unlock code
   - The ESP32 responds by sending the TI-BASIC program

4. **Wait 5-10 seconds** for the program to install

5. **Exit and run** `prgmTIAI`:
   ```
   2ND → [PRGM] → TIAI → ENTER
   ```

### Step 6: Connect to WiFi

The first time:

1. In the TI-BASIC menu, go to: **SETTINGS > CONFIGURE**
2. **Do NOT connect to WiFi yet** - ESP32 is in AP (Access Point) mode
3. **On your phone/laptop**, look for WiFi network: **`TI84AI`**
4. **Password**: `12345678`
5. **Open a browser** and go to: `192.168.4.1`
6. You'll see a config page - enter:
   - **WiFi SSID**: Your home WiFi name
   - **WiFi Password**: Your home WiFi password
   - **Gemini API Key**: Your free key from Google (step 5️⃣)
   - **Enable Deep Sleep**: YES (to save battery)
   - **Click SAVE**

7. **The ESP32 reboots** and connects to your WiFi

8. **Back on calculator**, go to: **SETTINGS > CONNECT**
   - Should show: `CONNECTED`

---

## 8️⃣ DEEP SLEEP BATTERY MANAGEMENT

### What is Deep Sleep?

**Deep Sleep** is when the ESP32 turns off almost everything to save power. It's like putting your calculator in hibernation instead of just leaving it on.

- **Normal Mode**: Uses ~80mA (drains battery in ~12 hours)
- **Light Sleep**: Uses ~5mA (a bit better)
- **Deep Sleep**: Uses ~10µA (MUCH better - could last weeks!)

### How It Works

The firmware **automatically** enters deep sleep if:

1. **No commands from calculator** for 5 minutes
2. **Battery voltage** is above 4.5V (safe threshold)
3. **Deep sleep is enabled** in config (it is by default)

When deep sleep triggers:
- ESP32 turns off WiFi, CPU, and camera
- RTC (Real Time Clock) keeps running
- Battery consumption drops to basically nothing
- Wakes up when calculator sends command

### Enable/Disable Deep Sleep

In the web config portal (192.168.4.1):
- **Deep Sleep**: Toggle ON or OFF
- **Default**: ON (saves battery)

### Monitor Battery Health

On calculator, you can check battery voltage:
- The display will show battery status
- If voltage drops below 4.5V:
  - Deep sleep is **disabled** (prevents data loss)
  - You should recharge or replace battery soon

---

## 9️⃣ TROUBLESHOOTING

### Problem: "No ACK after EOT" Error

**What it means**: The program transfer said it failed, but it usually worked anyway

**Fix**: This is normal - don't worry! The program was probably installed fine. Try running `prgmTIAI` anyway.

### Problem: ESP32 Won't Flash

**Check:**
1. USB cable is plugged in
2. ESP32 shows up in Device Manager / System Report
3. Try a different USB port
4. Try holding the BOOT button while connecting

**If still stuck:**
```bash
esptool.py --port COM3 erase_flash  # Windows - replace COM3 with your port
esptool.py --port /dev/ttyACM0 erase_flash  # Linux
```

### Problem: Calculator Won't Find ESP32

**Check:**
1. Wires are soldered correctly (use multimeter to test continuity)
2. D0 and D1 are connected to TIP and RING
3. Ground is connected
4. Try `Send({1})` again to resend the program

### Problem: "No WiFi CFG" Message

**Meaning**: The ESP32 doesn't have WiFi settings saved

**Fix**:
1. On calculator, go to **SETTINGS > CONFIGURE**
2. Connect phone to `TI84AI` WiFi
3. Go to 192.168.4.1
4. Enter your WiFi SSID, password, and Gemini key
5. Click SAVE
6. Try CONNECT again

### Problem: Camera Not Working

**Errors might say**: "CAMERA FAIL"

**Check:**
1. Camera ribbon is fully plugged into CSI port
2. Ribbon is facing the correct direction (shiny side up)
3. Lens isn't stuck (loosen gently by rotating)

### Problem: Battery Won't Charge

**ESP32 doesn't have built-in charging!**

Solution: Use a micro-USB charger designed for Lipo batteries:
- **Adafruit USB LiPoly Charger** (~$10)
- **TP4056 charger board** (~$2 on Amazon)

Connect charger to battery, then plug into USB power source.

---

## 🔟 ADVANCED: CUSTOMIZING THE FIRMWARE

### Change the Model

In `include/config.h`:

```c
#define GEMINI_MODEL "gemini-1.5-flash"  // Fast (your choice)
// OR
#define GEMINI_MODEL "gemini-1.5-pro"    // Smarter but slower
```

Rebuild and reflash:
```bash
platformio run --target upload
```

### Change Camera Quality

In `include/config.h`:

```c
#define CAM_PROFILE_DEFAULT CAM_PROFILE_BALANCED  // Current
// Options:
// CAM_PROFILE_LOW      - Fast, lower quality
// CAM_PROFILE_BALANCED - Good balance (default)
// CAM_PROFILE_HIGH     - Slow, best quality
```

### Change Sleep Timeout

In `include/config.h`:

```c
#define DEEPSLEEP_TIMEOUT_MS  300000  // 5 minutes - change to your preference
// 60000 = 1 minute
// 300000 = 5 minutes (default)
// 600000 = 10 minutes
```

---

## 📝 IMPORTANT REMINDERS

✅ **DO:**
- Test connections with a multimeter before soldering
- Keep your Gemini API key secret
- Recharge battery when voltage is low
- Backup your calculator programs before opening it

❌ **DON'T:**
- Drop soldering iron on wires
- Leave calculator open for extended periods
- Share your API key
- Use low-quality USB cables (they won't flash reliably)
- Bend the camera ribbon cable too much

---

## 🆘 STILL STUCK?

1. **Check serial logs**: `platformio device monitor --baud 115200`
2. **Re-read the README.md** in the repo
3. **Check your wiring** with a multimeter (continuity test)
4. **Try flashing again** - sometimes it just needs a retry
5. **Open a GitHub issue** in the repo with:
   - Serial log output
   - Which step you're stuck on
   - Photo of your wiring (if possible)

---

## 📚 REFERENCE

- **PlatformIO**: https://platformio.org/
- **ESP32-S3 Datasheet**: https://www.espressif.com/
- **Gemini API Docs**: https://ai.google.dev/docs
- **TI-84 Link Protocol**: https://education.ti.com/

Good luck! You're building something awesome! 🚀
````
