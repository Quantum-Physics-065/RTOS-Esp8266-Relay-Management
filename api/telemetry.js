const { storeGet, storeSet, sendCors } = require('./_store');

module.exports = async (req, res) => {
  sendCors(res);
  if (req.method === 'OPTIONS') return res.status(204).end();

  if (req.method === 'GET') {
    const data = await storeGet('telemetry', null);
    return res.status(200).json(data || { offline: true, message: 'No ESP telemetry cached on Vercel yet' });
  }

  if (req.method === 'POST' || req.method === 'PUT') {
    const payload = typeof req.body === 'string' ? JSON.parse(req.body || '{}') : (req.body || {});
    payload.serverSyncedAt = Math.floor(Date.now() / 1000);
    const backend = await storeSet('telemetry', payload);
    return res.status(200).json({ success: true, storageBackend: backend, serverSyncedAt: payload.serverSyncedAt });
  }

  return res.status(405).json({ error: 'Method not allowed' });
};
