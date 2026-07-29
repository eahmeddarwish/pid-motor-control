<div align="center">

# 🎛️ PID Motor Control

### Closed-Loop Position Control for DC and Stepper Motors — Turn a Knob, the Shaft Follows

![Arduino](https://img.shields.io/badge/Arduino-C%2B%2B-00979D?logo=arduino&logoColor=white)
![Domain](https://img.shields.io/badge/Domain-Control%20Systems-1f6feb)
![Control](https://img.shields.io/badge/Loop-PID%20closed--loop-8957e5)
[![License: MIT](https://img.shields.io/badge/License-MIT-00C896.svg)](LICENSE)
[![GitHub](https://img.shields.io/badge/GitHub-eahmeddarwish-181717?logo=github)](https://github.com/eahmeddarwish/pid-motor-control)
![Status](https://img.shields.io/badge/status-corrected%20%26%20verified-brightgreen)

**Built by [Ahmed Darwish](mailto:eahmeddarwish@gmail.com)**

[🚀 Quick Start](#-quick-start--البدء-السريع) · [📁 Structure](#-project-structure--هيكل-المشروع) · [⚠️ Honest Limitations](#-honest-limitations--محدوديات-صادقة)

</div>

![PID motor control](docs/hero.png)

---

## 🌍 Overview | نظرة عامة

**[English]**
Two takes on the same idea — **closed-loop position control**: you set a target
with a potentiometer, a sensor reports the real position, and a **PID controller**
drives the motor until the two match. One sketch controls a **DC motor** with a
**quadrature encoder**; the other controls a **stepper** with a hand-written PID
so the maths is visible, not hidden in a library.

**[العربية]**
تطبيقان لنفس الفكرة — **التحكّم في الموضع بحلقةٍ مغلقة**: تضبط هدفًا بمقاومةٍ
متغيّرة، وحسّاسٌ يبلّغ الموضع الحقيقي، و**متحكّم PID** يدير الموتور حتى يتطابقا.
سكربتٌ يتحكّم في **موتور DC** عبر **encoder رباعي الطور**، وآخر يتحكّم في **موتور
stepper** بـ PID مكتوبٍ يدويًا لتظهر المعادلة بوضوحٍ لا مخبّأةً في مكتبة.

---

## ✨ Key Features | أهم المميزات

| Feature | Description |
|---|---|
| 🔄 **Quadrature decode** | Full 4-state encoder decode on interrupts (no missed counts) |
| 🎚️ **Live set-point** | A potentiometer sets the target position in real time |
| 🔇 **31 kHz PWM** | Timer1 tweak moves PWM above hearing range (no motor whine) |
| ✍️ **Explicit PID** | The stepper sketch shows the P, I, D terms in plain code |

---

## 📁 Project Structure | هيكل المشروع

```
.
├── dc-motor-position/
│   └── dc_motor_position.ino    # DC motor + encoder + PID library
├── stepper-position/
│   └── stepper_position.ino     # stepper + hand-written PID + AccelStepper
├── docs/hero.png
└── LICENSE
```

---

## 🚀 Quick Start | البدء السريع

**DC motor:** install **PID** (Brett Beauregard), open `dc-motor-position/`, wire the
encoder to D2/D3 and a pot to A0, upload, and turn the knob — the shaft tracks it.

**Stepper:** install **AccelStepper** (Mike McCauley), open `stepper-position/`, wire a
4-wire driver to D8–D11 and a pot to A1, upload.

---

## 🧠 Technical Decisions | قرارات تقنية

- **Interrupt-driven quadrature.** The encoder is decoded from a 4-bit state
  transition table on pin-change interrupts, so counts aren't lost at speed.
- **31 kHz PWM.** A one-line Timer1 change pushes the PWM frequency above the
  audible range, removing the motor's high-pitched whine.
- **PID made visible.** The stepper sketch computes P, I, and D by hand so the
  controller is a teaching artifact, not a black box.

---

## ⚠️ Honest Limitations | محدوديات صادقة

**[English]**
- **Gains need tuning** per motor, load, and gearing — the provided values are a start.
- **No wind-up guard** on the hand-written stepper integral yet.
- **Pot-as-power hack** in the stepper sketch is for breadboarding; use the real 5V/GND rails for a clean build.

**[العربية]**
- **الثوابت تحتاج ضبطًا** لكل موتورٍ وحملٍ وتعشيق — القيم المرفقة بداية.
- **بلا حماية تشبّع (wind-up)** للتكامل في سكربت الـstepper بعد.
- **تغذية المقاومة من أطراف تناظرية** في سكربت الـstepper للتجربة فقط؛ استخدم أطراف 5V/GND الحقيقية لبناءٍ نظيف.

---

## 🗺️ Roadmap | خطط التطوير

- [x] **Phase 1** — DC (encoder) + stepper position control with a live pot set-point *(current)*
- [ ] **Phase 2** — Anti-windup + output deadband
- [ ] **Phase 3** — Serial command interface for target position
- [ ] **Phase 4** — Velocity-control mode

---

## 👤 Author | المطور

<div align="center">

**Ahmed Darwish** — *Electrical & Computer Engineer | Python · Arduino · Raspberry Pi · AI/ML*

[![Email](https://img.shields.io/badge/Email-eahmeddarwish%40gmail.com-EA4335?logo=gmail&logoColor=white)](mailto:eahmeddarwish@gmail.com)
[![GitHub](https://img.shields.io/badge/GitHub-eahmeddarwish-181717?logo=github)](https://github.com/eahmeddarwish)

</div>

---

## 📄 License

MIT License — see [LICENSE](LICENSE).

---

<div align="center">

⭐ **If this project is useful, please give it a star on GitHub!** ⭐

*Made with ❤️ by Ahmed Darwish*

</div>
