const crypto = require('crypto');

const PREDEFINED_USERS = [
  { id: 1, username: 'Yash_Gajjar', passHash: sha256('Iamyashacker@17'), role: 'admin', status: 'active', created: '2026-11-11' },
  { id: 2, username: 'Mahi_Gajjar', passHash: sha256('MahiSecure#2026'), role: 'guarded_operator', status: 'active', created: '2026-11-11' },
  { id: 3, username: 'Guest', passHash: sha256('Guest@123'), role: 'guest_analytics', status: 'active', created: '2026-11-11' }
];

const memFallback = {
  users: [...PREDEFINED_USERS],
  userData: {},
  telemetry: null,
  command: null
};

function sha256(str) {
  return crypto.createHash('sha256').update(String(str || '')).digest('hex');
}

function getSecret() {
  return process.env.AUTH_SECRET || process.env.VERCEL_PROJECT_ID || 'CyberRelay_RTOS_2026_DefaultSecret';
}

function signToken(payload) {
  const body = Buffer.from(JSON.stringify(payload)).toString('base64url');
  const sig = crypto.createHmac('sha256', getSecret()).update(body).digest('base64url');
  return `${body}.${sig}`;
}

function verifyToken(token) {
  if (!token || !String(token).includes('.')) return null;
  const [body, sig] = String(token).split('.');
  const expected = crypto.createHmac('sha256', getSecret()).update(body).digest('base64url');
  if (sig !== expected) return null;
  try {
    return JSON.parse(Buffer.from(body, 'base64url').toString('utf8'));
  } catch (e) {
    return null;
  }
}

function getKvConfig() {
  const url = process.env.KV_REST_API_URL || process.env.UPSTASH_REDIS_REST_URL || '';
  const token = process.env.KV_REST_API_TOKEN || process.env.UPSTASH_REDIS_REST_TOKEN || '';
  return url && token ? { url: url.replace(/\/+$/, ''), token } : null;
}

function getFirebaseBase() {
  const raw = process.env.FIREBASE_RTDB_URL || 'https://cyber-relay-rtos-default-rtdb.firebaseio.com';
  return raw.replace(/\/+$/, '');
}

async function storeGet(key, defaultVal = null) {
  const kv = getKvConfig();
  if (kv) {
    try {
      const r = await fetch(`${kv.url}/get/${encodeURIComponent(key)}`, {
        headers: { Authorization: `Bearer ${kv.token}` }
      });
      if (r.ok) {
        const j = await r.json();
        if (j && j.result !== null && j.result !== undefined) {
          return typeof j.result === 'string' ? JSON.parse(j.result) : j.result;
        }
      }
    } catch (e) {}
  }

  try {
    const auth = process.env.FIREBASE_AUTH ? `?auth=${encodeURIComponent(process.env.FIREBASE_AUTH)}` : '';
    const r = await fetch(`${getFirebaseBase()}/vercel_store/${encodeURIComponent(key)}.json${auth}`);
    if (r.ok) {
      const d = await r.json();
      if (d !== null && d !== undefined) return d;
    }
  } catch (e) {}

  return memFallback[key] !== undefined ? memFallback[key] : defaultVal;
}

async function storeSet(key, val) {
  memFallback[key] = val;
  const kv = getKvConfig();
  if (kv) {
    try {
      await fetch(`${kv.url}/set/${encodeURIComponent(key)}`, {
        method: 'POST',
        headers: { Authorization: `Bearer ${kv.token}`, 'Content-Type': 'application/json' },
        body: JSON.stringify(JSON.stringify(val))
      });
      return 'kv';
    } catch (e) {}
  }

  try {
    const auth = process.env.FIREBASE_AUTH ? `?auth=${encodeURIComponent(process.env.FIREBASE_AUTH)}` : '';
    const r = await fetch(`${getFirebaseBase()}/vercel_store/${encodeURIComponent(key)}.json${auth}`, {
      method: 'PUT',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(val)
    });
    if (r.ok) return 'firebase';
  } catch (e) {}

  return 'memory';
}

function sendCors(res) {
  res.setHeader('Access-Control-Allow-Origin', '*');
  res.setHeader('Access-Control-Allow-Methods', 'GET,POST,OPTIONS');
  res.setHeader('Access-Control-Allow-Headers', 'Content-Type, Authorization');
  res.setHeader('Cache-Control', 'no-store');
}

module.exports = {
  PREDEFINED_USERS,
  sha256,
  signToken,
  verifyToken,
  getKvConfig,
  storeGet,
  storeSet,
  sendCors
};
