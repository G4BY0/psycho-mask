/* ════════════════════════════════════════════════════════════════
   PSYCHO MASK — control panel
   · Talks to the ESP8266 over /api/*
   · With no mask (e.g. the HTML opened on its own) it runs in DEMO MODE
   · The effects engine is a 1:1 port of src/eyes.cpp, so the
     preview does exactly what the real LEDs do.
   · UI text is intentionally in Spanish.
   ════════════════════════════════════════════════════════════════ */
(() => {
  "use strict";

  const $ = (s, r = document) => r.querySelector(s);
  const $$ = (s, r = document) => [...r.querySelectorAll(s)];

  // ── catalog ───────────────────────────────────────────────────────
  const MODES = [
    ["off", "APAGADO"], ["solid", "FIJO"], ["breathe", "RESPIRA"], ["blink", "PARPADEO"],
    ["flicker", "LOCURA"], ["heartbeat", "LATIDO"], ["strobe", "ESTROBO"],
    ["rainbow", "ARCOÍRIS"], ["siren", "SIRENA"], ["glitch", "GLITCH"],
  ];
  const COLORS = [
    ["#ff2a00", "PSYCHO"], ["#ff0018", "SANGRE"], ["#ff7a00", "FUEGO"], ["#ffc400", "ORO"],
    ["#57ff1a", "CORROSIVO"], ["#19b8ff", "SHOCK"], ["#9fefff", "CRIO"], ["#a020ff", "ESCORIA"],
    ["#ffffff", "BLANCO"],
  ];
  const LINES = [
    "¡MIS OJOS BRILLAN Y LOS TUYOS NO!",
    "¡HUMO! ¡MÁS HUMO!",
    "¿QUIÉN TOCÓ MI WIFI?",
    "¡BATERÍA LLENA, CABEZA VACÍA!",
    "¡SOY UN HUMIDIFICADOR CON SENTIMIENTOS!",
    "¡CABLES! ¡AMO LOS CABLES!",
    "¡ESTOS LENTES ERAN DE UN TURISTA!",
    "¡TOCÁ EL BOTÓN ROJO! ¡TOCALO!",
    "¡TENGO UN ESP8266 EN LA NUCA Y NO ME QUEJO!",
    "¡RGB SIGNIFICA RABIA, GRITOS Y BRILLO!",
    "¡HOLA, AMIGUITO! ¿JUGAMOS?",
  ];
  const RAGE_LINES = ["¡¡AAAAARGH!!", "¡¡FUEGO EN LOS OJOS!!", "¡¡NADIE ME CALMA!!", "¡¡RAGE!! ¡¡RAGE!!"];
  const POPS = ["¡PUM!", "¡ZAS!", "¡KRAK!", "¡BAM!", "¡ZING!", "¡POW!"];

  // ── color helpers ───────────────────────────────────────────────
  const hexToRgb = (h) => {
    const n = parseInt(h.replace("#", ""), 16);
    return [(n >> 16) & 255, (n >> 8) & 255, n & 255];
  };
  const rgbToHex = ([r, g, b]) => "#" + [r, g, b].map((v) => Math.round(v).toString(16).padStart(2, "0")).join("");
  const complement = ([r, g, b]) => [255 - r, 255 - g, 255 - b];
  const hsv = (h) => { // h 0..1, s=v=1
    const i = Math.floor(h * 6), f = h * 6 - i, q = 1 - f;
    return [[1, f, 0], [q, 1, 0], [0, 1, f], [0, q, 1], [f, 0, 1], [1, 0, q]][((i % 6) + 6) % 6].map((v) => v * 255);
  };
  const clamp = (v, a, b) => Math.min(b, Math.max(a, v));
  const rand = (a, b) => a + Math.random() * (b - a);
  const randi = (a, b) => Math.floor(rand(a, b));

  // ── effects engine (mirror of src/eyes.cpp) ─────────────────────
  class EyeFx {
    constructor() { this.reset(performance.now()); this.rageUntil = 0; }
    reset(now) {
      this.start = now;
      this.fc = [0.8, 0.8]; this.ft = [1, 1]; this.fn = [0, 0];
      this.nextBlink = now + 800; this.blinkStart = -1e9;
      this.gNext = now + 300; this.gUntil = 0; this.gKind = 0; this.gEye = 2; this.gColor = [255, 255, 255];
    }
    frame(now, mode, hex, speed) {
      const base = hexToRgb(hex);
      const per = (slow, fast) => slow + (fast - slow) * ((speed - 1) / 99);
      const t = now - this.start;
      const col = [base, base], lv = [1, 1];

      if (now < this.rageUntil) {
        for (let i = 0; i < 2; i++) {
          if (now >= this.fn[i]) { this.ft[i] = rand(0.45, 1); this.fn[i] = now + randi(15, 45); }
          this.fc[i] += (this.ft[i] - this.fc[i]) * 0.6;
          col[i] = Math.random() < 0.04 ? [255, 255, 255] : [255, 20, 0];
          lv[i] = this.fc[i];
        }
        return { col, lv, rage: true };
      }

      switch (mode) {
        case "off": lv[0] = lv[1] = 0; break;
        case "breathe": {
          const p = per(6000, 700);
          const v = 0.5 - 0.5 * Math.cos((2 * Math.PI * (t % p)) / p);
          lv[0] = lv[1] = 0.06 + 0.94 * v; break;
        }
        case "blink": {
          if (now >= this.nextBlink) {
            this.blinkStart = now;
            this.nextBlink = now + (Math.random() < 0.2 ? 280 : per(7000, 1500) * rand(0.6, 1.4));
          }
          const x = (now - this.blinkStart) / 170;
          let v = 1;
          if (x < 0.4) v = 1 - x / 0.4; else if (x < 0.55) v = 0; else if (x < 1) v = (x - 0.55) / 0.45;
          lv[0] = lv[1] = v; break;
        }
        case "flicker": {
          const gap = per(220, 40);
          for (let i = 0; i < 2; i++) {
            if (now >= this.fn[i]) {
              this.ft[i] = Math.random() < 0.06 ? rand(0.1, 0.3) : rand(0.55, 1);
              this.fn[i] = now + rand(gap * 0.3, gap);
            }
            this.fc[i] += (this.ft[i] - this.fc[i]) * 0.35;
            lv[i] = this.fc[i];
          }
          break;
        }
        case "heartbeat": {
          const p = per(1700, 550), ph = t % p;
          const beat = (x) => (x < 0 ? 0 : Math.exp(-x / 90));
          lv[0] = lv[1] = clamp(beat(ph) + 0.7 * beat(ph - 220), 0.06, 1); break;
        }
        case "strobe": {
          const p = per(500, 70);
          lv[0] = lv[1] = t % p < p * 0.3 ? 1 : 0; break;
        }
        case "rainbow": {
          const p = per(12000, 1200), h = (t % p) / p;
          col[0] = hsv(h); col[1] = hsv(h + 1 / 3); break;
        }
        case "siren": {
          const p = per(1400, 350), ph = (t % p) / p;
          for (let i = 0; i < 2; i++) {
            const l = ph - i * 0.5;
            lv[i] = (l >= 0 && l < 0.1) || (l >= 0.17 && l < 0.27) ? 1 : 0;
          }
          col[1] = complement(base); break;
        }
        case "glitch": {
          if (now >= this.gNext) {
            this.gUntil = now + randi(25, 110);
            this.gKind = randi(0, 4); this.gEye = randi(0, 3);
            this.gColor = hsv(Math.random());
            this.gNext = now + per(2500, 250) * rand(0.3, 1.7);
          }
          if (now < this.gUntil) {
            for (let i = 0; i < 2; i++) {
              if (this.gEye !== 2 && this.gEye !== i) continue;
              if (this.gKind === 0) lv[i] = 0;
              else if (this.gKind === 1) col[i] = [255, 255, 255];
              else if (this.gKind === 2) col[i] = this.gColor;
              else col[i] = complement(base);
            }
          }
          break;
        }
        default: break; // solid
      }
      return { col, lv, rage: false };
    }
  }

  // ── state ──────────────────────────────────────────────────────
  let state = {
    fw: "-",
    eyes: { mode: "flicker", color: "#ff2a00", brightness: 180, speed: 50, raging: false },
    mist: { mode: "off", on: false, onFor: 0, pulseOn: 1500, pulseOff: 3500, maxOn: 45000, autoOff: false, cooldown: false, safetyTrips: 0 },
    battery: { enabled: false },
    sys: { uptime: 0, heap: 0, clients: 0, rage: 0, ip: "-", chip: "-" },
  };
  let demo = location.protocol === "file:";
  let online = false;
  let lastLocalEdit = 0;
  let failCount = 0;
  const mainFx = new EyeFx();

  // ── DEMO MODE: a fake ESP8266 ───────────────────────────────────
  const Demo = {
    t0: Date.now(), mistStart: 0, burstUntil: 0, onSince: 0, cooldownUntil: 0, rageUntil: 0, bat: 4.05,
    tick() {
      const now = Date.now(), m = state.mist;
      let want = false;
      if (now < this.burstUntil) want = true;
      else if (m.mode === "on") want = true;
      else if (m.mode === "pulse") want = (now - this.mistStart) % (m.pulseOn + m.pulseOff) < m.pulseOn;
      if (now < this.cooldownUntil) want = false;
      if (m.on && want && now - this.onSince >= m.maxOn) {
        want = false; this.burstUntil = 0; this.cooldownUntil = now + 5000; m.safetyTrips++;
        if (m.mode === "on") { m.mode = "off"; m.autoOff = true; }
      }
      if (want && !m.on) this.onSince = now;
      m.on = want; m.onFor = want ? now - this.onSince : 0; m.cooldown = now < this.cooldownUntil;
      state.eyes.raging = now < this.rageUntil;
      this.bat = Math.max(3.4, this.bat - 0.00002);
      const pct = clamp(Math.round(((this.bat - 3.4) / 0.8) * 100), 0, 100);
      state.battery = { enabled: true, voltage: this.bat.toFixed(2), percent: pct, low: this.bat < 3.45 };
      Object.assign(state.sys, {
        uptime: Math.floor((now - this.t0) / 1000), heap: 38000 + randi(0, 900), clients: 1,
        ip: "192.168.4.1", chip: "d3m0", rssi: undefined,
      });
      state.fw = "1.0.0-demo";
    },
    handle(path, body) {
      const now = Date.now();
      if (path === "/api/eyes") Object.assign(state.eyes, body);
      if (path === "/api/mist") {
        if (body.pulseOn) state.mist.pulseOn = body.pulseOn;
        if (body.pulseOff) state.mist.pulseOff = body.pulseOff;
        if (body.mode) { state.mist.mode = body.mode; state.mist.autoOff = false; this.mistStart = now; if (body.mode === "off") this.burstUntil = 0; }
        if (body.burst) { this.burstUntil = now + body.burst; state.mist.autoOff = false; }
      }
      if (path === "/api/rage") {
        const ms = body.ms || 4000;
        this.rageUntil = now + ms; this.burstUntil = now + ms; state.sys.rage++;
      }
      this.tick();
      return JSON.parse(JSON.stringify(state));
    },
  };

  // ── network ────────────────────────────────────────────────────────
  async function api(path, body) {
    if (demo) return Demo.handle(path, body || {});
    const opts = body !== undefined
      ? { method: "POST", headers: { "Content-Type": "application/json" }, body: JSON.stringify(body) }
      : { cache: "no-store" };
    const ctl = new AbortController();
    const timer = setTimeout(() => ctl.abort(), 4000);
    try {
      const r = await fetch(path, { ...opts, signal: ctl.signal });
      if (!r.ok) throw new Error((await r.json().catch(() => ({}))).error || r.status);
      return await r.json();
    } finally { clearTimeout(timer); }
  }

  async function send(path, body) {
    try {
      const s = await api(path, body);
      if (s && s.eyes) applyState(s, true);
      setConn(demo ? "demo" : "online");
    } catch (e) {
      console.warn(e);
      setConn("offline");
      say("¡NO TE ESCUCHO! ¿ESTÁS EN EL WIFI PSYCHO-MASK?");
    }
  }

  async function poll() {
    if (demo) { Demo.tick(); applyState(state, false); return; }
    try {
      const s = await api("/api/state");
      failCount = 0; online = true;
      applyState(s, false);
      setConn("online");
    } catch {
      failCount++;
      if (!online && failCount >= 1) enterDemo();
      else if (failCount >= 2) setConn("offline");
    }
  }

  function enterDemo() {
    demo = true;
    $("#demoBanner").hidden = false;
    setConn("demo");
    Demo.tick();
    applyState(state, true);
  }

  let debounceTimers = {};
  function debounced(key, fn, ms = 120) {
    clearTimeout(debounceTimers[key]);
    debounceTimers[key] = setTimeout(fn, ms);
  }

  // ── UI: build ──────────────────────────────────────────────────
  const modesEl = $("#modes");
  const modeButtons = MODES.map(([id, label]) => {
    const b = document.createElement("button");
    b.type = "button";
    b.dataset.mode = id;
    b.setAttribute("aria-pressed", "false");
    b.innerHTML = `<span class="mini"><i></i><i></i></span><span>${label}</span>`;
    b.addEventListener("click", (ev) => {
      state.eyes.mode = id; lastLocalEdit = Date.now();
      mainFx.reset(performance.now());
      renderEyesControls();
      pop(ev, POPS[randi(0, POPS.length)]);
      send("/api/eyes", { mode: id });
    });
    modesEl.appendChild(b);
    return { el: b, id, fx: new EyeFx(), dots: $$("i", b) };
  });

  const swatchesEl = $("#swatches");
  const customSwatch = $(".swatch.custom", swatchesEl);
  const swatchButtons = COLORS.map(([hex, name]) => {
    const b = document.createElement("button");
    b.type = "button"; b.className = "swatch"; b.style.setProperty("--c", hex);
    b.dataset.color = hex; b.title = name; b.setAttribute("aria-label", name);
    b.innerHTML = `<span class="name">${name}</span>`;
    b.addEventListener("click", () => setColor(hex));
    swatchesEl.insertBefore(b, customSwatch);
    return b;
  });
  $("#colorInput").addEventListener("input", (e) => setColor(e.target.value));

  function setColor(hex) {
    state.eyes.color = hex.toLowerCase(); lastLocalEdit = Date.now();
    renderEyesControls();
    debounced("color", () => send("/api/eyes", { color: state.eyes.color }));
  }

  const bright = $("#brightness"), speed = $("#speed");
  bright.addEventListener("input", () => {
    state.eyes.brightness = +bright.value; lastLocalEdit = Date.now(); renderEyesControls();
    debounced("bright", () => send("/api/eyes", { brightness: state.eyes.brightness }));
  });
  speed.addEventListener("input", () => {
    state.eyes.speed = +speed.value; lastLocalEdit = Date.now(); renderEyesControls();
    debounced("speed", () => send("/api/eyes", { speed: state.eyes.speed }));
  });

  // mist
  $$("#mistModes button").forEach((b) => b.addEventListener("click", (ev) => {
    state.mist.mode = b.dataset.mode; lastLocalEdit = Date.now();
    renderMist();
    if (b.dataset.mode !== "off") pop(ev, "¡FSSSH!");
    send("/api/mist", { mode: b.dataset.mode });
  }));
  $$("[data-burst]").forEach((b) => b.addEventListener("click", (ev) => {
    pop(ev, "¡FSSSHH!");
    send("/api/mist", { burst: +b.dataset.burst });
  }));
  const pOn = $("#pulseOn"), pOff = $("#pulseOff");
  const pulseChanged = () => {
    state.mist.pulseOn = +pOn.value; state.mist.pulseOff = +pOff.value; lastLocalEdit = Date.now();
    renderMist();
    debounced("pulse", () => send("/api/mist", { pulseOn: state.mist.pulseOn, pulseOff: state.mist.pulseOff }), 250);
  };
  pOn.addEventListener("input", pulseChanged);
  pOff.addEventListener("input", pulseChanged);

  // RAGE
  $("#rageBtn").addEventListener("click", (ev) => {
    const btn = ev.currentTarget;
    btn.classList.remove("fire"); void btn.offsetWidth; btn.classList.add("fire");
    const ov = $("#rageOverlay");
    ov.classList.remove("show"); void ov.offsetWidth; ov.classList.add("show");
    mainFx.rageUntil = performance.now() + 4000;
    $("#stage").classList.add("raging");
    setTimeout(() => $("#stage").classList.remove("raging"), 4000);
    say(RAGE_LINES[randi(0, RAGE_LINES.length)], true);
    if (navigator.vibrate) navigator.vibrate([80, 40, 120, 40, 200]);
    send("/api/rage", { ms: 4000 });
  });

  // reboot
  $("#rebootBtn").addEventListener("click", () => {
    if (!confirm("¿Reiniciar la máscara? Se apagan ojos y humo unos segundos.")) return;
    send("/api/reboot", {});
    say("ME VOY A DORMIR UN TOQUE... ZZZ");
  });

  // ── UI: render ─────────────────────────────────────────────────
  const fmtS = (ms) => (ms / 1000).toFixed(1).replace(".0", "") + " s";
  const fmtUptime = (s) => {
    const h = Math.floor(s / 3600), m = Math.floor((s % 3600) / 60), x = s % 60;
    return (h ? h + "h " : "") + (h || m ? m + "m " : "") + x + "s";
  };
  const setRangeFill = (el) => el.style.setProperty("--p", ((el.value - el.min) / (el.max - el.min)) * 100 + "%");

  function renderEyesControls() {
    const e = state.eyes;
    modeButtons.forEach((m) => m.el.setAttribute("aria-pressed", String(m.id === e.mode)));
    let matched = false;
    swatchButtons.forEach((b) => {
      const on = b.dataset.color === e.color; matched ||= on;
      b.setAttribute("aria-pressed", String(on));
    });
    customSwatch.style.outline = matched ? "" : "3px solid var(--ink)";
    $("#colorInput").value = e.color;
    if (document.activeElement !== bright) bright.value = e.brightness;
    if (document.activeElement !== speed) speed.value = e.speed;
    $("#brightOut").textContent = Math.round((e.brightness / 255) * 100) + "%";
    $("#speedOut").textContent = e.speed;
    [bright, speed].forEach(setRangeFill);
    document.documentElement.style.setProperty("--eye", e.color);
  }

  function renderMist() {
    const m = state.mist;
    $$("#mistModes button").forEach((b) => b.setAttribute("aria-pressed", String(b.dataset.mode === m.mode)));
    if (document.activeElement !== pOn) pOn.value = m.pulseOn;
    if (document.activeElement !== pOff) pOff.value = m.pulseOff;
    $("#pulseOnOut").textContent = fmtS(m.pulseOn);
    $("#pulseOffOut").textContent = fmtS(m.pulseOff);
    [pOn, pOff].forEach(setRangeFill);
    $("#pulseSliders").classList.toggle("dim", m.mode !== "pulse");
    $("#maxOnText").textContent = Math.round(m.maxOn / 1000);

    const st = $("#mistStatus");
    st.classList.toggle("on", m.on);
    st.classList.toggle("warn", m.autoOff || m.cooldown);
    let title, detail;
    if (m.cooldown) { title = "ENFRIANDO"; detail = "Corte de seguridad. Revisá que tenga agua."; }
    else if (m.autoOff) { title = "AUTO-APAGADO"; detail = `Estuvo ${Math.round(m.maxOn / 1000)} s seguidos prendido. Volvé a darle ON.`; }
    else if (m.on) { title = "¡ECHANDO HUMO!"; detail = m.mode === "on" ? `${fmtS(m.onFor)} de ${fmtS(m.maxOn)} máx.` : "Ráfaga en curso."; }
    else if (m.mode === "pulse") { title = "PULSO EN ESPERA"; detail = `Próxima bocanada en un ratito.`; }
    else { title = "APAGADO"; detail = "Listo para largar vapor (de agua, tranqui)."; }
    $("#mistState").textContent = title;
    $("#mistDetail").textContent = detail;
    $("#tankFill").style.height = m.on && m.mode === "on" ? 100 - (m.onFor / m.maxOn) * 100 + "%" : m.on ? "80%" : "35%";
    $("#mask").classList.toggle("mist-on", m.on);
  }

  function renderSys() {
    const s = state.sys, b = state.battery;
    $("#sFw").textContent = state.fw;
    $("#sUptime").textContent = fmtUptime(s.uptime || 0);
    $("#sIp").textContent = s.ip || "-";
    $("#sClients").textContent = s.clients ?? "-";
    $("#sHeap").textContent = s.heap ? (s.heap / 1024).toFixed(1) + " KB" : "-";
    $("#sTrips").textContent = state.mist.safetyTrips ?? 0;
    $("#sChip").textContent = s.chip || "-";
    $("#rageCount").textContent = "×" + (s.rage || 0);
    $("#rageBar").style.width = Math.min(100, (s.rage || 0) * 10) + "%";

    const batEl = $("#battery");
    const cells = $$(".battery-cells b", batEl);
    if (b && b.enabled) {
      const n = Math.ceil(b.percent / 20);
      cells.forEach((c, i) => c.classList.toggle("on", i < n));
      $("#batteryText").textContent = b.percent + "%";
      batEl.classList.toggle("low", !!b.low);
      $("#sBat").textContent = `${b.voltage} V · ${b.percent}%`;
    } else {
      cells.forEach((c) => c.classList.remove("on"));
      $("#batteryText").textContent = "N/D";
      $("#sBat").textContent = "sin sensor";
    }
  }

  function applyState(s, fromAction) {
    const keepEyes = !fromAction && Date.now() - lastLocalEdit < 1500;
    const prevMode = state.eyes.mode;
    const eyes = keepEyes ? state.eyes : s.eyes;
    const mist = keepEyes ? { ...s.mist, mode: state.mist.mode, pulseOn: state.mist.pulseOn, pulseOff: state.mist.pulseOff } : s.mist;
    state = { ...s, eyes: { ...eyes, raging: s.eyes.raging }, mist };
    if (state.eyes.mode !== prevMode) mainFx.reset(performance.now());
    if (state.eyes.raging && performance.now() > mainFx.rageUntil) {
      mainFx.rageUntil = performance.now() + 1500; // rage triggered from the physical button
      $("#stage").classList.add("raging");
    } else if (!state.eyes.raging && performance.now() > mainFx.rageUntil) {
      $("#stage").classList.remove("raging");
    }
    renderEyesControls();
    renderMist();
    renderSys();
  }

  function setConn(kind) {
    const pill = $("#connPill");
    pill.dataset.state = kind;
    $("span", pill).textContent = { online: "ONLINE", demo: "DEMO", offline: "SIN SEÑAL", connecting: "CONECTANDO" }[kind];
  }

  // ── eye animation (big preview + thumbnails) ─────────────────
  const eyeEls = [$("#eyeL"), $("#eyeR")].map((g) => ({
    light: $(".lens-light", g), core: $(".lens-core", g),
  }));
  const glows = [$("#glowL"), $("#glowR")];
  const DARK = [23, 6, 4];

  function paintEye(i, rgb, level) {
    const k = level * (0.25 + 0.75 * (state.eyes.brightness / 255));
    const mixed = rgb.map((c, j) => DARK[j] + (c - DARK[j]) * k);
    const hex = rgbToHex(mixed);
    eyeEls[i].light.style.fill = hex;
    eyeEls[i].light.style.opacity = 0.35 + 0.65 * k;
    eyeEls[i].core.style.opacity = 0.75 * k;
    glows[i].style.fill = rgbToHex(rgb);
    glows[i].style.opacity = 0.95 * k;
  }

  function loop(now) {
    const e = state.eyes;
    const f = mainFx.frame(now, e.mode, e.color, e.speed);
    for (let i = 0; i < 2; i++) paintEye(i, f.col[i], f.lv[i]);

    for (const m of modeButtons) {
      const r = m.fx.frame(now, m.id, e.color, e.speed);
      for (let i = 0; i < 2; i++) {
        const k = r.lv[i];
        m.dots[i].style.background = rgbToHex(r.col[i].map((c) => c * k));
        m.dots[i].style.boxShadow = k > 0.1 ? `0 0 ${6 + 8 * k}px ${rgbToHex(r.col[i])}` : "none";
      }
    }
    requestAnimationFrame(loop);
  }

  // ── personality ───────────────────────────────────────────────
  let bubbleLock = 0;
  function say(text, force) {
    const now = Date.now();
    if (!force && now < bubbleLock) return;
    bubbleLock = now + 3500;
    const el = $("#bubble"), out = $("#bubbleText");
    el.classList.remove("pop-in"); void el.offsetWidth; el.classList.add("pop-in");
    let i = 0;
    clearInterval(say.timer);
    say.timer = setInterval(() => {
      out.textContent = text.slice(0, ++i);
      if (i >= text.length) clearInterval(say.timer);
    }, 28);
  }
  setInterval(() => say(LINES[randi(0, LINES.length)]), 7000);

  function pop(ev, text) {
    const x = ev && ev.clientX ? ev.clientX : innerWidth / 2;
    const y = ev && ev.clientY ? ev.clientY : innerHeight / 2;
    const p = document.createElement("span");
    p.className = "pop"; p.textContent = text;
    p.style.left = x + "px"; p.style.top = y + "px"; p.style.setProperty("--r", rand(-14, 14) + "deg");
    $("#pops").appendChild(p);
    setTimeout(() => p.remove(), 950);
  }

  // ── startup ───────────────────────────────────────────────────
  if (demo) enterDemo();
  else { setConn("connecting"); poll(); }
  applyState(state, true);
  setInterval(poll, 1500);
  requestAnimationFrame(loop);
})();
