const { sendCors } = require('./_store');

const DEFAULT_IPA_URL = 'https://github.com/YashGajjar7017/RTOS-Esp8266-Relay-Management/releases/download/v3.2.0/CyberRelay-RTOS.ipa';

function escapeXml(str) {
  return String(str || '')
    .replace(/&/g, '&amp;')
    .replace(/</g, '&lt;')
    .replace(/>/g, '&gt;')
    .replace(/"/g, '&quot;')
    .replace(/'/g, '&apos;');
}

module.exports = async (req, res) => {
  sendCors(res);
  if (req.method === 'OPTIONS') return res.status(204).end();

  const host = req.headers['x-forwarded-host'] || req.headers.host || 'localhost';
  const proto = String(req.headers['x-forwarded-proto'] || 'https').split(',')[0].trim();
  const baseUrl = `${proto}://${host}`;
  const rawIpa = (req.query && req.query.ipa) ? String(req.query.ipa).trim() : '';
  const ipaUrl = /^https?:\/\//i.test(rawIpa) ? rawIpa : DEFAULT_IPA_URL;
  const icon512 = `${baseUrl}/icon-512.png`;
  const icon57 = `${baseUrl}/apple-touch-icon.png`;

  const plist = `<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>items</key>
  <array>
    <dict>
      <key>assets</key>
      <array>
        <dict>
          <key>kind</key>
          <string>software-package</string>
          <key>url</key>
          <string>${escapeXml(ipaUrl)}</string>
        </dict>
        <dict>
          <key>kind</key>
          <string>display-image</string>
          <key>url</key>
          <string>${escapeXml(icon57)}</string>
        </dict>
        <dict>
          <key>kind</key>
          <string>full-size-image</string>
          <key>url</key>
          <string>${escapeXml(icon512)}</string>
        </dict>
      </array>
      <key>metadata</key>
      <dict>
        <key>bundle-identifier</key>
        <string>com.cyberrelay.app</string>
        <key>bundle-version</key>
        <string>3.2.0</string>
        <key>kind</key>
        <string>software</string>
        <key>title</key>
        <string>CyberRelay RTOS</string>
      </dict>
    </dict>
  </array>
</dict>
</plist>
`;

  res.setHeader('Content-Type', 'application/xml; charset=utf-8');
  res.setHeader('Cache-Control', 'no-store');
  res.status(200).send ? res.status(200).send(plist) : res.status(200).end(plist);
};
