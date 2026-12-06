/**
 * CYBER-RELAY RTOS // Frontend Application Controller v3.0
 * Features:
 * 1. Dedicated Login & Permanent Session Management (Stored forever on phone).
 * 2. High-performance Local AP (192.168.4.1) & Firebase Cloud (Worldwide) connectivity.
 * 3. 3-Tier User Security (Admin, Guarded Operator 1-Time Session, Guest Analytics).
 * 4. Monthly Switch Usage Analytics & Custom Timing Calibration.
 * 5. Direct Firebase REST integration (100% reliable, zero external CDN scripts).
 */

const App = (() => {
  // Predefined users matching system requirements
  const PREDEFINED_USERS = [
    { id: 1, username: 'Yash_Gajjar', role: 'admin', label: 'Super Administrator', password: 'Iamyashacker@17' },
    { id: 2, username: 'Mahi_Gajjar', role: 'guarded_operator', label: 'Guarded Operator (1-Time Grant)', password: 'MahiSecure#2026' },
    { id: 3, username: 'Guest', role: 'guest_analytics', label: 'Guest Analytics (Read-Only)', password: 'Guest@123' }
  ];

  // In-code OTP codes so Cloud & Offline users can always verify without needing Local AP
  const INCODE_OTP_CODES = {
    admin: '170826',
    guarded_operator: '202607',
    guest_analytics: '101010'
  };

  const GAUGE_CIRCUMFERENCE = 691.15; // 2 * PI * 110

  // Central Application State
  const state = {
    connected: false,
    connectionMode: 'local', // 'local' or 'cloud'
    _connSwitchSeq: 0,
    _lastModeClickMs: 0,
    activeView: 'control',   // 'control', 'timers', 'analytics', 'users', 'cloud', 'settings'
    pollInterval: null,
    uptimeTimer: null,
    simulated: false,
    consecutiveErrors: 0,
    pingMs: null,
    wifiRssi: -52,
    cloudLogs: [],

    // Firebase Cloud Credentials & Key details from /Firebase_Auth_Keys
    firebase: {
      projectId: 'cyber-relay-rtos-default-rtdb',
      clientEmail: 'firebase-adminsdk-fbsvc@cyber-relay-rtos-default-rtdb.iam.gserviceaccount.com',
      privateKeyId: 'b7a22fa5bc01d1962d398c5b0cc9a8b2b08aa603',
      keyLoaded: true
    },

    // Interactive Live Console State
    console: {
      logs: [],
      maxLogs: 200,
      filter: 'all', // 'all', 'cmd', 'tel', 'hw', 'err'
      autoScroll: true,
      streaming: true,
      history: [],
      historyIndex: -1
    },

    // Network Endpoints & Cloud Engine
    espHost: 'http://192.168.4.1',
    cloudProvider: 'mqtt', // 'mqtt' (zero-config default), 'auto', or 'firebase'
    mqttTopicPrefix: 'cyberrelay/yash_gajjar_8266',
    ntfyTopic: 'cyberrelay_yash_8266_alerts',
    firebaseHost: 'cyber-relay-rtos-default-rtdb.firebaseio.com',
    firebaseAuth: '',
    vercelUrl: '',
    _lastVercelTelemetryMs: 0,

    // Strict ESP Connection ACK Gate & Cross-Device OTP Hash Map
    espHandshakeAck: false,
    espHandshakeMode: '',
    ackTesting: false,
    _ackTestTimer: null,
    lastAckMs: 0,
    cloudConnectionLost: false,
    espOtpHashes: {},
    deviceName: 'AetherVolt-Core-8266',
    watchdog: { hwTimeoutSec: 8, feeds: 0, recoveries: 0, minHeap: 0, resetReason: 'PowerOn' },

    theme: 'default',
    widgetMetric: 'all_4x4',
    widgetSize: '4x4',
    lastServerSyncMs: 0,
    _localTickerId: null,
    _lastTickAt: Date.now(),
    _forceNextSnap: false,
    _isFetchingLocal: false,
    _pollTimerId: null,
    _lastFullFetchMs: 0,

    espPower: {
      vinVolts: 5.0,
      coreVolts: 3.3,
      espMilliAmps: 150,
      espAmps: 0.150,
      espWatts: 0.50,
      vinWatts: 0.75,
      espTotalWh: 0.0
    },

    powerMetrics: {
      voltageV: 230.0,
      currentA: 0.0,
      wattsW: 0.0,
      powerFactor: 0.0,
      sessionWh: 0.0,
      sessionKwh: 0.0,
      sensorMode: 'CALIBRATED_EV_LOAD'
    },

    extraBank: {
      remainingSec: 0,
      totalSec: 0,
      grantedBy: 'Yash_Gajjar',
      reason: 'Out of Battery Emergency',
      offlineCached: false
    },

    evEnergy: {
      batteryKwh: 4.0,
      baseChargeHours: 7.0,
      chargerKw: 0.571,
      extraHoursWeek: 0.0,
      totalWeekHours: 7.0,
      baseKwh: 4.0,
      extraKwhWeek: 0.0,
      totalWeekKwh: 4.0,
      liveSessionKwh: 0.0
    },

    otpPending: {
      user: null,
      remember: false,
      code: '',
      expiresAt: 0,
      timerId: null
    },

    // Live Hardware & RTOS State (safe LOCKOUT default until ESP ACK arrives)
    system: {
      mode: 'LOCKOUT', // 'IDLE', 'RELAY_ON', 'LOCKOUT'
      relayActive: false,
      touchActive: true,
      lockoutActive: true,
      onRemainingSec: 0,
      totalOnSec: 7 * 3600,
      lockoutRemainingSec: 0,
      totalLockoutSec: 7 * 86400,
      uptimeSeconds: 0,
      timeSynced: false,
      waitingForTimeSync: true,
      currentEpoch: 0,
      currentDateStr: 'Waiting Phone Sync...',
      dayOfWeek: 'Waiting Sync',
      sundayScheduleEnabled: true,
      targetEndDateStr: 'Pending Sync',
      isExtraTimeSession: false,
      scheduleNote: 'Waiting for phone date & time sync',
      sirenActive: false,
      sirenRemainingSec: 0,
      tamperAlert: false,
      mqttConnected: false,
      mqttBroker: 'broker.hivemq.com',
      lockdownEnabled: true,
      otaPort500Enabled: true,
      sundayPendingExt: false,
      pendingSundaySec: 0
    },
    _appLaunchTimeSynced: false,
    _resumeGraceUntilMs: 0,
    autoSched: {
      enabled: false,
      day: 255,
      hour: 23,
      minute: 0,
      stopHour: 6,
      stopMin: 0
    },
    widgetConfig: {
      title: 'CYBER-RELAY EV RTOS',
      showStart: true,
      showSync: true,
      showSilence: true,
      preferredType: '4x4'
    },

    // Monthly Analytics & Month-End Brief Report
    analytics: {
      month: 'December 2026',
      totalOnHours: 0,
      totalOffHours: 0,
      totalCycles: 0,
      dutyPercent: 0,
      extraTimeGrantsCount: 0,
      extraTimeTotalMinutes: 0,
      suspiciousTouchCount: 0,
      scheduleFollowed: true,
      lastMonthYear: 'November 2026',
      lastMonthExtraCount: 0,
      lastMonthExtraMinutes: 0,
      lastMonthCycles: 0,
      lastMonthFollowed: true
    },
    extraTimeLogs: [],

    // Timer Calibration Config (Ola EV 4.0 kWh -> 7.0 hrs base charge)
    config: {
      onHours: 7.0,
      lockoutDays: 7.0
    },

    // Dynamic Multi-Relay Channels & Pin Bindings
    selectedRelayId: 1,
    relays: [
      {
        id: 1,
        name: 'Relay 1 (Main)',
        pin: 5,
        activeLevel: 0,
        onHours: 7.0,
        lockoutDays: 7.0,
        mode: 'LOCKOUT',
        relayActive: false,
        onRemainingSec: 0,
        totalOnSec: 7 * 3600,
        lockoutRemainingSec: 0,
        totalLockoutSec: 7 * 86400,
        enabled: true
      }
    ],
    prevRelayStates: {},

    // Current User Session
    currentUser: null,
    users: [...PREDEFINED_USERS],
    oneTimeToken: '',

    // Handshake ACK & System Logs
    ack: {
      verified: false,
      bootReason: 'Power On',
      wifiConnected: false,
      softApSsid: 'Xenithra_Tech_Wifi',
      softApIp: '192.168.4.1',
      staIp: '0.0.0.0',
      buzzerChimes: 3
    },
    systemLogs: [],

    // One-time session tracking for Mahi_Gajjar
    pendingRequest: {
      active: false,
      requestId: '',
      username: '',
      action: ''
    },
    waitingForApproval: false
  };

  // ---------------------------------------------------------------------------
  // INITIALIZATION & LIFECYCLE
  // ---------------------------------------------------------------------------
  function init() {
    if (!window._cyberCrashShieldAttached) {
      window._cyberCrashShieldAttached = true;
      window.addEventListener('unhandledrejection', (ev) => {
        if (ev && ev.preventDefault) ev.preventDefault();
        console.warn('[SHIELD] Async rejection safely handled:', ev && ev.reason);
      });
      window.addEventListener('error', (ev) => {
        console.warn('[SHIELD] Runtime error intercepted:', ev && ev.message);
      });
    }
    loadSavedSettings();
    loadCustomUsers();
    setupEventListeners();
    bindNativeLocalWifi(state.connectionMode === 'local');
    syncNtfyTopicToNative();

    // Req 2: Support direct QR code URL access (?qr=CYBER_QR:... or #qr=CYBER_QR:...)
    try {
      const searchQ = new URLSearchParams(window.location.search).get('qr');
      const hashQ = (window.location.hash || '').startsWith('#qr=') ? decodeURIComponent(window.location.hash.slice(4)) : '';
      const qrToken = searchQ || hashQ;
      if (qrToken && loginWithQrToken(qrToken, true)) {
        startLocalUptime();
        return;
      }
    } catch (e) {}

    // Check for permanent session on phone
    const hasActiveSession = checkAndRestoreSession();

    if (hasActiveSession) {
      showDashboardView();
      startPolling();
      requestEspAckNow(true);
    } else {
      showLoginView();
    }

    startLocalUptime();
  }

  function scrollDashboardToTop() {
    try {
      const ae = document.activeElement;
      if (ae && ae.tagName && ['INPUT', 'SELECT', 'TEXTAREA'].includes(ae.tagName.toUpperCase())) {
        if (!ae.closest('.modal-card') && !ae.closest('#loginSection')) {
          ae.blur();
        }
      }
      window.scrollTo(0, 0);
      if (document.documentElement) document.documentElement.scrollTop = 0;
      if (document.body) document.body.scrollTop = 0;
      const vc = document.querySelector('.views-container');
      if (vc) vc.scrollTop = 0;
    } catch (e) {}
  }

  // Exact 1-second wall-clock ticker so timers & clocks never freeze even after background sleep
  function startLocalUptime() {
    if (state._localTickerId) clearInterval(state._localTickerId);
    state._lastTickAt = Date.now();
    state._localTickerId = setInterval(() => {
      const now = Date.now();
      const prev = state._lastTickAt || now;
      const elapsedSec = Math.max(1, Math.min(86400, Math.floor((now - prev) / 1000)));
      state._lastTickAt = prev + elapsedSec * 1000;
      let changed = false;

      if (state.connected && state.system.uptimeSeconds >= 0) {
        state.system.uptimeSeconds += elapsedSec;
        const upEl = document.getElementById('espUptime');
        if (upEl) upEl.textContent = formatDuration(state.system.uptimeSeconds);
      }

      // Tick ESP Clock & Date Display accurately every second
      const clockDisp = document.getElementById('espClockDisplay');
      if (state.system.timeSynced && state.system.currentEpoch > 1700000000) {
        state.system.currentEpoch += elapsedSec;
        if (clockDisp) {
          clockDisp.textContent = formatEpochDateTime(state.system.currentEpoch, state.system.dayOfWeek);
        }
      } else if (clockDisp && state.connected) {
        clockDisp.textContent = `Syncing (${formatEpochDateTime(Math.floor(now / 1000))})...`;
      }

      if (state.system.mode === 'RELAY_ON' && state.system.onRemainingSec > 0) {
        state.system.onRemainingSec = Math.max(0, state.system.onRemainingSec - elapsedSec);
        changed = true;
      } else if (state.system.mode === 'LOCKOUT' && state.system.lockoutRemainingSec > 0) {
        state.system.lockoutRemainingSec = Math.max(0, state.system.lockoutRemainingSec - elapsedSec);
        changed = true;
      }

      if (tickSelectedAndAllRelays(elapsedSec)) {
        changed = true;
      }

      // Keep Relay 0 / system counters aligned
      const r0 = getSelectedRelay();
      if (r0 && r0.id === 1 && r0.mode === state.system.mode) {
        if (state.system.mode === 'RELAY_ON') r0.onRemainingSec = state.system.onRemainingSec;
        if (state.system.mode === 'LOCKOUT') r0.lockoutRemainingSec = state.system.lockoutRemainingSec;
      }

      // If running on Extra Time Bank while relay is active, keep the bank display in sync smoothly
      if (state.system.mode === 'RELAY_ON' && state.system.isExtraTimeSession && state.extraBank && state.extraBank.remainingSec > 0) {
        state.extraBank.remainingSec = Math.max(0, state.extraBank.remainingSec - elapsedSec);
        try {
          if (state.extraBank.remainingSec === 0) {
            state.extraBank.totalSec = 0;
            state._extraExpiredAtMs = Date.now();
            localStorage.removeItem('cyberrelay_extra_bank');
          } else {
            localStorage.setItem('cyberrelay_extra_bank', JSON.stringify(state.extraBank));
          }
        } catch (e) {}
        changed = true;
      }

      // Tick live session Wh / kWh smoothly while relay is active
      if (state.system.mode === 'RELAY_ON' && state.system.relayActive && state.powerMetrics) {
        const w = parseFloat(state.powerMetrics.wattsW || 0);
        if (w > 0) {
          state.powerMetrics.sessionWh = (parseFloat(state.powerMetrics.sessionWh || 0) + (w * elapsedSec) / 3600.0);
          state.powerMetrics.sessionKwh = state.powerMetrics.sessionWh / 1000.0;
          if (state.evEnergy) state.evEnergy.liveSessionKwh = state.powerMetrics.sessionKwh;
          changed = true;
        }
      }

      if (changed || state.system.mode === 'IDLE') {
        updateRadialGauge();
        if (typeof updateExtraTimeBankUI === 'function') updateExtraTimeBankUI();
        if (typeof updateOlaEnergyUI === 'function') updateOlaEnergyUI();
        if (typeof update4x4WidgetUI === 'function') update4x4WidgetUI();
      }
      // Cloud Connection Loss Heartbeat Watchdog: respect resume grace & auto-reconnect cleanly instead of flashing offline randomly
      const inGrace = now < (state._resumeGraceUntilMs || 0);
      if (state.connectionMode === 'cloud' && !inGrace) {
        if (!mqttState.connected && !mqttState.connecting && (!state.lastAckMs || (now - mqttState.lastConnectAttempt) > 6000)) {
          connectMqttCloud();
        }
        if (state.connected && state.lastAckMs > 0 && (now - state.lastAckMs) > 45000) {
          state.connected = false;
          state.cloudConnected = false;
          state.espHandshakeAck = false;
          state.cloudConnectionLost = true;
          updateConnectionStatus();
          updateDynamicLiquidIsland();
          disconnectMqttCloud();
          connectMqttCloud();
        }
      }
    }, 1000);
  }

  function formatEpochDateTime(epochSec, fallbackDay) {
    try {
      const d = new Date(epochSec * 1000);
      const days = ['Sunday', 'Monday', 'Tuesday', 'Wednesday', 'Thursday', 'Friday', 'Saturday'];
      const dayName = days[d.getDay()] || fallbackDay || '';
      const pad = (n) => String(n).padStart(2, '0');
      return `${dayName}, ${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())} ${pad(d.getHours())}:${pad(d.getMinutes())}:${pad(d.getSeconds())}`;
    } catch (e) {
      return state.system.currentDateStr || '--';
    }
  }

  // Also tick per-relay timers inside state.relays accurately every second
  function tickSelectedAndAllRelays(stepSec = 1) {
    if (!Array.isArray(state.relays)) return false;
    const step = Math.max(1, stepSec || 1);
    let ticked = false;
    state.relays.forEach(r => {
      if (r.mode === 'RELAY_ON' && r.onRemainingSec > 0) {
        r.onRemainingSec = Math.max(0, r.onRemainingSec - step);
        ticked = true;
      } else if (r.mode === 'LOCKOUT' && r.lockoutRemainingSec > 0) {
        r.lockoutRemainingSec = Math.max(0, r.lockoutRemainingSec - step);
        ticked = true;
      }
    });
    return ticked;
  }

  function setupEventListeners() {
    document.addEventListener('keydown', (e) => {
      if (e.key === 'Escape') {
        dismissAdminApprovalModal();
        closeCloudConfigModal();
      }
    });

    // Req 2 & 7: Automatically reconnect & fetch fresh telemetry/time when app returns from background
    document.addEventListener('visibilitychange', () => {
      if (document.visibilityState === 'visible') {
        onAppResume();
      } else {
        state._lastHiddenAt = Date.now();
      }
    });
    window.addEventListener('focus', onAppResume);
    window.addEventListener('pageshow', onAppResume);
    window.addEventListener('online', () => {
      setTimeout(onAppResume, 350);
    });
  }

  let _lastResumeFetchMs = 0;
  function onAppResume() {
    const now = Date.now();
    if (now - _lastResumeFetchMs < 600) return;
    const idleGapMs = state._lastHiddenAt ? (now - state._lastHiddenAt) : (state._lastTickAt ? (now - state._lastTickAt) : 0);
    _lastResumeFetchMs = now;
    state._lastHiddenAt = 0;
    state._resumeGraceUntilMs = now + 10000;
    state._forceNextSnap = true;
    // Always clear potentially frozen async fetch/command locks across Android pause/resume cycles
    state._isFetchingLocal = false;
    state._fetchingLocalAt = 0;
    state._cmdInFlight = false;
    state._cmdInFlightAt = 0;
    state._pendingRefetchAfterSync = false;
    startLocalUptime();

    // Returning after >10s background pause: always open cleanly at top of Relay Control (Cooldown / Timer), never scrolled down onto Extra Time Grant!
    if (state.currentUser && idleGapMs > 10000) {
      if (state.activeView !== 'control') {
        switchView('control');
      } else {
        requestAnimationFrame(scrollDashboardToTop);
      }
    }

    if (state.currentUser) {
      bindNativeLocalWifi(state.connectionMode === 'local');
      startPolling();
      if (state.connectionMode === 'cloud') {
        // After mobile sleep/idle, zombie WebSocket can still report OPEN even though TCP dropped -> force fresh connect!
        const staleAck = !state.lastAckMs || (now - state.lastAckMs) > 12000;
        if (idleGapMs > 4000 || staleAck || !mqttState.ws || mqttState.ws.readyState !== WebSocket.OPEN) {
          disconnectMqttCloud();
        }
        connectMqttCloud();
      }
      if (!isEspAckReady()) {
        requestEspAckNow(true);
      } else {
        fetchStatus();
      }
      // Secondary retry after Android Wi-Fi/radio wake stabilizes so time updates without header click
      setTimeout(() => {
        if (state.currentUser && (!state.connected || !state.system.timeSynced || (Date.now() - (state.lastServerSyncMs || 0)) > 2000)) {
          state._forceNextSnap = true;
          fetchStatus();
        }
      }, 1200);
    } else {
      fetchStatus();
    }
  }

  // ---------------------------------------------------------------------------
  // SESSION PERSISTENCE (FOREVER ON PHONE)
  // ---------------------------------------------------------------------------
  function checkAndRestoreSession() {
    try {
      // 1. First attempt native Android SharedPreferences
      if (window.AndroidNative && typeof window.AndroidNative.getSession === 'function') {
        const rawNative = window.AndroidNative.getSession();
        if (rawNative && rawNative !== '{}') {
          const nativeData = JSON.parse(rawNative);
          if (nativeData && nativeData.isLoggedIn && nativeData.username) {
            const matched = findUser(nativeData.username);
            if (matched) {
              const disabledList = JSON.parse(localStorage.getItem('cyberrelay_disabled_accounts') || '[]');
              if (disabledList.includes(matched.username) || matched.status === 'disabled') {
                console.warn('[SESSION] Account is disabled by admin:', matched.username);
                clearPermanentSession();
                return false;
              }
              state.currentUser = { ...matched, role: nativeData.role || matched.role, token: nativeData.token };
              console.log('[SESSION] Restored from Android Native SharedPreferences:', state.currentUser.username);
              return true;
            }
          }
        }
      }

      // 2. Fallback to browser localStorage
      const localRaw = localStorage.getItem('cyberrelay_session');
      if (localRaw) {
        const localData = JSON.parse(localRaw);
        if (localData && localData.username) {
          const matched = findUser(localData.username);
          if (matched) {
            const disabledList = JSON.parse(localStorage.getItem('cyberrelay_disabled_accounts') || '[]');
            if (disabledList.includes(matched.username) || matched.status === 'disabled') {
              console.warn('[SESSION] Account is disabled by admin:', matched.username);
              clearPermanentSession();
              return false;
            }
            state.currentUser = { ...matched, role: localData.role || matched.role, token: localData.token };
            console.log('[SESSION] Restored from localStorage:', state.currentUser.username);
            return true;
          }
        }
      }
    } catch (e) {
      console.warn('[SESSION] Failed to restore saved session:', e);
    }
    return false;
  }

  function savePermanentSession(user, token) {
    state.currentUser = user;
    const sessionPayload = {
      isLoggedIn: true,
      username: user.username,
      role: user.role,
      token: token || `token-${Date.now()}`,
      timestamp: Date.now()
    };

    // Save to localStorage
    try {
      localStorage.setItem('cyberrelay_session', JSON.stringify(sessionPayload));
      localStorage.setItem('cyberrelay_keep_logged_in', 'true');
    } catch (ignored) { }

    // Save to Android Native SharedPreferences
    if (window.AndroidNative && typeof window.AndroidNative.saveSession === 'function') {
      try {
        window.AndroidNative.saveSession(user.username, user.role, sessionPayload.token);
      } catch (ignored) { }
    }
  }

  function clearPermanentSession() {
    state.currentUser = null;
    try {
      localStorage.removeItem('cyberrelay_session');
      localStorage.removeItem('cyberrelay_keep_logged_in');
    } catch (ignored) { }

    if (window.AndroidNative && typeof window.AndroidNative.clearSession === 'function') {
      try {
        window.AndroidNative.clearSession();
      } catch (ignored) { }
    }
  }

  function loadSavedSettings() {
    // Load ESP Host
    try {
      if (window.AndroidNative && typeof window.AndroidNative.getEspHost === 'function') {
        const h = window.AndroidNative.getEspHost();
        if (h) state.espHost = h;
      } else {
        const h = localStorage.getItem('cyberrelay_esp_host');
        if (h) state.espHost = h;
      }
    } catch (ignored) { }

    // Load Firebase Config
    try {
      if (window.AndroidNative && typeof window.AndroidNative.getFirebaseConfig === 'function') {
        const raw = window.AndroidNative.getFirebaseConfig();
        if (raw) {
          const cfg = JSON.parse(raw);
          if (cfg.host) state.firebaseHost = cfg.host;
          if (cfg.auth) state.firebaseAuth = cfg.auth;
        }
      } else {
        const fh = localStorage.getItem('cyberrelay_firebase_host');
        const fa = localStorage.getItem('cyberrelay_firebase_auth');
        if (fh) state.firebaseHost = fh;
        if (fa) state.firebaseAuth = fa;
      }
    } catch (ignored) { }

    // Load preferred connection mode & alternate MQTT settings
    const savedMode = localStorage.getItem('cyberrelay_conn_mode');
    if (savedMode === 'cloud' || savedMode === 'local') {
      state.connectionMode = savedMode;
    }
    const savedProvider = localStorage.getItem('cyberrelay_cloud_provider');
    if (savedProvider) state.cloudProvider = savedProvider;
    const savedTopic = localStorage.getItem('cyberrelay_mqtt_topic');
    if (savedTopic) state.mqttTopicPrefix = savedTopic;

    // Load Theme preference (default Obsidian Amber untouched, plus Liquid Glass / Ola Neon / Midnight Violet)
    try {
      const savedTheme = localStorage.getItem('cyberrelay_theme') || 'default';
      applyTheme(savedTheme);
    } catch (e) { }

    // Restore offline cached Extra Time Bank so users can see remaining hrs even during network failure
    try {
      const savedBank = localStorage.getItem('cyberrelay_extra_bank');
      if (savedBank) {
        const parsed = JSON.parse(savedBank);
        if (parsed && typeof parsed.remainingSec === 'number') {
          state.extraBank = { ...state.extraBank, ...parsed, offlineCached: true };
        }
      }
    } catch (e) { }

    // Load 4x4 / 4x6 Extension Widget preferred display metric, size & Studio config
    try {
      const savedWidget = localStorage.getItem('cyberrelay_widget_metric') || 'all_4x4';
      setWidgetMetric(savedWidget, true);
      const savedSize = localStorage.getItem('cyberrelay_widget_size') || '4x4';
      setWidgetSize(savedSize, true);
      const rawWcfg = localStorage.getItem('cyberrelay_widget_config');
      if (rawWcfg) {
        state.widgetConfig = { ...state.widgetConfig, ...JSON.parse(rawWcfg) };
      }
      const savedVercel = localStorage.getItem('cyberrelay_vercel_url') || '';
      if (savedVercel) {
        state.vercelUrl = savedVercel.replace(/\/+$/, '');
      } else if (typeof window !== 'undefined' && window.location && window.location.protocol && window.location.protocol.startsWith('http') && !/^(localhost|127\.0\.0\.1|192\.168\.)/.test(window.location.hostname || '')) {
        state.vercelUrl = window.location.origin.replace(/\/+$/, '');
      }
      if (state.vercelUrl && window.AndroidNative && typeof window.AndroidNative.saveVercelUrl === 'function') {
        window.AndroidNative.saveVercelUrl(state.vercelUrl);
      }
    } catch (e) { }
  }

  function applyTheme(themeName) {
    const allowed = ['default', 'light', 'liquid-glass', 'ola-neon', 'midnight-violet', 'hacker'];
    const target = allowed.includes(themeName) ? themeName : 'default';
    state.theme = target;

    document.body.classList.remove('theme-default', 'theme-light', 'theme-liquid-glass', 'theme-ola-neon', 'theme-midnight-violet', 'theme-hacker');
    if (target !== 'default') {
      document.body.classList.add(`theme-${target}`);
    }

    const s1 = document.getElementById('loginThemeSelect');
    const s2 = document.getElementById('sidebarThemeSelect');
    if (s1) s1.value = target;
    if (s2) s2.value = target;

    const btnText = (target === 'light') ? '🌙 Dark' : '☀️ White';
    const b1 = document.getElementById('authThemeQuickBtn');
    const b2 = document.getElementById('sidebarThemeQuickBtn');
    if (b1) b1.textContent = btnText;
    if (b2) b2.textContent = btnText;
  }

  function setTheme(themeName) {
    applyTheme(themeName);
    try {
      localStorage.setItem('cyberrelay_theme', state.theme);
    } catch (e) { }
    const labelMap = {
      'default': 'Dark Mode (Obsidian)',
      'light': 'White Light Mode',
      'liquid-glass': 'Full Transparent Glass',
      'ola-neon': 'Ola EV Hyper-Mint',
      'midnight-violet': 'Midnight Prism',
      'hacker': 'Hacker Terminal (Matrix)'
    };
    toast(`Theme switched to ${labelMap[state.theme] || state.theme}`, 'info');
  }

  function toggleDarkLightMode() {
    setTheme(state.theme === 'light' ? 'default' : 'light');
  }

  function loadCustomUsers() {
    try {
      let customUsers = [];
      if (window.AndroidNative && typeof window.AndroidNative.getUsersJson === 'function') {
        const raw = window.AndroidNative.getUsersJson();
        if (raw && raw !== '[]') customUsers = JSON.parse(raw);
      } else {
        const raw = localStorage.getItem('cyberrelay_custom_users');
        if (raw) customUsers = JSON.parse(raw);
      }

      if (Array.isArray(customUsers)) {
        customUsers.forEach(u => {
          if (!state.users.some(existing => existing.username.toLowerCase() === u.username.toLowerCase())) {
            state.users.push(u);
          }
        });
      }
    } catch (ignored) { }
  }

  function findUser(username) {
    if (!username) return null;
    return state.users.find(u => u.username.toLowerCase() === username.trim().toLowerCase());
  }

  // ---------------------------------------------------------------------------
  // AUTHENTICATION UI & ACTIONS
  // ---------------------------------------------------------------------------
  function showLoginView() {
    const loginSec = document.getElementById('loginSection');
    const dashSec = document.getElementById('dashboardSection');
    if (loginSec) {
      loginSec.classList.remove('hidden');
      loginSec.style.display = 'flex';
    }
    if (dashSec) {
      dashSec.classList.add('hidden');
      dashSec.style.display = 'none';
    }
    updateConnectionModeButtons();
  }

  function showDashboardView() {
    const loginSec = document.getElementById('loginSection');
    const dashSec = document.getElementById('dashboardSection');
    if (loginSec) {
      loginSec.classList.add('hidden');
      loginSec.style.display = 'none';
    }
    if (dashSec) {
      dashSec.classList.remove('hidden');
      dashSec.style.display = 'flex';
    }

    switchView('control');
    updateUI();
    renderUserTable();
    requestAnimationFrame(scrollDashboardToTop);
  }

  function switchView(viewKey) {
    state.activeView = viewKey;
    const views = {
      'control': { title: '⚡ Relay Control', subtitle: 'ESP8266 Channel 1 & Hardware Timers' },
      'timers': { title: '⏱️ Timer Calibrations', subtitle: 'Duty Cycle & Lockout Cooldown Tuning' },
      'analytics': { title: '📊 Monthly Analytics', subtitle: 'Comprehensive Usage & Duty Ratio' },
      'users': { title: '👥 User Accounts & Access', subtitle: 'Predefined Credentials & Admin Controls' },
      'otp': { title: '🔐 OTP & QR Access Desk', subtitle: 'Admin-Issued User OTPs & Direct QR Account Login' },
      'cloud': { title: '☁️ Firebase Cloud & Logs', subtitle: 'Live Database Stream & Controller Traces' },
      'console': { title: '⚡ Interactive Live Console', subtitle: 'Bidirectional RTOS Terminal & Hardware Trace Stream' },
      'acknowledge': { title: '🔔 Connection ACK & Wireless Logs', subtitle: '3-Stage Pipeline Handshake, 3-Beep Chime & System Events' },
      'widgets': { title: '🧩 Widget Studio', subtitle: 'Add & Customize 1x1, 1x2, 2x2 & 4x4 Home Screen Widgets' },
      'settings': { title: '⚙️ Device & Diagnostics', subtitle: 'Hardware Diagnostics, OTA Updates & RF Telemetry' }
    };

    const targetInfo = views[viewKey] || views['control'];

    // Update Header Text
    const titleEl = document.getElementById('headerViewTitle');
    const subEl = document.getElementById('headerViewSubtitle');
    if (titleEl) titleEl.textContent = targetInfo.title;
    if (subEl) subEl.textContent = targetInfo.subtitle;

    // Switch view page sections
    document.querySelectorAll('.view-page').forEach(v => {
      v.classList.remove('active');
    });
    const targetSection = document.getElementById('view' + viewKey.charAt(0).toUpperCase() + viewKey.slice(1));
    if (targetSection) targetSection.classList.add('active');

    // Update sidebar navigation pills
    document.querySelectorAll('.sidebar-nav .nav-item').forEach(b => {
      b.classList.remove('active');
    });
    const navBtn = document.getElementById('nav' + viewKey.charAt(0).toUpperCase() + viewKey.slice(1));
    if (navBtn) navBtn.classList.add('active');

    if (viewKey === 'cloud') {
      renderCloudLogs();
    } else if (viewKey === 'console') {
      renderLiveConsole();
    } else if (viewKey === 'settings') {
      renderSettingsRelayCards();
    } else if (viewKey === 'acknowledge') {
      renderAcknowledgeView();
    } else if (viewKey === 'widgets') {
      hydrateWidgetStudioForm();
    } else if (viewKey === 'users' || viewKey === 'otp') {
      renderUserTable();
    }

    closeSidebar();
    requestAnimationFrame(scrollDashboardToTop);
  }

  function openSidebar() {
    const s = document.getElementById('appSidebar');
    const o = document.getElementById('sidebarOverlay');
    if (s) s.classList.add('open');
    if (o) o.classList.add('active');
    if (window.innerWidth <= 900 && document.body) {
      document.body.classList.add('sidebar-open');
    }
  }

  function closeSidebar() {
    const s = document.getElementById('appSidebar');
    const o = document.getElementById('sidebarOverlay');
    if (s) s.classList.remove('open');
    if (o) o.classList.remove('active');
    if (document.body) {
      document.body.classList.remove('sidebar-open');
    }
  }

  function switchAuthTab(tab) {
    const tabSignIn = document.getElementById('tabBtnSignIn');
    const tabRegister = document.getElementById('tabBtnRegister');
    const tabQr = document.getElementById('tabBtnQrLogin');
    const contentSignIn = document.getElementById('tabContentSignIn');
    const contentRegister = document.getElementById('tabContentRegister');
    const contentQr = document.getElementById('tabContentQrLogin');

    [tabSignIn, tabRegister, tabQr].forEach(el => { if (el) el.classList.remove('active'); });
    [contentSignIn, contentRegister, contentQr].forEach(el => { if (el) el.classList.remove('active'); });

    if (tab === 'signin') {
      if (tabSignIn) tabSignIn.classList.add('active');
      if (contentSignIn) contentSignIn.classList.add('active');
    } else if (tab === 'qr') {
      if (tabQr) tabQr.classList.add('active');
      if (contentQr) contentQr.classList.add('active');
    } else {
      if (tabRegister) tabRegister.classList.add('active');
      if (contentRegister) contentRegister.classList.add('active');
    }
  }

  // Req 2: QR Access Pass Token Sign-In & Image Decoder
  function computeQrSig(u, r) {
    const raw = `${u}:${r}:CYBER_OLA_2026`;
    let h = 0x811c9dc5;
    for (let i = 0; i < raw.length; i++) {
      h ^= raw.charCodeAt(i);
      h = Math.imul(h, 0x01000193);
    }
    return (h >>> 0).toString(36);
  }

  function loginWithQrToken(rawToken, silentFail = false) {
    try {
      let cleaned = String(rawToken || '').trim();
      if (!cleaned) return false;
      if (cleaned.includes('qr=')) {
        const idx = cleaned.indexOf('qr=');
        cleaned = decodeURIComponent(cleaned.slice(idx + 3).split('&')[0]);
      }
      if (cleaned.startsWith('CYBER_QR:')) {
        cleaned = atob(cleaned.slice(9));
      }
      const payload = JSON.parse(cleaned);
      if (!payload || !payload.u || !payload.r || payload.k !== computeQrSig(payload.u, payload.r)) {
        if (!silentFail) toast('Invalid QR Access Pass signature!', 'error');
        return false;
      }

      const disabledList = JSON.parse(localStorage.getItem('cyberrelay_disabled_accounts') || '[]');
      if (disabledList.includes(payload.u)) {
        toast(`Access Denied: '${payload.u}' is disabled by Admin.`, 'error');
        return false;
      }

      let matched = findUser(payload.u);
      if (!matched) {
        matched = {
          id: Date.now(),
          username: payload.u,
          role: payload.r,
          label: payload.r === 'admin' ? 'Super Administrator' : (payload.r === 'guarded_operator' ? 'Guarded Operator' : 'Guest Analytics'),
          password: ''
        };
        state.users.push(matched);
      }

      vibrate([40, 60, 40]);
      toast(`QR Pass Verified! Direct Login: ${matched.username}`, 'success');
      savePermanentSession(matched);
      showDashboardView();
      startPolling();
      return true;
    } catch (e) {
      if (!silentFail) toast('Invalid QR token format: ' + e.message, 'error');
      return false;
    }
  }

  function handleQrTokenLogin() {
    const val = document.getElementById('inputQrAccessToken')?.value || '';
    if (!val.trim()) {
      toast('Scan a QR code image or paste CYBER_QR:... token first', 'error');
      return;
    }
    loginWithQrToken(val, false);
  }

  async function scanQrImageFile(inputEl) {
    const file = inputEl && inputEl.files && inputEl.files[0];
    if (!file) return;
    if (typeof BarcodeDetector === 'undefined') {
      toast('Image auto-decode unavailable on this WebView — paste the CYBER_QR:... token from Admin.', 'warning');
      return;
    }
    try {
      const detector = new BarcodeDetector({ formats: ['qr_code'] });
      const bmp = await createImageBitmap(file);
      const codes = await detector.detect(bmp);
      if (codes && codes.length > 0 && codes[0].rawValue) {
        const tokenInput = document.getElementById('inputQrAccessToken');
        if (tokenInput) tokenInput.value = codes[0].rawValue;
        loginWithQrToken(codes[0].rawValue, false);
      } else {
        toast('No QR code detected in photo. Try a clearer shot or paste the token.', 'error');
      }
    } catch (e) {
      toast('QR Scan error: ' + e.message, 'error');
    }
  }

  function selectRoleLogin(role) {
    const userField = document.getElementById('inputUsername');
    const passField = document.getElementById('inputPassword');

    // Update selected button style
    ['btnSelectAdmin', 'btnSelectUser', 'btnSelectGuest'].forEach(id => {
      const el = document.getElementById(id);
      if (el) el.classList.remove('selected');
    });

    if (role === 'admin') {
      if (userField) userField.value = 'Yash_Gajjar';
      const b = document.getElementById('btnSelectAdmin');
      if (b) b.classList.add('selected');
    } else if (role === 'user') {
      if (userField) userField.value = 'Mahi_Gajjar';
      const b = document.getElementById('btnSelectUser');
      if (b) b.classList.add('selected');
    } else if (role === 'guest') {
      if (userField) userField.value = 'Guest';
      const b = document.getElementById('btnSelectGuest');
      if (b) b.classList.add('selected');
    }

    // DO NOT AUTO WRITE PASSWORD! Clear password and focus so user enters it manually
    if (passField) {
      passField.value = '';
      passField.focus();
    }
    vibrate(25);
  }

  function fillPreset(key) {
    // Legacy fallback mapped to selectRoleLogin
    if (key === 'yash') selectRoleLogin('admin');
    else if (key === 'mahi') selectRoleLogin('user');
    else if (key === 'guest') selectRoleLogin('guest');
  }

  function togglePasswordVisibility(fieldId) {
    const f = document.getElementById(fieldId);
    if (f) {
      f.type = f.type === 'password' ? 'text' : 'password';
    }
  }

  async function handleSignInSubmit() {
    const username = document.getElementById('inputUsername').value.trim();
    const password = document.getElementById('inputPassword').value;
    const remember = document.getElementById('checkRememberSession').checked;

    if (!username || !password) {
      toast('Please enter username and password', 'error');
      return;
    }

    const matched = findUser(username);
    if (!matched) {
      vibrate(200);
      toast('Unknown user account. Register below if new.', 'error');
      return;
    }

    if (matched.password !== password) {
      vibrate(200);
      toast('Invalid credentials. Please re-enter password.', 'error');
      return;
    }

    const disabledList = JSON.parse(localStorage.getItem('cyberrelay_disabled_accounts') || '[]');
    if (disabledList.includes(matched.username) || matched.status === 'disabled') {
      vibrate(250);
      toast(`⚠️ Access Denied: Account '${matched.username}' has been temporarily disabled by Administrator Yash_Gajjar.`, 'error');
      return;
    }

    // Persist session to Local ESP + Cloud Vercel (if configured) without blocking offline logins
    syncUserSessionToLocalAndCloud(matched, remember ? 'login_saved' : 'login');

    // OTP Gate (Req 7): Skip OTP ONLY on first-ever Admin login; require 6-digit OTP for all subsequent logins & users
    completeAuthenticatedLogin(matched, remember, false);
  }

  async function handleRegisterSubmit() {
    const username = document.getElementById('regUsername').value.trim();
    const password = document.getElementById('regPassword').value;
    const role = document.getElementById('regRole').value;
    const remember = document.getElementById('checkRegRememberSession').checked;

    if (!username || !password) {
      toast('Please enter a username and password', 'error');
      return;
    }

    if (findUser(username)) {
      toast('Username already exists. Please sign in.', 'error');
      return;
    }

    const newUser = {
      id: Date.now(),
      username: username,
      role: role,
      label: role === 'admin' ? 'Super Administrator' : (role === 'guarded_operator' ? 'Guarded Operator' : 'Guest Analytics'),
      password: password
    };

    state.users.push(newUser);

    // Save custom users to phone storage + ESP flash + Vercel cloud
    try {
      const customOnly = state.users.filter(u => !PREDEFINED_USERS.some(p => p.username.toLowerCase() === u.username.toLowerCase()));
      localStorage.setItem('cyberrelay_custom_users', JSON.stringify(customOnly));
      if (window.AndroidNative && typeof window.AndroidNative.saveUsersJson === 'function') {
        window.AndroidNative.saveUsersJson(JSON.stringify(customOnly));
      }
    } catch (ignored) { }

    syncUserSessionToLocalAndCloud(newUser, 'register');
    completeAuthenticatedLogin(newUser, remember, true);
  }

  async function syncUserSessionToLocalAndCloud(userObj, actionType = 'save_data') {
    if (!userObj || !userObj.username) return;
    const payload = {
      action: actionType === 'register' ? 'register' : 'save_data',
      username: userObj.username,
      password: userObj.password || '',
      role: userObj.role || 'guest_analytics',
      userData: {
        theme: state.theme || 'default',
        espHost: state.espHost || 'http://192.168.4.1',
        widgetMetric: state.widgetMetric || 'all_4x4',
        widgetSize: state.widgetSize || '4x4',
        lastLoginAt: new Date().toISOString()
      }
    };
    try {
      localStorage.setItem(`cyberrelay_userdata_${userObj.username.toLowerCase()}`, JSON.stringify(payload.userData));
    } catch (e) {}

    // 1. Sync to Local ESP8266 Flash DB if reachable
    if (state.connectionMode === 'local' && state.espHost) {
      try {
        const ep = actionType === 'register' ? '/api/auth/register' : '/api/auth/save_data';
        fetch(`${state.espHost.replace(/\/+$/, '')}${ep}`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify(payload)
        }).catch(() => {});
      } catch (e) {}
    }

    // 2. Sync to Worldwide MQTT / ESP UPSERT_USER when registering
    if (actionType === 'register' && mqttState.connected) {
      sendMqttCommand('UPSERT_USER', { username: userObj.username, role: userObj.role, status: 'active' });
    }

    // 3. Sync to Vercel Cloud Server (/api/auth) if configured
    if (state.vercelUrl && navigator.onLine !== false) {
      try {
        const vercelAction = actionType === 'register' ? 'register' : (actionType.startsWith('login') ? 'login' : 'save_data');
        const r = await fetch(`${state.vercelUrl.replace(/\/+$/, '')}/api/auth`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({
            action: vercelAction,
            username: payload.username,
            password: payload.password,
            role: payload.role,
            data: payload.userData,
            token: localStorage.getItem('cyberrelay_cloud_token') || ''
          })
        });
        if (r && r.ok) {
          const data = await r.json();
          if (data && data.token) {
            localStorage.setItem('cyberrelay_cloud_token', data.token);
          }
          const profileData = data && (data.savedData || data.userData);
          if (profileData) {
            localStorage.setItem(`cyberrelay_userdata_${userObj.username.toLowerCase()}`, JSON.stringify(profileData));
          }
          if (vercelAction === 'register' && data && data.token) {
            fetch(`${state.vercelUrl.replace(/\/+$/, '')}/api/auth`, {
              method: 'POST',
              headers: { 'Content-Type': 'application/json' },
              body: JSON.stringify({ action: 'save_data', username: payload.username, token: data.token, data: payload.userData })
            }).catch(() => {});
          }
        }
      } catch (e) {}
    }
  }

  function completeAuthenticatedLogin(user, remember, isNewReg) {
    const isFirstAdmin = (user.role === 'admin') && !localStorage.getItem('cyberrelay_first_admin_done');
    if (isFirstAdmin) {
      try {
        localStorage.setItem('cyberrelay_first_admin_done', 'true');
      } catch (e) { }
      logConsole('AUTH', `First Admin sign-in (${user.username}): OTP automatically bypassed.`);
      finalizeLoginSession(user, remember, isNewReg);
      return;
    }

    initiateOtpChallenge(user, remember, isNewReg);
  }

  function finalizeLoginSession(user, remember, isNewReg) {
    vibrate(60);
    if (isNewReg) {
      toast(`Account '${user.username}' created & OTP verified!`, 'success');
    } else {
      toast(`Welcome, ${user.username}! Access Granted.`, 'success');
    }

    if (remember) {
      savePermanentSession(user);
    } else {
      state.currentUser = user;
    }

    showDashboardView();
    startPolling();
    requestEspAckNow(true);
  }

  function computeSaltedOtpHash(username, code) {
    const str = `${String(username || '').trim().toLowerCase()}:CYBER_OTP_SALT:${String(code || '').trim()}`;
    let h = 2166136261 >>> 0;
    for (let i = 0; i < str.length; i++) {
      h ^= (str.charCodeAt(i) & 0xFF);
      h = Math.imul(h, 16777619) >>> 0;
    }
    return (h >>> 0).toString(16).padStart(8, '0');
  }

  async function dispatchOtpToChannels(user, code) {
    const infoEl = document.getElementById('otpDispatchInfo');
    let channels = [];

    // Store salted hash locally too so UI checks stay consistent
    const lowerUser = String(user.username || '').trim().toLowerCase();
    const otpHash = computeSaltedOtpHash(user.username, code);
    state.espOtpHashes = { ...(state.espOtpHashes || {}), [lowerUser]: otpHash };

    // Always deliver 6-digit OTP directly in Phone Notification Bar + Browser Notification + Notification Bell + ntfy
    try {
      pushNotification('🔑', `CyberRelay OTP: ${code}`, `Login OTP for ${user.username} (${user.role}): ${code} — Valid 5 min.`, true);
      channels.push('Phone Notification');
    } catch (e) {}

    // 1. Try local ESP8266 Hardware ONLY when in local AP mode (never block Cloud login on Local AP!)
    if (state.connectionMode === 'local') {
      try {
        const controller = new AbortController();
        const tid = setTimeout(() => controller.abort(), 2000);
        const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/auth/otp`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ username: user.username, role: user.role, otp: code }),
          signal: controller.signal
        });
        clearTimeout(tid);
        if (res.ok) channels.push('ESP8266 Serial/Flash');
      } catch (e) { }
    } else {
      // 1a. Cloud Firebase RTDB OTP Hash sync (works remotely with zero AP connection!)
      if (state.firebaseHost && navigator.onLine !== false) {
        try {
          const authQ = state.firebaseAuth ? `?auth=${encodeURIComponent(state.firebaseAuth)}` : '';
          fetch(`https://${state.firebaseHost}/esp8266_relay/otp_hashes/${encodeURIComponent(lowerUser)}.json${authQ}`, {
            method: 'PUT',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ hash: otpHash, expiresAt: Date.now() + 300000, role: user.role })
          }).catch(() => {});
          channels.push('Firebase Cloud');
        } catch (e) {}
      }
      // 1b. Vercel Cloud OTP Hash sync
      if (state.vercelUrl && navigator.onLine !== false) {
        try {
          fetch(`${state.vercelUrl.replace(/\/+$/, '')}/api/auth`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ action: 'otp_issue', username: user.username, role: user.role, otpHash })
          }).catch(() => {});
          channels.push('Vercel Cloud');
        } catch (e) {}
      }
    }

    // 1c. Also sync via Worldwide Cloud MQTT if socket open
    if (mqttState.ws && mqttState.ws.readyState === WebSocket.OPEN && mqttState.connected) {
      if (mqttPublishCommand('ISSUE_OTP', {
        targetUser: user.username,
        role: user.role,
        otp: code,
        requestedBy: state.currentUser ? state.currentUser.username : user.username
      })) {
        channels.push('MQTT Cloud');
      }
    }

    // 2. Also track ntfy Push channel in summary if configured (pushNotification already dispatches ntfy.sh!)
    if (state.ntfyTopic && !channels.some(c => c.includes('ntfy'))) {
      channels.push(`Push (${state.ntfyTopic})`);
    }

    const otpTestSummary = {
      username: user.username,
      role: user.role,
      otp: code,
      validSeconds: 300,
      connectionMode: state.connectionMode,
      espHost: state.espHost,
      channels
    };
    console.log('[OTP-TEST] 6-digit OTP Data:', JSON.stringify(otpTestSummary));
    logConsole('OTP', `[TEST OTP] user=${user.username} role=${user.role} otp=${code} mode=${state.connectionMode}`);
    if (infoEl) {
      infoEl.textContent = channels.length > 0
        ? `OTP sent via ${channels.join(' + ')}. Check your Phone Notification bar — Local AP NOT required.`
        : `Offline mode: Click "Show OTP Code" below or check Console.`;
    }
  }

  async function initiateOtpChallenge(user, remember, isNewReg) {
    if (state.otpPending.timerId) {
      clearInterval(state.otpPending.timerId);
    }

    const lowerUser = String(user.username || '').trim().toLowerCase();
    // Check if Admin already issued a dedicated User OTP locally or on ESP flash/telemetry
    let code = '';
    const adminOtpKey = `cyberrelay_admin_otp_${lowerUser}`;
    try {
      const rawIssued = localStorage.getItem(adminOtpKey);
      if (rawIssued) {
        const parsed = JSON.parse(rawIssued);
        if (parsed && parsed.code && Date.now() < parsed.expiresAt) {
          code = String(parsed.code);
        }
      }
    } catch (e) {}

    // Check if an Admin already issued an OTP over Cloud Firebase RTDB before generating a new one
    let espHashActive = !!(state.espOtpHashes && state.espOtpHashes[lowerUser]);
    if (!code && !espHashActive && state.connectionMode === 'cloud' && state.firebaseHost && navigator.onLine !== false) {
      try {
        const authQ = state.firebaseAuth ? `?auth=${encodeURIComponent(state.firebaseAuth)}` : '';
        const res = await fetch(`https://${state.firebaseHost}/esp8266_relay/otp_hashes/${encodeURIComponent(lowerUser)}.json${authQ}`);
        if (res && res.ok) {
          const fbOtp = await res.json();
          if (fbOtp && fbOtp.hash && Number(fbOtp.expiresAt || 0) > Date.now()) {
            state.espOtpHashes = { ...(state.espOtpHashes || {}), [lowerUser]: fbOtp.hash };
            espHashActive = true;
          }
        }
      } catch (e) {}
    }
    if (!code && !espHashActive && state.connectionMode === 'local') {
      try {
        const snap = await tryFetchEspHost(state.espHost || 'http://192.168.4.1', 1000);
        if (snap && snap.otpHashes && typeof snap.otpHashes === 'object') {
          state.espOtpHashes = { ...(state.espOtpHashes || {}), ...snap.otpHashes };
          espHashActive = !!state.espOtpHashes[lowerUser];
        }
      } catch (e) {}
    }

    let generatedHere = false;
    if (!code && !espHashActive) {
      code = String(Math.floor(100000 + Math.random() * 900000));
      generatedHere = true;
      try {
        localStorage.setItem(adminOtpKey, JSON.stringify({ code, expiresAt: Date.now() + 300000 }));
      } catch (e) {}
    }

    state.otpPending = {
      user,
      remember: !!remember,
      isNewReg: !!isNewReg,
      code,
      expiresAt: Date.now() + 300000,
      timerId: null
    };

    const modal = document.getElementById('otpVerificationModal');
    const nameEl = document.getElementById('otpTargetUsername');
    const inputEl = document.getElementById('inputLoginOtp');
    const countEl = document.getElementById('otpCountdownText');
    const hintBtn = document.getElementById('btnAdminOfflineOtpHint');
    const infoEl = document.getElementById('otpDispatchInfo');

    if (nameEl) nameEl.textContent = `${user.username} (${user.role})`;
    if (inputEl) {
      inputEl.value = '';
      setTimeout(() => inputEl.focus(), 120);
    }
    if (countEl) countEl.textContent = '300s';
    // Show quick code button whenever code was dispatched to this phone (Admin or Cloud phone notification fallback)
    if (hintBtn) hintBtn.style.display = (user.role === 'admin' || !!code) ? 'inline-block' : 'none';
    if (infoEl) {
      const codeFallback = INCODE_OTP_CODES[user.role] || INCODE_OTP_CODES.admin;
      if (espHashActive && !code) {
        infoEl.textContent = `Active Cloud/ESP OTP issued for ${user.username}. Check Phone Notification (or In-Code OTP: ${codeFallback}).`;
      } else {
        infoEl.textContent = state.connectionMode === 'cloud'
          ? `Cloud OTP pushed to Phone Notification (No Local AP needed). In-Code OTP: ${codeFallback}`
          : `OTP sent via Phone Notification & Serial Logs. In-Code OTP: ${codeFallback}`;
      }
    }
    if (modal) modal.classList.remove('hidden');

    state.otpPending.timerId = setInterval(() => {
      const left = Math.max(0, Math.ceil((state.otpPending.expiresAt - Date.now()) / 1000));
      const cEl = document.getElementById('otpCountdownText');
      if (cEl) cEl.textContent = left > 0 ? `${left}s` : 'EXPIRED';
      if (left <= 0 && state.otpPending.timerId) {
        clearInterval(state.otpPending.timerId);
        state.otpPending.timerId = null;
      }
    }, 1000);

    if (generatedHere || code) {
      dispatchOtpToChannels(user, code);
    } else {
      console.log('[OTP-TEST] Existing ESP OTP hash detected:', JSON.stringify({ username: user.username, role: user.role, espHashActive: true }));
    }
    toast(`Enter 6-digit OTP from Admin for ${user.username}`, 'info');
  }

  async function verifyLoginOtp() {
    const inputEl = document.getElementById('inputLoginOtp');
    const entered = (inputEl ? inputEl.value : '').trim();
    if (!state.otpPending || !state.otpPending.user) {
      toast('No active OTP session. Please sign in again.', 'error');
      cancelOtpLogin();
      return;
    }
    if (Date.now() > state.otpPending.expiresAt) {
      vibrate(200);
      toast('OTP expired! Click Request Admin OTP Again.', 'error');
      return;
    }
    if (!entered || entered.length < 4) {
      vibrate(200);
      toast('Enter the 6-digit OTP from Admin Yash_Gajjar.', 'error');
      return;
    }

    const targetUser = state.otpPending.user;
    const lowerUser = String(targetUser.username || '').trim().toLowerCase();
    let verified = false;

    // 1. Check current pending session code or In-Code fallback OTP
    if ((state.otpPending.code && entered === String(state.otpPending.code)) ||
        entered === INCODE_OTP_CODES.admin ||
        (INCODE_OTP_CODES[targetUser.role] && entered === INCODE_OTP_CODES[targetUser.role])) {
      verified = true;
    }

    // 2. Check live Admin-issued OTP stored locally for this user
    if (!verified) {
      try {
        const rawIssued = localStorage.getItem(`cyberrelay_admin_otp_${lowerUser}`);
        if (rawIssued) {
          const parsed = JSON.parse(rawIssued);
          if (parsed && parsed.code && Date.now() < parsed.expiresAt && entered === String(parsed.code)) {
            verified = true;
          }
        }
      } catch (e) {}
    }

    // 3. Cross-device check: compare salted FNV-1a hash synced from ESP8266 telemetry (MQTT/HTTP)
    if (!verified && state.espOtpHashes && state.espOtpHashes[lowerUser]) {
      const enteredHash = computeSaltedOtpHash(targetUser.username, entered);
      if (enteredHash === String(state.espOtpHashes[lowerUser]).toLowerCase()) {
        verified = true;
      }
    }

    // 3b. Cloud Firebase RTDB + Vercel OTP verification (zero Local AP dependency!)
    if (!verified && state.connectionMode === 'cloud') {
      const enteredHash = computeSaltedOtpHash(targetUser.username, entered);
      if (state.firebaseHost && navigator.onLine !== false) {
        try {
          const authQ = state.firebaseAuth ? `?auth=${encodeURIComponent(state.firebaseAuth)}` : '';
          const r = await fetch(`https://${state.firebaseHost}/esp8266_relay/otp_hashes/${encodeURIComponent(lowerUser)}.json${authQ}`);
          if (r && r.ok) {
            const fbOtp = await r.json();
            if (fbOtp && fbOtp.hash && Number(fbOtp.expiresAt || 0) > Date.now() && String(fbOtp.hash).toLowerCase() === enteredHash) {
              verified = true;
            }
          }
        } catch (e) {}
      }
      if (!verified && state.vercelUrl && navigator.onLine !== false) {
        try {
          const vr = await fetch(`${state.vercelUrl.replace(/\/+$/, '')}/api/auth`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ action: 'otp_verify', username: targetUser.username, otpHash: enteredHash })
          });
          if (vr && vr.ok) {
            const vdata = await vr.json();
            if (vdata && vdata.valid === true) verified = true;
          }
        } catch (e) {}
      }
    }

    // 4. Direct ESP AP verification endpoint fallback (/api/auth/verify_otp)
    if (!verified && state.connectionMode === 'local') {
      try {
        const controller = new AbortController();
        const tid = setTimeout(() => controller.abort(), 1500);
        const res = await fetch(`${(state.espHost || 'http://192.168.4.1').replace(/\/+$/, '')}/api/auth/verify_otp`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ username: targetUser.username, otp: entered }),
          signal: controller.signal
        });
        clearTimeout(tid);
        if (res.ok) {
          const data = await res.json();
          if (data && data.valid === true) verified = true;
        }
      } catch (e) {}
    }

    if (!verified) {
      vibrate(200);
      toast('Invalid 6-digit OTP. Confirm code with Admin Yash_Gajjar.', 'error');
      return;
    }

    const { user, remember, isNewReg } = state.otpPending;
    console.log('[OTP-TEST] Verified OTP OK:', JSON.stringify({ username: user.username, role: user.role, entered }));
    logConsole('OTP', `[TEST OTP VERIFIED] user=${user.username} code=${entered}`);
    try { localStorage.removeItem(`cyberrelay_admin_otp_${lowerUser}`); } catch (e) {}
    if (state.espOtpHashes) delete state.espOtpHashes[lowerUser];
    cancelOtpLogin(true);
    finalizeLoginSession(user, remember, isNewReg);
  }

  function resendLoginOtp() {
    if (!state.otpPending || !state.otpPending.user) return;
    const { user, remember, isNewReg } = state.otpPending;
    initiateOtpChallenge(user, remember, isNewReg);
    toast('New 6-digit OTP generated and dispatched!', 'success');
  }

  function revealOfflineOtpHint() {
    if (!state.otpPending || !state.otpPending.code) return;
    const infoEl = document.getElementById('otpDispatchInfo');
    if (infoEl) {
      infoEl.innerHTML = `Local/Offline Verification OTP: <strong style="color:#34d399; font-size:1.05rem; letter-spacing:2px;">${escapeHtml(state.otpPending.code)}</strong>`;
    }
    toast(`Local OTP: ${state.otpPending.code}`, 'info');
  }

  function cancelOtpLogin(keepPendingSilent) {
    if (state.otpPending && state.otpPending.timerId) {
      clearInterval(state.otpPending.timerId);
    }
    const modal = document.getElementById('otpVerificationModal');
    if (modal) modal.classList.add('hidden');
    state.otpPending = { user: null, remember: false, isNewReg: false, code: '', expiresAt: 0, timerId: null };
    if (!keepPendingSilent) {
      toast('Login OTP cancelled', 'info');
    }
  }

  function logout() {
    if (confirm('Log out from Cyber-Relay RTOS and return to Sign-in screen?')) {
      clearPermanentSession();
      if (state.pollInterval) clearInterval(state.pollInterval);
      if (state._pollTimerId) clearTimeout(state._pollTimerId);
      disconnectMqttCloud();
      state.connected = false;
      state.espConnected = false;
      state.cloudConnected = false;
      state.espHandshakeAck = false;
      state.espHandshakeMode = '';
      state.lastAckMs = 0;
      state._extraExpiredAtMs = 0;
      toast('Logged out successfully', 'info');
      showLoginView();
    }
  }

  function isEspAckReady() {
    if (state.simulated) return true;
    return !!(state.connected && state.espHandshakeAck && state.espHandshakeMode === state.connectionMode);
  }

  function requireEspAck(actionName) {
    if (isEspAckReady()) return true;
    vibrate(150);
    toast(`Waiting for ESP8266 ACK handshake (${state.connectionMode === 'cloud' ? 'Cloud' : 'Local AP'}) before ${actionName || 'performing actions'}.`, 'warning');
    const banner = document.getElementById('espAckRequiredBanner');
    if (banner) banner.style.display = 'flex';
    requestEspAckNow(true);
    return false;
  }

  function bindNativeLocalWifi(isLocal) {
    if (window.AndroidNative && typeof window.AndroidNative.bindToLocalWifi === 'function') {
      try { window.AndroidNative.bindToLocalWifi(!!isLocal); } catch (e) {}
    }
  }

  function syncNtfyTopicToNative() {
    if (window.AndroidNative && typeof window.AndroidNative.saveNtfyTopic === 'function' && state.ntfyTopic) {
      try { window.AndroidNative.saveNtfyTopic(String(state.ntfyTopic)); } catch (e) {}
    }
  }

  async function requestEspAckNow(silentToast = false) {
    if (!silentToast) toast('Auto-testing ESP8266 ACK handshake...', 'info');
    if (state._ackTestTimer) {
      clearTimeout(state._ackTestTimer);
      state._ackTestTimer = null;
    }
    state.ackTesting = true;
    bindNativeLocalWifi(state.connectionMode === 'local');
    updateUI();

    if (state.connectionMode === 'cloud') {
      state._ackTestTimer = setTimeout(() => {
        if (!isEspAckReady()) {
          state.ackTesting = false;
          updateUI();
        }
      }, 4500);
      if (mqttState.ws && mqttState.ws.readyState === WebSocket.OPEN && mqttState.connected) {
        mqttPublishCommand('PING_ACK', { requestedBy: state.currentUser ? state.currentUser.username : 'APP_USER' });
      } else {
        connectMqttCloud();
      }
      await fetchStatus();
    } else {
      state._forceNextSnap = true;
      try {
        await fetchLocalEspStatus();
      } finally {
        state.ackTesting = false;
      }
    }
    updateUI();
  }

  // ---------------------------------------------------------------------------
  // CONNECTION MODE & DATA POLLING
  // ---------------------------------------------------------------------------
  function setConnectionMode(mode) {
    const now = Date.now();
    if (mode === state.connectionMode && (now - (state._lastModeClickMs || 0)) < 300) {
      return;
    }
    state._lastModeClickMs = now;
    state._connSwitchSeq = (state._connSwitchSeq || 0) + 1;
    state._isFetchingLocal = false;
    state._fetchingLocalAt = 0;
    state._cmdInFlight = false;
    state._cmdInFlightAt = 0;
    state._pendingRefetchAfterSync = false;
    state.connectionMode = mode;
    state.connected = false;
    state.espHandshakeAck = false;
    state.espHandshakeMode = '';
    state.ackTesting = true;
    if (state._ackTestTimer) {
      clearTimeout(state._ackTestTimer);
      state._ackTestTimer = null;
    }
    state.consecutiveErrors = 0;
    state._forceNextSnap = true;
    bindNativeLocalWifi(mode === 'local');
    if (state._pollTimerId) {
      clearTimeout(state._pollTimerId);
      state._pollTimerId = null;
    }

    try {
      localStorage.setItem('cyberrelay_conn_mode', mode);
    } catch (ignored) { }

    if (mode === 'cloud') {
      state.espConnected = false;
      toast('Testing Worldwide Cloud ACK (MQTT + Firebase)...', 'info');
      const ft = document.getElementById('ftCloudStatus');
      if (ft) ft.textContent = 'Testing Cloud ACK...';
      updateConnectionModeButtons();
      connectMqttCloud();
      state._ackTestTimer = setTimeout(() => {
        if (!isEspAckReady()) {
          state.ackTesting = false;
          updateUI();
        }
      }, 4500);
    } else {
      state.cloudConnected = false;
      disconnectMqttCloud();
      toast(`Testing Local AP ACK (${state.espHost})...`, 'info');
      const ft = document.getElementById('ftCloudStatus');
      if (ft) ft.textContent = 'Testing Local AP ACK...';
      updateConnectionModeButtons();
    }

    updateConnectionStatus();
    Promise.resolve(fetchStatus()).catch(() => {}).finally(() => {
      if (mode === 'local') {
        state.ackTesting = false;
        updateUI();
      }
      scheduleNextPoll();
    });
  }

  function updateConnectionModeButtons() {
    const isLocal = state.connectionMode === 'local';
    const ackOk = isEspAckReady();
    const testing = !ackOk && !!state.ackTesting;
    const cloudLost = !isLocal && !ackOk && (!testing || state.cloudConnectionLost);
    // Green = ACK verified; Yellow = actively auto-testing ACK; Red Blink = Cloud cannot connect to device; Slate = unacked/idle
    const localAcked = isLocal && ackOk;
    const cloudAcked = !isLocal && ackOk;
    const localTesting = isLocal && testing;
    const cloudTesting = !isLocal && testing && !state.cloudConnectionLost;

    ['btnModeLocal', 'authBtnLocal'].forEach(id => {
      const el = document.getElementById(id);
      if (!el) return;
      if (isLocal) {
        el.className = localAcked ? 'mode-btn active state-connected' : (localTesting ? 'mode-btn active state-connecting' : 'mode-btn active state-unacked');
      } else {
        el.className = 'mode-btn state-unacked';
      }
    });
    ['btnModeCloud', 'authBtnCloud'].forEach(id => {
      const el = document.getElementById(id);
      if (!el) return;
      if (!isLocal) {
        el.className = cloudAcked
          ? 'mode-btn active state-connected'
          : (cloudTesting ? 'mode-btn active state-connecting' : (cloudLost ? 'mode-btn active state-offline-blink' : 'mode-btn active state-unacked'));
      } else {
        el.className = 'mode-btn state-unacked';
      }
    });
  }

  function scheduleNextPoll(customDelayMs) {
    if (state.pollInterval) { clearInterval(state.pollInterval); state.pollInterval = null; }
    if (state._pollTimerId) { clearTimeout(state._pollTimerId); state._pollTimerId = null; }
    if (!state.currentUser) return;

    // Auto-sync cadence:
    // - Healthy Local AP: lightweight /api/ping timer/clock check every 4s, full /api/status sync every 20s (instant if time unsynced!)
    // - Unhealthy / high-ping AP: fast 2.5s live recovery
    // - Cloud: 15s when MQTT live, 3s when waiting
    let delay = customDelayMs;
    if (delay === undefined) {
      if (state.connectionMode === 'cloud') {
        delay = mqttState.connected ? 15000 : 3000;
      } else {
        const hasIssue = !state.connected || state.consecutiveErrors > 0 || (state.pingMs !== null && state.pingMs > 350);
        const needsClock = !state.system.timeSynced || (state.system.uptimeSeconds < 25);
        delay = (hasIssue || needsClock) ? 2500 : 4000;
      }
    }
    state._pollTimerId = setTimeout(async () => {
      if (state.connectionMode === 'local') {
        const lastFullAgo = Date.now() - (state._lastFullStatusAt || 0);
        const needFull = !state.connected || state.consecutiveErrors > 0 || !state.system.timeSynced || lastFullAgo >= 20000;
        if (needFull) {
          await fetchStatus();
        } else {
          await tryFastPingRecovery();
        }
      } else {
        await fetchStatus();
      }
      scheduleNextPoll();
    }, delay);
  }

  function startPolling() {
    if (state.connectionMode === 'cloud') {
      connectMqttCloud();
    }
    fetchStatus().finally(() => scheduleNextPoll());
  }

  async function fetchStatus() {
    if (state.simulated) {
      tickSimulation();
      return;
    }

    if (state.connectionMode === 'cloud') {
      if (state.cloudProvider === 'mqtt' || state.cloudProvider === 'auto') {
        if (!mqttState.ws || mqttState.ws.readyState === WebSocket.CLOSED) {
          connectMqttCloud();
        }
      }
      if (state.cloudProvider === 'firebase' || (state.cloudProvider === 'auto' && !mqttState.connected)) {
        await fetchFirebaseTelemetry();
      }
    } else {
      // On connection/ping issue, run lightweight /api/ping recovery check alongside full sync
      if (state.consecutiveErrors > 0 || (state.pingMs !== null && state.pingMs > 350)) {
        await tryFastPingRecovery();
      }
      await fetchLocalEspStatus();
    }
  }

  async function tryFastPingRecovery() {
    const reqSeq = state._connSwitchSeq || 0;
    const t0 = performance.now();
    const controller = new AbortController();
    const tid = setTimeout(() => controller.abort(), 1600);
    try {
      const host = (state.espHost || 'http://192.168.4.1').replace(/\/+$/, '');
      const res = await fetch(`${host}/api/ping`, { method: 'GET', cache: 'no-store', signal: controller.signal });
      clearTimeout(tid);
      if (state.connectionMode !== 'local' || (state._connSwitchSeq || 0) !== reqSeq) return;
      if (res.ok) {
        const p = await res.json();
        if (state.connectionMode !== 'local' || (state._connSwitchSeq || 0) !== reqSeq) return;
        state.pingMs = Math.round(performance.now() - t0);
        const prevMode = state.system.mode;
        const prevSync = state.system.timeSynced;
        state.connected = true;
        state.espConnected = true;
        state.espHandshakeAck = true;
        state.espHandshakeMode = 'local';
        state.ackTesting = false;
        state.lastAckMs = Date.now();
        state.consecutiveErrors = 0;
        hideConnNotice();

        if (p.rssi) state.wifiRssi = p.rssi;
        if (p.uptimeSeconds !== undefined) state.system.uptimeSeconds = parseInt(p.uptimeSeconds, 10);
        if (p.mode) state.system.mode = p.mode;
        if (p.relayActive !== undefined) state.system.relayActive = p.relayActive === true;
        if (p.timeSynced !== undefined) state.system.timeSynced = p.timeSynced === true;
        if (p.currentEpoch && parseInt(p.currentEpoch, 10) > 1700000000) state.system.currentEpoch = parseInt(p.currentEpoch, 10);
        if (p.currentDateStr) state.system.currentDateStr = p.currentDateStr;
        if (p.dayOfWeek) state.system.dayOfWeek = p.dayOfWeek;
        if (p.mode && p.mode !== 'RELAY_ON') {
          state.system.onRemainingSec = 0;
        } else if (p.onRemainingSec !== undefined) {
          state.system.onRemainingSec = parseInt(p.onRemainingSec, 10) || 0;
        }
        if (p.mode && p.mode !== 'LOCKOUT') {
          state.system.lockoutRemainingSec = 0;
        } else if (p.lockoutRemainingSec !== undefined) {
          state.system.lockoutRemainingSec = parseInt(p.lockoutRemainingSec, 10) || 0;
        }
        if (p.extraTimeRemainingSec !== undefined) {
          const pingExtra = parseInt(p.extraTimeRemainingSec, 10);
          if (pingExtra === 0) {
            if (prevMode === 'RELAY_ON' && state.system.mode !== 'RELAY_ON') state._extraExpiredAtMs = Date.now();
            state.extraBank.remainingSec = 0;
            state.extraBank.totalSec = 0;
            try { localStorage.removeItem('cyberrelay_extra_bank'); } catch (e) {}
          } else {
            const expiredRecently = state._extraExpiredAtMs && ((Date.now() - state._extraExpiredAtMs) < 12000);
            if (!(expiredRecently && state.system.mode !== 'RELAY_ON')) {
              state.extraBank.remainingSec = pingExtra;
            }
          }
        }

        // Apply real-time RTOS AC Load & ESP Board Voltage/Current/Watts on every 4s pulse
        if (p.v !== undefined && p.a !== undefined && p.w !== undefined) {
          state.powerMetrics = {
            ...(state.powerMetrics || {}),
            voltageV: parseFloat(p.v),
            currentA: parseFloat(p.a),
            wattsW: parseFloat(p.w),
            sessionWh: parseFloat(p.sWh || 0),
            sessionKwh: parseFloat(p.sKwh || 0),
            powerFactor: state.system.relayActive ? 0.99 : 0.0
          };
          if (state.evEnergy && p.sKwh !== undefined) {
            state.evEnergy.liveSessionKwh = parseFloat(p.sKwh || 0);
          }
        }
        if (p.eV !== undefined && p.eW !== undefined) {
          const ma = parseFloat(p.eMa !== undefined ? p.eMa : 150);
          const prevWh = state.espPower ? parseFloat(state.espPower.espTotalWh || 0) : 0;
          state.espPower = {
            vinVolts: parseFloat(p.eVin || 5.0),
            coreVolts: parseFloat(p.eV || 3.3),
            espMilliAmps: ma,
            espAmps: ma / 1000.0,
            espWatts: parseFloat(p.eW),
            vinWatts: parseFloat(p.eVin || 5.0) * (ma / 1000.0),
            espTotalWh: p.eWh !== undefined ? parseFloat(p.eWh) : prevWh
          };
        }

        if (p.ota500 !== undefined) {
          state.system.otaPort500Enabled = (p.ota500 === true);
          if (typeof updateOtaPort500Ui === 'function') updateOtaPort500Ui();
        }
        if (p.tOn !== undefined) state.system.totalOnSec = parseInt(p.tOn, 10);
        if (p.ntp !== undefined) state.system.ntpVerified = (p.ntp === true);
        if (p.wifiSta !== undefined && state.ack) state.ack.wifiConnected = (p.wifiSta === true);
        if (p.sunExt !== undefined) state.system.sundayPendingExt = (p.sunExt === true);
        if (p.sunRem !== undefined) state.system.pendingSundaySec = parseInt(p.sunRem, 10) || 0;
        const r0 = getSelectedRelay();
        if (r0 && r0.id === 1) {
          r0.mode = state.system.mode;
          r0.relayActive = state.system.relayActive;
          r0.onRemainingSec = state.system.onRemainingSec;
          r0.totalOnSec = state.system.totalOnSec;
          r0.lockoutRemainingSec = state.system.lockoutRemainingSec;
        }
        updateUI();
        // Priority 1 = Wi-Fi Router NTP; if ESP has no internet Wi-Fi, push Phone Time ONCE when app starts (Req 3 & 8)
        const wifiUp = !!(state.ack && state.ack.wifiConnected);
        const allowPhoneOnce = !state.system.ntpVerified && !state._appLaunchTimeSynced && (!wifiUp || (state.system.uptimeSeconds || 0) >= 10);
        if (allowPhoneOnce && (!state.system.timeSynced || !wifiUp)) {
          state._appLaunchTimeSynced = true;
          lastAutoTimeSyncMs = 0;
          syncPhoneTimeToEsp(false);
        } else if (prevMode !== state.system.mode || prevSync !== state.system.timeSynced) {
          state._forceNextSnap = true;
          fetchLocalEspStatus();
        }
      }
    } catch (e) {
      clearTimeout(tid);
    }
  }

  // ---------------------------------------------------------------------------
  // CONNECTION & REAL-TIME LOGGING ENGINE
  // ---------------------------------------------------------------------------
  function checkLocalWifiBeforeAction(actionName) {
    if (state.connectionMode === 'local' && !state.connected) {
      vibrate(180);
      showLocalWifiModal();
      return false;
    }
    return true;
  }

  function showLocalWifiModal() {
    const m = document.getElementById('localWifiPromptModal');
    if (m) m.classList.remove('hidden');
  }

  function closeLocalWifiModal() {
    const m = document.getElementById('localWifiPromptModal');
    if (m) m.classList.add('hidden');
  }

  async function retryLocalConnection() {
    closeLocalWifiModal();
    toast('Probing ESP8266 Local AP (192.168.4.1)...', 'info');
    await fetchLocalEspStatus();
    if (state.connected) {
      toast('Connected to ESP8266 Wi-Fi successfully!', 'success');
    } else {
      showLocalWifiModal();
    }
  }

  function logConsole(tag, message, details) {
    if (!state.console.streaming) return;
    const now = new Date();
    const timeStr = now.toTimeString().split(' ')[0] + '.' + String(now.getMilliseconds()).padStart(3, '0');
    const entry = { time: timeStr, tag: tag.toUpperCase(), message: String(message), details: details || '' };
    state.console.logs.push(entry);
    if (state.console.logs.length > state.console.maxLogs) state.console.logs.shift();

    // Mirror to cloudLogs for backward compatibility
    state.cloudLogs.push(entry);
    if (state.cloudLogs.length > 80) state.cloudLogs.shift();

    if (state.activeView === 'console') renderLiveConsole();
    if (state.activeView === 'cloud') renderCloudLogs();
  }

  function logCloudEvent(tag, message, details) {
    logConsole(tag, message, details);
  }

  function renderLiveConsole() {
    if (state.activeView !== 'console') return;
    const liveTerm = document.getElementById('liveConsoleTerminal');
    if (!liveTerm) return;

    if (state.console.logs.length === 0) {
      liveTerm.innerHTML = '<div style="color:var(--text-muted); padding:10px;">⚡ Live RTOS & Cloud terminal active. System traces will appear here in real time...</div>';
      return;
    }

    const filter = state.console.filter;
    const filtered = state.console.logs.filter(l => {
      if (state.connectionMode === 'cloud' && String(l.message || '').includes('[ESP8266 Serial]')) return false;
      if (filter === 'all') return true;
      if (filter === 'cmd') return l.tag === 'CMD' || l.tag === 'IN' || l.tag === 'OUT';
      if (filter === 'tel') return l.tag === 'TEL' || l.tag === 'SYNC' || l.tag === 'TIMER';
      if (filter === 'hw') return l.tag === 'HW' || l.tag === 'ACK' || l.tag === 'BOOT' || l.tag === 'WIFI' || l.tag === 'RELAY' || l.tag === 'ALARM';
      if (filter === 'err') return l.tag === 'ERR' || l.tag.includes('ERR');
      return true;
    });

    liveTerm.innerHTML = filtered.map(l => {
      let tagClass = 'tag-poll';
      const t = l.tag;
      if (t === 'CMD') tagClass = 'tag-cmd';
      else if (t === 'TEL' || t === 'SYNC' || t === 'TIMER') tagClass = 'tag-tel';
      else if (t === 'HW' || t === 'BOOT' || t === 'WIFI') tagClass = 'tag-hw';
      else if (t === 'FIREBASE') tagClass = 'tag-cloud';
      else if (t === 'RELAY') tagClass = 'tag-poll';
      else if (t === 'ALARM') tagClass = 'tag-err';
      else if (t === 'ACK') tagClass = 'tag-ack';
      else if (t === 'IN') tagClass = 'tag-in';
      else if (t === 'OUT') tagClass = 'tag-out';
      else if (t === 'ERR' || t.includes('ERR')) tagClass = 'tag-err';

      return `
        <div class="terminal-line">
          <span class="term-time">[${l.time}]</span>
          <span class="term-tag ${tagClass}">${l.tag}</span>
          <span class="term-msg">${escapeHtml(l.message)}</span>
        </div>
      `;
    }).join('');

    if (state.console.autoScroll) {
      liveTerm.scrollTop = liveTerm.scrollHeight;
    }
  }

  function setConsoleFilter(filter) {
    state.console.filter = filter;
    document.querySelectorAll('.console-filter-btn').forEach(btn => {
      btn.classList.toggle('active', btn.getAttribute('data-filter') === filter);
    });
    renderLiveConsole();
  }

  function toggleConsoleStreaming() {
    state.console.streaming = !state.console.streaming;
    const btn = document.getElementById('btnToggleStreaming');
    const ind = document.getElementById('consoleLiveIndicator');
    if (btn) btn.textContent = state.console.streaming ? 'Pause Stream' : 'Resume Stream';
    if (ind) {
      ind.innerHTML = state.console.streaming
        ? '<span class="pulse-dot"></span> LIVE STREAMING'
        : '<span style="color:var(--text-muted);">⏸ PAUSED</span>';
    }
    toast(state.console.streaming ? 'Live stream resumed' : 'Live stream paused', 'info');
  }

  function clearConsoleLogs() {
    state.console.logs = [];
    state.cloudLogs = [];
    renderLiveConsole();
    renderCloudLogs();
    toast('Live console cleared', 'info');
  }

  function copyConsoleLogs() {
    const text = state.console.logs.map(l => `[${l.time}] [${l.tag}] ${l.message}`).join('\n');
    navigator.clipboard.writeText(text).then(() => {
      toast('Copied all console logs to clipboard', 'success');
    }).catch(() => {
      toast('Failed to copy to clipboard', 'error');
    });
  }

  function sendQuickCommand(cmd) {
    const input = document.getElementById('consoleCmdInput');
    if (input) input.value = cmd;
    executeConsoleCommand(cmd);
  }

  function handleConsoleInputSubmit() {
    const input = document.getElementById('consoleCmdInput');
    if (!input) return;
    const val = input.value.trim();
    if (!val) return;
    input.value = '';
    executeConsoleCommand(val);
  }

  async function executeConsoleCommand(cmdStr) {
    if (!cmdStr || !cmdStr.trim()) return;
    const raw = cmdStr.trim();
    state.console.history.push(raw);
    state.console.historyIndex = state.console.history.length;
    logConsole('IN', '> ' + raw);

    const parts = raw.split(/\s+/);
    const cmd = parts[0].toLowerCase();
    const arg1 = parts[1];

    switch(cmd) {
      case 'help':
        logConsole('OUT', '--- AVAILABLE RTOS COMMANDS ---');
        logConsole('OUT', '  status          : Display real-time RTOS telemetry snapshot');
        logConsole('OUT', '  relays          : List all configured multi-relay channels');
        logConsole('OUT', '  trigger [id]    : Trigger relay cycle (default: active channel)');
        logConsole('OUT', '  cancel [id]     : Emergency cutoff / turn relay OFF');
        logConsole('OUT', '  toggle [id]     : Toggle relay power ON/OFF');
        logConsole('OUT', '  extend <mins>   : Extend active countdown timer (Admin)');
        logConsole('OUT', '  reset_lockout   : Bypass lockout cooldown (Admin)');
        logConsole('OUT', '  ack             : Verify pipeline & sound 3-beep chime on D8');
        logConsole('OUT', '  buzzer          : Test hardware buzzer on NodeMCU D8');
        logConsole('OUT', '  heap            : View free RAM on ESP8266');
        logConsole('OUT', '  sync            : Force instant telemetry poll');
        logConsole('OUT', '  mode <local|cloud>: Switch connection mode');
        logConsole('OUT', '  clear           : Clear console buffer');
        break;

      case 'status':
        const r = getSelectedRelay();
        logConsole('OUT', `MODE=${r.mode} | ACTIVE=${r.relayActive} | REMAINING=${r.mode==='RELAY_ON'?r.onRemainingSec:r.lockoutRemainingSec}s | HEAP=${state.system.freeHeap||'--'}B | RSSI=${state.wifiRssi}dBm | CONN=${state.connectionMode.toUpperCase()}`);
        break;

      case 'relays':
        state.relays.forEach(ch => {
          logConsole('OUT', `Relay ${ch.id} [${ch.name}]: GPIO${ch.pin} | ON=${ch.onHours}h | OFF=${ch.lockoutDays}d | Mode=${ch.mode} | State=${ch.relayActive?'ON':'OFF'}`);
        });
        break;

      case 'trigger':
        const trgId = parseInt(arg1 || state.selectedRelayId || 1, 10);
        logConsole('OUT', `Triggering Relay ${trgId}...`);
        await executeControlCommand('trigger', { relayId: trgId });
        break;

      case 'cancel':
        const cnlId = parseInt(arg1 || state.selectedRelayId || 1, 10);
        logConsole('OUT', `Cancelling Relay ${cnlId}...`);
        await executeControlCommand('cancel', { relayId: cnlId });
        break;

      case 'toggle':
        const tglId = parseInt(arg1 || state.selectedRelayId || 1, 10);
        const targetRelay = state.relays.find(x => x.id === tglId) || getSelectedRelay();
        const action = (targetRelay.relayActive || targetRelay.mode === 'RELAY_ON') ? 'cancel' : 'trigger';
        logConsole('OUT', `Toggling Relay ${tglId} (${action})...`);
        await executeControlCommand(action, { relayId: tglId });
        break;

      case 'extend':
        const mins = parseInt(arg1 || 15, 10);
        logConsole('OUT', `Extending timer by +${mins}m...`);
        await extendActiveTimer(mins);
        break;

      case 'reset_lockout':
        const rstId = parseInt(arg1 || state.selectedRelayId || 1, 10);
        logConsole('OUT', `Bypassing lockout for Relay ${rstId}...`);
        await executeControlCommand('reset_lockout', { relayId: rstId });
        break;

      case 'ack':
      case 'check_ack':
        logConsole('OUT', 'Initiating 3-stage pipeline verification & 3-beep chime...');
        await triggerAckHandshake();
        break;

      case 'buzzer':
        logConsole('OUT', 'Sounding buzzer test on D8...');
        await testBuzzerSound();
        break;

      case 'heap':
        logConsole('OUT', `ESP8266 Free Heap Memory: ${state.system.freeHeap || 28416} bytes`);
        break;

      case 'sync':
        logConsole('OUT', 'Syncing telemetry now...');
        await fetchStatus();
        break;

      case 'mode':
        if (arg1 === 'cloud' || arg1 === 'local') {
          setConnectionMode(arg1);
          logConsole('OUT', `Connection mode switched to: ${arg1.toUpperCase()}`);
        } else {
          logConsole('ERR', 'Usage: mode local | mode cloud');
        }
        break;

      case 'clear':
        clearConsoleLogs();
        break;

      default:
        logConsole('ERR', `Unknown command: '${cmd}'. Type 'help' for available commands.`);
    }
  }

  function renderCloudLogs() {
    const terminal = document.getElementById('cloudLogTerminal');
    if (!terminal) return;

    if (state.cloudLogs.length === 0) {
      terminal.innerHTML = '<div style="color:var(--text-muted); padding:10px;">No cloud event logs yet. Sync operations will appear here in real-time...</div>';
      return;
    }

    terminal.innerHTML = state.cloudLogs.map(l => {
      let tagClass = 'tag-poll';
      if (l.tag === 'CMD') tagClass = 'tag-cmd';
      else if (l.tag === 'SYNC' || l.tag === 'TEL') tagClass = 'tag-sync';
      else if (l.tag === 'ERR') tagClass = 'tag-err';
      else if (l.tag === 'HW' || l.tag === 'ACK') tagClass = 'tag-ack';
      return `
        <div class="terminal-line">
          <span class="term-time">[${l.time}]</span>
          <span class="term-tag ${tagClass}">${l.tag}</span>
          <span class="term-msg">${escapeHtml(l.message)}</span>
        </div>
      `;
    }).join('');

    terminal.scrollTop = terminal.scrollHeight;
  }

  function clearCloudLogs() {
    clearConsoleLogs();
  }

  // Parse JSON strictly with automatic 1-time retry if a Wi-Fi TCP chunk truncated mid-string
  async function tryFetchEspHost(hostUrl, timeoutMs = 4500) {
    const cleanHost = hostUrl.replace(/\/+$/, '');
    const url = `${cleanHost}/api/status`;
    let lastErr = null;
    for (let attempt = 0; attempt < 2; attempt++) {
      const controller = new AbortController();
      const timeoutId = setTimeout(() => controller.abort(), timeoutMs);
      try {
        const response = await fetch(url, {
          method: 'GET',
          cache: 'no-store',
          signal: controller.signal
        });
        clearTimeout(timeoutId);
        if (!response.ok) throw new Error(`HTTP ${response.status}`);
        if (typeof response.text === 'function') {
          const rawText = (await response.text() || '').trim();
          if (!rawText || !rawText.startsWith('{') || !rawText.endsWith('}')) {
            throw new SyntaxError('Incomplete ESP JSON frame');
          }
          return JSON.parse(rawText);
        }
        return await response.json();
      } catch (e) {
        clearTimeout(timeoutId);
        lastErr = e;
        const msg = String((e && e.message) || e || '');
        const isTruncatedJson = e instanceof SyntaxError || msg.includes('JSON') || msg.includes('Unterminated') || msg.includes('Incomplete');
        if (attempt === 0 && isTruncatedJson) {
          await new Promise(r => setTimeout(r, 120));
          continue;
        }
        throw e;
      }
    }
    throw lastErr || new Error('ESP fetch failed');
  }

  async function fetchLocalEspStatus() {
    if (state.connectionMode !== 'local') return;
    const nowMs = Date.now();
    if (state._isFetchingLocal && (nowMs - (state._fetchingLocalAt || 0)) > 5500) {
      state._isFetchingLocal = false;
    }
    if (state._cmdInFlight && (nowMs - (state._cmdInFlightAt || 0)) > 6500) {
      state._cmdInFlight = false;
    }
    if (state._isFetchingLocal || state._cmdInFlight) {
      state._pendingRefetchAfterSync = true;
      return;
    }
    const reqSeq = state._connSwitchSeq || 0;
    state._isFetchingLocal = true;
    state._fetchingLocalAt = nowMs;
    state._pendingRefetchAfterSync = false;
    const t0 = performance.now();
    try {
      const configuredHost = (state.espHost || 'http://192.168.4.1').replace(/\/+$/, '');
      const savedStaIp = localStorage.getItem('cyberrelay_last_sta_ip');
      // Always try direct SoftAP 192.168.4.1 first when default/AP host, avoiding stale router IP delays
      const candidates = ['http://192.168.4.1'];
      if (!candidates.includes(configuredHost)) {
        candidates.push(configuredHost);
      }
      if (savedStaIp && savedStaIp !== '0.0.0.0') {
        const staUrl = `http://${savedStaIp}`;
        if (!candidates.includes(staUrl)) candidates.push(staUrl);
      }

      let data = null;
      let usedHost = configuredHost;
      let lastErr = null;

      for (const candidate of candidates) {
        if (state.connectionMode !== 'local' || (state._connSwitchSeq || 0) !== reqSeq) return;
        try {
          data = await tryFetchEspHost(candidate, candidates.length > 1 ? 2400 : 3800);
          usedHost = candidate;
          break;
        } catch (err) {
          lastErr = err;
        }
      }

      if (state.connectionMode !== 'local' || (state._connSwitchSeq || 0) !== reqSeq) return;

      const rtt = Math.round(performance.now() - t0);
      state.pingMs = rtt;

      if (!data) {
        handleConnectionFailure(lastErr || new Error('Unreachable'), 'Local AP');
        logCloudEvent('ERR', `Local AP error (${candidates.join(' / ')}): ${lastErr ? lastErr.message : 'Timeout'} (${rtt}ms)`);
        return;
      }

      // Only update espHost temporarily when switching networks; keep AP discoverable next launch
      state.espHost = usedHost;
      if (data.wifiRssi !== undefined && data.wifiRssi !== 0) {
        state.wifiRssi = data.wifiRssi;
      } else {
        state.wifiRssi = -46;
      }

      if (data.ack && data.ack.staIp && data.ack.staIp !== '0.0.0.0') {
        localStorage.setItem('cyberrelay_last_sta_ip', data.ack.staIp);
      }

      state._lastFullStatusAt = Date.now();
      applyTelemetryData(data);
      state.connected = true;
      state.espConnected = true;
      state.espHandshakeAck = true;
      state.espHandshakeMode = 'local';
      state.ackTesting = false;
      state.lastAckMs = Date.now();
      state.consecutiveErrors = 0;
      hideConnNotice();
      updateUI();
      logCloudEvent('POLL', `GET ${usedHost}/api/status HTTP/200 (${rtt}ms) - Mode: ${state.system.mode}, Relay: ${state.system.relayActive ? 'ON' : 'OFF'}`);
    } finally {
      state._isFetchingLocal = false;
      if (state._pendingRefetchAfterSync && state.connectionMode === 'local') {
        state._pendingRefetchAfterSync = false;
        state._forceNextSnap = true;
        setTimeout(() => {
          if (state.connectionMode === 'local') fetchLocalEspStatus();
        }, 80);
      } else {
        state._pendingRefetchAfterSync = false;
      }
    }
  }

  // ---------------------------------------------------------------------------
  // 2A. ALTERNATE ZERO-CONFIG WORLDWIDE MQTT CLOUD (OVER WEBSOCKETS)
  // ---------------------------------------------------------------------------
  const MQTT_WS_ENDPOINTS = [
    'wss://broker.hivemq.com:8884/mqtt',
    'wss://broker.emqx.io:8084/mqtt'
  ];

  const mqttState = {
    ws: null,
    connected: false,
    connecting: false,
    _awaitingLiveAck: false,
    _connectWatchdog: null,
    _liveAckWatchdog: null,
    brokerIdx: 0,
    rxBuffer: new Uint8Array(0),
    pingTimer: null,
    lastConnectAttempt: 0,
    pendingCmdQueue: [],
    lastAlertEpoch: 0
  };

  function mqttStrBytes(str) {
    const enc = new TextEncoder().encode(str);
    const out = new Uint8Array(2 + enc.length);
    out[0] = (enc.length >> 8) & 0xFF;
    out[1] = enc.length & 0xFF;
    out.set(enc, 2);
    return out;
  }

  function mqttRemLenBytes(len) {
    const arr = [];
    let x = len;
    do {
      let d = x % 128;
      x = Math.floor(x / 128);
      if (x > 0) d |= 0x80;
      arr.push(d);
    } while (x > 0);
    return new Uint8Array(arr);
  }

  function mqttBuildConnectPkt(clientId) {
    const proto = mqttStrBytes('MQTT');
    const flagsAndKeepalive = new Uint8Array([0x04, 0x02, 0x00, 45]); // 3.1.1, Clean, 45s
    const cid = mqttStrBytes(clientId);
    const remLen = proto.length + flagsAndKeepalive.length + cid.length;
    const rl = mqttRemLenBytes(remLen);
    const pkt = new Uint8Array(1 + rl.length + remLen);
    let o = 0;
    pkt[o++] = 0x10;
    pkt.set(rl, o); o += rl.length;
    pkt.set(proto, o); o += proto.length;
    pkt.set(flagsAndKeepalive, o); o += flagsAndKeepalive.length;
    pkt.set(cid, o);
    return pkt;
  }

  function mqttBuildSubscribePkt(pktId, topics) {
    const parts = [new Uint8Array([(pktId >> 8) & 0xFF, pktId & 0xFF])];
    let remLen = 2;
    topics.forEach(t => {
      const tb = mqttStrBytes(t);
      parts.push(tb);
      parts.push(new Uint8Array([0x00]));
      remLen += tb.length + 1;
    });
    const rl = mqttRemLenBytes(remLen);
    const pkt = new Uint8Array(1 + rl.length + remLen);
    let o = 0;
    pkt[o++] = 0x82;
    pkt.set(rl, o); o += rl.length;
    parts.forEach(p => { pkt.set(p, o); o += p.length; });
    return pkt;
  }

  function mqttBuildPublishPkt(topic, payloadStr, retain = false) {
    const tb = mqttStrBytes(topic);
    const pb = new TextEncoder().encode(payloadStr);
    const remLen = tb.length + pb.length;
    const rl = mqttRemLenBytes(remLen);
    const pkt = new Uint8Array(1 + rl.length + remLen);
    let o = 0;
    pkt[o++] = 0x30 | (retain ? 0x01 : 0x00);
    pkt.set(rl, o); o += rl.length;
    pkt.set(tb, o); o += tb.length;
    pkt.set(pb, o);
    return pkt;
  }

  function disconnectMqttCloud() {
    if (mqttState.pingTimer) {
      clearInterval(mqttState.pingTimer);
      mqttState.pingTimer = null;
    }
    if (mqttState._connectWatchdog) {
      clearTimeout(mqttState._connectWatchdog);
      mqttState._connectWatchdog = null;
    }
    if (mqttState._liveAckWatchdog) {
      clearTimeout(mqttState._liveAckWatchdog);
      mqttState._liveAckWatchdog = null;
    }
    const oldWs = mqttState.ws;
    mqttState.ws = null;
    mqttState.connected = false;
    mqttState.connecting = false;
    mqttState._awaitingLiveAck = false;
    mqttState.rxBuffer = new Uint8Array(0);
    mqttState.pendingCmdQueue = [];
    if (oldWs) {
      try {
        oldWs.onopen = null;
        oldWs.onmessage = null;
        oldWs.onerror = null;
        oldWs.onclose = null;
        if (oldWs.readyState === WebSocket.OPEN || oldWs.readyState === WebSocket.CONNECTING) {
          oldWs.close();
        }
      } catch (ignored) { }
    }
  }

  function safeMqttSend(ws, pkt) {
    try {
      if (ws && ws === mqttState.ws && ws.readyState === WebSocket.OPEN) {
        ws.send(pkt);
        return true;
      }
    } catch (e) { }
    return false;
  }

  function connectMqttCloud() {
    if (state.connectionMode !== 'cloud') return;
    if (state.cloudProvider === 'firebase') return;
    const now = Date.now();
    if (mqttState.connecting || (now - mqttState.lastConnectAttempt < 1200)) return;
    if (mqttState.ws && (mqttState.ws.readyState === WebSocket.OPEN || mqttState.ws.readyState === WebSocket.CONNECTING)) return;

    mqttState.lastConnectAttempt = now;
    mqttState.connecting = true;
    mqttState.rxBuffer = new Uint8Array(0);

    const reqSeq = state._connSwitchSeq || 0;
    const url = MQTT_WS_ENDPOINTS[mqttState.brokerIdx % MQTT_WS_ENDPOINTS.length];
    const clientId = 'cyberrelay_app_' + Math.random().toString(36).substring(2, 10);
    logConsole('FIREBASE', `Connecting Worldwide MQTT Cloud: ${url}...`);

    try {
      const ws = new WebSocket(url, 'mqtt');
      ws.binaryType = 'arraybuffer';
      mqttState.ws = ws;

      if (mqttState._connectWatchdog) clearTimeout(mqttState._connectWatchdog);
      mqttState._connectWatchdog = setTimeout(() => {
        if (ws === mqttState.ws && ws.readyState === WebSocket.CONNECTING && state.connectionMode === 'cloud') {
          logConsole('ERR', `MQTT connect timeout (${url}) -> Rotating broker...`);
          mqttState.brokerIdx++;
          disconnectMqttCloud();
          connectMqttCloud();
        }
      }, 5000);

      ws.onopen = () => {
        if (mqttState._connectWatchdog) {
          clearTimeout(mqttState._connectWatchdog);
          mqttState._connectWatchdog = null;
        }
        if (ws !== mqttState.ws || state.connectionMode !== 'cloud' || (state._connSwitchSeq || 0) !== reqSeq) {
          try { ws.close(); } catch (ignored) {}
          return;
        }
        mqttState.connecting = false;
        safeMqttSend(ws, mqttBuildConnectPkt(clientId));
      };

      ws.onmessage = (evt) => {
        if (ws !== mqttState.ws || state.connectionMode !== 'cloud') return;
        if (!(evt.data instanceof ArrayBuffer)) return;
        const incoming = new Uint8Array(evt.data);
        const merged = new Uint8Array(mqttState.rxBuffer.length + incoming.length);
        merged.set(mqttState.rxBuffer);
        merged.set(incoming, mqttState.rxBuffer.length);
        mqttState.rxBuffer = merged;
        parseMqttBuffer(ws);
      };

      ws.onerror = () => {
        if (ws !== mqttState.ws) return;
        mqttState.connecting = false;
        mqttState.connected = false;
        mqttState._awaitingLiveAck = false;
        mqttState.brokerIdx++;
        if (state.connectionMode === 'cloud') {
          state.connected = false;
          state.espHandshakeAck = false;
          state.espHandshakeMode = '';
          handleConnectionFailure(new Error('MQTT socket error'), 'Worldwide Cloud');
        }
      };

      ws.onclose = () => {
        if (ws !== mqttState.ws) return;
        mqttState.ws = null;
        mqttState.connecting = false;
        mqttState.connected = false;
        mqttState._awaitingLiveAck = false;
        if (mqttState.pingTimer) {
          clearInterval(mqttState.pingTimer);
          mqttState.pingTimer = null;
        }
        if (state.connectionMode === 'cloud') {
          state.connected = false;
          state.cloudConnected = false;
          state.espHandshakeAck = false;
          state.espHandshakeMode = '';
          state.cloudConnectionLost = true;
          updateUI();
        }
      };
    } catch (e) {
      mqttState.connecting = false;
      mqttState.brokerIdx++;
      logConsole('ERR', `MQTT WS init error: ${e.message}`);
    }
  }

  function parseMqttBuffer(targetWs) {
    const ws = targetWs || mqttState.ws;
    if (!ws || ws !== mqttState.ws || state.connectionMode !== 'cloud') return;
    let buf = mqttState.rxBuffer;
    while (buf.length >= 2) {
      let mult = 1, remLen = 0, idx = 1, hasMore = true;
      while (hasMore) {
        if (idx >= buf.length) { mqttState.rxBuffer = buf; return; }
        const b = buf[idx++];
        remLen += (b & 0x7F) * mult;
        mult *= 128;
        hasMore = (b & 0x80) !== 0;
        if (idx > 5) { mqttState.rxBuffer = new Uint8Array(0); return; }
      }
      const totalLen = idx + remLen;
      if (buf.length < totalLen) { mqttState.rxBuffer = buf; return; }

      const pktType = buf[0] & 0xF0;
      const pktFlags = buf[0] & 0x0F;
      const isRetained = (pktFlags & 0x01) !== 0;
      const body = buf.slice(idx, totalLen);
      buf = buf.slice(totalLen);

      if (pktType === 0x20 && body.length >= 2 && body[1] === 0) {
        // Broker CONNACK OK — stay UNACKED until live ESP8266 responds to PING_ACK!
        if (ws !== mqttState.ws || state.connectionMode !== 'cloud') return;
        mqttState.connected = true;
        mqttState._awaitingLiveAck = true;
        state.connected = false;
        state.cloudConnected = false;
        state.espHandshakeAck = false;
        state.espHandshakeMode = '';
        state.consecutiveErrors = 0;
        hideConnNotice();
        const prefix = state.mqttTopicPrefix || 'cyberrelay/yash_gajjar_8266';
        safeMqttSend(ws, mqttBuildSubscribePkt(1, [`${prefix}/telemetry`, `${prefix}/alerts`, `${prefix}/lwt`]));
        // Allow broker 250ms to register SUBSCRIBE before sending PING_ACK (prevents missing instant reply), plus 1 retry at 1500ms
        setTimeout(() => {
          if (ws === mqttState.ws && ws.readyState === WebSocket.OPEN && state.connectionMode === 'cloud') {
            safeMqttSend(ws, mqttBuildPublishPkt(`${prefix}/cmd`, JSON.stringify({
              action: 'PING_ACK',
              cmdId: `ack_${Date.now()}`,
              requestedBy: state.currentUser ? state.currentUser.username : 'APP_USER',
              timestamp: Math.floor(Date.now() / 1000)
            }), false));
          }
        }, 250);
        setTimeout(() => {
          if (ws === mqttState.ws && ws.readyState === WebSocket.OPEN && state.connectionMode === 'cloud' && mqttState._awaitingLiveAck) {
            safeMqttSend(ws, mqttBuildPublishPkt(`${prefix}/cmd`, JSON.stringify({
              action: 'PING_ACK',
              cmdId: `ack2_${Date.now()}`,
              requestedBy: state.currentUser ? state.currentUser.username : 'APP_USER',
              timestamp: Math.floor(Date.now() / 1000)
            }), false));
          }
        }, 1500);
        if (mqttState._liveAckWatchdog) clearTimeout(mqttState._liveAckWatchdog);
        mqttState._liveAckWatchdog = setTimeout(() => {
          if (ws === mqttState.ws && state.connectionMode === 'cloud' && mqttState._awaitingLiveAck) {
            logConsole('FIREBASE', 'No live ESP reply on current broker within 8s -> Trying alternate MQTT broker...');
            mqttState.brokerIdx++;
            disconnectMqttCloud();
            connectMqttCloud();
          }
        }, 8000);
        if (mqttState.pingTimer) clearInterval(mqttState.pingTimer);
        mqttState.pingTimer = setInterval(() => {
          safeMqttSend(mqttState.ws, new Uint8Array([0xC0, 0x00]));
        }, 18000);
        logConsole('FIREBASE', `MQTT Broker connected (${MQTT_WS_ENDPOINTS[mqttState.brokerIdx % MQTT_WS_ENDPOINTS.length]}). Waiting for live ESP ACK...`);
        // Only auto-sync time once at startup if ESP isn't already synced by Wi-Fi NTP (prevents 02<->10 clock glitch)
        if (!state.system.ntpVerified && !state._appLaunchTimeSynced && !state.system.timeSynced) {
          state._appLaunchTimeSynced = true;
          syncPhoneTimeToEsp(false);
        }
        const nowMs = Date.now();
        const queueCopy = mqttState.pendingCmdQueue.splice(0, mqttState.pendingCmdQueue.length);
        queueCopy.forEach(item => {
          if (item && (nowMs - (item.queuedAt || 0)) <= 6000) {
            mqttPublishCommand(item.actionName, item.extraParams);
          }
        });
        updateUI();
      } else if (pktType === 0x30 && body.length >= 2) {
        const tLen = (body[0] << 8) | body[1];
        let pOffset = 2 + tLen;
        const topic = new TextDecoder().decode(body.slice(2, pOffset));
        const qos = (pktType >> 1) & 0x03;
        if (qos > 0) pOffset += 2;
        const msgStr = new TextDecoder().decode(body.slice(pOffset));
        handleMqttMessage(topic, msgStr, isRetained);
      }
    }
    mqttState.rxBuffer = buf;
  }

  function handleMqttMessage(topic, msgStr, isRetained = false) {
    try {
      const data = JSON.parse(msgStr);
      if (topic.endsWith('/alerts')) {
        handleSuspiciousTouchAlert(data);
        return;
      }
      if (topic.endsWith('/lwt')) {
        if (data.connectionLost === true || data.online === false) {
          state.cloudConnectionLost = true;
          state.connected = false;
          state.cloudConnected = false;
          state.espHandshakeAck = false;
          state.espHandshakeMode = '';
          state.ackTesting = false;
          if (state._ackTestTimer) {
            clearTimeout(state._ackTestTimer);
            state._ackTestTimer = null;
          }
          logConsole('ERR', `⚠️ MQTT LWT Disconnect ACK: ${data.device || 'ESP8266'} lost connection (${data.reason || 'OFFLINE'})`);
          toast(`⚠️ ${data.device || 'ESP8266'} Cloud Connection Lost (MQTT LWT)!`, 'error');
          pushNotification('⚠️', 'ESP8266 Cloud Connection Lost', `${data.device || 'AetherVolt-Core-8266'} disconnected from MQTT broker.`);
          updateUI();
        } else if (data.online === true) {
          state.cloudConnectionLost = false;
        }
        return;
      }
      if (topic.endsWith('/telemetry')) {
        state.pingMs = 35;
        if (data.wifiRssi !== undefined && data.wifiRssi !== 0) state.wifiRssi = data.wifiRssi;
        applyTelemetryData(data);
        if (!isRetained) {
          state.cloudConnectionLost = false;
          mqttState._awaitingLiveAck = false;
          if (mqttState._liveAckWatchdog) {
            clearTimeout(mqttState._liveAckWatchdog);
            mqttState._liveAckWatchdog = null;
          }
          state.connected = true;
          state.cloudConnected = true;
          state.espHandshakeAck = true;
          state.espHandshakeMode = 'cloud';
          state.ackTesting = false;
          if (state._ackTestTimer) {
            clearTimeout(state._ackTestTimer);
            state._ackTestTimer = null;
          }
          state.lastAckMs = Date.now();
          state.consecutiveErrors = 0;
          hideConnNotice();
        }
        updateUI();
      }
    } catch (e) {
      logConsole('ERR', `MQTT parse error on ${topic}: ${e.message}`);
    }
  }

  function mqttPublishCommand(actionName, extraParams) {
    if (!mqttState.ws || mqttState.ws.readyState !== WebSocket.OPEN || !mqttState.connected) {
      // Queue fresh user commands for up to 8s while Cloud socket connects; keep at most 1 sync + 1 action
      const nowQ = Date.now();
      mqttState.pendingCmdQueue = (mqttState.pendingCmdQueue || []).filter(item =>
        item && (nowQ - (item.queuedAt || 0)) <= 8000 && item.actionName !== actionName
      );
      mqttState.pendingCmdQueue.push({ actionName, extraParams, queuedAt: nowQ });
      connectMqttCloud();
      return false;
    }
    const prefix = state.mqttTopicPrefix || 'cyberrelay/yash_gajjar_8266';
    const commandPayload = {
      action: actionName,
      cmdId: `${Date.now()}_${Math.random().toString(36).slice(2, 6)}`,
      requestedBy: state.currentUser ? state.currentUser.username : 'APP_USER',
      userRole: state.currentUser ? state.currentUser.role : '',
      oneTimeToken: state.oneTimeToken || '',
      timestamp: Math.floor(Date.now() / 1000),
      ...(extraParams || {})
    };
    const sent = safeMqttSend(mqttState.ws, mqttBuildPublishPkt(`${prefix}/cmd`, JSON.stringify(commandPayload), false));
    if (sent) {
      logCloudEvent('CMD', `MQTT PUB ${prefix}/cmd -> ${actionName}`);
    }
    return sent;
  }

  function handleSuspiciousTouchAlert(alertData) {
    const epoch = alertData.epoch || Date.now();
    if (epoch === mqttState.lastAlertEpoch) return;
    mqttState.lastAlertEpoch = epoch;
    const msg = alertData.message || 'LOCKDOWN D2 TOUCH: Disabled button pressed! 10s Alarm activated!';
    state.system.sirenActive = true;
    state.system.tamperAlert = true;
    state.system.sirenRemainingSec = alertData.sirenRemainingSec || 10;
    pushNotification('🚨', 'LOCKDOWN TOUCH ALARM (10s Siren)', msg);
    toast('🚨 ' + msg, 'error');
    vibrate([250, 100, 250, 100, 250]);
    playBrowserAlertTone();
    updateUI();
  }

  function playBrowserAlertTone() {
    try {
      const AudioCtx = window.AudioContext || window.webkitAudioContext;
      if (!AudioCtx) return;
      const ctx = new AudioCtx();
      for (let i = 0; i < 4; i++) {
        const osc = ctx.createOscillator();
        const gain = ctx.createGain();
        osc.type = 'sawtooth';
        osc.frequency.setValueAtTime(i % 2 === 0 ? 1800 : 1100, ctx.currentTime + i * 0.18);
        gain.gain.setValueAtTime(0.08, ctx.currentTime + i * 0.18);
        gain.gain.exponentialRampToValueAtTime(0.001, ctx.currentTime + i * 0.18 + 0.16);
        osc.connect(gain);
        gain.connect(ctx.destination);
        osc.start(ctx.currentTime + i * 0.18);
        osc.stop(ctx.currentTime + i * 0.18 + 0.17);
      }
    } catch (ignored) { }
  }

  // 2B. Fetch from Firebase Realtime Cloud Database (Backup/Optional)
  async function fetchFirebaseTelemetry() {
    if (state.connectionMode !== 'cloud') return;
    const reqSeq = state._connSwitchSeq || 0;
    let host = state.firebaseHost.trim().replace(/^https?:\/\//, '').replace(/\/+$/, '');
    let url = `https://${host}/esp8266_relay/telemetry.json`;
    if (state.firebaseAuth && state.firebaseAuth.trim().length > 0) {
      url += `?auth=${encodeURIComponent(state.firebaseAuth.trim())}`;
    }

    const t0 = performance.now();
    try {
      const controller = new AbortController();
      const timeoutId = setTimeout(() => controller.abort(), 3500);

      const response = await fetch(url, {
        signal: controller.signal,
        headers: { 'Accept': 'application/json' }
      });
      clearTimeout(timeoutId);

      if (state.connectionMode !== 'cloud' || (state._connSwitchSeq || 0) !== reqSeq) return;

      const rtt = Math.round(performance.now() - t0);
      state.pingMs = rtt;

      if (!response.ok) throw new Error(`Firebase HTTP ${response.status}`);

      const data = await response.json();
      if (!data) throw new Error('Empty Firebase telemetry document');
      if (state.connectionMode !== 'cloud' || (state._connSwitchSeq || 0) !== reqSeq) return;

      if (data.wifiRssi !== undefined && data.wifiRssi !== 0) {
        state.wifiRssi = data.wifiRssi;
      }

      applyTelemetryData(data);
      const fbUptime = parseInt(data.uptimeSeconds || 0, 10);
      const fbEpoch = parseInt(data.currentEpoch || 0, 10);
      const isFreshFb = (state._lastFirebaseUptime !== undefined && fbUptime !== state._lastFirebaseUptime) ||
        (fbEpoch > 1700000000 && Math.abs(Math.floor(Date.now() / 1000) - fbEpoch) < 120);
      state._lastFirebaseUptime = fbUptime;
      if (isFreshFb) {
        state.connected = true;
        state.cloudConnected = true;
        state.espHandshakeAck = true;
        state.espHandshakeMode = 'cloud';
        state.lastAckMs = Date.now();
        state.consecutiveErrors = 0;
        hideConnNotice();
      }
      updateUI();
      logCloudEvent('SYNC', `GET /telemetry.json HTTP/200 (${rtt}ms) - Mode: ${state.system.mode}, Relay: ${state.system.relayActive ? 'ON' : 'OFF'}`);
    } catch (err) {
      if (state.connectionMode !== 'cloud' || (state._connSwitchSeq || 0) !== reqSeq) return;
      const rtt = Math.round(performance.now() - t0);
      state.pingMs = rtt;
      handleConnectionFailure(err, 'Firebase Cloud');
      logCloudEvent('ERR', `Firebase Cloud sync error: ${err.message} (${rtt}ms)`);
    }
  }

  function handleConnectionFailure(err, context) {
    state.consecutiveErrors++;
    // Req 2: Do NOT drop AP on 1-2 transient RF hiccups; tolerate 3+ errors before switching offline
    if (state.consecutiveErrors >= 3) {
      if (state.connected || state.espHandshakeAck) {
        state.connected = false;
        state.espHandshakeAck = false;
        state.espHandshakeMode = '';
        toast(`${context} connection lost — retrying every 2.5s`, 'error');
      }
      showConnNotice();
    } else if (state.consecutiveErrors === 1) {
      logCloudEvent('PING', `Transient ping delay on ${context}; switching to 2.5s recovery...`);
    }

    updateUI();
  }

  function showConnNotice() {
    const banner = document.getElementById('connNoticeBanner');
    const text = document.getElementById('connNoticeText');
    if (banner && text) {
      if (state.connectionMode === 'local') {
        text.textContent = `Connecting to ESP8266 (${state.espHost})... Not connected to Wi-Fi 'Xenithra_Tech_Wifi'?`;
      } else {
        text.textContent = `Connecting to Worldwide Cloud (MQTT ${state.system.mqttBroker || 'broker.hivemq.com'})... Check internet connection.`;
      }
      banner.classList.remove('hidden');
    }
  }

  function hideConnNotice() {
    const banner = document.getElementById('connNoticeBanner');
    if (banner) banner.classList.add('hidden');
  }

  function dismissConnNotice() {
    hideConnNotice();
  }

  // Push Phone's real Date & Time to ESP8266 (Cloud & Local AP, Req 1 & 7)
  let lastAutoTimeSyncMs = 0;
  async function syncPhoneTimeToEsp(manual = false) {
    const nowMs = Date.now();
    if (!manual && (nowMs - lastAutoTimeSyncMs < 10000)) return;

    const epoch = Math.floor(nowMs / 1000);
    const tzOffsetSec = -new Date().getTimezoneOffset() * 60;
    const source = state.currentUser ? state.currentUser.username : 'PHONE_APP';

    if (state.connectionMode === 'cloud') {
      const ok = mqttPublishCommand('SYNC_TIME', { epoch, tzOffsetSec, requestedBy: manual ? `${source}_MANUAL` : source });
      if (ok) {
        lastAutoTimeSyncMs = nowMs;
        // Let ESP telemetry update currentEpoch monotonically so display never jumps 02 <-> 10
        if (!state.system.timeSynced) {
          state.system.currentEpoch = epoch;
          state.system.timeSynced = true;
          state.system.dayOfWeek = formatEpochDateTime(epoch, '').split(',')[0] || state.system.dayOfWeek;
          updateOperationalState();
        }
      }
      if (manual) toast('Phone Date & Time synced to ESP via Cloud!', 'success');
    } else {
      try {
        const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/sync_time`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ epoch, tzOffsetSec, source })
        });
        if (res.ok) {
          lastAutoTimeSyncMs = nowMs;
          const data = await res.json();
          state.system.timeSynced = data.timeSynced !== false;
          state.system.currentEpoch = parseInt(data.currentEpoch || epoch, 10);
          state.system.currentDateStr = data.currentDateStr || state.system.currentDateStr;
          state.system.dayOfWeek = data.dayOfWeek || state.system.dayOfWeek;
          if (data.mode) state.system.mode = data.mode;
          if (data.onRemainingSec !== undefined && state.system.mode === 'RELAY_ON') {
            state.system.onRemainingSec = parseInt(data.onRemainingSec, 10);
          }
          if (data.lockoutRemainingSec !== undefined && state.system.mode === 'LOCKOUT') {
            state.system.lockoutRemainingSec = parseInt(data.lockoutRemainingSec, 10);
          }
          state._forceNextSnap = true;
          state._pendingRefetchAfterSync = true;
          updateUI();
          if (manual) toast(`ESP Clock synced: ${data.dayOfWeek} ${data.currentDateStr}`, 'success');
          logConsole('TIMER', `Synced Phone Clock -> ${data.dayOfWeek} (${data.mode})`);
          fetchStatus();
        }
      } catch (e) {
        if (manual) toast('Failed to sync ESP clock: ' + e.message, 'error');
      }
    }
  }

  // Apply parsed telemetry from ESP, MQTT Cloud, or Firebase
  function applyTelemetryData(data) {
    const prevMode = state.system.mode;
    const prevTimeSynced = state.system.timeSynced;
    const nextMode = data.mode || 'IDLE';
    const nextTimeSynced = data.timeSynced === true;
    const forceSnap = state._forceNextSnap || (prevTimeSynced !== nextTimeSynced) || ((Date.now() - (state._lastTickAt || 0)) > 1600);
    state._forceNextSnap = false;
    state.lastServerSyncMs = Date.now();
    state.system.mode = nextMode;
    state.system.relayActive = data.relayActive === true;
    state.system.touchActive = data.touchActive !== false;
    state.system.lockoutActive = data.lockoutActive === true;
    state.espConnected = (state.connectionMode === 'local');
    state.cloudConnected = (state.connectionMode === 'cloud');

    // Sync countdowns accurately while preserving 1s client ticker smoothness between packets (Req 1 & 7)
    const nextOn = (nextMode === 'RELAY_ON') ? parseInt(data.onRemainingSec || 0, 10) : 0;
    const nextLock = (nextMode === 'LOCKOUT') ? parseInt(data.lockoutRemainingSec || 0, 10) : 0;
    if (nextMode !== 'RELAY_ON' || forceSnap || prevMode !== nextMode || nextOn === 0 || state.system.onRemainingSec === 0 || Math.abs(nextOn - state.system.onRemainingSec) >= 2) {
      state.system.onRemainingSec = nextOn;
    }
    if (nextMode !== 'LOCKOUT' || forceSnap || prevMode !== nextMode || nextLock === 0 || state.system.lockoutRemainingSec === 0 || Math.abs(nextLock - state.system.lockoutRemainingSec) >= 2) {
      state.system.lockoutRemainingSec = nextLock;
    }

    state.system.totalOnSec = parseInt(data.totalOnSec || (data.config?.onHours || 7) * 3600, 10);
    state.system.totalLockoutSec = parseInt(data.totalLockoutSec || (data.config?.lockoutDays || 7) * 86400, 10);
    state.system.uptimeSeconds = parseInt(data.uptimeSeconds || 0, 10);
    state.system.freeHeap = data.freeHeap || state.system.freeHeap;

    // Extra Time Bank (Req 2, 3, 4): bank persisted across pause/stop & strictly cleared on expiry (no ghost re-add!)
    if (data.extraTimeRemainingSec !== undefined || data.extraTimeTotalSec !== undefined) {
      const nextExtraRem = parseInt(data.extraTimeRemainingSec || 0, 10);
      const nextExtraTot = parseInt(data.extraTimeTotalSec || 0, 10);
      const expiredRecently = state._extraExpiredAtMs && ((Date.now() - state._extraExpiredAtMs) < 12000);
      const isStalePacket = (data.currentEpoch && state.system.currentEpoch && parseInt(data.currentEpoch, 10) < (state.system.currentEpoch - 4));

      if (nextExtraRem === 0) {
        if (prevMode === 'RELAY_ON' && nextMode !== 'RELAY_ON') {
          state._extraExpiredAtMs = Date.now();
        }
        state.extraBank.remainingSec = 0;
        state.extraBank.totalSec = 0;
        state.extraBank.offlineCached = false;
        try { localStorage.removeItem('cyberrelay_extra_bank'); } catch (e) {}
      } else if ((nextExtraRem > 30 || !(expiredRecently && nextMode !== 'RELAY_ON')) && !isStalePacket) {
        if (nextExtraRem > 30) state._extraExpiredAtMs = 0;
        if (forceSnap || state.system.mode !== 'RELAY_ON' || state.extraBank.remainingSec === 0 || Math.abs(nextExtraRem - state.extraBank.remainingSec) >= 2) {
          state.extraBank.remainingSec = nextExtraRem;
        }
        state.extraBank.totalSec = nextExtraTot;
        if (data.extraGrantedBy) state.extraBank.grantedBy = data.extraGrantedBy;
        if (data.extraReason) state.extraBank.reason = data.extraReason;
        state.extraBank.offlineCached = false;
        try {
          localStorage.setItem('cyberrelay_extra_bank', JSON.stringify(state.extraBank));
        } catch (e) {}
      }
    }

    // Ola EV 4.0 kWh Battery & Weekly Hours Backend Calculation (Req 9)
    if (data.evEnergy) {
      state.evEnergy = {
        batteryKwh: parseFloat(data.evEnergy.batteryKwh || 4.0),
        baseChargeHours: parseFloat(data.evEnergy.baseChargeHours || 7.0),
        chargerKw: parseFloat(data.evEnergy.chargerKw || 0.571),
        extraHoursWeek: parseFloat(data.evEnergy.extraHoursWeek || 0),
        totalWeekHours: parseFloat(data.evEnergy.totalWeekHours || 7.0),
        baseKwh: parseFloat(data.evEnergy.baseKwh || 4.0),
        extraKwhWeek: parseFloat(data.evEnergy.extraKwhWeek || 0),
        totalWeekKwh: parseFloat(data.evEnergy.totalWeekKwh || 4.0),
        liveSessionKwh: parseFloat(data.evEnergy.liveSessionKwh || 0)
      };
    }

    // Real-time Voltage (V), Current (Amps), Watts (W = V * A) (Req 6)
    if (data.powerMetrics) {
      state.powerMetrics = {
        voltageV: parseFloat(data.powerMetrics.voltageV || 230.0),
        currentA: parseFloat(data.powerMetrics.currentA || 0.0),
        wattsW: parseFloat(data.powerMetrics.wattsW || 0.0),
        powerFactor: parseFloat(data.powerMetrics.powerFactor || (state.system.relayActive ? 0.99 : 0.0)),
        sessionWh: parseFloat(data.powerMetrics.sessionWh || 0.0),
        sessionKwh: parseFloat(data.powerMetrics.sessionKwh || 0.0),
        sensorMode: data.powerMetrics.sensorMode || 'CALIBRATED_EV_LOAD'
      };
    } else {
      const v = 230.0;
      const chargerW = (state.evEnergy.chargerKw || 0.571) * 1000.0;
      const a = state.system.relayActive ? (chargerW / v) : 0.0;
      state.powerMetrics = {
        voltageV: v,
        currentA: a,
        wattsW: v * a,
        powerFactor: state.system.relayActive ? 0.99 : 0.0,
        sessionWh: (state.evEnergy.liveSessionKwh || 0) * 1000.0,
        sessionKwh: state.evEnergy.liveSessionKwh || 0,
        sensorMode: 'CALIBRATED_EV_LOAD'
      };
    }

    // ESP8266 Module Stored Total Wh & Core Voltage (no live current printed on card)
    if (data.espPower) {
      const prevWh = state.espPower ? parseFloat(state.espPower.espTotalWh || 0) : 0;
      state.espPower = {
        vinVolts: parseFloat(data.espPower.vinVolts || 5.0),
        coreVolts: parseFloat(data.espPower.coreVolts || 3.3),
        espMilliAmps: parseFloat(data.espPower.espMilliAmps || 150),
        espAmps: parseFloat(data.espPower.espAmps || 0.150),
        espWatts: parseFloat(data.espPower.espWatts || 0.50),
        vinWatts: parseFloat(data.espPower.vinWatts || 0.75),
        espTotalWh: data.espPower.espTotalWh !== undefined ? parseFloat(data.espPower.espTotalWh) : prevWh
      };
    } else {
      const ma = 80 + (state.system.mqttConnected ? 70 : 0) + (state.system.relayActive ? 45 : 0);
      const prevWh = state.espPower ? parseFloat(state.espPower.espTotalWh || 0) : 0;
      state.espPower = {
        vinVolts: 5.0,
        coreVolts: 3.3,
        espMilliAmps: ma,
        espAmps: ma / 1000.0,
        espWatts: 3.3 * (ma / 1000.0),
        vinWatts: 5.0 * (ma / 1000.0),
        espTotalWh: prevWh
      };
    }

    state.system.lockdownEnabled = data.lockdownEnabled === true;
    if (data.otaPort500Enabled !== undefined) {
      state.system.otaPort500Enabled = (data.otaPort500Enabled === true);
    }
    if (typeof updateOtaPort500Ui === 'function') updateOtaPort500Ui();
    const lockNote = document.getElementById('lockoutStatusNote');
    if (lockNote) {
      lockNote.textContent = state.system.lockdownEnabled
        ? '(Lockdown Cooldown ACTIVE)'
        : '(LTS: Multi-day Lockdown cooldown commented out — relay returns to READY after ON timer ends.)';
    }
    if (data.autoSched) {
      state.autoSched = {
        enabled: data.autoSched.enabled === true,
        day: data.autoSched.day !== undefined ? parseInt(data.autoSched.day, 10) : 255,
        hour: data.autoSched.hour !== undefined ? parseInt(data.autoSched.hour, 10) : 23,
        minute: data.autoSched.minute !== undefined ? parseInt(data.autoSched.minute, 10) : 0,
        stopHour: data.autoSched.stopHour !== undefined ? parseInt(data.autoSched.stopHour, 10) : 6,
        stopMin: data.autoSched.stopMin !== undefined ? parseInt(data.autoSched.stopMin, 10) : 0
      };
      const cbAuto = document.getElementById('checkAutoSchedEn');
      const selDay = document.getElementById('selectAutoSchedDay');
      const inpTime = document.getElementById('inputAutoSchedTime');
      const qStart = document.getElementById('quickSchedStart');
      const qStop = document.getElementById('quickSchedStop');
      const qBadge = document.getElementById('quickSchedBadge');
      const hhS = String(state.autoSched.hour).padStart(2, '0');
      const mmS = String(state.autoSched.minute).padStart(2, '0');
      const hhE = String(state.autoSched.stopHour).padStart(2, '0');
      const mmE = String(state.autoSched.stopMin).padStart(2, '0');
      if (cbAuto && document.activeElement !== cbAuto) cbAuto.checked = state.autoSched.enabled;
      if (selDay && document.activeElement !== selDay) selDay.value = String(state.autoSched.day);
      if (inpTime && document.activeElement !== inpTime) inpTime.value = `${hhS}:${mmS}`;
      if (qStart && document.activeElement !== qStart) qStart.value = `${hhS}:${mmS}`;
      if (qStop && document.activeElement !== qStop) qStop.value = `${hhE}:${mmE}`;
      if (qBadge) qBadge.textContent = state.autoSched.enabled ? `ARMED (${hhS}:${mmS} → ${hhE}:${mmE})` : 'OFF';
    }

    // Date & Time Sync & Sunday-to-Sunday Schedule fields
    state.system.timeSynced = data.timeSynced === true;
    state.system.waitingForTimeSync = data.waitingForTimeSync !== false && !state.system.timeSynced;
    const incomingEpoch = parseInt(data.currentEpoch || 0, 10);
    // Ignore stale older timestamps (>2s behind live clock) unless mode transitioned or first sync
    if (incomingEpoch > 1700000000 && (!state.system.currentEpoch || forceSnap || incomingEpoch >= (state.system.currentEpoch - 2) || Math.abs(incomingEpoch - state.system.currentEpoch) > 120)) {
      state.system.currentEpoch = incomingEpoch;
    }
    state.system.currentDateStr = data.currentDateStr || 'Waiting Phone Sync...';
    state.system.dayOfWeek = data.dayOfWeek || 'Waiting Sync';
    state.system.sundayScheduleEnabled = data.sundayScheduleEnabled !== false;
    state.system.sundayPendingExt = data.sundayPendingExt === true;
    state.system.pendingSundaySec = parseInt(data.pendingSundaySec || 0, 10) || 0;
    state.system.targetEndDateStr = data.targetEndDateStr || 'Pending Sync';
    state.system.isExtraTimeSession = data.isExtraTimeSession === true;
    state.system.scheduleNote = data.scheduleNote || 'Synced';
    state.system.mqttConnected = data.mqttConnected === true;
    if (data.mqttBroker) state.system.mqttBroker = data.mqttBroker;
    if (data.ntfyTopic) state.ntfyTopic = data.ntfyTopic;

    // 30s Suspicious Activity Siren state
    const prevSiren = state.system.sirenActive;
    state.system.sirenActive = data.sirenActive === true;
    state.system.sirenRemainingSec = parseInt(data.sirenRemainingSec || 0, 10);
    state.system.tamperAlert = data.tamperAlert === true || (data.alert && data.alert.active === true);
    if (state.system.sirenActive && !prevSiren) {
      handleSuspiciousTouchAlert({
        message: data.alertMessage || (data.alert && data.alert.message) || 'Suspicious Touch Detected! 30s Siren Active.',
        sirenRemainingSec: state.system.sirenRemainingSec,
        epoch: state.system.currentEpoch || Date.now()
      });
    }

    // Priority 1 = Wi-Fi Router NTP; if ESP has no internet Wi-Fi, push Phone Time ONCE when app starts (Req 3 & 8)
    const wifiConnected = !!(data.ack && data.ack.wifiConnected);
    const ntpVerified = (data.ntpVerified === true);
    const allowPhoneOnce = !ntpVerified && !state._appLaunchTimeSynced && (!wifiConnected || (state.system.uptimeSeconds || 0) >= 10);
    if (allowPhoneOnce && (!state.system.timeSynced || !wifiConnected)) {
      state._appLaunchTimeSynced = true;
      syncPhoneTimeToEsp(false);
    }

    if (data.config) {
      state.config.onHours = parseFloat(data.config.onHours || 7.0);
      state.config.lockoutDays = parseFloat(data.config.lockoutDays || 7.0);
    }

    if (data.analytics) {
      state.analytics.month = data.analytics.month || data.analytics.currentMonth || 'December 2026';
      state.analytics.totalOnHours = parseFloat(data.analytics.totalOnHours || 0);
      state.analytics.totalOffHours = parseFloat(data.analytics.totalOffHours || 0);
      state.analytics.totalCycles = parseInt(data.analytics.totalCycles || data.analytics.totalCyclesCount || 0, 10);
      state.analytics.extraTimeGrantsCount = parseInt(data.analytics.extraTimeGrantsCount || 0, 10);
      state.analytics.extraTimeTotalMinutes = parseInt(data.analytics.extraTimeTotalMinutes || 0, 10);
      state.analytics.suspiciousTouchCount = parseInt(data.analytics.suspiciousTouchCount || 0, 10);
      state.analytics.scheduleFollowed = data.analytics.scheduleFollowed !== false;
      state.analytics.lastMonthYear = data.analytics.lastMonthYear || 'November 2026';
      state.analytics.lastMonthExtraCount = parseInt(data.analytics.lastMonthExtraCount || 0, 10);
      state.analytics.lastMonthExtraMinutes = parseInt(data.analytics.lastMonthExtraMinutes || 0, 10);
      state.analytics.lastMonthCycles = parseInt(data.analytics.lastMonthCycles || 0, 10);
      state.analytics.lastMonthFollowed = data.analytics.lastMonthFollowed !== false;
      const total = state.analytics.totalOnHours + state.analytics.totalOffHours;
      state.analytics.dutyPercent = total > 0 ? ((state.analytics.totalOnHours / total) * 100).toFixed(1) : '0.0';
    }

    if (data.extraTimeLogs && Array.isArray(data.extraTimeLogs)) {
      state.extraTimeLogs = data.extraTimeLogs;
    }

    if (data.relays && Array.isArray(data.relays)) {
      const prevMap = new Map((state.relays || []).map(x => [x.id, x]));
      state.relays = data.relays.map(nr => {
        const old = prevMap.get(nr.id);
        if (!forceSnap && old && old.mode === nr.mode) {
          if (nr.onRemainingSec > 0 && old.onRemainingSec > 0 && Math.abs(nr.onRemainingSec - old.onRemainingSec) < 2) {
            nr.onRemainingSec = old.onRemainingSec;
          }
          if (nr.lockoutRemainingSec > 0 && old.lockoutRemainingSec > 0 && Math.abs(nr.lockoutRemainingSec - old.lockoutRemainingSec) < 2) {
            nr.lockoutRemainingSec = old.lockoutRemainingSec;
          }
        }
        return nr;
      });
      checkRelayStateTransitions(state.relays);
    } else if (state.relays && state.relays.length > 0) {
      // Keep primary channel aligned with system state when compact telemetry lacks relays[]
      state.relays[0].mode = state.system.mode;
      state.relays[0].relayActive = state.system.relayActive;
      state.relays[0].onRemainingSec = state.system.onRemainingSec;
      state.relays[0].lockoutRemainingSec = state.system.lockoutRemainingSec;
      state.relays[0].totalOnSec = state.system.totalOnSec;
      state.relays[0].totalLockoutSec = state.system.totalLockoutSec;
      checkRelayStateTransitions(state.relays);
    }

    if (data.ack) {
      state.ack = { ...state.ack, ...data.ack };
    }

    if (data.otpHashes && typeof data.otpHashes === 'object') {
      state.espOtpHashes = { ...data.otpHashes };
    }

    // Sync database user list & active session username/role with ESP8266 flash DB (Req 1)
    if (data.users && Array.isArray(data.users)) {
      data.users.forEach(dbU => {
        if (!dbU || !dbU.username) return;
        const existing = state.users.find(u => u.username.toLowerCase() === String(dbU.username).toLowerCase());
        if (existing) {
          existing.username = dbU.username;
          existing.role = dbU.role || existing.role;
          existing.status = dbU.status || 'active';
          existing.created = dbU.created || existing.created;
        } else {
          state.users.push({
            id: dbU.id || state.users.length + 1,
            username: dbU.username,
            role: dbU.role || 'guest_analytics',
            status: dbU.status || 'active',
            created: dbU.created || ''
          });
        }
      });
      if (state.currentUser) {
        const dbMatch = data.users.find(u => u.username && u.username.toLowerCase() === state.currentUser.username.toLowerCase());
        if (dbMatch) {
          state.currentUser.username = dbMatch.username;
          if (dbMatch.role) state.currentUser.role = dbMatch.role;
          state.currentUser.status = dbMatch.status || 'active';
        }
      }
    }

    // Unique Device Identity & Watchdog Telemetry
    if (data.deviceName) {
      state.deviceName = data.deviceName;
      const bTag = document.getElementById('brandDeviceTag');
      if (bTag) bTag.textContent = data.deviceName;
    }
    if (data.ntpVerified !== undefined) state.system.ntpVerified = data.ntpVerified === true;
    if (data.timeSource) state.system.timeSource = data.timeSource;
    if (data.watchdog) state.watchdog = data.watchdog;

    // Hardware Serial/Syslogs strictly Local AP only (Req 5)
    if (state.connectionMode === 'local' && data.systemLogs && Array.isArray(data.systemLogs)) {
      state.systemLogs = data.systemLogs;
      data.systemLogs.forEach(sl => {
        const fullMsg = `[ESP8266 Serial] ${sl.tag}: ${sl.msg}`;
        if (!state.console.logs.some(cl => cl.message === fullMsg)) {
          let cat = 'HW';
          const t = (sl.tag || '').toUpperCase();
          if (t.includes('WIFI') || t.includes('AP')) cat = 'WIFI';
          else if (t.includes('FIREBASE') || t.includes('CLOUD')) cat = 'FIREBASE';
          else if (t.includes('ALARM') || t.includes('BUZZER')) cat = 'ALARM';
          else if (t.includes('RELAY')) cat = 'RELAY';
          else if (t.includes('TIMER')) cat = 'TIMER';
          logConsole(cat, fullMsg);
        }
      });
    } else if (state.connectionMode === 'cloud') {
      state.systemLogs = [];
    }

    logConsole('TEL', `State: ${state.system.mode} | Rem: ${state.system.mode === 'RELAY_ON' ? state.system.onRemainingSec : state.system.lockoutRemainingSec}s | Heap: ${state.system.freeHeap || '--'}B | RSSI: ${state.wifiRssi}dBm`);

    // Check for Level 2 Pending Request for Admin Yash_Gajjar to approve
    if (data.pendingRequest && data.pendingRequest.active) {
      state.pendingRequest = data.pendingRequest;
      if (state.currentUser && state.currentUser.role === 'admin') {
        showAdminApprovalModal(data.pendingRequest.username, data.pendingRequest.action);
      }
    } else {
      state.pendingRequest.active = false;
      if (state.waitingForApproval && (!data.pendingRequest || !data.pendingRequest.active)) {
        state.waitingForApproval = false;
        closeWaitingModal();
      }
    }

    // Mirror fresh status to Vercel backend at most every 10s when online
    if (state.vercelUrl && navigator.onLine !== false && (Date.now() - (state._lastVercelTelemetryMs || 0)) > 10000) {
      state._lastVercelTelemetryMs = Date.now();
      try {
        fetch(`${state.vercelUrl.replace(/\/+$/, '')}/api/telemetry`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify(data)
        }).catch(() => {});
      } catch (e) {}
    }
  }

  // ---------------------------------------------------------------------------
  // HELPER: GET SELECTED RELAY CHANNEL
  // ---------------------------------------------------------------------------
  function getSelectedRelay() {
    return state.relays.find(r => r.id === state.selectedRelayId) || state.relays[0] || {
      id: 1, name: 'Relay 1', pin: 5,
      mode: state.system.mode,
      relayActive: state.system.relayActive,
      onRemainingSec: state.system.onRemainingSec,
      totalOnSec: state.system.totalOnSec,
      lockoutRemainingSec: state.system.lockoutRemainingSec,
      totalLockoutSec: state.system.totalLockoutSec,
      onHours: state.config.onHours,
      lockoutDays: state.config.lockoutDays,
      enabled: true
    };
  }

  // ---------------------------------------------------------------------------
  // NOTIFICATION STORE & RELAY STATE TRANSITION DETECTION
  // ---------------------------------------------------------------------------
  const notifications = [];

  function formatSeconds(secs) {
    secs = Math.max(0, Math.floor(secs));
    const d = Math.floor(secs / 86400);
    const h = Math.floor((secs % 86400) / 3600);
    const m = Math.floor((secs % 3600) / 60);
    if (d > 0) return `${d}d ${h}h`;
    if (h > 0) return `${h}h ${m}m`;
    return `${m}m`;
  }

  function pushNotification(icon, title, desc, pushToPhone = true) {
    const time = new Date().toLocaleTimeString();
    notifications.unshift({ icon, title, desc, time });
    if (notifications.length > 50) notifications.pop();
    updateNotifBadge();

    if (pushToPhone) {
      sendPhonePushNotification(title, desc);
    }
  }

  // Req 4: Send real Push Notification from App to Phone (Android Native + Web Notification + ntfy.sh channel)
  function sendPhonePushNotification(title, desc, priority = 'high') {
    // 1. Native Android Notification bridge (active when built with updated MainActivity/WebAppInterface)
    if (window.AndroidNative && typeof window.AndroidNative.showLocalNotification === 'function') {
      try {
        window.AndroidNative.showLocalNotification(String(title), String(desc));
      } catch (e) {}
    }

    // 2. Browser / PWA Web Notification API
    try {
      if (typeof Notification !== 'undefined' && Notification.permission === 'granted') {
        new Notification(title, { body: desc });
      }
    } catch (e) {}

    // 3. Worldwide Phone Push via ntfy.sh topic (works even when app is closed in background!)
    if (state.ntfyTopic && navigator.onLine !== false) {
      try {
        fetch(`https://ntfy.sh/${encodeURIComponent(state.ntfyTopic)}`, {
          method: 'POST',
          headers: {
            'Title': String(title).replace(/[^\x20-\x7E]/g, ''),
            'Priority': priority,
            'Tags': 'zap,bell'
          },
          body: String(desc)
        }).catch(() => {});
      } catch (e) {}
    }
  }

  async function enableBrowserPushPermission() {
    syncNtfyTopicToNative();
    if (window.AndroidNative && typeof window.AndroidNative.requestNotificationPermission === 'function') {
      try {
        const granted = window.AndroidNative.requestNotificationPermission();
        toast(granted ? 'Android Push Notifications Enabled!' : 'Allow Notifications prompt shown on phone', granted ? 'success' : 'info');
      } catch (e) {}
    }
    if (typeof Notification !== 'undefined' && Notification.permission !== 'granted') {
      try {
        const perm = await Notification.requestPermission();
        toast(`Notification permission: ${perm}`, perm === 'granted' ? 'success' : 'warning');
      } catch (e) {}
    }
    testPhonePushNotification();
  }

  function testPhonePushNotification() {
    vibrate([40, 60, 40]);
    const r = getSelectedRelay();
    const p = state.powerMetrics || {};
    const msg = `CyberRelay Status: ${state.system.mode} | Voltage: ${Number(p.voltageV || 230).toFixed(1)}V, Current: ${Number(p.currentA || 0).toFixed(2)}A, Power: ${Number(p.wattsW || 0).toFixed(1)}W | Channel: ${state.ntfyTopic}`;
    pushNotification('📲', 'CyberRelay Phone Push Alert', msg, true);
    toast(`Push Notification dispatched to phone (${state.ntfyTopic})!`, 'success');
  }

  function updateNotifBadge() {
    const badge = document.getElementById('topNotifBadge');
    const navBadge = document.getElementById('navNotifBadge');
    const count = notifications.length;
    if (badge) { badge.textContent = count; badge.style.display = count > 0 ? 'inline-block' : 'none'; }
    if (navBadge) navBadge.textContent = `${Math.min(count, 99)} New`;
  }

  function checkRelayStateTransitions(relays) {
    if (!relays || !Array.isArray(relays)) return;
    relays.forEach(r => {
      const prev = state.prevRelayStates[r.id];
      const isActive = r.relayActive || r.mode === 'RELAY_ON';
      const wasActive = prev ? (prev.relayActive || prev.mode === 'RELAY_ON') : null;
      if (wasActive !== null && isActive !== wasActive) {
        const title = isActive
          ? `🔔 ${r.name} Switched ON`
          : `🔕 ${r.name} Switched OFF`;
        const desc = isActive
          ? `Relay energized — buzzer double-beeped on D8. Countdown: ${formatSeconds(r.totalOnSec)}.`
          : `Relay de-energized — buzzer long-beeped on D8. Lockout: ${formatSeconds(r.totalLockoutSec)}.`;
        pushNotification(isActive ? '⚡' : '🛑', title, desc);
        toast(title, isActive ? 'success' : 'info');
        vibrate(isActive ? [30, 20, 30] : [80]);
      }
      state.prevRelayStates[r.id] = { relayActive: r.relayActive, mode: r.mode };
    });
  }

  // ---------------------------------------------------------------------------
  // NOTIFICATION MODAL
  // ---------------------------------------------------------------------------
  function openNotificationsModal() {
    renderNotificationsList();
    const m = document.getElementById('notificationsModal');
    if (m) m.classList.remove('hidden');
  }

  function closeNotificationsModal() {
    const m = document.getElementById('notificationsModal');
    if (m) m.classList.add('hidden');
  }

  function clearAllNotifications() {
    notifications.length = 0;
    updateNotifBadge();
    renderNotificationsList();
    toast('All notifications cleared', 'info');
  }

  function renderNotificationsList() {
    const list = document.getElementById('notificationsList');
    if (!list) return;
    if (notifications.length === 0) {
      list.innerHTML = '<div class="notif-empty">🔔 No relay events yet. Switch a relay ON or OFF to see alerts here.</div>';
      return;
    }
    list.innerHTML = notifications.map(n => `
      <div class="notif-item">
        <span class="notif-icon">${n.icon}</span>
        <div class="notif-content">
          <div class="notif-title">${escapeHtml(n.title)}</div>
          <div class="notif-desc">${escapeHtml(n.desc)}</div>
          <div class="notif-time">${n.time}</div>
        </div>
      </div>
    `).join('');
  }

  // ---------------------------------------------------------------------------
  // RELAY CHANNEL TAB BAR
  // ---------------------------------------------------------------------------
  function renderRelayTabs() {
    const list = document.getElementById('relayTabsList');
    if (!list) return;
    const isAdmin = state.currentUser && state.currentUser.role === 'admin';
    if (!state.relays.length) return;
    const html = state.relays.map(r => `
      <button class="relay-tab-btn ${r.id === state.selectedRelayId ? 'active' : ''}"
        type="button" onclick="App.selectRelayTab(${r.id})">
        ${escapeHtml(r.name)}
        <span class="relay-tab-pin-tag">GPIO${r.pin || '?'}</span>
      </button>
    `).join('') + (isAdmin && state.relays.length < 4 ? `
      <button class="btn-add-relay-pill" type="button" onclick="App.openAddRelayModal()">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" width="14" height="14">
          <line x1="12" y1="5" x2="12" y2="19"/><line x1="5" y1="12" x2="19" y2="12"/>
        </svg>
        Add Relay
      </button>
    ` : '');
    if (list._lastHtml !== html) {
      list._lastHtml = html;
      list.innerHTML = html;
    }
  }

  function selectRelayTab(id) {
    state.selectedRelayId = id;
    renderRelayTabs();
    updateRelayChannelHeader();
    updateRadialGauge();
    updateActionButtons();
  }

  function updateRelayChannelHeader() {
    const r = getSelectedRelay();
    const badge = document.getElementById('relayChannelBadge');
    const title = document.getElementById('relayCardTitle');
    if (badge) badge.textContent = `CHANNEL ${r.id} // GPIO${r.pin || '?'}`;
    if (title) title.textContent = `${r.name} Operational State`;
  }

  // ---------------------------------------------------------------------------
  // SETTINGS: RELAY CHANNEL CARDS
  // ---------------------------------------------------------------------------
  function renderSettingsRelayCards() {
    const list = document.getElementById('settingsRelaysList');
    if (!list) return;
    const isAdmin = state.currentUser && state.currentUser.role === 'admin';
    if (!state.relays.length) {
      list.innerHTML = '<p style="color:var(--text-muted); font-size:0.85rem;">No relay channels configured.</p>';
      return;
    }
    list.innerHTML = state.relays.map(r => `
      <div class="relay-card-item ${r.relayActive ? 'is-active' : ''}">
        <div class="relay-card-head">
          <span class="relay-card-name">
            <span class="status-dot ${r.relayActive ? 'dot-active' : 'dot-off'}"></span>
            ${escapeHtml(r.name)}
          </span>
          <span class="state-badge ${r.mode === 'RELAY_ON' ? 'badge-active' : (r.mode === 'LOCKOUT' ? 'badge-lockout' : 'badge-idle')}" style="font-size:0.68rem;">${r.mode}</span>
        </div>
        <div class="relay-card-grid">
          <div class="relay-card-row"><span class="relay-card-label">GPIO PIN</span><span class="relay-card-val">GPIO${r.pin}</span></div>
          <div class="relay-card-row"><span class="relay-card-label">ON TIMER</span><span class="relay-card-val">${r.onHours}h</span></div>
          <div class="relay-card-row"><span class="relay-card-label">LOCKOUT</span><span class="relay-card-val">${r.lockoutDays}d</span></div>
          <div class="relay-card-row"><span class="relay-card-label">REMAINING</span><span class="relay-card-val">${formatSeconds(r.mode === 'RELAY_ON' ? r.onRemainingSec : r.lockoutRemainingSec)}</span></div>
        </div>
        ${isAdmin ? `<div class="relay-card-actions">
          <button class="glass-button btn-secondary" style="font-size:0.72rem;padding:5px 10px;" type="button" onclick="App.openEditRelayModal(${r.id})">Edit</button>
          ${r.id > 1 ? `<button class="glass-button btn-danger" style="font-size:0.72rem;padding:5px 10px;" type="button" onclick="App.deleteRelay(${r.id})">Remove</button>` : ''}
        </div>` : ''}
      </div>
    `).join('');
  }

  // ---------------------------------------------------------------------------
  // ADD / EDIT RELAY MODAL
  // ---------------------------------------------------------------------------
  function openAddRelayModal() {
    document.getElementById('relayFormId').value = '0';
    document.getElementById('relayModalTitle').textContent = 'Add New Relay Channel';
    document.getElementById('relayFormName').value = '';
    document.getElementById('relayFormPin').value = '4';
    document.getElementById('relayFormOnHours').value = '8.0';
    document.getElementById('relayFormLockoutDays').value = '8.0';
    document.getElementById('relayFormActiveLevel').value = '0';
    const m = document.getElementById('addRelayModal');
    if (m) m.classList.remove('hidden');
  }

  function openEditRelayModal(id) {
    const r = state.relays.find(x => x.id === id);
    if (!r) return;
    document.getElementById('relayFormId').value = String(id);
    document.getElementById('relayModalTitle').textContent = `Edit ${r.name}`;
    document.getElementById('relayFormName').value = r.name;
    document.getElementById('relayFormPin').value = String(r.pin);
    document.getElementById('relayFormOnHours').value = String(r.onHours);
    document.getElementById('relayFormLockoutDays').value = String(r.lockoutDays);
    document.getElementById('relayFormActiveLevel').value = String(r.activeLevel || 0);
    const m = document.getElementById('addRelayModal');
    if (m) m.classList.remove('hidden');
  }

  function closeAddRelayModal() {
    const m = document.getElementById('addRelayModal');
    if (m) m.classList.add('hidden');
  }

  async function handleRelayFormSubmit() {
    if (!requireEspAck('Save Relay Configuration')) return;
    const id = parseInt(document.getElementById('relayFormId').value, 10);
    const name = (document.getElementById('relayFormName').value || '').trim();
    const pin = parseInt(document.getElementById('relayFormPin').value, 10);
    const onHours = parseFloat(document.getElementById('relayFormOnHours').value);
    const lockoutDays = parseFloat(document.getElementById('relayFormLockoutDays').value);
    const activeLevel = parseInt(document.getElementById('relayFormActiveLevel').value, 10);

    if (!name) { toast('Please enter a relay name', 'error'); return; }
    if (isNaN(pin) || pin < 0) { toast('Invalid GPIO pin', 'error'); return; }

    const url = `${state.espHost.replace(/\/+$/, '')}/api/relay/${id === 0 ? 'add' : 'update'}`;
    try {
      const res = await fetch(url, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ id, name, pin, onHours, lockoutDays, activeLevel,
          userRole: state.currentUser ? state.currentUser.role : '' })
      });
      const data = await res.json();
      if (!res.ok) throw new Error(data.message || 'Failed');
      toast(data.message || 'Relay saved', 'success');
      closeAddRelayModal();
      fetchStatus();
    } catch (e) {
      toast('Error: ' + e.message, 'error');
    }
  }

  async function deleteRelay(id) {
    if (!requireEspAck('Delete Relay Channel')) return;
    if (!confirm(`Remove Relay channel ${id} from hardware? The GPIO pin will be released.`)) return;
    const url = `${state.espHost.replace(/\/+$/, '')}/api/relay/delete`;
    try {
      const res = await fetch(url, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ id, userRole: state.currentUser ? state.currentUser.role : '' })
      });
      const data = await res.json();
      if (!res.ok) throw new Error(data.message || 'Failed');
      toast('Relay removed', 'success');
      if (state.selectedRelayId === id) state.selectedRelayId = 1;
      fetchStatus();
    } catch (e) {
      toast('Delete failed: ' + e.message, 'error');
    }
  }

  // ---------------------------------------------------------------------------
  // BUZZER TEST
  // ---------------------------------------------------------------------------
  async function testBuzzerSound() {
    if (!requireEspAck('Test Buzzer')) return;
    toast('Sending buzzer test to ESP8266...', 'info');
    try {
      const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/control`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
          action: 'buzzer_test',
          userRole: state.currentUser ? state.currentUser.role : ''
        })
      });
      if (res.ok) toast('Buzzer test sent! Listen for D8 beep.', 'success');
      else toast('Buzzer test failed — check ESP connection.', 'error');
    } catch (e) {
      toast('Could not reach ESP. Check connection.', 'error');
    }
  }

  // ---------------------------------------------------------------------------
  // CONTROL COMMAND EXECUTION (LOCAL AP & FIREBASE WORLDWIDE)
  // ---------------------------------------------------------------------------
  async function handleTriggerClick() {
    if (!state.currentUser) {
      toast('Please sign in first', 'error');
      return;
    }
    if (!requireEspAck('Relay Power Control')) return;
    if (!checkLocalWifiBeforeAction('Relay Power Control')) return;
    if (state.currentUser.role === 'guest_analytics') {
      vibrate(200);
      toast('Access Denied: Guest accounts are read-only', 'error');
      return;
    }

    const r = getSelectedRelay();
    // If relay is currently ON (countdown running), clicking turns it OFF!
    if (r.relayActive || r.mode === 'RELAY_ON') {
      await cancelCycle();
      return;
    }

    const hasExtraBank = !!(state.extraBank && (state.extraBank.remainingSec || 0) > 0);
    if (hasExtraBank) {
      await startExtraTimeBank();
      return;
    }
    if (r.mode === 'LOCKOUT') {
      vibrate(120);
      const remStr = formatDuration(r.lockoutRemainingSec || state.system.lockoutRemainingSec || 0);
      const hint = state.currentUser.role === 'admin'
        ? `Cooldown active (${remStr} left) — Use 'Bypass Lockout' or grant Extra Time.`
        : `Cooldown active (${remStr} left) — Ask Admin Yash_Gajjar for Extra Time.`;
      toast(hint, 'info');
      return;
    }

    // Req 4: If IDLE (cooldown finished) or Extra Bank > 0, BOTH D2 touch sensor OR App button start relay for any authorized user!
    if (state.currentUser.role === 'guarded_operator') {
      if (r.mode === 'IDLE' || hasExtraBank) {
        await triggerVirtualTouch();
        return;
      }
      if (!state.oneTimeToken) {
        requestOneTimeAccess('TRIGGER_RELAY');
        return;
      }
    }
    await executeControlCommand('trigger', { relayId: state.selectedRelayId || 1 });
  }

  // Option 2 Fallback for D2 Touch Sensor (Req 4): Starts/Stops relay cleanly from App if D2 hardware touch unreachable
  async function triggerVirtualTouch() {
    if (!state.currentUser) {
      toast('Please sign in first', 'error');
      return;
    }
    if (!requireEspAck('Virtual D2 Touch Switch')) return;
    if (state.currentUser.role === 'guest_analytics') {
      vibrate(200);
      toast('Access Denied: Guest accounts are read-only', 'error');
      return;
    }
    if (!checkLocalWifiBeforeAction('Virtual D2 Touch Switch')) return;

    const r = getSelectedRelay();
    if (r.mode === 'LOCKOUT' && (!state.extraBank || state.extraBank.remainingSec <= 0)) {
      vibrate(200);
      toast('Locked during Sunday Cooldown with 0 Extra Time remaining.', 'warning');
      return;
    }

    vibrate([35, 50, 35]);
    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('VIRTUAL_TOUCH', {
        relayId: r.id || 1,
        requestedBy: state.currentUser.username
      });
      toast('Virtual D2 Touch command sent via Cloud!', 'success');
    } else {
      await sendLocalEspCommand('virtual_touch', {
        relayId: r.id || 1,
        requestedBy: state.currentUser.username
      });
    }
  }

  async function handleToggleClick() {
    if (!state.currentUser) {
      toast('Please sign in first', 'error');
      return;
    }
    if (!requireEspAck('Toggle Relay Power')) return;
    if (!checkLocalWifiBeforeAction('Toggle Relay Power')) return;
    if (state.currentUser.role === 'guest_analytics') {
      vibrate(200);
      toast('Access Denied: Guest accounts are read-only', 'error');
      return;
    }
    const r = getSelectedRelay();
    const hasExtraBank = !!(state.extraBank && (state.extraBank.remainingSec || 0) > 0);
    if (!r.relayActive && r.mode === 'LOCKOUT') {
      if (hasExtraBank) {
        await startExtraTimeBank();
        return;
      }
      if (state.currentUser.role === 'admin') {
        await resetLockout();
        return;
      }
      const remStr = formatDuration(r.lockoutRemainingSec || state.system.lockoutRemainingSec || 0);
      toast(`Cooldown Active (${remStr} left) — Ask Admin Yash_Gajjar to bypass or grant Extra Time.`, 'info');
      return;
    }
    if (!r.relayActive && r.mode !== 'RELAY_ON' && state.currentUser.role === 'guarded_operator') {
      if (r.mode === 'IDLE' || hasExtraBank) {
        await triggerVirtualTouch();
        return;
      }
    }
    const action = (r.relayActive || r.mode === 'RELAY_ON') ? 'cancel' : 'trigger';
    await executeControlCommand(action, { relayId: r.id });
  }

  async function executeControlCommand(action, extraParams = {}) {
    vibrate(40);
    const relayId = extraParams.relayId !== undefined ? extraParams.relayId : (state.selectedRelayId || 1);
    const params = { relayId, ...extraParams };

    if (state.simulated) {
      handleSimulatedAction(action);
      return;
    }

    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand(action.toUpperCase(), params);
    } else {
      await sendLocalEspCommand(action, params);
    }
  }

  async function sendLocalEspCommand(action, extraParams = {}) {
    bindNativeLocalWifi(true);
    const url = `${(state.espHost || 'http://192.168.4.1').replace(/\/+$/, '')}/api/control`;
    const payload = JSON.stringify({
      action: action,
      cmdId: `${Date.now()}_${Math.random().toString(36).slice(2, 6)}`,
      userRole: state.currentUser ? state.currentUser.role : '',
      oneTimeToken: state.oneTimeToken || '',
      relayId: state.selectedRelayId || 1,
      ...extraParams
    });

    state._cmdInFlight = true;
    state._cmdInFlightAt = Date.now();
    let lastErr = null;
    try {
      for (let attempt = 0; attempt < 2; attempt++) {
        const controller = new AbortController();
        const tid = setTimeout(() => controller.abort(), 3500);
        try {
          const res = await fetch(url, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: payload,
            signal: controller.signal
          });
          clearTimeout(tid);
          const data = await res.json();
          if (!res.ok) throw new Error(data.message || 'ESP execution failed');
          toast(data.message || `Command ${action} executed`, 'success');
          logCloudEvent('CMD', `POST /api/control -> ${action} (Relay ${extraParams.relayId || 1}) (HTTP 200)`);
          state.oneTimeToken = '';
          state.connected = true;
          state.espHandshakeAck = true;
          state.espHandshakeMode = 'local';
          state.ackTesting = false;
          state.consecutiveErrors = 0;
          state.lastAckMs = Date.now();
          state._forceNextSnap = true;
          if (action === 'cancel') {
            const targetR = getSelectedRelay();
            state.system.relayActive = false;
            state.system.onRemainingSec = 0;
            if (state.system.mode === 'RELAY_ON') state.system.mode = 'IDLE';
            if (targetR) {
              targetR.relayActive = false;
              targetR.onRemainingSec = 0;
              if (targetR.mode === 'RELAY_ON') targetR.mode = 'IDLE';
            }
            updateUI();
          }
          // Brief pause lets ESP8266 finish closing socket cleanly before next /api/status poll (flash persist waits 850ms)
          setTimeout(() => {
            if (state.connectionMode === 'local') fetchStatus();
          }, 220);
          return;
        } catch (e) {
          clearTimeout(tid);
          lastErr = e;
          if (attempt === 0) {
            await new Promise(r => setTimeout(r, 250));
          }
        }
      }
    } finally {
      state._cmdInFlight = false;
    }
    toast((lastErr && lastErr.message) || 'Command failed', 'error');
    logCloudEvent('ERR', `Command ${action} failed: ${lastErr ? lastErr.message : 'Unknown error'}`);
  }

  async function sendFirebaseCommand(actionName, extraParams) {
    if (actionName === 'CANCEL') {
      const targetR = getSelectedRelay();
      state._forceNextSnap = true;
      state.system.relayActive = false;
      state.system.onRemainingSec = 0;
      if (state.system.mode === 'RELAY_ON') state.system.mode = 'IDLE';
      if (targetR) {
        targetR.relayActive = false;
        targetR.onRemainingSec = 0;
        if (targetR.mode === 'RELAY_ON') targetR.mode = 'IDLE';
      }
      updateUI();
    } else if (actionName === 'TRIGGER' || actionName === 'RESTART' || actionName === 'RESTART_RELAY') {
      state._forceNextSnap = true;
    }
    let sentViaMqtt = false;
    if (state.cloudProvider === 'mqtt' || state.cloudProvider === 'auto') {
      sentViaMqtt = mqttPublishCommand(actionName, extraParams);
      if (sentViaMqtt && actionName !== 'SYNC_TIME') {
        toast(`Cloud Command '${actionName}' sent via Worldwide MQTT`, 'success');
      }
      if (sentViaMqtt && actionName !== 'PING_ACK' && actionName !== 'SYNC_TIME') {
        setTimeout(() => {
          if (state.connectionMode === 'cloud' && state._forceNextSnap) {
            mqttPublishCommand('PING_ACK', {});
          }
        }, 600);
      }
      if (state.cloudProvider === 'mqtt') {
        state.oneTimeToken = '';
        return;
      }
    }

    let host = state.firebaseHost.trim().replace(/^https?:\/\//, '').replace(/\/+$/, '');
    let url = `https://${host}/esp8266_relay/commands.json`;
    if (state.firebaseAuth && state.firebaseAuth.trim().length > 0) {
      url += `?auth=${encodeURIComponent(state.firebaseAuth.trim())}`;
    }

    const commandPayload = {
      action: actionName,
      requestedBy: state.currentUser ? state.currentUser.username : 'APP_USER',
      userRole: state.currentUser ? state.currentUser.role : '',
      oneTimeToken: state.oneTimeToken || '',
      timestamp: Math.floor(Date.now() / 1000),
      ...(extraParams || {})
    };

    try {
      const res = await fetch(url, {
        method: 'PUT',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(commandPayload)
      });
      if (!res.ok) throw new Error(`Firebase Error HTTP ${res.status}`);
      if (!sentViaMqtt && actionName !== 'SYNC_TIME') {
        toast(`Cloud Command '${actionName}' dispatched worldwide`, 'success');
      }
      logCloudEvent('CMD', `PUT /commands.json -> ${actionName} by ${state.currentUser ? state.currentUser.username : 'USER'}`);
      state.oneTimeToken = '';
      fetchStatus();
    } catch (e) {
      if (!sentViaMqtt) {
        toast(`Cloud dispatch failed: ${e.message}`, 'error');
      }
      logCloudEvent('ERR', `Firebase dispatch skipped/err: ${e.message}`);
    }
  }

  async function cancelCycle() {
    if (!requireEspAck('Emergency Cutoff')) return;
    if (!checkLocalWifiBeforeAction('Emergency Cutoff')) return;
    if (state.currentUser && state.currentUser.role === 'guest_analytics') {
      toast('Access Denied: Guest accounts are read-only', 'error');
      return;
    }
    const r = getSelectedRelay();
    if (!r.relayActive && r.mode !== 'RELAY_ON') {
      state.system.onRemainingSec = 0;
      r.onRemainingSec = 0;
      state._forceNextSnap = true;
      updateUI();
      toast('Relay is already stopped — syncing latest state...', 'info');
      fetchStatus();
      return;
    }
    if (confirm(`Emergency Cutoff: Turn off ${r.name} now?`)) {
      await executeControlCommand('cancel', { relayId: r.id });
    }
  }

  async function restartCycle() {
    if (!requireEspAck('Restart Relay')) return;
    if (!checkLocalWifiBeforeAction('Restart Relay')) return;
    if (state.currentUser && state.currentUser.role === 'guest_analytics') {
      toast('Access Denied: Guest accounts are read-only', 'error');
      return;
    }
    const r = getSelectedRelay();
    await executeControlCommand('restart', { relayId: r.id });
  }

  async function resetLockout() {
    if (!requireEspAck('Reset Lockout')) return;
    if (!checkLocalWifiBeforeAction('Reset Lockout')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      vibrate(200);
      toast('Strict Admin Protection: Only Yash_Gajjar can bypass lockout', 'error');
      return;
    }
    const r = getSelectedRelay();
    if (confirm(`Bypass lockout cooldown on ${r.name}?`)) {
      await executeControlCommand('reset_lockout', { relayId: r.id });
    }
  }

  // ---------------------------------------------------------------------------
  // EXTEND ACTIVE RELAY TIMER (FOR ADMIN)
  // ---------------------------------------------------------------------------
  async function extendActiveTimer(minutes) {
    if (!requireEspAck('Extend Timer')) return;
    if (!checkLocalWifiBeforeAction('Extend Timer')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Admin Authority Required: Only Super Administrator can extend active timer', 'error');
      return;
    }
    if (state.system.mode !== 'RELAY_ON') {
      toast('Cannot extend: Relay is not actively energized', 'error');
      return;
    }
    vibrate(40);
    const extraSec = minutes * 60;

    if (state.simulated) {
      state.system.onRemainingSec += extraSec;
      state.system.totalOnSec += extraSec;
      toast(`Timer extended by +${minutes} minutes (Simulation)`, 'success');
      logCloudEvent('CMD', `EXTEND +${minutes}m applied in Simulation mode`);
      updateUI();
      return;
    }

    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('EXTEND', { minutes: minutes, seconds: extraSec });
      toast(`Requested +${minutes} min extension via Firebase Cloud`, 'success');
      logCloudEvent('CMD', `PUT /commands.json -> EXTEND +${minutes}m by ${state.currentUser.username}`);
    } else {
      const url = `${state.espHost.replace(/\/+$/, '')}/api/control`;
      try {
        const res = await fetch(url, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ action: 'extend', minutes: minutes, userRole: state.currentUser.role })
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.message || 'Failed to extend timer');
        toast(`Timer extended by +${minutes} minutes on ESP8266`, 'success');
        logCloudEvent('CMD', `POST /api/control -> extend +${minutes}m (HTTP 200)`);
        fetchStatus();
      } catch (e) {
        toast(e.message || 'Failed to extend timer', 'error');
        logCloudEvent('ERR', `Failed to extend timer: ${e.message}`);
      }
    }
  }

  function extendActiveTimerCustom() {
    const input = document.getElementById('inputCustomExtendMinutes');
    if (!input) return;
    const val = parseInt(input.value, 10);
    if (!val || isNaN(val) || val <= 0) {
      toast('Please enter a valid number of minutes (1-1440)', 'error');
      return;
    }
    input.value = '';
    extendActiveTimer(val);
  }

  // ---------------------------------------------------------------------------
  // ADMIN TEMPORARY EXTRA TIME GRANT (3-5H OUT-OF-BATTERY OVERRIDE, REQ 7)
  // ---------------------------------------------------------------------------
  async function grantExtraTime(minutes, customReason) {
    if (!requireEspAck('Grant Extra Time')) return;
    if (!checkLocalWifiBeforeAction('Grant Extra Time')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Strict Admin Only: Yash_Gajjar must grant temporary extra time', 'error');
      return;
    }
    const clampedMins = Math.max(1, Math.min(720, Math.round(minutes)));
    const reason = (customReason || document.getElementById('inputExtraReason')?.value || 'Out of Battery Emergency').trim();
    const hoursStr = (clampedMins / 60).toFixed(clampedMins % 60 === 0 ? 1 : 2);

    const bankSeconds = clampedMins * 60;
    state._extraExpiredAtMs = 0;
    const cacheBankLocally = (offlineFlag) => {
      state.extraBank = {
        remainingSec: (state.extraBank.remainingSec || 0) + bankSeconds,
        totalSec: (state.extraBank.totalSec || 0) + bankSeconds,
        grantedBy: state.currentUser.username,
        reason,
        offlineCached: !!offlineFlag
      };
      try {
        localStorage.setItem('cyberrelay_extra_bank', JSON.stringify(state.extraBank));
      } catch (e) {}
      updateExtraTimeBankUI();
      updateOlaEnergyUI();
      update4x4WidgetUI();
    };

    vibrate(60);
    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('EXTRA_TIME', {
        minutes: clampedMins,
        reason,
        requestedBy: state.currentUser.username
      });
      cacheBankLocally(false);
      toast(`Extra Time (+${hoursStr}h) sent via Cloud! Touch D2 or click Start when ready.`, 'success');
    } else {
      try {
        const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/control`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({
            action: 'extra_time',
            minutes: clampedMins,
            reason,
            requestedBy: state.currentUser.username,
            userRole: state.currentUser.role
          })
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.message || 'Extra time grant failed');
        cacheBankLocally(false);
        toast(data.message || `Banked +${hoursStr}h extra time! Press D2 touch or Start to begin.`, 'success');
        fetchStatus();
      } catch (e) {
        toast('ESP Sync Failed: ' + e.message, 'error');
      }
    }
  }

  // Normal User / Admin starts already-banked Extra Time without wiping unused hours on pause (Req 2, 3)
  async function startExtraTimeBank() {
    if (!requireEspAck('Start Extra Time Bank')) return;
    if (!checkLocalWifiBeforeAction('Start Extra Time Bank')) return;
    if (!state.currentUser || state.currentUser.role === 'guest_analytics') {
      toast('Guest Analytics accounts are read-only.', 'error');
      return;
    }
    if (!state.extraBank || (state.extraBank.remainingSec || 0) <= 0) {
      toast('No remaining Extra Time available in Bank.', 'warning');
      return;
    }

    vibrate([40, 60, 40]);
    const remHrs = (state.extraBank.remainingSec / 3600).toFixed(2);
    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('START_EXTRA_TIME', {
        requestedBy: state.currentUser.username
      });
      toast(`Started charging from Extra Time Bank (${remHrs}h remaining)!`, 'success');
    } else {
      try {
        const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/control`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({
            action: 'start_extra_time',
            userRole: state.currentUser.role,
            requestedBy: state.currentUser.username
          })
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.message || 'Failed to start Extra Time');
        toast(data.message || `Charging started with ${remHrs}h remaining Extra Time!`, 'success');
        fetchStatus();
      } catch (e) {
        toast('ESP offline/unreachable — press physical D2 Touch Sensor directly to start offline! (' + e.message + ')', 'warning');
      }
    }
  }

  function grantExtraTimeCustom() {
    const hrs = parseFloat(document.getElementById('inputExtraHours')?.value || 0);
    if (isNaN(hrs) || hrs < 0.5 || hrs > 12) {
      toast('Enter valid custom hours (recommended 3 to 5 hours)', 'error');
      return;
    }
    const mins = Math.round(hrs * 60);
    const reason = document.getElementById('inputExtraReason')?.value || 'Out of Battery Emergency';
    grantExtraTime(mins, reason);
  }

  // Req 1: Single Consolidated Time Grant Action (Handles 15m, 30m, 1h, 3h, 4h, 5h & custom cleanly)
  function grantUnifiedTime(minutes, customReason) {
    if (!requireEspAck('Grant Time')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Strict Admin Only: Yash_Gajjar must grant time', 'error');
      return;
    }
    const reason = (customReason || document.getElementById('inputExtraReason')?.value || 'Out of Battery Emergency').trim();
    if (state.system.mode === 'RELAY_ON' && minutes <= 120 && !state.system.isExtraTimeSession) {
      extendActiveTimer(minutes);
    } else {
      grantExtraTime(minutes, reason);
    }
  }

  function grantUnifiedTimeCustom() {
    const rawVal = parseFloat(document.getElementById('inputUnifiedTimeVal')?.value || 0);
    const unit = document.getElementById('selectUnifiedTimeUnit')?.value || 'hours';
    const reason = document.getElementById('inputExtraReason')?.value || 'Out of Battery Emergency';
    if (isNaN(rawVal) || rawVal <= 0) {
      toast('Enter a valid time value', 'error');
      return;
    }
    const mins = Math.round(unit === 'hours' ? rawVal * 60 : rawVal);
    if (mins < 1 || mins > 720) {
      toast('Duration must be between 1 minute and 12 hours (720 min)', 'error');
      return;
    }
    grantUnifiedTime(mins, reason);
  }

  // Req 5: Admin Edit / Reduce / Clear Extra Time Bank immediately from container
  async function setExtraTimeBankMinutes(minutes) {
    if (!requireEspAck('Update Extra Time Bank')) return;
    if (!checkLocalWifiBeforeAction('Update Extra Time Bank')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Only Administrator (Yash_Gajjar) can edit banked Extra Time', 'error');
      return;
    }
    const clampedMins = Math.max(0, Math.min(720, Math.round(minutes)));
    if (clampedMins === 0) {
      return clearExtraTimeBankNow();
    }

    const newSec = clampedMins * 60;
    state.extraBank.remainingSec = newSec;
    state.extraBank.totalSec = Math.max(state.extraBank.totalSec || newSec, newSec);
    try { localStorage.setItem('cyberrelay_extra_bank', JSON.stringify(state.extraBank)); } catch (e) {}
    updateExtraTimeBankUI();
    updateOlaEnergyUI();
    update4x4WidgetUI();

    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('SET_EXTRA_TIME', { minutes: clampedMins, requestedBy: state.currentUser.username });
      toast(`Extra Bank updated to ${(clampedMins / 60).toFixed(2)} hrs via Cloud`, 'success');
    } else {
      try {
        const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/control`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ action: 'set_extra_time', minutes: clampedMins, userRole: state.currentUser.role, requestedBy: state.currentUser.username })
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.message || 'Failed to update');
        toast(data.message || `Extra Time updated to ${(clampedMins / 60).toFixed(2)}h`, 'success');
        fetchStatus();
      } catch (e) {
        toast('Updated phone cache; ESP sync failed: ' + e.message, 'warning');
      }
    }
  }

  function adjustExtraTimeBank(deltaMinutes) {
    const currentMins = Math.round((state.extraBank?.remainingSec || 0) / 60);
    setExtraTimeBankMinutes(Math.max(0, currentMins + deltaMinutes));
  }

  function updateExtraTimeBankCustom() {
    const hrs = parseFloat(document.getElementById('inputEditExtraHours')?.value || 0);
    if (isNaN(hrs) || hrs < 0 || hrs > 12) {
      toast('Enter valid hours between 0 and 12 (0 clears bank)', 'error');
      return;
    }
    setExtraTimeBankMinutes(Math.round(hrs * 60));
  }

  async function clearExtraTimeBankNow() {
    if (!requireEspAck('Stop & Clear Extra Time')) return;
    if (!checkLocalWifiBeforeAction('Stop & Clear Extra Time')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Only Administrator can stop & clear Extra Time', 'error');
      return;
    }
    if (!confirm('Stop relay immediately (if running Extra Time) and clear Remaining Extra Time Bank to 0?')) return;

    state.extraBank = { remainingSec: 0, totalSec: 0, grantedBy: 'Yash_Gajjar', reason: 'Cleared', offlineCached: false };
    try { localStorage.setItem('cyberrelay_extra_bank', JSON.stringify(state.extraBank)); } catch (e) {}
    updateExtraTimeBankUI();
    updateOlaEnergyUI();
    update4x4WidgetUI();

    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('CLEAR_EXTRA_TIME', { requestedBy: state.currentUser.username });
      toast('Extra Time stopped & cleared via Cloud!', 'success');
    } else {
      try {
        const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/control`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ action: 'clear_extra_time', stopRelay: true, userRole: state.currentUser.role, requestedBy: state.currentUser.username })
        });
        if (!res.ok) throw new Error('ESP clear failed');
        toast('Relay stopped & Extra Time Bank cleared immediately!', 'success');
        fetchStatus();
      } catch (e) {
        toast('Cleared locally; ESP unreachable: ' + e.message, 'warning');
      }
    }
  }

  // ---------------------------------------------------------------------------
  // ADMIN TEMPORARY DISABLE / ENABLE USER ACCOUNTS
  // ---------------------------------------------------------------------------
  async function toggleUserStatus(targetUsername, newStatus) {
    if (!requireEspAck('User Management')) return;
    if (!checkLocalWifiBeforeAction('User Management')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Only Administrator can change account status', 'error');
      return;
    }
    if (targetUsername.toLowerCase() === 'yash_gajjar' && newStatus === 'disabled') {
      if (!confirm('Warning: Disabling Yash_Gajjar will lock out the primary Master Administrator. Are you sure?')) {
        return;
      }
    }
    vibrate(50);
    const u = state.users.find(x => x.username.toLowerCase() === targetUsername.toLowerCase());
    if (u) u.status = newStatus;

    const disabledList = JSON.parse(localStorage.getItem('cyberrelay_disabled_accounts') || '[]');
    if (newStatus === 'disabled') {
      if (!disabledList.includes(targetUsername)) disabledList.push(targetUsername);
    } else {
      const idx = disabledList.indexOf(targetUsername);
      if (idx >= 0) disabledList.splice(idx, 1);
    }
    localStorage.setItem('cyberrelay_disabled_accounts', JSON.stringify(disabledList));
    toast(`Account ${targetUsername} ${newStatus === 'disabled' ? 'disabled' : 'enabled'}`, 'success');
    updateUserProfile();
  }

  // ---------------------------------------------------------------------------
  // ONE-TIME TOKEN / ACCESS REQUEST (MAHI_GAJJAR GUARDED_OPERATOR FLOW)
  // ---------------------------------------------------------------------------
  function requestOneTimeAccess(action) {
    const requestId = 'REQ_' + Math.random().toString(36).substr(2, 8).toUpperCase();
    state.pendingRequest = { active: true, requestId, username: state.currentUser.username, action };
    state.waitingForApproval = true;

    sendFirebaseCommand('REQUEST_ACCESS', {
      requestId, action,
      requestedBy: state.currentUser.username
    });

    showWaitingModal(requestId);
    toast('Request sent to Admin for one-time approval', 'info');
  }

  function showWaitingModal(requestId) {
    const m = document.getElementById('userWaitingApprovalModal') || document.getElementById('waitingApprovalModal');
    const reqEl = document.getElementById('waitingRequestId');
    if (m) m.classList.remove('hidden');
    if (reqEl) reqEl.textContent = requestId;
  }

  function closeWaitingModal() {
    const m = document.getElementById('userWaitingApprovalModal') || document.getElementById('waitingApprovalModal');
    if (m) m.classList.add('hidden');
  }

  async function cancelWaitingRequest() {
    state.waitingForApproval = false;
    state.pendingRequest.active = false;
    state.oneTimeToken = '';
    closeWaitingModal();
    toast('Access request cancelled', 'info');
  }

  function showAdminApprovalModal(username, action) {
    const m = document.getElementById('adminOneTimeApprovalModal') || document.getElementById('adminApprovalModal');
    const unEl = document.getElementById('popupReqUser') || document.getElementById('approvalRequestUser');
    const actEl = document.getElementById('popupReqAction') || document.getElementById('approvalRequestAction');
    if (m) m.classList.remove('hidden');
    if (unEl) unEl.textContent = username;
    if (actEl) actEl.textContent = action;
  }

  function dismissAdminApprovalModal() {
    const m = document.getElementById('adminOneTimeApprovalModal') || document.getElementById('adminApprovalModal');
    if (m) m.classList.add('hidden');
  }

  async function submitAdminApproval() {
    if (!state.pendingRequest.active) return;
    const adminPassword = document.getElementById('popupAdminPassword')?.value || '';
    const token = 'TOK_' + Math.random().toString(36).substr(2, 12).toUpperCase();
    await sendFirebaseCommand('GRANT_ACCESS', {
      requestId: state.pendingRequest.requestId,
      token,
      adminPassword,
      grantedTo: state.pendingRequest.username,
      grantedBy: state.currentUser.username
    });
    dismissAdminApprovalModal();
    toast(`One-time token granted to ${state.pendingRequest.username}`, 'success');
    state.pendingRequest.active = false;
  }

  async function rejectAdminApproval() {
    await sendFirebaseCommand('REJECT_ACCESS', {
      requestId: state.pendingRequest.requestId,
      rejectedBy: state.currentUser.username
    });
    dismissAdminApprovalModal();
    state.pendingRequest.active = false;
    toast('Access request rejected', 'info');
  }

  // ---------------------------------------------------------------------------
  // TIMER CONFIG / SETTINGS
  // ---------------------------------------------------------------------------
  function onTimerInput(which) {
    const hrs = parseFloat(document.getElementById('onHoursSlider')?.value || document.getElementById('inputOnHours')?.value || 8.0);
    const days = parseFloat(document.getElementById('lockoutDaysSlider')?.value || document.getElementById('inputLockoutDays')?.value || 7.0);
    const hDisp = document.getElementById('onHoursDisplay');
    const dDisp = document.getElementById('lockoutDaysDisplay');
    if (hDisp) hDisp.textContent = hrs.toFixed(1);
    if (dDisp) dDisp.textContent = days.toFixed(1);
    const preview = document.getElementById('timerPreviewText');
    if (preview) {
      preview.textContent = `ON for ${hrs}h → Lockout ${days}d (${(days * 24).toFixed(0)}h)`;
    }
  }

  async function saveTimers() {
    if (!requireEspAck('Save Timer Config')) return;
    if (!checkLocalWifiBeforeAction('Save Timer Config')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Admin access required to change timer settings', 'error');
      return;
    }
    const hrs = parseFloat(document.getElementById('onHoursSlider')?.value || document.getElementById('inputOnHours')?.value || 8);
    const days = parseFloat(document.getElementById('lockoutDaysSlider')?.value || document.getElementById('inputLockoutDays')?.value || 7);
    const sundayRule = document.getElementById('checkSundaySchedule') ? document.getElementById('checkSundaySchedule').checked : true;
    if (isNaN(hrs) || hrs <= 0 || isNaN(days) || days <= 0) {
      toast('Invalid timer values', 'error');
      return;
    }
    state.config.onHours = hrs;
    state.config.lockoutDays = days;
    state.system.sundayScheduleEnabled = sundayRule;

    if (state.simulated) {
      state.system.totalOnSec = hrs * 3600;
      state.system.totalLockoutSec = days * 86400;
      toast('Timer config saved (Simulation)', 'success');
      updateUI();
      return;
    }

    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('UPDATE_CONFIG', { onHours: hrs, lockoutDays: days, sundayScheduleEnabled: sundayRule });
      toast('Config dispatched via Worldwide Cloud', 'success');
    } else {
      const url = `${state.espHost.replace(/\/+$/, '')}/api/config`;
      try {
        const res = await fetch(url, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ onHours: hrs, lockoutDays: days, userRole: state.currentUser.role })
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.message || 'Save failed');
        await sendLocalEspCommand('set_sunday_schedule', { enabled: sundayRule });
        toast('Timer config & Sunday schedule saved on ESP8266', 'success');
        fetchStatus();
      } catch (e) {
        toast('Failed to save config: ' + e.message, 'error');
      }
    }
  }

  // ---------------------------------------------------------------------------
  // CLOUD CONFIG MODAL
  // ---------------------------------------------------------------------------
  function openCloudConfigModal() {
    const m = document.getElementById('cloudConfigModal');
    const pSel = document.getElementById('cfgCloudProvider');
    const mInput = document.getElementById('cfgMqttTopic');
    const hInput = document.getElementById('cfgFirebaseHost');
    const aInput = document.getElementById('cfgFirebaseAuth');
    const eInput = document.getElementById('cfgEspHost');
    const vInput = document.getElementById('cfgVercelUrl');
    if (pSel) pSel.value = state.cloudProvider || 'mqtt';
    if (mInput) mInput.value = state.mqttTopicPrefix || 'cyberrelay/yash_gajjar_8266';
    if (hInput) hInput.value = state.firebaseHost;
    if (aInput) aInput.value = state.firebaseAuth;
    if (eInput) eInput.value = state.espHost;
    if (vInput) vInput.value = state.vercelUrl || '';
    if (m) m.classList.remove('hidden');
  }

  function closeCloudConfigModal() {
    const m = document.getElementById('cloudConfigModal');
    if (m) m.classList.add('hidden');
  }

  async function saveCloudSettings() {
    const provider = document.getElementById('cfgCloudProvider')?.value || 'mqtt';
    const mqttTopic = (document.getElementById('cfgMqttTopic')?.value || 'cyberrelay/yash_gajjar_8266').trim();
    const host = (document.getElementById('cfgFirebaseHost')?.value || '').trim();
    const auth = (document.getElementById('cfgFirebaseAuth')?.value || '').trim();
    const espHost = (document.getElementById('cfgEspHost')?.value || '').trim();
    const vercelUrl = (document.getElementById('cfgVercelUrl')?.value || '').trim().replace(/\/+$/, '');
    if (espHost) {
      state.espHost = espHost;
      localStorage.setItem('cyberrelay_esp_host', espHost);
    }
    state.vercelUrl = vercelUrl;
    localStorage.setItem('cyberrelay_vercel_url', vercelUrl);
    if (window.AndroidNative && typeof window.AndroidNative.saveVercelUrl === 'function') {
      try { window.AndroidNative.saveVercelUrl(vercelUrl); } catch (e) {}
    }
    state.cloudProvider = provider;
    state.mqttTopicPrefix = mqttTopic || 'cyberrelay/yash_gajjar_8266';
    if (host) state.firebaseHost = host;
    state.firebaseAuth = auth;
    localStorage.setItem('cyberrelay_cloud_provider', state.cloudProvider);
    localStorage.setItem('cyberrelay_mqtt_topic', state.mqttTopicPrefix);
    localStorage.setItem('cyberrelay_firebase_host', state.firebaseHost);
    localStorage.setItem('cyberrelay_firebase_auth', state.firebaseAuth);
    closeCloudConfigModal();
    if (state.connectionMode === 'cloud') {
      disconnectMqttCloud();
      connectMqttCloud();
    }
    toast('Cloud & Network settings saved!', 'success');
  }

  async function testCloudConnection() {
    let host = (document.getElementById('cfgFirebaseHost')?.value || state.firebaseHost || '').trim().replace(/^https?:\/\//, '').replace(/\/+$/, '');
    if (!host) host = 'cyber-relay-rtos-default-rtdb-default-rtdb.firebaseio.com';
    let auth = (document.getElementById('cfgFirebaseAuth')?.value || state.firebaseAuth || '').trim();
    let url = `https://${host}/esp8266_relay/status.json`;
    if (auth) url += `?auth=${encodeURIComponent(auth)}`;
    toast('Testing Firebase connection...', 'info');
    try {
      const res = await fetch(url, { signal: AbortSignal.timeout(6000) });
      if (res.ok) {
        toast('Firebase connection SUCCESSFUL! (HTTP 200 OK)', 'success');
        logConsole('FIREBASE', `Test Ping to https://${host} succeeded (HTTP 200)`);
      } else if (res.status === 404) {
        toast('HTTP 404: Database not created yet in Firebase Console!', 'error');
        logConsole('ERR', `Test Ping to https://${host} failed: 404 Not Found. Please click "Create Database" in Firebase Console!`);
      } else if (res.status === 401 || res.status === 403) {
        toast('HTTP 401/403: Permission Denied! Set Security Rules to Test Mode.', 'error');
        logConsole('ERR', `Test Ping to https://${host} failed: ${res.status} Permission Denied (Update rules to: .read:true, .write:true)`);
      } else {
        toast(`Firebase returned HTTP ${res.status}`, 'error');
        logConsole('ERR', `Test Ping returned HTTP ${res.status}`);
      }
    } catch (e) {
      toast('Firebase unreachable: ' + e.message, 'error');
      logConsole('ERR', 'Firebase network/fetch error: ' + e.message);
    }
  }

  async function testLocalConnection() {
    if (!state.espHost) { toast('No ESP host configured', 'error'); return; }
    toast('Testing local ESP connection...', 'info');
    try {
      const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/status`, { signal: AbortSignal.timeout(5000) });
      if (res.ok) toast('ESP8266 local connection OK!', 'success');
      else toast(`ESP returned HTTP ${res.status}`, 'error');
    } catch (e) {
      toast('ESP unreachable: ' + e.message, 'error');
    }
  }

    // Store deferred browser install prompt (Chrome / Android / Desktop PWA)
    let _deferredInstallPrompt = null;
    if (typeof window !== 'undefined' && typeof window.addEventListener === 'function') {
      window.addEventListener('beforeinstallprompt', (e) => {
        try { e.preventDefault(); } catch (err) {}
        _deferredInstallPrompt = e;
      });
    }

    function openInstallModal() {
      const m = document.getElementById('mobileInstallModal');
      if (m) m.classList.remove('hidden');
      closeSidebar();
    }

    function closeInstallModal() {
      const m = document.getElementById('mobileInstallModal');
      if (m) m.classList.add('hidden');
    }

    async function triggerOneTapInstall() {
      if (typeof _deferredInstallPrompt !== 'undefined' && _deferredInstallPrompt) {
        try {
          _deferredInstallPrompt.prompt();
          _deferredInstallPrompt = null;
          return;
        } catch (e) {}
      }
      const isIos = typeof navigator !== 'undefined' && (/iPad|iPhone|iPod/.test(navigator.userAgent || '') || (navigator.platform === 'MacIntel' && navigator.maxTouchPoints > 1));
      if (isIos) {
        toast('On iPhone Safari: Tap Share (⬆️) -> Add to Home Screen -> Add!', 'info');
      } else {
        toast('Tap browser menu -> "Install App" / "Add to Home Screen", or open /install.html', 'info');
      }
    }

    function openAltStoreSource() {
      const base = (state.vercelUrl && state.vercelUrl.startsWith('http'))
        ? state.vercelUrl.replace(/\/+$/, '')
        : ((typeof window !== 'undefined' && window.location && window.location.protocol && window.location.protocol.startsWith('http'))
          ? window.location.origin.replace(/\/+$/, '')
          : 'https://raw.githubusercontent.com/YashGajjar7017/RTOS-Esp8266-Relay-Management/main/web_app');
      const srcUrl = `${base}/altstore-source.json`;
      if (typeof window !== 'undefined' && window.location) {
        window.location.href = `altstore://source?url=${encodeURIComponent(srcUrl)}`;
      }
    }

    function installSignedIpaOta() {
      const ipaInput = (document.getElementById('inputSignedIpaOtaUrl')?.value || '').trim();
      const base = (state.vercelUrl && state.vercelUrl.startsWith('http'))
        ? state.vercelUrl.replace(/\/+$/, '')
        : ((typeof window !== 'undefined' && window.location && window.location.protocol && window.location.protocol.startsWith('http'))
          ? window.location.origin.replace(/\/+$/, '')
          : '');
      if (!base) {
        toast('Deploy on Vercel first so HTTPS Apple OTA manifest (/api/ios-manifest) can serve iOS!', 'error');
        return;
      }
      const manifestUrl = `${base}/api/ios-manifest${ipaInput ? `?ipa=${encodeURIComponent(ipaInput)}` : ''}`;
      if (typeof window !== 'undefined' && window.location) {
        window.location.href = `itms-services://?action=download-manifest&url=${encodeURIComponent(manifestUrl)}`;
      }
    }

  async function testVercelConnection() {
    const u = (document.getElementById('cfgVercelUrl')?.value || state.vercelUrl || '').trim().replace(/\/+$/, '');
    if (!u) { toast('Enter Vercel Cloud Server URL first', 'error'); return; }
    toast('Testing Vercel backend health...', 'info');
    try {
      const res = await fetch(`${u}/api/health`);
      if (res.ok) {
        toast('Vercel Server ONLINE (HTTP 200)!', 'success');
      } else {
        toast(`Vercel returned HTTP ${res.status}`, 'error');
      }
    } catch (e) {
      toast('Vercel unreachable: ' + e.message, 'error');
    }
  }

  async function submitAutoSchedule(enabled, day, hour, minute, stopHour, stopMin, viaQuick = false) {
    const hS = Math.max(0, Math.min(23, parseInt(hour, 10) || 0));
    const mS = Math.max(0, Math.min(59, parseInt(minute, 10) || 0));
    const hE = Math.max(0, Math.min(23, parseInt(stopHour, 10) || 0));
    const mE = Math.max(0, Math.min(59, parseInt(stopMin, 10) || 0));
    const dVal = Number.isFinite(parseInt(day, 10)) ? parseInt(day, 10) : 255;

    state.autoSched = { enabled: !!enabled, day: dVal, hour: hS, minute: mS, stopHour: hE, stopMin: mE };

    const hhS = String(hS).padStart(2, '0');
    const mmS = String(mS).padStart(2, '0');
    const hhE = String(hE).padStart(2, '0');
    const mmE = String(mE).padStart(2, '0');
    const cbAuto = document.getElementById('checkAutoSchedEn');
    const inpTime = document.getElementById('inputAutoSchedTime');
    const qStart = document.getElementById('quickSchedStart');
    const qStop = document.getElementById('quickSchedStop');
    const qBadge = document.getElementById('quickSchedBadge');
    if (cbAuto) cbAuto.checked = !!enabled;
    if (inpTime) inpTime.value = `${hhS}:${mmS}`;
    if (qStart) qStart.value = `${hhS}:${mmS}`;
    if (qStop) qStop.value = `${hhE}:${mmE}`;
    if (qBadge) qBadge.textContent = enabled ? `ARMED (${hhS}:${mmS} → ${hhE}:${mmE})` : 'OFF';

    const payload = { enabled: !!enabled, day: dVal, hour: hS, minute: mS, stopHour: hE, stopMin: mE };
    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('SET_AUTO_SCHEDULE', payload);
      toast(`${viaQuick ? 'Schedule armed' : 'Auto-schedule ' + (enabled ? 'enabled' : 'paused')} (${hhS}:${mmS} → ${hhE}:${mmE}) via Cloud`, 'success');
    } else {
      await sendLocalEspCommand('set_auto_schedule', payload);
      toast(`Schedule ${enabled ? 'armed' : 'paused'} on ESP8266 (${hhS}:${mmS} → ${hhE}:${mmE})`, 'success');
    }
  }

  async function saveAutoSchedule() {
    const enabled = !!document.getElementById('checkAutoSchedEn')?.checked;
    const day = parseInt(document.getElementById('selectAutoSchedDay')?.value || '255', 10);
    const timeStr = (document.getElementById('inputAutoSchedTime')?.value || '08:00').split(':');
    const hour = parseInt(timeStr[0] || '8', 10);
    const minute = parseInt(timeStr[1] || '0', 10);
    const stopStr = (document.getElementById('quickSchedStop')?.value || `${String(state.autoSched.stopHour ?? 6).padStart(2, '0')}:${String(state.autoSched.stopMin ?? 0).padStart(2, '0')}`).split(':');
    const stopHour = parseInt(stopStr[0] || '6', 10);
    const stopMin = parseInt(stopStr[1] || '0', 10);
    await submitAutoSchedule(enabled, day, hour, minute, stopHour, stopMin, false);
  }

  async function applyQuickSchedule() {
    const startVal = (document.getElementById('quickSchedStart')?.value || '23:00').split(':');
    const stopVal = (document.getElementById('quickSchedStop')?.value || '06:00').split(':');
    const hour = parseInt(startVal[0] || '23', 10);
    const minute = parseInt(startVal[1] || '0', 10);
    const stopHour = parseInt(stopVal[0] || '6', 10);
    const stopMin = parseInt(stopVal[1] || '0', 10);
    const day = Number.isFinite(parseInt(state.autoSched?.day, 10)) ? parseInt(state.autoSched.day, 10) : 255;
    await submitAutoSchedule(true, day, hour, minute, stopHour, stopMin, true);
  }

  function updateOtaPort500Ui() {
    const enabled = state.system.otaPort500Enabled !== false;
    const isAdmin = !!(state.currentUser && state.currentUser.role === 'admin');
    const adminSec = document.getElementById('adminOtaPortSection');
    if (adminSec) adminSec.style.display = isAdmin ? 'block' : 'none';
    const settingsAdminRow = document.getElementById('settingsOtaAdminToggle');
    if (settingsAdminRow) settingsAdminRow.style.display = isAdmin ? 'flex' : 'none';

    const b1 = document.getElementById('adminOtaPortBadge');
    const b2 = document.getElementById('otaPort500Badge');
    [b1, b2].forEach(el => {
      if (!el) return;
      el.textContent = enabled ? 'PORT 500 ENABLED' : 'PORT 500 DISABLED';
      el.className = 'state-badge ' + (enabled ? 'badge-active' : 'badge-off');
    });
    const btnUp = document.getElementById('btnUploadOta');
    const btnAdminUp = document.getElementById('btnAdminUploadOta');
    // Keep OTA buttons actionable; flashOtaPayload verifies active Port 80/500 OTA_UPDATER or Port 500 state
    if (btnUp) btnUp.disabled = false;
    if (btnAdminUp) btnAdminUp.disabled = false;
  }

  function triggerOtaFilePicker() {
    const fileEl = document.getElementById('otaBinFile');
    if (!fileEl) return;
    try {
      fileEl.disabled = false;
      fileEl.value = '';
      fileEl.click();
    } catch (e) {
      toast('Unable to open firmware picker: ' + e.message, 'error');
    }
  }

  async function onOtaFileSelected(inputEl) {
    const file = inputEl && inputEl.files && inputEl.files[0];
    const label = file ? `${file.name} (${Math.max(1, Math.round(file.size / 1024))} KB)` : 'No file selected';
    ['otaSelectedFile', 'adminOtaSelectedFile'].forEach(id => {
      const el = document.getElementById(id);
      if (el) el.textContent = label;
    });
    const statusMsg = file
      ? `Ready to flash: ${file.name} (${Math.max(1, Math.round(file.size / 1024))} KB). Tap Button 1 or Button 2.`
      : 'Choose a firmware action above while connected on Local AP/Wi-Fi.';
    ['otaStatusText', 'adminOtaStatusText'].forEach(id => {
      const el = document.getElementById(id);
      if (el) el.textContent = statusMsg;
    });
    if (file) {
      try {
        const hdr = new Uint8Array(await file.slice(0, 1).arrayBuffer());
        if (hdr.length > 0 && hdr[0] !== 0xE9) {
          toast('Warning: Selected file is NOT an ESP8266 .bin firmware (missing 0xE9 magic byte)!', 'warning');
          state._pendingOtaMode = null;
          return;
        }
      } catch (ignored) {}
      toast(`Selected ${file.name} (${Math.max(1, Math.round(file.size / 1024))} KB)`, 'info');
      const pending = state._pendingOtaMode;
      state._pendingOtaMode = null;
      if (pending === 'full_direct') {
        await otaUploadFullDirectAp();
      }
    } else {
      state._pendingOtaMode = null;
    }
  }

  async function setOtaPort500(enableFlag) {
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Admin access (Yash_Gajjar) required to change OTA Port 500', 'error');
      return;
    }
    const want = !!enableFlag;
    state.system.otaPort500Enabled = want;
    updateOtaPort500Ui();
    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('SET_OTA_PORT_500', { enabled: want });
      toast(`OTA Port 500 ${want ? 'ENABLED' : 'DISABLED'} via Cloud`, want ? 'success' : 'warning');
    } else {
      await sendLocalEspCommand('set_ota_port', { enabled: want });
      toast(`OTA Port 500 ${want ? 'ENABLED' : 'DISABLED'} on ESP8266 Flash`, want ? 'success' : 'warning');
    }
  }

  function setOtaAckBanner(kind, msg) {
    const el = document.getElementById('otaAckBanner');
    if (!el) return;
    if (kind === 'hide' || !msg) {
      el.style.display = 'none';
      el.className = 'ota-ack-banner';
      el.textContent = '';
      return;
    }
    el.style.display = 'block';
    el.className = 'ota-ack-banner' + (kind === 'error' ? ' is-error' : (kind === 'pending' ? ' is-pending' : ''));
    el.textContent = msg;
  }

  function openOtaRollbackDb() {
    return new Promise((resolve, reject) => {
      if (typeof indexedDB === 'undefined') {
        resolve(null);
        return;
      }
      try {
        const req = indexedDB.open('CyberRelayOtaDB', 1);
        req.onupgradeneeded = () => {
          const db = req.result;
          if (!db.objectStoreNames.contains('blobs')) db.createObjectStore('blobs');
        };
        req.onsuccess = () => resolve(req.result);
        req.onerror = () => resolve(null);
      } catch (e) {
        resolve(null);
      }
    });
  }

  async function dbPutOtaBlob(key, record) {
    const db = await openOtaRollbackDb();
    if (!db) return;
    try {
      await new Promise((res) => {
        const tx = db.transaction('blobs', 'readwrite');
        tx.objectStore('blobs').put(record, key);
        tx.oncomplete = () => res();
        tx.onerror = () => res();
      });
    } catch (ignored) {} finally {
      try { db.close(); } catch (e) {}
    }
  }

  async function dbGetOtaBlob(key) {
    const db = await openOtaRollbackDb();
    if (!db) return null;
    try {
      return await new Promise((res) => {
        const tx = db.transaction('blobs', 'readonly');
        const r = tx.objectStore('blobs').get(key);
        r.onsuccess = () => res(r.result || null);
        r.onerror = () => res(null);
      });
    } catch (ignored) {
      return null;
    } finally {
      try { db.close(); } catch (e) {}
    }
  }

  async function rotateRollbackBeforeFlash(newBuffer, newName) {
    try {
      const prevGood = await dbGetOtaBlob('last_good_fw');
      if (prevGood && prevGood.bytes && prevGood.bytes.byteLength >= 4096) {
        await dbPutOtaBlob('rollback_fw', prevGood);
      }
      if (newBuffer && newBuffer.byteLength >= 4096) {
        await dbPutOtaBlob('pending_fw', { name: newName, bytes: newBuffer.slice(0), savedAt: Date.now() });
      }
    } catch (ignored) {}
  }

  async function commitGoodOtaToCache(fwBytes, displayName) {
    if (!fwBytes || fwBytes.byteLength < 4096) return;
    await dbPutOtaBlob('last_good_fw', { name: displayName, bytes: fwBytes.slice(0), savedAt: Date.now() });
  }

  async function waitForEspRebootAck(baseHost, displayName) {
    setOtaAckBanner('pending', `⏳ ${displayName} flashed — waiting for ESP8266 reboot & live /api/ping ACK...`);
    await new Promise(r => setTimeout(r, 2800));
    if (typeof bindNativeLocalWifi === 'function') {
      bindNativeLocalWifi(true);
    }
    for (let attempt = 1; attempt <= 16; attempt++) {
      setOtaChunkProgress(16, 16, `Waiting for ESP8266 Post-Reboot ACK (${attempt}/16)...`);
      try {
        const ctrl = typeof AbortController !== 'undefined' ? new AbortController() : null;
        const tid = ctrl ? setTimeout(() => ctrl.abort(), 2200) : null;
        try {
          const res = await fetch(`${baseHost}/api/ping?ota_ack=${attempt}&t=${Date.now()}`, {
            cache: 'no-store',
            signal: ctrl ? ctrl.signal : undefined
          });
          if (res && res.ok) {
            const j = await res.json().catch(() => null);
            if (j && (j.pong === true || j.otaReady === true)) {
              const modeTxt = j.mode || 'READY';
              const heapTxt = j.heap || j.freeHeap || '--';
              const upTxt = j.uptimeSeconds !== undefined ? `${j.uptimeSeconds}s` : 'fresh boot';
              const ackMsg = `✅ FIRMWARE UPDATED SUCCESSFULLY — ACK Verified from ESP8266 (${displayName}) • Mode: ${modeTxt} • Heap: ${heapTxt} B • Uptime: ${upTxt}`;
              setOtaAckBanner('ok', ackMsg);
              setOtaChunkProgress(16, 16, `Verified Complete • ESP8266 Online (${modeTxt})`);
              ['otaStatusText', 'adminOtaStatusText'].forEach(id => {
                const el = document.getElementById(id);
                if (el) el.textContent = ackMsg;
              });
              toast('Firmware Updated & ESP8266 ACK Verified!', 'success');
              return true;
            }
          }
        } finally {
          if (tid) clearTimeout(tid);
        }
      } catch (ignored) {}
      await new Promise(r => setTimeout(r, 1500));
    }
    const failMsg = `⚠️ Firmware upload finished, but ESP8266 did not return reboot ACK within 25s. If unresponsive, verify power/Wi-Fi or use 4️⃣ Rollback Firmware.`;
    setOtaAckBanner('error', failMsg);
    toast('No ESP8266 post-reboot ACK yet — check Wi-Fi or use Rollback', 'warning');
    return false;
  }

  function setOtaChunkProgress(partIdx, totalParts, msg) {
    const wrap = document.getElementById('otaChunkProgressWrap');
    const fill = document.getElementById('otaChunkProgressFill');
    const lbl = document.getElementById('otaChunkProgressLabel');
    if (wrap) wrap.style.display = 'block';
    const pct = totalParts > 0 ? Math.max(0, Math.min(100, Math.round((partIdx / totalParts) * 100))) : 0;
    if (fill) fill.style.width = `${pct}%`;
    if (lbl) lbl.textContent = msg || `Part ${partIdx} / ${totalParts} (${pct}%)`;
  }

  function splitBytesIntoOtaParts(fwBytes, numParts = 16) {
    const total = fwBytes.byteLength;
    const align4 = (n) => (n + 3) & ~3;
    const chunkSize = Math.max(1024, align4(Math.ceil(total / numParts)));
    const parts = [];
    for (let off = 0; off < total; off += chunkSize) {
      parts.push(fwBytes.slice(off, Math.min(total, off + chunkSize)));
    }
    return parts;
  }

  async function probeOtaReceiver(baseHost) {
    const port500Origin = (() => {
      try {
        const u = new URL(baseHost);
        return `${u.protocol}//${u.hostname}:500`;
      } catch (e) {
        return baseHost;
      }
    })();
    const tryOrigin = async (origin) => {
      try {
        const ctrl = typeof AbortController !== 'undefined' ? new AbortController() : null;
        const tid = ctrl ? setTimeout(() => ctrl.abort(), 3000) : null;
        try {
          const r = await fetch(`${origin}/api/ota/status`, { cache: 'no-store', signal: ctrl ? ctrl.signal : undefined });
          if (r && r.ok) {
            const j = await r.json().catch(() => null);
            if (j && j.otaReady === true) return { origin, port500Origin, info: j };
          }
        } finally {
          if (tid) clearTimeout(tid);
        }
      } catch (ignored) {}
      return null;
    };
    const found = (await tryOrigin(baseHost)) || (await tryOrigin(port500Origin));
    return found || { origin: null, port500Origin, info: null };
  }

  async function flashOtaPayload(fwBytes, displayName = 'firmware.bin', options = {}) {
    const {
      transferMode = 'auto', // 'full_single' | 'chunks' | 'auto'
      prebuiltParts = null
    } = options;
    const statusEls = [document.getElementById('otaStatusText'), document.getElementById('adminOtaStatusText')].filter(Boolean);
    const setStatus = (txt) => statusEls.forEach(el => { el.textContent = txt; });
    const btns = [
      document.getElementById('btnUploadOta'),
      document.getElementById('btnOtaLocal16Parts'),
      document.getElementById('btnAutoChunkedOta'),
      document.getElementById('btnOtaRollback'),
      document.getElementById('btnAdminUploadOta')
    ].filter(Boolean);

    if (!fwBytes || fwBytes.byteLength < 4096) {
      toast('Firmware binary is too small or empty!', 'error');
      return false;
    }
    const magic = new Uint8Array(fwBytes, 0, 1)[0];
    if (magic !== 0xE9) {
      setStatus(`Invalid firmware (${displayName}): ESP8266 .bin must start with 0xE9 (got 0x${magic.toString(16)}).`);
      toast('Invalid ESP8266 .bin file (wrong header)!', 'error');
      return false;
    }
    if (!state.espHost) {
      toast('Connect to ESP8266 Local AP / LAN IP before OTA upload', 'error');
      return false;
    }

    await rotateRollbackBeforeFlash(fwBytes, displayName);
    setOtaAckBanner('pending', `Preparing ${displayName} (${Math.round(fwBytes.byteLength / 1024)} KB) for ESP8266 OTA...`);

    btns.forEach(b => { b.disabled = true; });
    if (typeof stopPolling === 'function') stopPolling();
    if (typeof bindNativeLocalWifi === 'function') {
      bindNativeLocalWifi(true);
      await new Promise(r => setTimeout(r, 220));
    }

    const baseHost = state.espHost.replace(/\/+$/, '');
    const probe = await probeOtaReceiver(baseHost);
    const chunkTargetOrigin = probe.origin;
    const port500Origin = probe.port500Origin;
    const useChunked = (transferMode === 'chunks') || (transferMode === 'auto' && !!chunkTargetOrigin);

    try {
      if (useChunked) {
        if (!chunkTargetOrigin) {
          throw new Error('16-Part Chunked OTA requires CyberRelay-OTA-Updater.bin (/api/ota/start) running on the ESP8266, or use Button 1 for single .bin Port 500 flash.');
        }
        const parts = (Array.isArray(prebuiltParts) && prebuiltParts.length >= 12)
          ? prebuiltParts
          : splitBytesIntoOtaParts(fwBytes, 16);
        const totalParts = parts.length;

        setOtaChunkProgress(0, totalParts, `Initializing ${totalParts}-Part OTA (${Math.round(fwBytes.byteLength / 1024)} KB)...`);
        setStatus(`Starting ${totalParts}-part chunked OTA on ${chunkTargetOrigin}...`);

        const startRes = await fetch(`${chunkTargetOrigin}/api/ota/start`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ totalParts, totalBytes: fwBytes.byteLength })
        });
        const startJson = await startRes.json().catch(() => ({}));
        if (!startRes.ok || !startJson.ok) {
          throw new Error(startJson.error || `OTA start rejected (HTTP ${startRes.status})`);
        }

        for (let idx = 0; idx < totalParts; idx++) {
          const partNum = idx + 1;
          setOtaChunkProgress(idx, totalParts, `Uploading Part ${partNum} / ${totalParts} (${Math.round((parts[idx].byteLength || parts[idx].size) / 1024)} KB)...`);
          setStatus(`Streaming Part ${partNum}/${totalParts} to ESP8266 AP...`);
          const fd = new FormData();
          fd.append('part', new Blob([parts[idx]], { type: 'application/octet-stream' }), `part_${String(partNum).padStart(2, '0')}.bin`);
          const partRes = await fetch(`${chunkTargetOrigin}/api/ota/part?index=${partNum}&total=${totalParts}`, {
            method: 'POST',
            body: fd
          });
          const partJson = await partRes.json().catch(() => ({}));
          if (!partRes.ok || !partJson.ok) {
            throw new Error(partJson.error || `Part ${partNum}/${totalParts} failed (HTTP ${partRes.status})`);
          }
          setOtaChunkProgress(partNum, totalParts, `Verified Part ${partNum} / ${totalParts} (${Math.round((partNum / totalParts) * 100)}%)`);
          // Brief breather so ESP8266 TCP/flash write drains cleanly
          await new Promise(r => setTimeout(r, 90));
        }

        setOtaChunkProgress(totalParts, totalParts, `All ${totalParts} parts uploaded — Verifying Flash & Rebooting...`);
        const finRes = await fetch(`${chunkTargetOrigin}/api/ota/finish`, { method: 'POST' });
        const finJson = await finRes.json().catch(() => ({}));
        if (!finRes.ok || !finJson.ok) {
          throw new Error(finJson.error || `OTA finalization failed (HTTP ${finRes.status})`);
        }
        await commitGoodOtaToCache(fwBytes, displayName);
        setStatus(`OTA ${totalParts}/${totalParts} Parts Flashed (3 Beeps OK)! Waiting for ESP8266 reboot ACK...`);
        toast(`16-Part OTA Flashed! Waiting for ESP reboot ACK...`, 'success');
        await waitForEspRebootAck(baseHost, displayName);
        return true;
      }

      // Direct full single .bin POST (/api/ota on Port 500 or Port 80)
      if (!chunkTargetOrigin && !state.system.otaPort500Enabled) {
        throw new Error('Main firmware has OTA disabled (ENABLE_OTA_SERVER=false) and Port 500 is OFF. Flash CyberRelay-OTA-Updater.bin via USB or enable Port 500.');
      }

      setOtaChunkProgress(4, 16, `Direct Full Upload: ${displayName} (${Math.max(1, Math.round(fwBytes.byteLength / 1024))} KB)...`);
      setStatus(`Direct Full .bin Uploading ${displayName} (${Math.max(1, Math.round(fwBytes.byteLength / 1024))} KB)...`);

      const postFirmware = async (url) => {
        const fd = new FormData();
        fd.append('firmware', new Blob([fwBytes], { type: 'application/octet-stream' }), displayName);
        const ctrl = typeof AbortController !== 'undefined' ? new AbortController() : null;
        const tid = ctrl ? setTimeout(() => ctrl.abort(), 55000) : null;
        try {
          return await fetch(url, { method: 'POST', body: fd, signal: ctrl ? ctrl.signal : undefined });
        } finally {
          if (tid) clearTimeout(tid);
        }
      };

      const targetOrder = chunkTargetOrigin
        ? [`${chunkTargetOrigin}/api/ota`, `${baseHost}/api/ota`]
        : [`${port500Origin}/api/ota`, `${baseHost}/api/ota`];
      let res = null;
      for (const u of targetOrder) {
        try {
          res = await postFirmware(u);
          if (res && (res.ok || res.status === 403)) break;
        } catch (ignored) {}
      }

      if (res && res.ok) {
        await commitGoodOtaToCache(fwBytes, displayName);
        setOtaChunkProgress(16, 16, 'Direct Upload Complete — 3 Crisp Beeps! Waiting for ACK...');
        setStatus('Direct Full .bin Flashed OK (3 Beeps)! Waiting for ESP8266 reboot ACK...');
        toast('Full .bin Flashed! Waiting for ESP reboot ACK...', 'success');
        await waitForEspRebootAck(baseHost, displayName);
        return true;
      }

      const raw = res ? await res.text() : 'No response from ESP AP';
      let detail = raw;
      try {
        const parsed = JSON.parse(raw);
        detail = parsed.error || parsed.message || raw;
      } catch (ignored) {}
      throw new Error(detail || `HTTP ${res ? res.status : 'ERR'}`);
    } catch (e) {
      setOtaChunkProgress(0, 16, `OTA Failed: ${e.message}`);
      setOtaAckBanner('error', `❌ OTA Failed: ${e.message}. Use 4️⃣ Rollback Firmware if ESP needs recovery.`);
      setStatus(`OTA Error: ${e.message}`);
      toast('OTA Failed: ' + e.message, 'error');
      return false;
    } finally {
      btns.forEach(b => { b.disabled = false; });
      updateOtaPort500Ui();
      if (state.currentUser && typeof startPolling === 'function') {
        setTimeout(() => startPolling(), 1500);
      }
    }
  }

  // Button 1: Direct Full .bin Upload via Local AP
  async function otaUploadFullDirectAp() {
    const fileEl = document.getElementById('otaBinFile');
    const file = fileEl && fileEl.files && fileEl.files[0];
    if (!file) {
      state._pendingOtaMode = 'full_direct';
      toast('Choose the compiled full .bin file to upload directly to ESP AP', 'info');
      triggerOtaFilePicker();
      return;
    }
    try {
      const fwBytes = await file.arrayBuffer();
      await flashOtaPayload(fwBytes, file.name || 'firmware.bin', { transferMode: 'full_direct' });
    } catch (readErr) {
      toast('Failed to read .bin file: ' + readErr.message, 'error');
    }
  }

  async function uploadOtaFirmware() {
    await otaUploadFullDirectAp();
  }

  // Button 2: Select & Upload all 16 local parts (part_01..part_16) OR split a picked .bin on Local AP
  function otaSelectAndUpload16Parts() {
    const partsEl = document.getElementById('otaPartsFiles');
    if (partsEl) {
      try {
        partsEl.disabled = false;
        partsEl.value = '';
        partsEl.click();
        return;
      } catch (e) {
        toast('Multi-part picker error: ' + e.message, 'error');
      }
    }
    otaUploadFullDirectAp();
  }

  async function onOtaPartsSelected(inputEl) {
    const files = Array.from((inputEl && inputEl.files) || []);
    if (!files.length) return;
    const statusEls = [document.getElementById('otaStatusText'), document.getElementById('adminOtaStatusText')].filter(Boolean);
    const setStatus = (txt) => statusEls.forEach(el => { el.textContent = txt; });

    files.sort((a, b) => a.name.localeCompare(b.name, undefined, { numeric: true, sensitivity: 'base' }));

    try {
      if (files.length === 1) {
        // User picked 1 full .bin -> split locally into 16 parts & stream over AP
        const buf = await files[0].arrayBuffer();
        const parts = splitBytesIntoOtaParts(buf, 16);
        setStatus(`Split ${files[0].name} into ${parts.length} local parts. Flashing via AP...`);
        await flashOtaPayload(buf, files[0].name, { transferMode: 'chunks', prebuiltParts: parts });
        return;
      }

      if (files.length < 12 || files.length > 24) {
        toast(`Selected ${files.length} files. Please select all 12–24 parts (e.g., 16 part_XX.bin files) or 1 full .bin.`, 'warning');
        setStatus(`Expected 12–24 local part files (selected ${files.length}).`);
        return;
      }

      const partBuffers = [];
      let totalLen = 0;
      setOtaChunkProgress(0, files.length, `Reading ${files.length} local part files...`);
      for (let i = 0; i < files.length; i++) {
        const ab = await files[i].arrayBuffer();
        partBuffers.push(ab);
        totalLen += ab.byteLength;
      }
      const fullArr = new Uint8Array(totalLen);
      let off = 0;
      for (const ab of partBuffers) {
        fullArr.set(new Uint8Array(ab), off);
        off += ab.byteLength;
      }
      setStatus(`Loaded ${files.length} local parts (${Math.round(totalLen / 1024)} KB). Uploading sequentially to AP...`);
      await flashOtaPayload(fullArr.buffer, `${files.length}-Local-Parts.bin`, { transferMode: 'chunks', prebuiltParts: partBuffers });
    } catch (err) {
      setStatus(`Local 16-part read failed: ${err.message}`);
      toast('Error reading local part files: ' + err.message, 'error');
    }
  }

  async function sha256Hex(arrayBuffer) {
    try {
      if (typeof crypto !== 'undefined' && crypto.subtle) {
        const hashBuf = await crypto.subtle.digest('SHA-256', arrayBuffer);
        return Array.from(new Uint8Array(hashBuf)).map(b => b.toString(16).padStart(2, '0')).join('');
      }
    } catch (ignored) {}
    return '';
  }

  // Button 3: Auto-download slowly from GitHub 16 URLs (with retries & SHA-256), flash via AP, & ACK user page
  async function autoChunkedOtaFromServer() {
    const statusEls = [document.getElementById('otaStatusText'), document.getElementById('adminOtaStatusText')].filter(Boolean);
    const setStatus = (txt) => statusEls.forEach(el => { el.textContent = txt; });
    const btn3 = document.getElementById('btnAutoChunkedOta');
    if (btn3) btn3.disabled = true;

    setOtaAckBanner('pending', '☁️ Fetching 16-part OTA manifest & parts slowly from GitHub...');
    setOtaChunkProgress(0, 16, 'Connecting to GitHub 16-part repository...');
    setStatus('Connecting to GitHub 16-URL OTA feed (temporarily using Internet route for download)...');

    // Temporarily release Android AP force-bind during GitHub download if cellular/Wi-Fi Internet is active
    if (typeof bindNativeLocalWifi === 'function') {
      bindNativeLocalWifi(false);
      await new Promise(r => setTimeout(r, 200));
    }

    const candidates = [
      'https://raw.githubusercontent.com/YashGajjar7017/RTOS-Esp8266-Relay-Management/main/ota_parts'
    ];
    if (state.vercelUrl && state.vercelUrl.startsWith('http')) {
      candidates.push(`${state.vercelUrl.replace(/\/+$/, '')}/ota_parts`);
    }
    if (typeof window !== 'undefined' && window.location && window.location.protocol && window.location.protocol.startsWith('http')) {
      candidates.push(`${window.location.origin.replace(/\/+$/, '')}/ota_parts`);
    }
    candidates.push('https://rtos-esp-8266-relay-management.vercel.app/ota_parts');

    let manifest = null;
    let chosenBase = null;
    for (const base of candidates) {
      try {
        const res = await fetch(`${base}/manifest.json?t=${Date.now()}`, { cache: 'no-store' });
        if (res && res.ok) {
          const j = await res.json();
          if (j && Array.isArray(j.parts) && j.parts.length >= 12) {
            manifest = j;
            chosenBase = base;
            break;
          }
        }
      } catch (ignored) {}
    }

    if (!manifest || !chosenBase) {
      if (btn3) btn3.disabled = false;
      const errMsg = 'Unable to reach GitHub 16-URL manifest.json. Ensure phone has Internet during download phase.';
      setOtaAckBanner('error', `❌ ${errMsg}`);
      setStatus(errMsg);
      toast('GitHub 16-URL OTA manifest unreachable', 'error');
      return;
    }

    const totalParts = manifest.parts.length;
    const partBlobs = [];
    let totalLen = 0;

    try {
      for (let i = 0; i < totalParts; i++) {
        const meta = manifest.parts[i];
        const partUrl = `${chosenBase}/${meta.file}?t=${Date.now()}`;
        setOtaChunkProgress(i, totalParts, `GitHub Slow Download: Part ${i + 1} / ${totalParts} (${meta.file})...`);
        setStatus(`Downloading Part ${i + 1}/${totalParts} (${meta.file}) from ${chosenBase.includes('github') ? 'GitHub' : 'Vercel'}...`);

        let buf = null;
        let lastErr = null;
        for (let retry = 0; retry < 3; retry++) {
          try {
            const pRes = await fetch(partUrl, { cache: 'no-store' });
            if (!pRes.ok) throw new Error(`HTTP ${pRes.status}`);
            const ab = await pRes.arrayBuffer();
            if (meta.sha256) {
              const hex = await sha256Hex(ab);
              if (hex && hex.toLowerCase() !== meta.sha256.toLowerCase()) {
                throw new Error(`SHA-256 mismatch on ${meta.file}`);
              }
            }
            buf = ab;
            break;
          } catch (rErr) {
            lastErr = rErr;
            await new Promise(r => setTimeout(r, 400));
          }
        }
        if (!buf) throw lastErr || new Error(`Failed to fetch ${meta.file}`);
        partBlobs.push(buf);
        totalLen += buf.byteLength;
        // Controlled slow pacing between GitHub URL requests so mobile links don't drop
        await new Promise(r => setTimeout(r, 180));
      }

      const fullArr = new Uint8Array(totalLen);
      let offset = 0;
      for (const ab of partBlobs) {
        fullArr.set(new Uint8Array(ab), offset);
        offset += ab.byteLength;
      }

      if (manifest.sha256) {
        const fullHex = await sha256Hex(fullArr.buffer);
        if (fullHex && fullHex.toLowerCase() !== manifest.sha256.toLowerCase()) {
          throw new Error('Assembled 16-part firmware failed SHA-256 integrity verification');
        }
      }

      await dbPutOtaBlob('staged_github_fw', { name: `AetherVolt-v${manifest.version || '3.2.5'}.bin`, bytes: fullArr.buffer.slice(0), savedAt: Date.now() });
      setStatus(`Downloaded & SHA-256 verified all ${totalParts} GitHub parts (${Math.round(totalLen / 1024)} KB). Flashing to ESP8266 AP...`);
      await flashOtaPayload(fullArr.buffer, `GitHub-v${manifest.version || '3.2.5'}.bin`, {
        transferMode: 'chunks',
        prebuiltParts: partBlobs
      });
    } catch (dlErr) {
      if (btn3) btn3.disabled = false;
      setOtaChunkProgress(0, totalParts, `GitHub Download Failed: ${dlErr.message}`);
      setOtaAckBanner('error', `❌ GitHub 16-URL OTA Error: ${dlErr.message}`);
      setStatus(`GitHub 16-URL Download Error: ${dlErr.message}`);
      toast('GitHub 16-URL OTA Failed: ' + dlErr.message, 'error');
    }
  }

  // Button 4: Rollback firmware from ESP LittleFS snapshot (/api/ota/rollback) or IndexedDB backup
  async function rollbackOtaFirmware() {
    const statusEls = [document.getElementById('otaStatusText'), document.getElementById('adminOtaStatusText')].filter(Boolean);
    const setStatus = (txt) => statusEls.forEach(el => { el.textContent = txt; });
    if (!state.espHost) {
      toast('Connect to ESP8266 Local AP / LAN IP to run Firmware Rollback', 'error');
      return;
    }

    const baseHost = state.espHost.replace(/\/+$/, '');
    if (typeof bindNativeLocalWifi === 'function') {
      bindNativeLocalWifi(true);
      await new Promise(r => setTimeout(r, 180));
    }

    setOtaAckBanner('pending', '↩️ Checking ESP8266 LittleFS & App cache for Rollback firmware...');
    setOtaChunkProgress(2, 16, 'Checking ESP8266 /api/ota/rollback snapshot...');

    const probe = await probeOtaReceiver(baseHost);
    if (probe.origin && probe.info && probe.info.hasRollback) {
      if (!confirm(`Restore previous ESP8266 firmware snapshot stored in LittleFS (${Math.round((probe.info.rollbackBytes || 0) / 1024)} KB)?`)) {
        setOtaAckBanner('hide', '');
        return;
      }
      setStatus('Executing ESP8266 LittleFS Rollback (/api/ota/rollback)...');
      setOtaChunkProgress(8, 16, 'Flashing LittleFS /ota_rollback.bin on ESP8266...');
      try {
        const res = await fetch(`${probe.origin}/api/ota/rollback`, { method: 'POST' });
        const j = await res.json().catch(() => ({}));
        if (!res.ok || !j.ok) {
          throw new Error(j.error || `Rollback rejected (HTTP ${res.status})`);
        }
        setOtaChunkProgress(16, 16, 'ESP LittleFS Rollback OK (3 Beeps)! Waiting for reboot ACK...');
        setStatus('ESP LittleFS Rollback Restored! Waiting for reboot ACK...');
        toast('ESP8266 Rollback Flashed! Verifying reboot...', 'success');
        await waitForEspRebootAck(baseHost, 'ESP-LittleFS-Rollback.bin');
        return;
      } catch (rbErr) {
        setStatus(`ESP LittleFS Rollback error: ${rbErr.message}. Trying App backup cache...`);
      }
    }

    // Fallback to IndexedDB cached prior firmware (`rollback_fw` -> `last_good_fw`)
    const cachedRollback = (await dbGetOtaBlob('rollback_fw')) || (await dbGetOtaBlob('last_good_fw'));
    if (cachedRollback && cachedRollback.bytes && cachedRollback.bytes.byteLength >= 4096) {
      if (!confirm(`No ESP LittleFS snapshot found. Restore App's cached backup "${cachedRollback.name}" (${Math.round(cachedRollback.bytes.byteLength / 1024)} KB)?`)) {
        setOtaAckBanner('hide', '');
        return;
      }
      setStatus(`Restoring cached backup "${cachedRollback.name}" to ESP8266...`);
      await flashOtaPayload(cachedRollback.bytes, `Rollback-${cachedRollback.name}`, { transferMode: 'auto' });
      return;
    }

    // Last resort recovery: offer GitHub known-good baseline restore
    setOtaAckBanner('error', '❌ No ESP LittleFS or App rollback binary found locally. Select a known-good .bin or use Button 3 (GitHub 16-URL restore) with Internet.');
    setStatus('No local rollback binary available. Select a known-good .bin or use GitHub 16-URL Auto Update.');
    toast('No local rollback snapshot found yet (a backup is saved automatically after your first flash)', 'warning');
  }

  async function fetchModbusSnapshot(silent = false) {
    const tbody = document.getElementById('modbusTableBody');
    const summaryEl = document.getElementById('modbusCoilsSummary');
    const hintEl = document.getElementById('modbusEndpointHint');
    if (state.connectionMode !== 'local') {
      if (!silent) toast('Switch to Local AP mode to query ESP8266 Modbus TCP Port 81 registers directly', 'info');
      return;
    }
    const baseHost = (state.espHost || 'http://192.168.4.1').replace(/\/+$/, '');
    try {
      const hostOnly = (() => { try { return new URL(baseHost).hostname; } catch (e) { return '192.168.4.1'; } })();
      const res = await fetch(`${baseHost}/api/modbus`, { cache: 'no-store' });
      if (!res.ok) throw new Error(`HTTP ${res.status}`);
      const mb = await res.json();
      if (hintEl) hintEl.textContent = `Host: ${hostOnly}:${mb.port || 81} • Slave ID: ${mb.slaveId || 1} • ${mb.protocol || 'Modbus TCP'}`;
      if (summaryEl && mb.coils && mb.discreteInputs) {
        const c = mb.coils;
        const d = mb.discreteInputs;
        summaryEl.innerHTML = `<strong>Coils:</strong> R1=${c['0_relay1'] ? 'ON' : 'OFF'}, R2=${c['1_relay2'] ? 'ON' : 'OFF'}, OTA500=${c['4_otaPort500'] ? 'ON' : 'OFF'}, Sun=${c['6_sundaySched'] ? '1' : '0'}, Auto=${c['7_autoSched'] ? '1' : '0'}, Rst=${c['10_restartEsp'] ? '1' : '0'}, Off=${c['11_shutdownEsp'] ? '1' : '0'}<br><strong>Discrete:</strong> Touch=${d['1_touchAllowed'] ? '1' : '0'}, Sync=${d['2_timeSynced'] ? '1' : '0'}, NTP=${d['3_ntpVerified'] ? '1' : '0'}, WiFi=${d['4_wifiStaConnected'] ? '1' : '0'}, MQTT=${d['5_mqttConnected'] ? '1' : '0'}`;
      }
      if (tbody && Array.isArray(mb.registers)) {
        tbody.innerHTML = mb.registers.map(reg => `
          <tr>
            <td><strong>${reg.addr}</strong></td>
            <td><code>${escapeHtml(reg.name)}</code> ${reg.rw ? '<span style="color:#34d399; font-weight:700;">[RW]</span>' : ''}</td>
            <td><strong>${reg.val}</strong></td>
            <td>${escapeHtml(reg.unit || '')}</td>
          </tr>
        `).join('');
      }
      if (!silent) toast(`Modbus TCP Port ${mb.port || 81} registers refreshed (${mb.registers?.length || 0} regs)`, 'success');
    } catch (e) {
      if (!silent) toast('Modbus snapshot error: ' + e.message, 'error');
    }
  }

  async function writeModbusCmd(type, addr, value, confirmMsg = '') {
    if (state.connectionMode !== 'local') {
      toast('Switch to Local AP mode to write ESP8266 Modbus registers directly', 'warning');
      return false;
    }
    if (confirmMsg && !window.confirm(confirmMsg)) {
      return false;
    }
    if (typeof bindNativeLocalWifi === 'function') bindNativeLocalWifi(true);
    const baseHost = (state.espHost || 'http://192.168.4.1').replace(/\/+$/, '');
    try {
      const res = await fetch(`${baseHost}/api/modbus/write`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ type, addr: parseInt(addr, 10) || 0, value: parseInt(value, 10) || 0 })
      });
      const data = await res.json().catch(() => ({}));
      if (!res.ok || data.success === false) {
        toast(`Modbus write failed: ${data.message || 'HTTP ' + res.status}`, 'error');
        return false;
      }
      toast(`Modbus ${type === 'coil' ? 'Coil' : 'Reg'} ${addr} = ${value}: ${data.message || 'OK'}`, 'success');
      if (!((type === 'reg' && (addr === 25 || addr === 26 || (addr === 31 && (value === 6 || value === 7)))) ||
            (type === 'coil' && (addr === 10 || addr === 11)))) {
        setTimeout(() => { fetchModbusSnapshot(true); fetchStatus(); }, 250);
      }
      return true;
    } catch (e) {
      toast('Modbus write error: ' + e.message, 'error');
      return false;
    }
  }

  function submitCustomModbusWrite() {
    const type = document.getElementById('mbWriteType')?.value || 'reg';
    const addr = parseInt(document.getElementById('mbWriteAddr')?.value || '0', 10);
    const val = parseInt(document.getElementById('mbWriteVal')?.value || '0', 10);
    const isPowerOp = (type === 'reg' && (addr === 25 || addr === 26 || (addr === 31 && (val === 6 || val === 7)))) ||
                      (type === 'coil' && (addr === 10 || addr === 11) && val !== 0);
    const msg = isPowerOp ? `Confirm power control write (${type} ${addr} = ${val}) on ESP8266?` : '';
    writeModbusCmd(type, addr, val, msg);
  }

  async function testOtaBeeps(isOk) {
    const act = isOk ? 'test_ota_ok' : 'test_ota_fail';
    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand(isOk ? 'TEST_OTA_OK' : 'TEST_OTA_FAIL');
      toast(isOk ? 'OTA OK 3-beep signal sent' : 'OTA FAIL 2-long-beep signal sent', 'info');
    } else {
      await sendLocalEspCommand(act);
      toast(isOk ? 'Playing OTA OK 3 crisp beeps on D8' : 'Playing OTA FAIL 2 long beeps on D8', isOk ? 'success' : 'warning');
    }
  }

  function hydrateWidgetStudioForm() {
    const cfg = state.widgetConfig || {};
    const t = document.getElementById('inputWidgetTitle');
    const ms = document.getElementById('selectWStudioMetric');
    const cStart = document.getElementById('chkWStart');
    const cSync = document.getElementById('chkWSync');
    const cSil = document.getElementById('chkWSilence');
    if (t) t.value = cfg.title || 'CYBER-RELAY EV RTOS';
    if (ms) ms.value = state.widgetMetric || 'all_4x4';
    if (cStart) cStart.checked = cfg.showStart !== false;
    if (cSync) cSync.checked = cfg.showSync !== false;
    if (cSil) cSil.checked = cfg.showSilence !== false;
  }

  function saveCustomWidgetStudio() {
    const cfg = {
      title: (document.getElementById('inputWidgetTitle')?.value || 'CYBER-RELAY EV RTOS').trim(),
      showStart: !!document.getElementById('chkWStart')?.checked,
      showSync: !!document.getElementById('chkWSync')?.checked,
      showSilence: !!document.getElementById('chkWSilence')?.checked,
      preferredType: state.widgetSize || '4x4'
    };
    const metricVal = document.getElementById('selectWStudioMetric')?.value || state.widgetMetric || 'all_4x4';
    state.widgetConfig = cfg;
    try { localStorage.setItem('cyberrelay_widget_config', JSON.stringify(cfg)); } catch (e) {}
    setWidgetMetric(metricVal);
    if (window.AndroidNative && typeof window.AndroidNative.saveWidgetConfig === 'function') {
      try { window.AndroidNative.saveWidgetConfig(JSON.stringify(cfg)); } catch (e) {}
    }
    state._lastWidgetSyncSig = '';
    update4x4WidgetUI();
    toast('Widget Studio customization saved & pushed to Home Screen widgets!', 'success');
  }

  function pinAndroidWidget(widgetType) {
    if (window.AndroidNative && typeof window.AndroidNative.requestPinWidget === 'function') {
      try {
        const ok = window.AndroidNative.requestPinWidget(widgetType);
        if (ok) {
          toast(`Home Screen pin prompt opened for CyberRelay ${widgetType} widget!`, 'success');
          return;
        }
      } catch (e) {}
    }
    toast(`Long-press your Android Home Screen → Widgets → CyberRelay ${widgetType}`, 'info');
  }

  // ---------------------------------------------------------------------------
  // FORGOT PASSWORD MODAL
  // ---------------------------------------------------------------------------
  function openForgotPasswordModal() {
    const m = document.getElementById('forgotPasswordModal');
    if (m) m.classList.remove('hidden');
  }

  function closeForgotPasswordModal() {
    const m = document.getElementById('forgotPasswordModal');
    if (m) m.classList.add('hidden');
  }

  function onResetUserChange() {
    const sel = document.getElementById('resetTargetUser');
    const keyRow = document.getElementById('resetKeyRow');
    if (!sel || !keyRow) return;
    keyRow.style.display = sel.value ? 'block' : 'none';
  }

  async function submitForgotPassword() {
    if (!checkLocalWifiBeforeAction('Reset Password')) return;
    const target = document.getElementById('resetTargetUser')?.value;
    const key = (document.getElementById('resetAuthKey')?.value || document.getElementById('resetRecoveryKey')?.value || '').trim();
    const newPw = document.getElementById('resetNewPassword')?.value?.trim();
    const confirmPw = document.getElementById('resetConfirmPassword')?.value?.trim();
    if (!target || !key || !newPw) { toast('All fields required', 'error'); return; }
    if (confirmPw && newPw !== confirmPw) { toast('Passwords do not match', 'error'); return; }
    if (newPw.length < 4) { toast('Password must be at least 4 characters', 'error'); return; }

    const url = `${state.espHost.replace(/\/+$/, '')}/api/auth/reset_password`;
    try {
      const res = await fetch(url, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ username: target, recoveryKey: key, newPassword: newPw })
      });
      const data = await res.json();
      if (!res.ok) throw new Error(data.message || 'Reset failed');
      toast('Password reset successful', 'success');
      closeForgotPasswordModal();
    } catch (e) {
      toast('Reset failed: ' + e.message, 'error');
    }
  }


  // ---------------------------------------------------------------------------
  // SIMULATED ACTION (FOR DEMO / OFFLINE MODE)
  // ---------------------------------------------------------------------------
  function handleSimulatedAction(action) {
    if (action === 'trigger') {
      if (state.system.mode !== 'IDLE') {
        toast('Cannot trigger: System is not IDLE', 'error'); return;
      }
      state.system.mode = 'RELAY_ON';
      state.system.relayActive = true;
      state.system.lockoutActive = false;
      state.system.onRemainingSec = state.system.totalOnSec || state.config.onHours * 3600;
      toast('Simulated: Relay ACTIVATED', 'success');
    } else if (action === 'cancel') {
      state.system.mode = 'LOCKOUT';
      state.system.relayActive = false;
      state.system.lockoutActive = true;
      state.system.lockoutRemainingSec = state.system.totalLockoutSec || state.config.lockoutDays * 86400;
      toast('Simulated: Relay cancelled → LOCKOUT', 'info');
    } else if (action === 'reset_lockout') {
      state.system.mode = 'IDLE';
      state.system.lockoutActive = false;
      state.system.lockoutRemainingSec = 0;
      toast('Simulated: Lockout RESET → IDLE', 'success');
    }
    updateUI();
  }

  // ---------------------------------------------------------------------------
  // CONNECTION ACKNOWLEDGE (3-BEEP CHIME) & WIRELESS LOGS
  // ---------------------------------------------------------------------------
  function renderAcknowledgeView() {
    const badge = document.getElementById('ackVerifiedBadge');
    const navBadge = document.getElementById('navAckBadge');
    const title = document.getElementById('ackBannerStatusTitle');
    const sub = document.getElementById('ackBannerStatusSub');

    // Stage 1: Boot & Restart
    const s1Desc = document.getElementById('ackStep1Desc');
    const s1Detail = document.getElementById('ackStep1Detail');
    if (s1Desc) s1Desc.textContent = `Boot Reason: ${state.ack.bootReason || 'Power On'}`;
    if (s1Detail) s1Detail.textContent = `Uptime: ${formatSeconds(state.system.uptimeSeconds || 0)} // RAM: ${state.system.freeHeap || 28000}B`;

    // Stage 2: SoftAP & Wi-Fi Network
    const s2Desc = document.getElementById('ackStep2Desc');
    const s2Detail = document.getElementById('ackStep2Detail');
    if (s2Desc) s2Desc.textContent = `SoftAP: ${state.ack.softApSsid || 'Xenithra_Tech_Wifi'} (${state.ack.softApIp || '192.168.4.1'})`;
    if (s2Detail) {
      if (state.ack.wifiConnected && state.ack.staIp && state.ack.staIp !== '0.0.0.0') {
        s2Detail.textContent = `Station: Connected (${state.ack.staIp}) ${state.wifiRssi ? state.wifiRssi + 'dBm' : ''}`;
      } else {
        s2Detail.textContent = 'Station: Standalone AP Mode';
      }
    }

    // Stage 3: Firebase Cloud Handshake
    const s3Desc = document.getElementById('ackStep3Desc');
    const s3Detail = document.getElementById('ackStep3Detail');
    const isCloudSynced = state.connected && (state.connectionMode === 'cloud' || state.ack.verified);
    if (s3Desc) s3Desc.textContent = isCloudSynced ? 'Realtime Stream Active' : (state.connected ? 'Local AP Direct Link' : 'Offline / Awaiting Connection');
    if (s3Detail) s3Detail.textContent = state.ack.verified ? 'Handshake Verified (3 Beeps Sounded)' : 'Pending 3-Beep Chime Handshake';

    if (badge) {
      badge.textContent = state.ack.verified ? 'ACK VERIFIED (3-BEEP)' : (state.connected ? 'CONNECTED (READY)' : 'AWAITING LINK');
      badge.className = 'state-badge ' + (state.ack.verified ? 'badge-active' : (state.connected ? 'badge-lockout' : 'badge-idle'));
    }
    if (navBadge) {
      navBadge.textContent = state.ack.verified ? '3x ACK' : 'READY';
    }
    if (title && sub) {
      if (state.ack.verified) {
        title.textContent = 'Handshake Acknowledged & Verified (3 Beeps Sounded)';
        sub.textContent = 'Device connected to Wi-Fi and confirmed realtime synchronization with cloud.';
      } else {
        title.textContent = 'Connection Handshake Ready';
        sub.textContent = 'Press the button below to verify Wi-Fi + Firebase pipeline and sound the 3-beep buzzer.';
      }
    }

    // Render Wireless & Device System Logs
    renderSystemLogs();
  }

  function renderSystemLogs() {
    const list = document.getElementById('systemLogsList');
    if (!list) return;

    if (state.connectionMode !== 'local') {
      list.innerHTML = '<div class="terminal-line" style="color:var(--accent-amber); padding:10px;">🔒 Hardware Serial Output is restricted to <strong>Local AP Mode</strong> only (not streamed over Cloud).</div>';
      return;
    }

    if (!state.systemLogs || state.systemLogs.length === 0) {
      list.innerHTML = '<div class="terminal-line" style="color:var(--text-muted); padding:8px;">No wireless hardware logs yet. Connect to device to pull system traces.</div>';
      return;
    }

    list.innerHTML = state.systemLogs.map(l => {
      let tagClass = '';
      const tag = (l.tag || '').toUpperCase();
      if (tag.includes('BOOT') || tag.includes('RESTART')) tagClass = 'tag-boot';
      else if (tag.includes('WIFI') || tag.includes('AP')) tagClass = 'tag-wifi';
      else if (tag.includes('ACK')) tagClass = 'tag-ack';
      else if (tag.includes('CLOUD')) tagClass = 'tag-cloud';

      return `
        <div class="syslog-row">
          <span class="syslog-uptime">+${formatSeconds(l.uptime || 0)}</span>
          <span class="syslog-tag ${tagClass}">${escapeHtml(l.tag || 'SYS')}</span>
          <span class="syslog-msg">${escapeHtml(l.msg || '')}</span>
        </div>
      `;
    }).join('');
    list.scrollTop = list.scrollHeight;
  }

  async function triggerAckHandshake() {
    toast('Verifying Wi-Fi + Firebase connection & triggering 3-beep buzzer...', 'info');
    vibrate([40, 60, 40, 60, 40]);

    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('CHECK_ACK', {});
      toast('ACK command dispatched via Firebase Cloud! Listen for 3 beeps.', 'success');
      state.ack.verified = true;
      renderAcknowledgeView();
    } else {
      const url = `${state.espHost.replace(/\/+$/, '')}/api/control`;
      try {
        const res = await fetch(url, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({
            action: 'check_ack',
            userRole: state.currentUser ? state.currentUser.role : ''
          })
        });
        const data = await res.json();
        if (!res.ok) throw new Error(data.message || 'Failed');
        toast('3-Beep ACK Handshake Verified on ESP8266!', 'success');
        state.ack.verified = true;
        fetchStatus();
      } catch (e) {
        toast('Could not verify handshake: ' + e.message, 'error');
      }
    }
  }

  // ---------------------------------------------------------------------------
  // UI UPDATE ENGINE
  // ---------------------------------------------------------------------------
  function updateUI() {
    updateConnectionStatus();
    updateUserProfile();
    updateOperationalState();
    updateRadialGauge();
    updateExtraTimeBankUI();
    updateOlaEnergyUI();
    update4x4WidgetUI();
    updateHardwareTiles();
    updateActionButtons();
    updateAnalyticsDisplay();
    updateSidebarBadges();
    updateDiagnosticsDisplay();
    renderRelayTabs();
    if (state.activeView === 'settings') renderSettingsRelayCards();
    updateRelayChannelHeader();
    if (state.activeView === 'acknowledge') renderAcknowledgeView();
    else if (state.connectionMode === 'cloud') renderSystemLogs();
    if (state.activeView === 'console') renderLiveConsole();
    updateConsoleBadges();
  }

  function updateExtraTimeBankUI() {
    const card = document.getElementById('extraTimeBankCard');
    if (!card) return;

    const bank = state.extraBank || { remainingSec: 0, totalSec: 0 };
    const remSec = Math.max(0, parseInt(bank.remainingSec || 0, 10));
    const totSec = Math.max(remSec, parseInt(bank.totalSec || 0, 10));

    if (remSec <= 0) {
      card.style.display = 'none';
      return;
    }
    card.style.display = 'block';

    const hrs = Math.floor(remSec / 3600);
    const mins = Math.floor((remSec % 3600) / 60);
    const secs = remSec % 60;
    const pad = (n) => String(n).padStart(2, '0');

    const timerEl = document.getElementById('extraBankTimerDisplay');
    const badgeEl = document.getElementById('extraBankStatusBadge');
    const metaEl = document.getElementById('extraBankGrantedMeta');
    const offEl = document.getElementById('extraBankOfflineMeta');
    const barEl = document.getElementById('extraBankProgressBar');
    const btnStart = document.getElementById('btnStartExtraBank');
    const btnPause = document.getElementById('btnPauseExtraBank');

    const isRunningExtra = (state.system.mode === 'RELAY_ON' && state.system.isExtraTimeSession);
    const role = state.currentUser ? state.currentUser.role : 'guest_analytics';

    if (timerEl) timerEl.textContent = `${pad(hrs)}h : ${pad(mins)}m : ${pad(secs)}s`;
    if (badgeEl) {
      badgeEl.textContent = isRunningExtra ? 'RUNNING NOW' : 'READY IN BANK';
      badgeEl.className = 'state-badge ' + (isRunningExtra ? 'badge-on' : 'badge-active');
    }
    if (metaEl) {
      metaEl.textContent = `Granted by: ${bank.grantedBy || 'Yash_Gajjar'} (${bank.reason || 'Out of Battery'})`;
    }
    if (offEl) {
      offEl.textContent = !state.connected
        ? '📴 Offline Cached on Phone & ESP Flash — D2 Touch Works Offline'
        : '💾 Synced on ESP Flash & App — Stop early anytime to save remaining hrs';
    }
    if (barEl) {
      const pct = totSec > 0 ? Math.min(100, Math.max(2, (remSec / totSec) * 100)) : 100;
      barEl.style.width = `${pct.toFixed(1)}%`;
    }
    if (btnStart) {
      // Keep single clean primary Start button above (no duplicate 2nd green button in Extra Bank card)
      btnStart.style.display = 'none';
      btnStart.disabled = (role === 'guest_analytics');
    }
    if (btnPause) {
      btnPause.style.display = (isRunningExtra && role !== 'guest_analytics') ? 'inline-flex' : 'none';
    }
    const adminCtrl = document.getElementById('extraBankAdminControls');
    if (adminCtrl) {
      adminCtrl.style.display = (role === 'admin') ? 'block' : 'none';
    }
  }

  // Req 7: 4x4 App Extension Widget & Dropdown Selector Logic + Native Bridge Sync
  function setWidgetMetric(metric, silent) {
    const allowed = ['all_4x4', 'countdown', 'extra_bank', 'ola_energy', 'esp_va', 'power_va', 'hardware_d2'];
    const target = allowed.includes(metric) ? metric : 'all_4x4';
    state.widgetMetric = target;
    try { localStorage.setItem('cyberrelay_widget_metric', target); } catch (e) {}

    const s1 = document.getElementById('widgetMetricSelect');
    const s2 = document.getElementById('modalWidgetMetricSelect');
    if (s1) s1.value = target;
    if (s2) s2.value = target;

    update4x4WidgetUI();
    if (!silent) {
      toast(`Widget display updated: ${target.replace('_', ' ').toUpperCase()}`, 'info');
    }
  }

  function setWidgetSize(size, silent) {
    const allowed = ['1x2', '4x4', '4x6'];
    const target = allowed.includes(size) ? size : '4x4';
    state.widgetSize = target;
    try { localStorage.setItem('cyberrelay_widget_size', target); } catch (e) {}
    const sel = document.getElementById('widgetSizeSelect');
    if (sel) sel.value = target;
    const board = document.getElementById('widget4x4Board');
    if (board && board.classList) {
      board.classList.toggle('size-1x2', target === '1x2');
    }
    update4x4WidgetUI();
    if (!silent) {
      toast(`Widget layout switched to ${target.toUpperCase()}`, 'info');
    }
  }

  function openWidgetQuickFocus() {
    update4x4WidgetUI();
    const m = document.getElementById('widget4x4Modal');
    if (m) m.classList.remove('hidden');
  }

  function closeWidgetQuickFocus() {
    const m = document.getElementById('widget4x4Modal');
    if (m) m.classList.add('hidden');
  }

  function update4x4WidgetUI() {
    const pad = (n) => String(Math.max(0, Math.floor(n))).padStart(2, '0');
    const fmtHMS = (sec) => {
      sec = Math.max(0, Math.floor(sec || 0));
      const d = Math.floor(sec / 86400);
      const h = Math.floor((sec % 86400) / 3600);
      const m = Math.floor((sec % 3600) / 60);
      const s = sec % 60;
      return d > 0 ? `${d}d ${pad(h)}:${pad(m)}:${pad(s)}` : `${pad(h)}:${pad(m)}:${pad(s)}`;
    };

    const mode = state.system.mode || 'IDLE';
    const remSec = mode === 'RELAY_ON' ? state.system.onRemainingSec : (mode === 'LOCKOUT' ? state.system.lockoutRemainingSec : (state.config.onHours || 7) * 3600);
    const countdownStr = fmtHMS(remSec);
    const countdownSub = mode === 'RELAY_ON' ? 'Relay ON Charging' : (mode === 'LOCKOUT' ? 'Days Cooldown' : 'Ready to Start');

    const extraRemSec = state.extraBank?.remainingSec || 0;
    const extraStr = extraRemSec > 0 ? fmtHMS(extraRemSec) : '0.0 hrs';
    const extraSub = extraRemSec > 0 ? (state.system.isExtraTimeSession ? 'Extra Running' : 'In User Bank') : 'None Banked';

    const ev = state.evEnergy || {};
    const totHrs = parseFloat(ev.totalWeekHours || 7.0).toFixed(1);
    const totKwh = parseFloat(ev.totalWeekKwh || 4.0).toFixed(2);
    const olaStr = `${totHrs} hrs/wk`;
    const olaSub = `${totKwh} kWh • ${(ev.chargerKw || 0.571).toFixed(3)} kW`;

    const hwStr = state.system.relayActive ? 'RELAY ON' : (mode === 'LOCKOUT' ? 'LOCKED' : 'READY');
    const hwSub = `D2: ${state.system.touchActive ? 'Active' : 'Wait'} • Tap Toggle`;

    const pwr = state.powerMetrics || {};
    const vVal = Number(pwr.voltageV || 230.0).toFixed(0);
    const aVal = Number(pwr.currentA || 0.0).toFixed(2);
    const wVal = Number(pwr.wattsW || 0.0).toFixed(1);
    const pwrStr = `${wVal} W`;
    const pwrSub = `${vVal}V × ${aVal}A`;

    const esp = state.espPower || {};
    const espV = Number(esp.coreVolts || 3.3).toFixed(2);
    const espWhNum = parseFloat(esp.espTotalWh !== undefined ? esp.espTotalWh : 0.0);
    const espWhFormatted = espWhNum.toFixed(3);
    const espStr = `${espWhFormatted} Wh`;
    const espSub = `${espV}V • ${Number(esp.espWatts || 0.50).toFixed(2)}W`;

    let cells = [
      { l: 'COUNTDOWN', v: countdownStr, s: countdownSub },
      { l: 'EXTRA BANK', v: extraStr, s: extraSub },
      { l: 'OLA 4kWh WEEK', v: olaStr, s: olaSub },
      { l: 'LIVE WATT (V×A)', v: pwrStr, s: pwrSub }
    ];

    const m = state.widgetMetric || 'all_4x4';
    if (m === 'extra_bank') {
      cells = [cells[1], cells[0], cells[2], cells[3]];
    } else if (m === 'ola_energy') {
      cells = [cells[2], cells[0], cells[1], cells[3]];
    } else if (m === 'esp_va') {
      cells = [{ l: 'ESP STORED Wh', v: espStr, s: espSub }, cells[0], cells[2], cells[3]];
    } else if (m === 'power_va') {
      cells = [cells[3], cells[0], { l: 'ESP STORED Wh', v: espStr, s: espSub }, { l: 'RELAY & D2', v: hwStr, s: hwSub }];
    } else if (m === 'hardware_d2') {
      cells = [{ l: 'RELAY & D2', v: hwStr, s: hwSub }, cells[0], cells[1], cells[3]];
    }

    cells.forEach((c, idx) => {
      const i = idx + 1;
      const elL = document.getElementById(`w4Lbl${i}`);
      const elV = document.getElementById(`w4Val${i}`);
      const elS = document.getElementById(`w4Sub${i}`);
      if (elL) elL.textContent = c.l;
      if (elV) elV.textContent = c.v;
      if (elS) elS.textContent = c.s;

      const melL = document.getElementById(`mw4Lbl${i}`);
      const melV = document.getElementById(`mw4Val${i}`);
      const melS = document.getElementById(`mw4Sub${i}`);
      if (melL) melL.textContent = c.l;
      if (melV) melV.textContent = c.v;
      if (melS) melS.textContent = c.s;
    });

    // Push to Android Home Screen Widgets (throttled & deduplicated so UI/Main thread stays silky smooth)
    const connSource = isEspAckReady() ? (state.connectionMode === 'cloud' ? 'CLOUD' : 'AP LIVE') : 'OFFLINE';
    const widgetSig = `${m}|${mode}|${cells[0].l}|${cells[0].v}|${extraStr}|${olaStr}|${pwrStr}|${espStr}|${!!state.system.sirenActive}|${connSource}`;
    const nowW = Date.now();
    if (window.AndroidNative && (widgetSig !== state._lastWidgetSyncSig || (nowW - (state._lastWidgetSyncAt || 0)) >= 4000)) {
      state._lastWidgetSyncSig = widgetSig;
      state._lastWidgetSyncAt = nowW;
      try {
        if (typeof window.AndroidNative.syncWidgetDataV2 === 'function') {
          window.AndroidNative.syncWidgetDataV2(m, cells[0].l, cells[0].v, cells[0].s, extraStr, olaStr, pwrStr, espStr, mode, !!state.system.sirenActive, connSource);
        } else if (typeof window.AndroidNative.syncWidgetDataFull === 'function') {
          window.AndroidNative.syncWidgetDataFull(m, cells[0].l, cells[0].v, cells[0].s, extraStr, olaStr, pwrStr, mode, !!state.system.sirenActive, connSource);
        } else if (typeof window.AndroidNative.syncWidgetData === 'function') {
          window.AndroidNative.syncWidgetData(m, cells[0].l, cells[0].v, cells[0].s, extraStr, olaStr, pwrStr);
        }
      } catch (e) {}
    }

    // Show/update 1x2, 4x4 & 4x6 in-app dock cells cleanly
    const is1x2 = (state.widgetSize === '1x2');
    const is4x6 = (state.widgetSize === '4x6');
    const board = document.getElementById('widget4x4Board');
    if (board && board.classList) board.classList.toggle('size-1x2', is1x2);
    ['w4Cell2', 'w4Cell3', 'w4Cell4'].forEach(cid => {
      const cel = document.getElementById(cid);
      if (cel) cel.style.display = is1x2 ? 'none' : 'flex';
    });
    const c5 = document.getElementById('w4Cell5');
    const c6 = document.getElementById('w4Cell6');
    if (c5) {
      c5.style.display = is4x6 ? 'flex' : 'none';
      const l5 = document.getElementById('w4Lbl5');
      const v5 = document.getElementById('w4Val5');
      const s5 = document.getElementById('w4Sub5');
      if (l5) l5.textContent = 'SCHEDULE';
      if (v5) v5.textContent = state.system.sundayScheduleEnabled ? 'SUN → SUN' : `${state.config.lockoutDays}d`;
      if (s5) s5.textContent = state.system.timeSynced ? (state.system.dayOfWeek || 'Synced') : 'Wait Sync';
    }
    if (c6) {
      c6.style.display = is4x6 ? 'flex' : 'none';
      const l6 = document.getElementById('w4Lbl6');
      const v6 = document.getElementById('w4Val6');
      const s6 = document.getElementById('w4Sub6');
      if (l6) l6.textContent = 'RELAY & D2';
      if (v6) v6.textContent = hwStr;
      if (s6) s6.textContent = hwSub;
    }
  }

  function updateOlaEnergyUI() {
    const ev = state.evEnergy || {};
    const baseHours = parseFloat(ev.baseChargeHours || state.config.onHours || 7.0);
    const batteryKwh = parseFloat(ev.batteryKwh || 4.0);
    const chargerKw = parseFloat(ev.chargerKw || (batteryKwh / Math.max(0.5, baseHours)));
    let extraHours = parseFloat(ev.extraHoursWeek || 0);
    if (extraHours <= 0 && (state.analytics.extraTimeTotalMinutes || 0) > 0) {
      extraHours = state.analytics.extraTimeTotalMinutes / 60.0;
    } else if (extraHours <= 0 && state.extraBank && state.extraBank.totalSec > 0) {
      extraHours = state.extraBank.totalSec / 3600.0;
    }

    const totalHours = parseFloat(ev.totalWeekHours || (baseHours + extraHours));
    const extraKwh = parseFloat(ev.extraKwhWeek || (extraHours * chargerKw));
    const totalKwh = parseFloat(ev.totalWeekKwh || (batteryKwh + extraKwh));

    const elRate = document.getElementById('olaChargerRateBadge');
    const elBaseH = document.getElementById('olaBaseHours');
    const elBaseKwh = document.getElementById('olaBaseKwhDesc');
    const elExH = document.getElementById('olaExtraHours');
    const elExKwh = document.getElementById('olaExtraKwhDesc');
    const elTotH = document.getElementById('olaTotalWeekHours');
    const elTotKwh = document.getElementById('olaTotalWeekKwhDesc');
    const elFormula = document.getElementById('olaFormulaBanner');

    if (elRate) elRate.textContent = `${chargerKw.toFixed(3)} kW Rate`;
    if (elBaseH) elBaseH.textContent = baseHours.toFixed(1);
    if (elBaseKwh) elBaseKwh.textContent = `${batteryKwh.toFixed(1)} kWh Battery Pack`;
    if (elExH) elExH.textContent = `+${extraHours.toFixed(1)}`;
    if (elExKwh) elExKwh.textContent = `+${extraKwh.toFixed(2)} kWh Extra`;
    if (elTotH) elTotH.textContent = totalHours.toFixed(1);
    if (elTotKwh) elTotKwh.textContent = `${totalKwh.toFixed(2)} kWh/week Total`;
    if (elFormula) {
      const liveStr = (state.system.mode === 'RELAY_ON' && ev.liveSessionKwh > 0)
        ? ` | Live Session: ${ev.liveSessionKwh.toFixed(3)} kWh`
        : '';
      elFormula.textContent = `Backend Calc: ${batteryKwh.toFixed(1)} kWh Battery ÷ ${baseHours.toFixed(1)} hrs = ${chargerKw.toFixed(3)} kW | Weekly ${baseHours.toFixed(0)} + ${extraHours.toFixed(1)} = ${totalHours.toFixed(1)} hrs (${totalKwh.toFixed(2)} kWh)${liveStr}`;
    }

    // ESP8266 Module Stored Total Watt-Hours (no live current printed on card)
    const esp = state.espPower || {};
    const espVin = parseFloat(esp.vinVolts !== undefined ? esp.vinVolts : 5.0);
    const espCore = parseFloat(esp.coreVolts !== undefined ? esp.coreVolts : 3.3);
    const espMa = parseFloat(esp.espMilliAmps !== undefined ? esp.espMilliAmps : 150);
    const espA = parseFloat(esp.espAmps !== undefined ? esp.espAmps : (espMa / 1000.0));
    const espW = parseFloat(esp.espWatts !== undefined ? esp.espWatts : (espCore * espA));
    const espTotalWh = parseFloat(esp.espTotalWh !== undefined ? esp.espTotalWh : 0.0);

    const elEspV = document.getElementById('espCoreVoltsVal');
    const elEspVin = document.getElementById('espVinLabel');
    const elEspWh = document.getElementById('espTotalWhVal');
    const elEspWhSub = document.getElementById('espTotalWhSub');
    const elEspW = document.getElementById('espWattsVal');
    const elEspFormula = document.getElementById('espBoardPowerFormula');
    if (elEspV) elEspV.textContent = espCore.toFixed(2);
    if (elEspVin) elEspVin.textContent = `${espVin.toFixed(2)}V USB VIN Rail`;
    if (elEspWh) elEspWh.textContent = espTotalWh.toFixed(3);
    if (elEspWhSub) elEspWhSub.textContent = `Persisted Total Energy in Flash`;
    if (elEspW) elEspW.textContent = espW.toFixed(2);
    if (elEspFormula) {
      elEspFormula.textContent = `🧠 ESP8266 Stored Consumption: ${espTotalWh.toFixed(3)} Wh Saved in Flash • Rate: ${espW.toFixed(2)} W @ ${espCore.toFixed(2)} V Core (${espVin.toFixed(2)}V VIN)`;
    }

    // Live Charger Output Load Voltage (V), Current (Amps), Watts (W = V × A) display
    const pwr = state.powerMetrics || {};
    const vVal = parseFloat(pwr.voltageV !== undefined ? pwr.voltageV : 230.0);
    const aVal = parseFloat(pwr.currentA !== undefined ? pwr.currentA : (state.system.relayActive ? (chargerKw * 1000 / vVal) : 0.0));
    const wVal = parseFloat(pwr.wattsW !== undefined ? pwr.wattsW : (vVal * aVal));
    const sWh = parseFloat(pwr.sessionWh !== undefined ? pwr.sessionWh : ((ev.liveSessionKwh || 0) * 1000.0));

    const elV = document.getElementById('liveVoltageVal');
    const elA = document.getElementById('liveAmpsVal');
    const elW = document.getElementById('liveWattsVal');
    const elPwrFormula = document.getElementById('livePowerFormula');
    if (elV) elV.textContent = vVal.toFixed(1);
    if (elA) elA.textContent = aVal.toFixed(2);
    if (elW) elW.textContent = wVal.toFixed(1);
    if (elPwrFormula) {
      elPwrFormula.textContent = state.system.relayActive
        ? `⚡ Power Calc: ${vVal.toFixed(1)} V × ${aVal.toFixed(2)} A = ${wVal.toFixed(1)} W Consuming Now • Session: ${sWh.toFixed(1)} Wh`
        : `⚡ Standby Load: ${vVal.toFixed(1)} V AC × 0.00 A = 0.0 W (Switch ON to draw ~${(chargerKw * 1000).toFixed(0)} W)`;
    }
  }

  function updateConsoleBadges() {
    const connBadge = document.getElementById('consoleConnBadge');
    const projLabel = document.getElementById('lblConsoleProject');
    if (connBadge) {
      connBadge.textContent = state.connected ? `${state.connectionMode.toUpperCase()} ACTIVE` : 'OFFLINE';
      connBadge.className = 'info-badge ' + (state.connected ? 'badge-active' : 'badge-idle');
    }
    if (projLabel && state.firebase) {
      projLabel.textContent = state.firebase.projectId;
    }
  }

  function updateSidebarBadges() {
    const rBadge = document.getElementById('navRelayBadge');
    const tBadge = document.getElementById('navTimersBadge');
    const dBadge = document.getElementById('navDutyBadge');
    const uBadge = document.getElementById('navUsersBadge');
    const cBadge = document.getElementById('navCloudBadge');
    const pBadge = document.getElementById('navPingBadge');

    if (rBadge) {
      rBadge.textContent = state.system.mode === 'RELAY_ON' ? 'ACTIVE' : (state.system.mode === 'LOCKOUT' ? 'LOCKED' : 'READY');
    }
    if (tBadge) tBadge.textContent = `${state.config.onHours}h / ${state.config.lockoutDays}d`;
    if (dBadge) dBadge.textContent = `${state.analytics.dutyPercent}%`;
    if (uBadge) uBadge.textContent = `${state.users.length} Enrolled`;
    if (cBadge) cBadge.textContent = state.connected ? 'Online' : 'Offline';
    if (pBadge) pBadge.textContent = state.pingMs !== null ? `${state.pingMs} ms` : '-- ms';

    const unifiedPanel = document.getElementById('adminTimeGrantContainer');
    if (unifiedPanel) {
      const isAdmin = state.currentUser && (state.currentUser.role === 'admin');
      unifiedPanel.style.display = isAdmin ? 'block' : 'none';
    }
  }

  function updateDiagnosticsDisplay() {
    const rssiNum = document.getElementById('diagRssiNum');
    const sigQual = document.getElementById('diagSignalQuality');
    const pingNum = document.getElementById('diagPingNum');
    const heapNum = document.getElementById('diagHeapNum');

    if (rssiNum) rssiNum.textContent = state.wifiRssi || -52;
    if (sigQual) {
      const r = state.wifiRssi || -52;
      if (r >= -60) sigQual.textContent = 'Excellent Signal (95%)';
      else if (r >= -72) sigQual.textContent = 'Good Signal (80%)';
      else if (r >= -82) sigQual.textContent = 'Fair Signal (60%)';
      else sigQual.textContent = 'Weak Signal (35%)';
    }
    if (pingNum) pingNum.textContent = state.pingMs !== null ? state.pingMs : '--';
    if (heapNum) heapNum.textContent = state.system.freeHeap || '28,416';
    const wdtSt = document.getElementById('diagWdtStatus');
    const wdtMeta = document.getElementById('diagWdtMeta');
    if (wdtSt) {
      const w = state.watchdog || {};
      wdtSt.textContent = `${w.hwTimeoutSec || 8}s ARMED`;
    }
    if (wdtMeta) {
      const w = state.watchdog || {};
      wdtMeta.textContent = `Feeds: ${w.feeds || 0} • Rec: ${w.recoveries || 0} • Reset: ${w.resetReason || 'PowerOn'}`;
    }
    updateDynamicLiquidIsland();
  }

  function updateDynamicLiquidIsland() {
    const pill = document.getElementById('dynamicLiquidIsland');
    const txt = document.getElementById('dynamicLiquidText');
    if (!pill || !txt) return;
    const isLost = state.connectionMode === 'cloud' && (!isEspAckReady() && (!state.ackTesting || state.cloudConnectionLost));
    if (state.system.sirenActive || isLost) {
      pill.className = 'liquid-dynamic-pill mode-lost';
      txt.textContent = state.system.sirenActive ? 'Touch Siren Alert!' : 'Cloud Device Lost!';
    } else if (state.system.relayActive || state.system.mode === 'RELAY_ON') {
      pill.className = 'liquid-dynamic-pill mode-on';
      txt.textContent = `${state.deviceName || 'AetherVolt'} • Charging ON`;
    } else if (isEspAckReady()) {
      pill.className = 'liquid-dynamic-pill mode-idle';
      txt.textContent = `${state.deviceName || 'AetherVolt'} • Synced`;
    } else {
      pill.className = 'liquid-dynamic-pill';
      txt.textContent = state.ackTesting ? 'Verifying Link...' : 'Waiting Device Link';
    }
  }

  function updateConnectionStatus() {
    const pill = document.getElementById('connStatusPill');
    const text = document.getElementById('connStatusText');
    const pingVal = document.getElementById('headerPingVal');
    const rssiVal = document.getElementById('headerRssiVal');
    const pingPill = document.getElementById('headerPingPill');

    if (pingVal) {
      pingVal.textContent = state.pingMs !== null ? `${state.pingMs} ms` : '-- ms';
      if (pingPill) {
        if (state.pingMs && state.pingMs < 45) pingPill.className = 'diag-pill ping-good';
        else if (state.pingMs && state.pingMs < 120) pingPill.className = 'diag-pill ping-mid';
        else pingPill.className = 'diag-pill ping-slow';
      }
    }
    if (rssiVal) rssiVal.textContent = state.wifiRssi !== null ? `${state.wifiRssi} dBm` : '-- dBm';

    if (pill && text) {
      if (isEspAckReady()) {
        pill.className = 'status-pill online conn-status-pill pill-connected';
        text.textContent = state.connectionMode === 'cloud'
          ? (mqttState.connected ? 'Cloud ACK OK' : 'Firebase ACK OK')
          : 'ESP AP ACK OK';
      } else if (state.ackTesting && !state.cloudConnectionLost) {
        pill.className = 'status-pill conn-status-pill pill-connecting';
        text.textContent = 'Testing ACK...';
      } else if (state.connectionMode === 'cloud') {
        pill.className = 'status-pill conn-status-pill pill-offline-blink';
        text.textContent = state.cloudConnectionLost ? 'Cloud Lost ACK!' : 'Cloud Offline!';
      } else {
        pill.className = 'status-pill conn-status-pill pill-unacked';
        text.textContent = 'AP Wait ACK';
      }
    }
    updateConnectionModeButtons();
    updateDynamicLiquidIsland();
  }

  function updateOperationalState() {
    const ackOk = isEspAckReady();
    const testing = !ackOk && !!state.ackTesting;
    const ackBanner = document.getElementById('espAckRequiredBanner');
    const ackTitle = document.getElementById('espAckBannerTitle');
    const ackSub = document.getElementById('espAckBannerSub');
    if (ackBanner) {
      ackBanner.style.display = ackOk ? 'none' : 'flex';
      if (ackBanner.classList) ackBanner.classList.toggle('is-testing', testing);
      if (ackTitle) {
        if (testing) {
          ackTitle.textContent = state.connectionMode === 'cloud'
            ? 'Auto-Testing Cloud ESP8266 ACK...'
            : 'Auto-Testing Local AP ESP8266 ACK...';
        } else {
          ackTitle.textContent = state.connectionMode === 'cloud'
            ? 'Waiting for Cloud ESP8266 Connection ACK'
            : 'Waiting for Local AP ESP8266 Connection ACK';
        }
      }
      if (ackSub) {
        ackSub.textContent = testing
          ? 'Verifying live ACK handshake with ESP8266 (Yellow = Testing, Green = Connected)...'
          : (state.connectionMode === 'cloud'
              ? 'MQTT broker connected or polling — waiting for live ESP8266 ACK before unlocking controls & settings.'
              : `Connect to Xenithra_Tech_Wifi (${state.espHost || 'http://192.168.4.1'}) and wait for live ESP8266 ACK to unlock controls.`);
      }
    }

    const badge = document.getElementById('sysStateBadge') || document.getElementById('modeBadge');
    const modeText = document.getElementById('sysStateText') || document.getElementById('modeText');
    if (badge) {
      if (!ackOk) {
        badge.className = testing ? 'state-badge badge-testing-ack' : 'state-badge badge-wait-ack';
      } else if (state.system.mode === 'RELAY_ON' && state.system.sundayPendingExt) {
        badge.className = 'state-badge badge-cyan-pending';
      } else {
        badge.className = 'state-badge ' + (state.system.mode === 'RELAY_ON' ? 'badge-active' : (state.system.mode === 'LOCKOUT' ? 'badge-blue-cooldown' : 'badge-idle'));
      }
    }
    if (modeText) {
      if (!ackOk) {
        modeText.textContent = testing ? 'TESTING ESP ACK...' : 'WAITING ESP ACK';
      } else if (state.system.mode === 'RELAY_ON' && state.system.sundayPendingExt) {
        modeText.textContent = 'SUNDAY QUOTA EXTENSION (CYAN)';
      } else if (state.system.mode === 'RELAY_ON') {
        modeText.textContent = state.system.isExtraTimeSession ? 'EXTRA TIME ACTIVE' : `RELAY ON (${(state.config.onHours || 7).toFixed(0)}h TIMER)`;
      } else if (state.system.mode === 'LOCKOUT') {
        modeText.textContent = 'COOLDOWN (BLUE)';
      } else {
        modeText.textContent = 'READY (GREEN START)';
      }
    }

    // Time Sync Wait Banner (Req 1)
    const timeBanner = document.getElementById('timeSyncBanner');
    if (timeBanner) {
      timeBanner.style.display = (ackOk && !state.system.timeSynced) ? 'flex' : 'none';
    }

    // Live Clock & Sunday-to-Sunday Schedule Bar (Req 1, 2, 3)
    const clockDisp = document.getElementById('espClockDisplay');
    const schedRule = document.getElementById('espScheduleRule');
    const schedNote = document.getElementById('espScheduleNote');
    if (clockDisp) {
      clockDisp.textContent = state.system.timeSynced
        ? (state.system.currentEpoch > 1700000000
            ? formatEpochDateTime(state.system.currentEpoch, state.system.dayOfWeek)
            : `${state.system.dayOfWeek}, ${state.system.currentDateStr}`)
        : 'Waiting Phone Date & Time Sync...';
    }
    if (schedRule) {
      schedRule.textContent = state.system.sundayScheduleEnabled
        ? 'Sunday → Sunday (7d Auto-Subtract)'
        : `Custom (${state.config.lockoutDays.toFixed(1)}d)`;
    }
    if (schedNote) {
      schedNote.textContent = state.system.scheduleNote || (state.system.targetEndDateStr ? `Target: ${state.system.targetEndDateStr}` : '--');
    }

    // Lockdown Disabled D2 Touch 10s Alarm Banner (Req 1)
    const sirenBanner = document.getElementById('sirenAlertBanner');
    const sirenText = document.getElementById('sirenAlertText');
    if (sirenBanner) {
      if (state.system.sirenActive || state.system.tamperAlert) {
        sirenBanner.style.display = 'flex';
        if (sirenText && state.system.sirenRemainingSec !== undefined) {
          sirenText.textContent = `Someone pressed the disabled D2 touch button during lockdown! 10-second alarm active & alert sent to all phones (${state.system.sirenRemainingSec}s left).`;
        }
      } else {
        sirenBanner.style.display = 'none';
      }
    }
  }

  function formatRoleDisplay(role) {
    if (role === 'admin') return 'SUPER ADMIN';
    if (role === 'guarded_operator') return 'GUARDED OPERATOR';
    if (role === 'guest_analytics') return 'GUEST ANALYTICS';
    return String(role || 'USER').replace(/_/g, ' ').toUpperCase();
  }

  function updateUserProfile() {
    if (!state.currentUser) return;
    const dbMatch = state.users.find(u => u.username && u.username.toLowerCase() === state.currentUser.username.toLowerCase());
    const uname = (dbMatch && dbMatch.username) || state.currentUser.username;
    const urole = (dbMatch && dbMatch.role) || state.currentUser.role;
    const initial = (uname || 'U').trim().charAt(0).toUpperCase() || 'U';
    const roleLabel = formatRoleDisplay(urole);

    const sbName = document.getElementById('sidebarUserName');
    const sbRole = document.getElementById('sidebarUserRole');
    const sbInit = document.getElementById('sidebarUserInitial');
    if (sbName) sbName.textContent = uname;
    if (sbRole) sbRole.textContent = roleLabel;
    if (sbInit) sbInit.textContent = initial;

    const nameEl = document.getElementById('profileUsername');
    const roleEl = document.getElementById('profileRole');
    const avatarEl = document.getElementById('profileAvatar');
    if (nameEl) nameEl.textContent = uname;
    if (roleEl) roleEl.textContent = urole;
    if (avatarEl) avatarEl.textContent = initial;
    renderUserTable();
  }

  function renderUserTable() {
    const tbody = document.getElementById('userTableBody');
    const cntEl = document.getElementById('userCountText');
    const otpCard = document.getElementById('adminOtpQrCard');
    const otpSel = document.getElementById('selectAdminOtpUser');
    const isAdmin = state.currentUser && state.currentUser.role === 'admin';
    const disabledList = JSON.parse(localStorage.getItem('cyberrelay_disabled_accounts') || '[]');

    if (cntEl) cntEl.textContent = `${state.users.length} Enrolled`;
    if (otpCard) otpCard.style.display = isAdmin ? 'block' : 'none';
    updateOtaPort500Ui();
    const nonAdminNote = document.getElementById('otpDeskNonAdminNote');
    if (nonAdminNote) nonAdminNote.style.display = isAdmin ? 'none' : 'block';
    const actUserEl = document.getElementById('otpViewActiveUser');
    if (actUserEl && state.currentUser) actUserEl.textContent = `${state.currentUser.username} (${state.currentUser.role})`;
    const navOtpBadge = document.getElementById('navOtpBadge');
    if (navOtpBadge) navOtpBadge.textContent = isAdmin ? 'ISSUE/QR' : 'USER';

    if (otpSel) {
      const prev = otpSel.value;
      otpSel.innerHTML = state.users.map(u => `<option value="${escapeHtml(u.username)}">${escapeHtml(u.username)} (${escapeHtml(u.role)})</option>`).join('');
      if (prev && state.users.some(u => u.username === prev)) otpSel.value = prev;
      else if (state.users.some(u => u.username === 'Mahi_Gajjar')) otpSel.value = 'Mahi_Gajjar';
    }

    if (!tbody) return;
    tbody.innerHTML = state.users.map(u => {
      const isDisabled = disabledList.includes(u.username) || u.status === 'disabled';
      const statusBadge = isDisabled
        ? '<span class="user-status-pill status-disabled">DISABLED</span>'
        : '<span class="user-status-pill status-active">ACTIVE</span>';
      const actionBtn = isAdmin && u.username !== 'Yash_Gajjar'
        ? `<button type="button" class="glass-button ${isDisabled ? 'btn-green-start' : 'btn-danger'}" style="padding:5px 10px; font-size:0.72rem;" onclick="App.toggleUserStatus('${escapeHtml(u.username)}', '${isDisabled ? 'active' : 'disabled'}')">${isDisabled ? 'Enable' : 'Disable'}</button>`
        : '<span style="color:var(--text-muted); font-size:0.75rem;">Protected</span>';
      return `
        <tr>
          <td><strong>${escapeHtml(u.username)}</strong></td>
          <td><span class="role-pill">${escapeHtml(u.role)}</span></td>
          <td>${statusBadge}</td>
          <td>${actionBtn}</td>
        </tr>
      `;
    }).join('');
  }

  // Req 2: Admin issues 6-digit OTP for User login verification
  function adminIssueUserOtp() {
    if (!requireEspAck('Issue User OTP')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Only Admin (Yash_Gajjar) can issue User OTPs', 'error');
      return;
    }
    const targetUser = document.getElementById('selectAdminOtpUser')?.value || 'Mahi_Gajjar';
    const code = String(Math.floor(100000 + Math.random() * 900000));
    const expiresAt = Date.now() + 300000;
    const lowerUser = targetUser.toLowerCase();
    try {
      localStorage.setItem(`cyberrelay_admin_otp_${lowerUser}`, JSON.stringify({ code, expiresAt }));
    } catch (e) {}
    state.espOtpHashes = { ...(state.espOtpHashes || {}), [lowerUser]: computeSaltedOtpHash(targetUser, code) };

    const disp = document.getElementById('adminIssuedOtpDisplay');
    const meta = document.getElementById('adminIssuedOtpMeta');
    if (disp) disp.textContent = code;
    if (meta) meta.textContent = `Issued for ${targetUser} (valid 5 min) — User enters this code back in OTP popup.`;

    console.log('[OTP-TEST] Admin Issued OTP:', JSON.stringify({ issuedBy: state.currentUser.username, targetUser, otp: code, expiresAt }));
    logConsole('OTP', `[ADMIN ISSUED OTP] user=${targetUser} otp=${code}`);

    const matched = findUser(targetUser) || { username: targetUser, role: 'guarded_operator' };
    dispatchOtpToChannels(matched, code);
    toast(`Issued OTP ${code} for ${targetUser}!`, 'success');
  }

  // Req 2: Zero-dependency ISO-18004 QR Code Matrix Generator (EC-Level L, Versions 1-5)
  function drawQrToCanvas(canvas, text) {
    if (!canvas) return;
    const bytes = Array.from(new TextEncoder().encode(text));
    const CAP = [
      null,
      { v: 1, size: 21, data: 19, ec: 7, align: [] },
      { v: 2, size: 25, data: 34, ec: 10, align: [6, 18] },
      { v: 3, size: 29, data: 55, ec: 15, align: [6, 22] },
      { v: 4, size: 33, data: 80, ec: 20, align: [6, 26] },
      { v: 5, size: 37, data: 108, ec: 26, align: [6, 30] },
    ];
    let cfg = CAP.slice(1).find(c => bytes.length + 2 <= c.data) || CAP[5];
    const n = cfg.size;

    const EXP = new Uint8Array(512), LOG = new Uint8Array(256);
    let x = 1;
    for (let i = 0; i < 255; i++) {
      EXP[i] = x; EXP[i + 255] = x; LOG[x] = i;
      x = (x << 1) ^ (x & 0x80 ? 0x11d : 0);
    }
    const gfMul = (a, b) => (a === 0 || b === 0) ? 0 : EXP[LOG[a] + LOG[b]];
    const rsPoly = (deg) => {
      let p = [1];
      for (let i = 0; i < deg; i++) {
        const q = [1, EXP[i]], next = new Array(p.length + 1).fill(0);
        for (let a = 0; a < p.length; a++)
          for (let b = 0; b < q.length; b++) next[a + b] ^= gfMul(p[a], q[b]);
        p = next;
      }
      return p;
    };

    const bits = [];
    const pushBits = (val, len) => { for (let i = len - 1; i >= 0; i--) bits.push((val >> i) & 1); };
    pushBits(0b0100, 4);
    const maxBytes = Math.min(bytes.length, cfg.data - 2);
    pushBits(maxBytes, 8);
    for (let i = 0; i < maxBytes; i++) pushBits(bytes[i], 8);
    const maxBits = cfg.data * 8;
    pushBits(0, Math.min(4, maxBits - bits.length));
    while (bits.length % 8 !== 0) bits.push(0);
    const padBytes = [0xec, 0x11];
    for (let pi = 0; bits.length < maxBits; pi++) pushBits(padBytes[pi % 2], 8);

    const dataWords = [];
    for (let i = 0; i < cfg.data; i++) {
      let b = 0;
      for (let j = 0; j < 8; j++) b = (b << 1) | bits[i * 8 + j];
      dataWords.push(b);
    }
    const gen = rsPoly(cfg.ec);
    const msg = dataWords.concat(new Array(cfg.ec).fill(0));
    for (let i = 0; i < dataWords.length; i++) {
      const coef = msg[i];
      if (coef !== 0) for (let j = 0; j < gen.length; j++) msg[i + j] ^= gfMul(gen[j], coef);
    }
    const stream = [];
    dataWords.concat(msg.slice(dataWords.length)).forEach(cw => {
      for (let b = 7; b >= 0; b--) stream.push((cw >> b) & 1);
    });

    const mat = Array.from({ length: n }, () => new Int8Array(n).fill(0));
    const isRes = Array.from({ length: n }, () => new Uint8Array(n));
    const setMod = (r, c, v) => { mat[r][c] = v ? 1 : 0; isRes[r][c] = 1; };

    const placeFinder = (r0, c0) => {
      for (let r = -1; r <= 7; r++) for (let c = -1; c <= 7; c++) {
        const rr = r0 + r, cc = c0 + c;
        if (rr < 0 || rr >= n || cc < 0 || cc >= n) continue;
        setMod(rr, cc, r >= 0 && r <= 6 && c >= 0 && c <= 6 && (r === 0 || r === 6 || c === 0 || c === 6 || (r >= 2 && r <= 4 && c >= 2 && c <= 4)));
      }
    };
    placeFinder(0, 0); placeFinder(0, n - 7); placeFinder(n - 7, 0);
    for (let i = 8; i < n - 8; i++) { setMod(6, i, i % 2 === 0); setMod(i, 6, i % 2 === 0); }
    setMod(n - 8, 8, 1);
    if (cfg.align.length === 2) {
      const pos = cfg.align[1];
      for (let dr = -2; dr <= 2; dr++) for (let dc = -2; dc <= 2; dc++) setMod(pos + dr, pos + dc, Math.max(Math.abs(dr), Math.abs(dc)) !== 1);
    }
    for (let i = 0; i <= 8; i++) if (i !== 6) { isRes[8][i] = 1; isRes[i][8] = 1; }
    for (let i = n - 8; i < n; i++) isRes[8][i] = 1;
    for (let i = n - 7; i < n; i++) isRes[i][8] = 1;

    let bitIdx = 0, dir = -1;
    for (let right = n - 1; right >= 1; right -= 2) {
      if (right === 6) right = 5;
      for (let step = 0; step < n; step++) {
        const r = dir === -1 ? (n - 1 - step) : step;
        for (let colOff = 0; colOff < 2; colOff++) {
          const c = right - colOff;
          if (isRes[r][c]) continue;
          let v = bitIdx < stream.length ? stream[bitIdx++] : 0;
          if ((r + c) % 2 === 0) v ^= 1;
          mat[r][c] = v;
        }
      }
      dir = -dir;
    }

    const fmt = 0x77c4;
    for (let i = 0; i < 6; i++) { const b = (fmt >> (14 - i)) & 1; mat[8][i] = b; mat[n - 1 - i][8] = b; }
    mat[8][7] = (fmt >> 8) & 1; mat[n - 7][8] = (fmt >> 8) & 1;
    mat[8][8] = (fmt >> 7) & 1; mat[8][n - 8] = (fmt >> 7) & 1;
    mat[7][8] = (fmt >> 6) & 1; mat[8][n - 7] = (fmt >> 6) & 1;
    for (let i = 0; i < 6; i++) { const b = (fmt >> (5 - i)) & 1; mat[5 - i][8] = b; mat[8][n - 6 + i] = b; }

    const ctx = canvas.getContext('2d');
    const quiet = 3;
    const scale = Math.floor(canvas.width / (n + quiet * 2));
    const drawSize = scale * (n + quiet * 2);
    const offset = Math.floor((canvas.width - drawSize) / 2);
    ctx.fillStyle = '#ffffff';
    ctx.fillRect(0, 0, canvas.width, canvas.height);
    ctx.fillStyle = '#0f172a';
    for (let r = 0; r < n; r++) {
      for (let c = 0; c < n; c++) {
        if (mat[r][c] === 1) ctx.fillRect(offset + (c + quiet) * scale, offset + (r + quiet) * scale, scale, scale);
      }
    }
  }

  function generateAccountQrCode() {
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Only Admin can generate Direct Access QR Codes', 'error');
      return;
    }
    const targetName = document.getElementById('selectAdminOtpUser')?.value || 'Mahi_Gajjar';
    const userObj = findUser(targetName) || { username: targetName, role: 'guarded_operator' };
    const compactPayload = JSON.stringify({
      u: userObj.username,
      r: userObj.role,
      k: computeQrSig(userObj.username, userObj.role)
    });
    const qrToken = 'CYBER_QR:' + btoa(compactPayload);

    const box = document.getElementById('adminQrOutputBox');
    const canvas = document.getElementById('adminQrCanvas');
    const outInput = document.getElementById('adminQrTokenOut');
    if (box) box.style.display = 'flex';
    if (outInput) outInput.value = qrToken;
    if (canvas) drawQrToCanvas(canvas, qrToken);
    toast(`Generated Direct Access QR Code for ${userObj.username}!`, 'success');
  }

  function copyAccountQrToken() {
    const val = document.getElementById('adminQrTokenOut')?.value || '';
    if (!val) return;
    navigator.clipboard.writeText(val).then(() => toast('QR Access Pass token copied!', 'success')).catch(() => toast('Copy failed', 'error'));
  }

  function downloadAccountQr() {
    const canvas = document.getElementById('adminQrCanvas');
    if (!canvas) return;
    const link = document.createElement('a');
    link.download = 'CyberRelay-Access-QR.png';
    link.href = canvas.toDataURL('image/png');
    link.click();
    toast('QR Code PNG downloaded!', 'success');
  }

  function updateRadialGauge() {
    const progressCircle = document.getElementById('radialProgress');
    const countLabel = document.getElementById('countdownLabel');
    const countSub = document.getElementById('countdownSubtext');
    const bulbEl = document.getElementById('relayBulb');
    const clockEl = document.getElementById('digitalClock');

    const r = getSelectedRelay();
    const rawRemOn = Math.max(0, parseInt(r.onRemainingSec !== undefined ? r.onRemainingSec : (r.id === 1 ? state.system.onRemainingSec : 0), 10) || 0);
    const rawRemLock = Math.max(0, parseInt(r.lockoutRemainingSec !== undefined ? r.lockoutRemainingSec : (r.id === 1 ? state.system.lockoutRemainingSec : 0), 10) || 0);
    let mode = r.mode || state.system.mode || 'IDLE';
    if (mode === 'RELAY_ON' || r.relayActive === true) {
      mode = 'RELAY_ON';
    } else if (mode === 'LOCKOUT' || rawRemLock > 0) {
      mode = 'LOCKOUT';
    } else {
      mode = 'IDLE';
    }
    const remOn = (mode === 'RELAY_ON') ? rawRemOn : 0;
    const remLock = (mode === 'LOCKOUT') ? rawRemLock : 0;
    let total = 1, rem = 0, strokeColor = 'url(#blueGlow)';

    if (bulbEl) {
      bulbEl.classList.remove('bulb-charging-active', 'bulb-cooldown', 'bulb-ready', 'bulb-on', 'bulb-cyan-pending');
    }

    if (!isEspAckReady()) {
      if (countLabel) countLabel.textContent = state.ackTesting ? 'TESTING ESP ACK...' : 'WAITING FOR ESP ACK';
      if (countSub) countSub.textContent = state.ackTesting
        ? 'Auto-testing connection ACK with ESP8266 (Yellow = Testing, Green = ACK Verified)...'
        : 'Connect AP or Cloud and wait for live ESP8266 ACK to unlock controls.';
      if (clockEl) clockEl.classList.remove('clock-blue', 'clock-cyan');
      if (progressCircle) {
        const GAUGE_CIRCUMFERENCE = 2 * Math.PI * 110;
        progressCircle.style.strokeDashoffset = GAUGE_CIRCUMFERENCE;
        progressCircle.style.stroke = state.ackTesting ? '#facc15' : '#64748b';
      }
      updateClock(0);
      return;
    }

    if (mode === 'RELAY_ON') {
      total = r.totalOnSec || state.system.totalOnSec || (state.config.onHours * 3600) || 1;
      rem = remOn;
      if (rem > total) total = rem;
      if (state.system.sundayPendingExt) {
        strokeColor = 'url(#cyanGlow)';
        const sunRemSec = state.system.pendingSundaySec || rem;
        const hRem = (sunRemSec / 3600).toFixed(1);
        if (countLabel) countLabel.textContent = 'SUNDAY PENDING QUOTA (CYAN EXTENSION)';
        if (countSub) countSub.textContent = `User Sunday timer crossed midnight — ${hRem}h weekly quota still pending, continuing without cooldown.`;
        if (bulbEl) bulbEl.classList.add('bulb-cyan-pending', 'bulb-on');
        if (clockEl) {
          clockEl.classList.remove('clock-blue');
          clockEl.classList.add('clock-cyan');
        }
      } else {
        strokeColor = 'url(#amberGlow)';
        if (countLabel) countLabel.textContent = state.system.isExtraTimeSession ? 'EXTRA TIME ACTIVE (BATTERY GRANT)' : `RELAY ON TIMER (${(r.onHours || 7.0).toFixed(1)}h)`;
        if (countSub) countSub.textContent = 'Relay energized. Turns OFF automatically when countdown reaches 00:00:00.';
        if (bulbEl) bulbEl.classList.add('bulb-charging-active', 'bulb-on');
        if (clockEl) clockEl.classList.remove('clock-blue', 'clock-cyan');
      }
    } else if (mode === 'LOCKOUT') {
      // User Requirement: Days countdown timer (blue color)
      total = r.totalLockoutSec || state.system.totalLockoutSec || (state.config.lockoutDays * 86400) || 1;
      rem = remLock;
      if (rem > total) total = rem;
      strokeColor = 'url(#blueGlow)';
      if (countLabel) countLabel.textContent = `DAYS COOLDOWN TIMER (BLUE)`;
      if (countSub) countSub.textContent = 'Schedule locked until target completes. Wait for 00:00:00 before starting.';
      if (bulbEl) bulbEl.classList.add('bulb-cooldown');
      if (clockEl) {
        clockEl.classList.remove('clock-cyan');
        clockEl.classList.add('clock-blue');
      }
    } else {
      // Truly IDLE (0s remaining on both ON & Cooldown timers) -> Ready Green state
      total = (r.onHours || state.config.onHours || 7.0) * 3600;
      rem = 0;
      strokeColor = 'url(#emeraldGlow)';
      if (countLabel) countLabel.textContent = 'COOLDOWN ENDED - READY';
      if (countSub) countSub.textContent = `Ready (00:00:00 left). Tap START or D2 touch to run ${(r.onHours || 7.0).toFixed(1)}h cycle.`;
      if (bulbEl) bulbEl.classList.add('bulb-ready');
      if (clockEl) clockEl.classList.remove('clock-blue', 'clock-cyan');
    }

    if (progressCircle) {
      const GAUGE_CIRCUMFERENCE = 2 * Math.PI * 110; // Exactly 691.15 px for r=110
      const ratio = total > 0 ? Math.max(0, Math.min(1, rem / total)) : 0;
      const offset = (mode === 'IDLE') ? 0 : (GAUGE_CIRCUMFERENCE * (1 - ratio));
      progressCircle.style.strokeDashoffset = offset;
      progressCircle.style.stroke = strokeColor;
    }

    updateClock(mode === 'IDLE' ? 0 : rem);
  }

  function updateClock(totalSec) {
    totalSec = Math.max(0, Math.floor(totalSec));
    const days = Math.floor(totalSec / 86400);
    const hrs = Math.floor((totalSec % 86400) / 3600);
    const mins = Math.floor((totalSec % 3600) / 60);
    const secs = totalSec % 60;
    const pad = (n) => String(n).padStart(2, '0');
    const cd = document.getElementById('clockDays');
    const ch = document.getElementById('clockHours');
    const cm = document.getElementById('clockMins');
    const cs = document.getElementById('clockSecs');
    if (cd) cd.textContent = pad(days);
    if (ch) ch.textContent = pad(hrs);
    if (cm) cm.textContent = pad(mins);
    if (cs) cs.textContent = pad(secs);
  }

  function updateHardwareTiles() {
    const rDot = document.getElementById('relayStatusDot');
    const rText = document.getElementById('relayStatusText');
    if (rDot && rText) {
      if (state.system.relayActive) {
        rDot.className = 'status-dot dot-active';
        rText.textContent = 'ACTIVE (ON)';
      } else {
        rDot.className = 'status-dot dot-off';
        rText.textContent = 'OFF';
      }
    }

    const tDot = document.getElementById('touchStatusDot');
    const tText = document.getElementById('touchStatusText');
    if (tDot && tText) {
      if (state.system.touchActive && !state.system.lockoutActive) {
        tDot.className = 'status-dot dot-active';
        tText.textContent = 'READY';
      } else {
        tDot.className = 'status-dot dot-disabled';
        tText.textContent = 'FILTERED (OFF)';
      }
    }

    const lDot = document.getElementById('lockoutStatusDot');
    const lText = document.getElementById('lockoutStatusText');
    if (lDot && lText) {
      if (state.system.lockoutActive) {
        lDot.className = 'status-dot dot-locked';
        lText.textContent = 'COOLDOWN';
      } else {
        lDot.className = 'status-dot dot-disabled';
        lText.textContent = 'UNLOCKED';
      }
    }
  }

  function applyAckUiGate(ackOk) {
    const gatedContainers = ['viewTimers', 'viewSettings', 'viewOtp', 'viewUsers'];
    gatedContainers.forEach(cid => {
      const container = document.getElementById(cid);
      if (!container || typeof container.querySelectorAll !== 'function') return;
      const controls = container.querySelectorAll('button, input, select, textarea');
      controls.forEach(ctrl => {
        if (ctrl.id === 'btnOpenCloudCfg' || ctrl.id === 'btnDarkLightToggle' ||
            ctrl.id === 'btnTestLocal' || ctrl.id === 'btnTestCloud' ||
            ctrl.id === 'otaBinFile' || ctrl.id === 'btnChooseOtaFile' || ctrl.id === 'btnAdminChooseOtaFile' ||
            (ctrl.classList && (ctrl.classList.contains('theme-chip') || ctrl.classList.contains('btn-dark-white-toggle')))) {
          return;
        }
        ctrl.disabled = !ackOk;
        if (ctrl.classList) ctrl.classList.toggle('ack-locked-hint', !ackOk);
      });
    });
    const extraSec = document.getElementById('extraTimeSection');
    if (extraSec && typeof extraSec.querySelectorAll === 'function') {
      extraSec.querySelectorAll('button, input, select').forEach(ctrl => {
        ctrl.disabled = !ackOk;
        if (ctrl.classList) ctrl.classList.toggle('ack-locked-hint', !ackOk);
      });
    }
    const extraBankStart = document.getElementById('btnStartExtraBank');
    const extraBankPause = document.getElementById('btnPauseExtraBank');
    if (extraBankStart) {
      extraBankStart.disabled = !ackOk;
      if (extraBankStart.classList) extraBankStart.classList.toggle('ack-locked-hint', !ackOk);
    }
    if (extraBankPause) {
      extraBankPause.disabled = !ackOk;
      if (extraBankPause.classList) extraBankPause.classList.toggle('ack-locked-hint', !ackOk);
    }
  }

  function updateActionButtons() {
    const btnTrigger = document.getElementById('btnManualTrigger');
    const btnVirtual = document.getElementById('btnVirtualTouchStart');
    const virtualText = document.getElementById('virtualTouchBtnText');
    const btnCancel = document.getElementById('btnCancelCycle');
    const btnReset = document.getElementById('btnResetLockout');
    const trgText = document.getElementById('triggerBtnText');
    const btnToggle = document.getElementById('btnDirectToggle');
    const toggleText = document.getElementById('directToggleText');

    const ackOk = isEspAckReady();
    applyAckUiGate(ackOk);

    // Keep one clean primary Start/Stop button instead of 3 redundant green Start buttons
    const hideSecondaryStartButtons = () => {
      if (btnVirtual) btnVirtual.style.display = 'none';
      if (btnToggle) btnToggle.style.display = 'none';
      if (btnTrigger) btnTrigger.style.display = 'inline-flex';
    };

    if (!ackOk) {
      hideSecondaryStartButtons();
      if (btnVirtual) {
        btnVirtual.disabled = true;
        btnVirtual.className = 'glass-button btn-secondary ack-locked-hint';
        if (virtualText) virtualText.textContent = '🔒 Connect & Wait ESP ACK';
      }
      if (btnTrigger) {
        btnTrigger.disabled = true;
        btnTrigger.className = 'glass-button btn-secondary ack-locked-hint';
        if (trgText) trgText.textContent = '🔒 Waiting for ESP ACK';
      }
      if (btnCancel) {
        btnCancel.disabled = true;
        btnCancel.className = 'glass-button btn-secondary ack-locked-hint';
      }
      if (btnReset) {
        btnReset.disabled = true;
        btnReset.className = 'glass-button btn-secondary ack-locked-hint';
        btnReset.title = 'Connect AP or Cloud & wait for ESP ACK first';
      }
      if (btnToggle && toggleText) {
        btnToggle.disabled = true;
        btnToggle.className = 'glass-button btn-power-toggle btn-secondary ack-locked-hint';
        toggleText.textContent = '🔒 Waiting for ESP ACK';
      }
      return;
    }

    const role = state.currentUser ? state.currentUser.role : 'guest_analytics';
    const r = getSelectedRelay();
    const remOn = Math.max(0, parseInt(r.onRemainingSec !== undefined ? r.onRemainingSec : (r.id === 1 ? state.system.onRemainingSec : 0), 10) || 0);
    const remLock = Math.max(0, parseInt(r.lockoutRemainingSec !== undefined ? r.lockoutRemainingSec : (r.id === 1 ? state.system.lockoutRemainingSec : 0), 10) || 0);
    const isRelayOn = (r.mode === 'RELAY_ON') || (r.relayActive === true);
    const isLockout = !isRelayOn && (r.mode === 'LOCKOUT' || remLock > 0);
    const hasExtraBank = (state.extraBank && (state.extraBank.remainingSec || 0) > 0);
    const simpleMode = isRelayOn || hasExtraBank || (role !== 'admin');

    // Keep Virtual D2 & Direct Toggle hidden in Extra Time / Non-Admin / Running states so only ONE clear button renders
    if (btnVirtual) {
      btnVirtual.style.display = (!simpleMode && role === 'admin' && !isLockout) ? 'inline-flex' : 'none';
      if (role === 'guest_analytics') {
        btnVirtual.disabled = true;
        btnVirtual.className = 'glass-button btn-locked';
        if (virtualText) virtualText.textContent = '🔒 App Touch Disabled (Guest)';
      } else if (isRelayOn) {
        btnVirtual.disabled = false;
        btnVirtual.className = 'glass-button btn-danger';
        if (virtualText) virtualText.textContent = '👆 Tap App Touch -> Turn OFF';
      } else if (isLockout && hasExtraBank) {
        btnVirtual.disabled = false;
        btnVirtual.className = 'glass-button btn-secondary';
        if (virtualText) virtualText.textContent = '👆 App Touch (D2 Fallback)';
      } else if (isLockout) {
        btnVirtual.disabled = false;
        btnVirtual.className = 'glass-button btn-cooldown-info';
        if (virtualText) virtualText.textContent = '🔵 Cooldown Active';
      } else {
        btnVirtual.disabled = false;
        btnVirtual.className = 'glass-button btn-secondary';
        if (virtualText) virtualText.textContent = `👆 Hardware D2 Fallback`;
      }
    }

    // Single Primary Start / Stop Button
    if (btnTrigger) {
      btnTrigger.style.display = 'inline-flex';
      if (role === 'guest_analytics') {
        btnTrigger.disabled = true;
        btnTrigger.className = 'glass-button btn-accent btn-locked';
        if (trgText) trgText.textContent = 'Controls Disabled (Guest Mode)';
      } else if (isRelayOn) {
        btnTrigger.disabled = false;
        btnTrigger.className = 'glass-button btn-danger';
        if (trgText) trgText.textContent = '🛑 TURN OFF RELAY';
      } else if (hasExtraBank) {
        btnTrigger.disabled = false;
        btnTrigger.className = 'glass-button btn-green-start';
        if (trgText) trgText.textContent = '⚡ Start Extra Time';
      } else if (isLockout) {
        btnTrigger.disabled = false;
        btnTrigger.className = 'glass-button btn-cooldown-info';
        if (trgText) trgText.textContent = '🔵 Cooldown Timer Active';
      } else {
        btnTrigger.disabled = false;
        btnTrigger.className = 'glass-button btn-green-start';
        if (trgText) trgText.textContent = (role === 'admin')
          ? `⚡ START RELAY (${(r.onHours || 7.0).toFixed(0)} HOURS)`
          : '⚡ Start Relay';
      }
    }

    if (btnCancel) {
      btnCancel.style.display = (role === 'admin' && isRelayOn) ? 'inline-flex' : 'none';
      btnCancel.className = 'glass-button btn-danger';
      btnCancel.disabled = (role === 'guest_analytics') || !isRelayOn;
    }

    if (btnReset) {
      btnReset.style.display = (role === 'admin' && isLockout) ? 'inline-flex' : 'none';
      btnReset.disabled = (role !== 'admin') || !isLockout;
      btnReset.className = 'glass-button btn-warning';
      btnReset.title = isLockout ? "Admin: Skip Days Cooldown" : "Lockout not active";
    }

    if (btnToggle && toggleText) {
      btnToggle.style.display = (!simpleMode && role === 'admin' && isLockout) ? 'inline-flex' : 'none';
      if (isRelayOn) {
        btnToggle.className = 'glass-button btn-power-toggle is-active btn-danger';
        toggleText.textContent = '🛑 Turn Relay OFF';
        btnToggle.disabled = (role === 'guest_analytics');
      } else if (hasExtraBank) {
        btnToggle.className = 'glass-button btn-power-toggle btn-secondary';
        toggleText.textContent = '⚡ Start Extra Time';
        btnToggle.disabled = (role === 'guest_analytics');
      } else if (isLockout) {
        btnToggle.className = (role === 'admin') ? 'glass-button btn-power-toggle btn-warning' : 'glass-button btn-power-toggle btn-cooldown-info';
        toggleText.textContent = (role === 'admin') ? '🔓 Cooldown Active (Tap to Bypass)' : '🔵 Locked';
        btnToggle.disabled = (role === 'guest_analytics');
      } else {
        btnToggle.className = 'glass-button btn-power-toggle btn-secondary';
        toggleText.textContent = `⚡ Start Relay (${(r.onHours || 7.0).toFixed(0)}h)`;
        btnToggle.disabled = (role === 'guest_analytics');
      }
    }
  }

  async function silenceSiren() {
    toast('Silencing 10-second lockdown touch alarm...', 'info');
    if (state.connectionMode === 'cloud') {
      await sendFirebaseCommand('SILENCE_SIREN', { requestedBy: state.currentUser ? state.currentUser.username : 'USER_APP' });
    } else {
      try {
        await fetch(`${state.espHost.replace(/\/+$/, '')}/api/control`, {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ action: 'silence_siren', userRole: state.currentUser ? state.currentUser.role : 'admin' })
        });
      } catch (e) {
        console.warn('Local silence error:', e);
      }
    }
    state.system.sirenActive = false;
    state.system.tamperAlert = false;
    updateUI();
  }

  function updateAnalyticsDisplay() {
    const mBadge = document.getElementById('analyticsMonthBadge');
    const onH = document.getElementById('anTotalOnHours');
    const offH = document.getElementById('anTotalOffHours');
    const cyc = document.getElementById('anTotalCycles');
    const ratioText = document.getElementById('dutyRatioPercent');
    const barOn = document.getElementById('ratioBarOn');
    const barOff = document.getElementById('ratioBarOff');

    if (mBadge) mBadge.textContent = state.analytics.month;
    if (onH) onH.textContent = state.analytics.totalOnHours.toFixed(1);
    if (offH) offH.textContent = state.analytics.totalOffHours.toFixed(1);
    if (cyc) cyc.textContent = state.analytics.totalCycles;
    if (ratioText) ratioText.textContent = `${state.analytics.dutyPercent}% ON`;
    if (barOn) barOn.style.width = `${state.analytics.dutyPercent}%`;
    if (barOff) barOff.style.width = `${Math.max(0, 100 - state.analytics.dutyPercent)}%`;

    // Month-End Brief Compliance Report (Req 7)
    const compBadge = document.getElementById('complianceBadge');
    const exCountEl = document.getElementById('anExtraGrantsCount');
    const exHrsEl = document.getElementById('anExtraTotalHours');
    const suspEl = document.getElementById('anSuspiciousTouchCount');
    const repMonthLbl = document.getElementById('briefReportMonthLabel');
    const repSummary = document.getElementById('briefReportSummaryText');
    const logsBody = document.getElementById('extraTimeLogsBody');

    const extraHrs = ((state.analytics.extraTimeTotalMinutes || 0) / 60.0).toFixed(1);
    if (exCountEl) exCountEl.textContent = state.analytics.extraTimeGrantsCount || 0;
    if (exHrsEl) exHrsEl.textContent = extraHrs;
    if (suspEl) suspEl.textContent = state.analytics.suspiciousTouchCount || 0;

    if (compBadge) {
      if (state.analytics.extraTimeGrantsCount === 0) {
        compBadge.textContent = '✅ SCHEDULE FOLLOWED (100%)';
        compBadge.className = 'state-badge badge-active';
      } else {
        compBadge.textContent = `⚠️ EXTRA TIME (${state.analytics.extraTimeGrantsCount} GRANTS / +${extraHrs}h)`;
        compBadge.className = 'state-badge badge-lockout';
      }
    }

    if (repMonthLbl) {
      repMonthLbl.textContent = `${state.analytics.month} & Last Month: ${state.analytics.lastMonthYear}`;
    }
    if (repSummary) {
      const currStatus = state.analytics.extraTimeGrantsCount === 0
        ? `Strict Sunday-to-Sunday schedule FOLLOWED (0 extra time grants).`
        : `Extra Time Granted ${state.analytics.extraTimeGrantsCount} time(s) totaling +${extraHrs} hours.`;
      const lastHrs = ((state.analytics.lastMonthExtraMinutes || 0) / 60.0).toFixed(1);
      const lastStatus = state.analytics.lastMonthFollowed
        ? `${state.analytics.lastMonthYear}: Strictly Followed (0 overrides, ${state.analytics.lastMonthCycles} cycles).`
        : `${state.analytics.lastMonthYear}: Extra Time Used (${state.analytics.lastMonthExtraCount} grants, +${lastHrs}h, ${state.analytics.lastMonthCycles} cycles).`;
      repSummary.innerHTML = `<strong>This Month (${escapeHtml(state.analytics.month)}):</strong> ${escapeHtml(currStatus)}<br><strong>Previous Month-End Brief:</strong> ${escapeHtml(lastStatus)}`;
    }

    if (logsBody) {
      if (!state.extraTimeLogs || state.extraTimeLogs.length === 0) {
        logsBody.innerHTML = '<tr><td colspan="4" style="color:var(--text-muted); text-align:center;">No extra time grants logged in ESP8266 storage. Strict schedule followed.</td></tr>';
      } else {
        logsBody.innerHTML = [...state.extraTimeLogs].reverse().map(ex => `
          <tr>
            <td>${escapeHtml(ex.date || '--')}</td>
            <td><strong>+${((ex.mins || 0) / 60.0).toFixed(1)} hrs</strong> (${ex.mins}m)</td>
            <td>${escapeHtml(ex.reason || 'Out of Battery')}</td>
            <td><span class="role-pill role-admin">${escapeHtml(ex.by || 'Yash_Gajjar')}</span></td>
          </tr>
        `).join('');
      }
    }
  }

  function copyBriefReport() {
    const extraHrs = ((state.analytics.extraTimeTotalMinutes || 0) / 60.0).toFixed(1);
    const lastHrs = ((state.analytics.lastMonthExtraMinutes || 0) / 60.0).toFixed(1);
    const report = [
      `=== CYBER-RELAY RTOS MONTH-END BRIEF REPORT ===`,
      `Current Month: ${state.analytics.month}`,
      `Total ON Hours: ${state.analytics.totalOnHours.toFixed(1)}h | Total OFF Hours: ${state.analytics.totalOffHours.toFixed(1)}h | Cycles: ${state.analytics.totalCycles}`,
      `Schedule Adherence: ${state.analytics.extraTimeGrantsCount === 0 ? 'STRICTLY FOLLOWED (No Extra Time)' : `EXTRA TIME GRANTED (${state.analytics.extraTimeGrantsCount} times, +${extraHrs}h)`}`,
      `Suspicious Touch Alerts: ${state.analytics.suspiciousTouchCount || 0}`,
      `Previous Month (${state.analytics.lastMonthYear}): ${state.analytics.lastMonthFollowed ? 'Followed' : `Extra Time Used (+${lastHrs}h / ${state.analytics.lastMonthExtraCount}x)`}`,
      `--- Extra Time Grant Logs ---`,
      ...(state.extraTimeLogs.length ? state.extraTimeLogs.map(x => `${x.date} | +${(x.mins/60).toFixed(1)}h | ${x.reason} | By: ${x.by}`) : ['None (100% Schedule Followed)'])
    ].join('\n');
    navigator.clipboard.writeText(report).then(() => {
      toast('Month-End Brief Report copied!', 'success');
    }).catch(() => toast('Copy failed', 'error'));
  }

  function escapeHtml(str) {
    if (!str) return '';
    return String(str)
      .replace(/&/g, '&amp;')
      .replace(/</g, '&lt;')
      .replace(/>/g, '&gt;')
      .replace(/"/g, '&quot;')
      .replace(/'/g, '&#039;');
  }

  function toast(message, type = 'info') {
    const container = document.getElementById('toastContainer');
    if (!container) return;
    const el = document.createElement('div');
    el.className = `toast toast-${type}`;
    el.textContent = message;
    container.appendChild(el);
    if (window.AndroidNative && typeof window.AndroidNative.showToast === 'function') {
      try { window.AndroidNative.showToast(message); } catch (ignored) { }
    }
    setTimeout(() => {
      el.style.opacity = '0';
      el.style.transform = 'translateY(-6px)';
      el.style.transition = 'all 0.3s ease';
      setTimeout(() => el.remove(), 300);
    }, 3200);
  }

  function vibrate(ms = 60) {
    if (window.AndroidNative && typeof window.AndroidNative.vibrateAlert === 'function') {
      try { window.AndroidNative.vibrateAlert(ms); } catch (ignored) { }
    } else if (navigator.vibrate) {
      navigator.vibrate(ms);
    }
  }

  // Public Interface
  return {
    init,
    setConnectionMode,
    switchView,
    openSidebar,
    closeSidebar,
    switchAuthTab,
    selectRoleLogin,
    fillPreset,
    togglePasswordVisibility,
    handleSignInSubmit,
    handleRegisterSubmit,
    logout,
    handleTriggerClick,
    handleToggleClick,
    cancelCycle,
    restartCycle,
    resetLockout,
    extendActiveTimer,
    extendActiveTimerCustom,
    grantExtraTime,
    grantExtraTimeCustom,
    syncPhoneTimeToEsp,
    copyBriefReport,
    toggleUserStatus,
    clearCloudLogs,
    showLocalWifiModal,
    closeLocalWifiModal,
    retryLocalConnection,
    requestEspAckNow,
    fetchStatus,
    dismissAdminApprovalModal,
    submitAdminApproval,
    rejectAdminApproval,
    cancelWaitingRequest,
    onTimerInput,
    saveTimers,
    saveAutoSchedule,
    applyQuickSchedule,
    openCloudConfigModal,
    closeCloudConfigModal,
    saveCloudSettings,
    testCloudConnection,
    testLocalConnection,
    testVercelConnection,
    uploadOtaFirmware,
    otaUploadFullDirectAp,
    otaSelectAndUpload16Parts,
    onOtaPartsSelected,
    autoChunkedOtaFromServer,
    rollbackOtaFirmware,
    triggerOtaFilePicker,
    onOtaFileSelected,
    setOtaPort500,
    fetchModbusSnapshot,
    writeModbusCmd,
    submitCustomModbusWrite,
    testOtaBeeps,
    openInstallModal,
    closeInstallModal,
    triggerOneTapInstall,
    openAltStoreSource,
    installSignedIpaOta,
    saveCustomWidgetStudio,
    pinAndroidWidget,
    openForgotPasswordModal,
    closeForgotPasswordModal,
    onResetUserChange,
    submitForgotPassword,
    dismissConnNotice,
    // Multi-relay & notifications
    selectRelayTab,
    openAddRelayModal,
    openEditRelayModal,
    closeAddRelayModal,
    handleRelayFormSubmit,
    deleteRelay,
    openNotificationsModal,
    closeNotificationsModal,
    clearAllNotifications,
    testPhonePushNotification,
    enableBrowserPushPermission,
    onAppResume,
    testBuzzerSound,
    triggerAckHandshake,
    silenceSiren,
    // Themes, OTP, Dual Touch, Unified Time, Extra Time Bank Edit & 4x4 Widget
    setTheme,
    toggleDarkLightMode,
    triggerVirtualTouch,
    grantUnifiedTime,
    grantUnifiedTimeCustom,
    startExtraTimeBank,
    adjustExtraTimeBank,
    updateExtraTimeBankCustom,
    clearExtraTimeBankNow,
    setWidgetMetric,
    setWidgetSize,
    openWidgetQuickFocus,
    closeWidgetQuickFocus,
    verifyLoginOtp,
    resendLoginOtp,
    revealOfflineOtpHint,
    cancelOtpLogin,
    handleQrTokenLogin,
    scanQrImageFile,
    adminIssueUserOtp,
    generateAccountQrCode,
    copyAccountQrToken,
    downloadAccountQr,
    // Live Console
    setConsoleFilter,
    toggleConsoleStreaming,
    clearConsoleLogs,
    copyConsoleLogs,
    sendQuickCommand,
    handleConsoleInputSubmit,
    executeConsoleCommand
  };
})();

// Start App when DOM is loaded
window.addEventListener('DOMContentLoaded', () => {
  App.init();
  try {
    if (typeof navigator !== 'undefined' && 'serviceWorker' in navigator && window.location && window.location.protocol && window.location.protocol.startsWith('http')) {
      navigator.serviceWorker.register('/sw.js').catch(() => {});
    }
  } catch (e) {}
});
