const fs = require('fs');
const path = require('path');
const zlib = require('zlib');

const webAppDir = path.join(__dirname, '..', 'web_app');
const targetHeader = path.join(__dirname, '..', 'firmware', 'include', 'web_assets.h');
const targetHeaderArduino = path.join(__dirname, '..', 'arduino_sketch', 'esp8266_relay_rtos', 'web_assets.h');
const targetDataHtml = path.join(__dirname, '..', 'firmware', 'data', 'index.html');

console.log('Packaging Web App for ESP8266...');

let html = fs.readFileSync(path.join(webAppDir, 'index.html'), 'utf-8');
const css = fs.readFileSync(path.join(webAppDir, 'style.css'), 'utf-8');
const js = fs.readFileSync(path.join(webAppDir, 'app.js'), 'utf-8');

// Replace external CSS and JS links with inlined content
html = html.replace('<link rel="stylesheet" href="style.css">', `<style>\n${css}\n</style>`);
html = html.replace('<script src="app.js"></script>', `<script>\n${js}\n</script>`);

// Write standalone inlined HTML to data/index.html
fs.writeFileSync(targetDataHtml, html, 'utf-8');
console.log(`Saved inlined HTML to ${targetDataHtml} (${(html.length / 1024).toFixed(1)} KB)`);

// Gzip-compress HTML so ESP8266 Flash usage drops by ~340 KB & loads 5x faster over SoftAP
const gz = zlib.gzipSync(Buffer.from(html, 'utf-8'), { level: 9 });
const hexRows = [];
for (let i = 0; i < gz.length; i += 24) {
  const slice = Array.from(gz.subarray(i, i + 24)).map(b => `0x${b.toString(16).padStart(2, '0')}`);
  hexRows.push('  ' + slice.join(','));
}

const headerContent = `#pragma once
#include <Arduino.h>

/**
 * Auto-generated gzip-compressed embedded Web App asset.
 * Raw HTML: ${(html.length / 1024).toFixed(1)} KB -> GZIP PROGMEM: ${(gz.length / 1024).toFixed(1)} KB
 */
static const size_t PAGE_INDEX_GZ_LEN = ${gz.length};
static const uint8_t PAGE_INDEX_GZ[] PROGMEM = {
${hexRows.join(',\n')}
};
`;

fs.writeFileSync(targetHeader, headerContent, 'utf-8');
fs.writeFileSync(targetHeaderArduino, headerContent, 'utf-8');
console.log(`Saved gzip C++ header (${(gz.length / 1024).toFixed(1)} KB) to ${targetHeader} & ${targetHeaderArduino}`);
console.log('Web asset generation complete!');

