# Known Issues and Verification Gates

| Item | Status / next check |
|---|---|
| Real ESP32 compile | Not run for the battery-monitor change. Earlier local builds were blocked by missing core/downloads; native tests do not validate ADC/sleep APIs. |
| Native coverage | Controller/motor tests use fake ports; they do not prove ESP32 APIs, task timing, I2S audio or electrical behavior. |
| Board identity | Check WROOM marking, regulator and expansion-board routing. GPIO16/17 conflict with PSRAM on other variants. |
| TPS61088 JXL V1.10 | Set/verify 5.00 V before attaching loads. Actual board current, thermal, startup, UVLO and EN behavior remain unverified; EN is not controlled by firmware. |
| IP5306 charging | Chip identity is believed to be IP5306 rather than IP5310; verify the physical marking and K648 module pinout before wiring. BAT port remains on protected pack; OUT unused. A load at the battery port can affect charging/termination; verify net charging and termination while playing. No automatic source mux. |
| Cold boot vs sleep | SW_LOAD powers boost and divider together; GPIO4 wakes normal sleep only. KEY driver and pulse timer removed. |
| Battery ADC | GPIO34 needs 100k/47k 1% divider plus 100nF, protected return and meter calibration. Wire it before using the firmware; missing/zero readings prevent startup. |
| Low-battery limits | Songs require >=3.50 V; 5 s below this latches soft inhibition. Hard sleep at startup <=3.30 V, <=3.30 V for 2 s running, or <=3.00 V on next sample. These are not verified 5-10% SOC or cell absolute limits. |
| Warning audio | Supply /player/low_battery.mp3 on SD. It plays once per record placement at volume 10, motor/LEDs off, maximum 10 s. Missing/failed warning never permits the song. |
| Charging recovery | Songs re-enable after charger-present (2N7000 on GPIO35, VBUS from the IP5306 USB input) AND >=3.70 V for 30 s. Not bench-verified: threshold is a starting point, charging-under-load current is unmeasured, and VBUS presence does not prove charging. IP5306 OUT is not used. |
| Peripheral 5 V switch | Adopted, not bench-verified: GPIO17 -> 2N7000 -> high-side P-MOSFET feeds SW_5V (SD, PN532, amp, LEDs, motor); ESP32 stays on LOAD_5V. Verify turn-on inrush/LOAD_5V dip, Q_PSW heating at peak current, SD/PN532 supply source, and sleep current. It is not a battery disconnect: boost, ESP32 and divider stay on. |
| Help button | Button on input-only GPIO39 needs an external 10k pull-up and must be moved off IP5306 KEY. help.mp3 is user-supplied and plays at the current volume (silent at volume 0). GPIO36/39 can glitch in some ADC/sleep cases; software debounce covers both the help button and the record switch, not bench-verified. It cannot wake deep sleep. |
| Deep sleep current | The peripheral rail is off, but the boost, ESP32 board and divider remain connected and ADC monitoring stops. Low-battery sleep disables all wake sources but is not isolation; switch off and recharge. Keep PCM protection and use a hardware disconnect if autonomous cutoff is required. |
| Boot timing | Stages are minimum offsets; SD/PN532 and decoder calls can block. Two seconds is not a guaranteed deadline. |
| 3.x support | PWM wrapper has both APIs; reference full stack is core 2.0.17. Don't infer full 3.x audio compatibility. |
| NFC tag queue | The reader's latest tag sits in a one-slot queue and only identifies a record during the 5 s search after it is placed; it no longer signals presence. Polling is 50 ms. Not bench-verified: whether the off-center tag passing at 33 RPM is read within the search (ramp plus about two turns), and reader retries. |
| Record switch | GPIO36 reads an Omron D2F-01L2 NC contact (100k pull-up, 100 nF), held open by the platter ring when empty and closed when a placed record lifts the ring. Not bench-verified: the pin/lever/ring mechanism, ring spring versus the 0.78 N maximum operating force versus the record magnet's pull, the trip point, ring chatter while spinning, and about 33 uA through the pull-up with a record left on during sleep. GPIO36 is not a wake source. See B13. |
| Record pause/resume | Lifting a playing record pauses the decoder (motor off, amp muted) after the 50 ms switch debounce; placing it again within `TAG_RESUME_MS` (5 s) spins up, searches, and resumes once the same tag is read and the motor is ready. A lift before that pauses again with a fresh window. Native tests use a fake audio port only. Not bench-verified: amp pop on pause/resume and MP3 continuity after up to 10 s (window plus search) without decoder calls. See B12. |
| MP3 errors | Decoder false means finished/error; bounded replay can repeat a corrupt track up to MAX_PLAYS. Fix bad files, not endless retries. |
| UID size | Supports up to 7 UID bytes/14 hex chars, preserving original behavior; 10-byte UIDs rejected. |
| Encoder fast turns | Polling can miss fast detents during library calls. No quadrature ISR decoder added without a demonstrated need. |
| Amp channel | SD selects shutdown/channel, GAIN selects gain. HIGH SD selects a channel; test stereo content, use mono files as appropriate. |
| Protection | Matched VTC5A 1S2P construction and total-current PCM/fuse sizing remain unverified. Pack voltage is still 4.20 V full; no fixed 3 A promise. |
| Motor current | PWM ramp/TC4420 are not current limiting. Stall, belt load, flyback rating and temperature need measurements. |
| Digital checks | Validate declarations/BOM consistency only, not physical solder joints or KiCad electrical correctness. |
| Historical files | Parent monolith, wiring guide and KiCad files are archived references. Only this folder is the modular project. |

No simultaneous external VIN and DevKit USB until both power paths are verified.
For uploads, disconnect the player harness from the DevKit to avoid back-powering
unpowered peripherals via GPIOs. The battery-only baseline intentionally omits
a series supply diode; it is not safe to add USB just because the diode is absent.

Do not resume testing the boost that previously produced 8-9 V. Inspect possibly
damaged components and use current-limited power during staged bring-up.