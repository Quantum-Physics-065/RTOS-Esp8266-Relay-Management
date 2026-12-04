const { storeGet, storeSet, sendCors } = require('./_store');

module.exports = async (req, res) => {
  sendCors(res);
  if (req.method === 'OPTIONS') return res.status(204).end();

  if (req.method === 'GET') {
    const cmd = await storeGet('command', null);
    return res.status(200).json(cmd || { action: null });
  }

  if (req.method === 'POST') {
    const body = typeof req.body === 'string' ? JSON.parse(req.body || '{}') : (req.body || {});
    if (!body.action) return res.status(400).json({ success: false, message: 'Missing command action' });
    const cmd = {
      ...body,
      cmdId: body.cmdId || `v_${Date.now()}`,
      timestamp: Math.floor(Date.now() / 1000)
    };
    const backend = await storeSet('command', cmd);
    return res.status(200).json({ success: true, dispatched: cmd, storageBackend: backend });
  }

  return res.status(405).json({ error: 'Method not allowed' });
};
