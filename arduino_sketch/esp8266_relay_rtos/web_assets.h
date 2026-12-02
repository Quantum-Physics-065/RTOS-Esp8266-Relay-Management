#pragma once
#include <Arduino.h>

/**
 * Auto-generated embedded Web App asset.
 * Contains complete responsive Single Page Application with styling,
 * real-time SVG countdown, and client logic stored directly in ESP8266 Flash PROGMEM.
 */

static const char PAGE_INDEX[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">

<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <meta name="theme-color" content="#08090c">
  <title>CYBER-RELAY RTOS // Smart IoT &amp; Firebase Control</title>
  <style>
/* CYBER-RELAY RTOS // Apple Glassy Prism Obsidian Amber Luxury Design System */
:root {
  --bg-deep: #08090c;
  --bg-surface: #0f1117;
  --bg-card: rgba(18, 21, 29, 0.85);
  --bg-card-hover: rgba(26, 30, 42, 0.92);

  --border-subtle: rgba(255, 255, 255, 0.08);
  --border-glow: rgba(245, 158, 11, 0.28);

  --accent-cyan: #fbbf24;
  --accent-cyan-glow: rgba(245, 158, 11, 0.4);
  --accent-blue: #d97706;
  --accent-emerald: #fbbf24;
  --accent-emerald-glow: rgba(245, 158, 11, 0.35);
  --accent-amber: #f59e0b;
  --accent-amber-glow: rgba(245, 158, 11, 0.45);
  --accent-rose: #f43f5e;
  --accent-rose-glow: rgba(244, 63, 94, 0.35);
  --accent-gold: #fbbf24;
  --accent-purple: #d97706;

  --text-primary: #f8fafc;
  --text-secondary: #94a3b8;
  --text-muted: #64748b;

  --radius-sm: 8px;
  --radius-md: 14px;
  --radius-lg: 20px;
  --radius-full: 9999px;

  --font-main: -apple-system, BlinkMacSystemFont, 'SF Pro Display', 'Plus Jakarta Sans', system-ui, sans-serif;
  --font-mono: 'SF Mono', 'JetBrains Mono', Menlo, monospace;
}

* {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
}

/* Global Hidden Utility */
.hidden {
  display: none !important;
}

html,
body {
  overflow-anchor: none;
}

body {
  background-color: var(--bg-deep);
  color: var(--text-primary);
  font-family: var(--font-main);
  min-height: 100vh;
  position: relative;
  overflow-x: hidden;
  line-height: 1.5;
  -webkit-font-smoothing: antialiased;
}

/* Ambient glow orbs (Warm dark amber / golden refraction) */
.ambient-glow {
  position: fixed;
  border-radius: 50%;
  pointer-events: none;
  z-index: 0;
  opacity: 0.16;
}

.glow-1 {
  width: 360px;
  height: 360px;
  background: radial-gradient(circle, rgba(245, 158, 11, 0.4) 0%, rgba(245, 158, 11, 0) 70%);
  top: -80px;
  left: -80px;
}

.glow-2 {
  width: 420px;
  height: 420px;
  background: radial-gradient(circle, rgba(217, 119, 6, 0.3) 0%, rgba(217, 119, 6, 0) 70%);
  bottom: -80px;
  right: -80px;
}

.glow-3 {
  display: none;
}

/* Base Glass Card (Apple Glassy Prism aesthetic: frosted dark acrylic with specular rim highlight) */
.glass-card {
  background: rgba(16, 18, 25, 0.88);
  backdrop-filter: blur(12px);
  -webkit-backdrop-filter: blur(12px);
  border: 1px solid rgba(255, 255, 255, 0.08);
  border-radius: var(--radius-lg);
  box-shadow: 0 16px 36px -10px rgba(0, 0, 0, 0.75), inset 0 1px 1px 0 rgba(255, 255, 255, 0.12), inset 0 0 0 1px rgba(251, 191, 36, 0.08);
  transition: all 0.25s cubic-bezier(0.16, 1, 0.3, 1);
}

.glass-card:hover {
  border-color: rgba(251, 191, 36, 0.22);
}

/* App Layout */
.app-layout {
  position: relative;
  z-index: 1;
  max-width: 1280px;
  margin: 0 auto;
  padding: 24px 20px 40px;
  display: flex;
  flex-direction: column;
  gap: 20px;
}

/* Header */
.app-header {
  padding: 16px 24px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 16px;
  flex-wrap: wrap;
}

.header-brand {
  display: flex;
  align-items: center;
  gap: 14px;
}

.brand-icon {
  width: 46px;
  height: 46px;
  border-radius: var(--radius-md);
  background: linear-gradient(135deg, #fbbf24, #d97706);
  display: flex;
  align-items: center;
  justify-content: center;
  color: #08090c;
  box-shadow: 0 0 24px rgba(245, 158, 11, 0.45);
}

.brand-icon svg {
  width: 24px;
  height: 24px;
}

.brand-info h1 {
  font-size: 1.35rem;
  font-weight: 800;
  letter-spacing: -0.02em;
  display: flex;
  align-items: center;
  gap: 10px;
}

.badge-rtos {
  font-family: var(--font-mono);
  font-size: 0.68rem;
  font-weight: 700;
  padding: 3px 8px;
  border-radius: var(--radius-full);
  background: rgba(245, 158, 11, 0.15);
  color: var(--accent-cyan);
  border: 1px solid rgba(245, 158, 11, 0.35);
  text-shadow: 0 0 8px var(--accent-cyan-glow);
}

.subtitle {
  font-size: 0.8rem;
  color: var(--text-secondary);
}

.header-meta {
  display: flex;
  align-items: center;
  gap: 12px;
  flex-wrap: wrap;
}

/* Connection Mode Switcher (Local AP vs Firebase Cloud) */
.conn-mode-switcher {
  display: flex;
  background: rgba(0, 0, 0, 0.4);
  padding: 3px;
  border-radius: var(--radius-full);
  border: 1px solid var(--border-subtle);
}

.mode-btn {
  background: none;
  border: none;
  color: var(--text-muted);
  font-family: var(--font-mono);
  font-size: 0.72rem;
  font-weight: 700;
  padding: 5px 12px;
  border-radius: var(--radius-full);
  cursor: pointer;
  transition: all 0.2s ease;
}

.mode-btn.active {
  background: linear-gradient(135deg, #fbbf24, #f59e0b);
  color: #08090c;
  font-weight: 800;
  box-shadow: 0 0 10px var(--accent-cyan-glow);
}

.status-pill {
  display: flex;
  align-items: center;
  gap: 8px;
  padding: 8px 14px;
  border-radius: var(--radius-full);
  font-size: 0.75rem;
  font-weight: 600;
  font-family: var(--font-mono);
  border: 1px solid var(--border-subtle);
  background: rgba(15, 23, 42, 0.6);
}

.status-pill.online {
  color: #fbbf24;
  border-color: rgba(251, 191, 36, 0.4);
  background: rgba(245, 158, 11, 0.12);
}

.status-pill.offline {
  color: var(--accent-rose);
  border-color: rgba(244, 63, 94, 0.3);
}

.pulsing-dot {
  width: 8px;
  height: 8px;
  border-radius: 50%;
  background-color: currentColor;
  box-shadow: 0 0 10px currentColor;
  animation: pulseDot 1.8s infinite ease-in-out;
}

@keyframes pulseDot {

  0%,
  100% {
    opacity: 1;
    transform: scale(1);
  }

  50% {
    opacity: 0.4;
    transform: scale(0.85);
  }
}

.user-pill {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 6px 12px 6px 6px;
  cursor: pointer;
}

.avatar-ring {
  width: 32px;
  height: 32px;
  border-radius: 50%;
  background: linear-gradient(135deg, #f59e0b, #d97706);
  display: flex;
  align-items: center;
  justify-content: center;
  font-weight: 700;
  font-size: 0.85rem;
  color: #08090c;
}

.avatar-ring.role-admin {
  background: linear-gradient(135deg, #fbbf24, #d97706);
}

.avatar-ring.role-guarded {
  background: linear-gradient(135deg, #fbbf24, #b45309);
  color: #08090c;
}

.avatar-ring.role-guest {
  background: linear-gradient(135deg, #64748b, #475569);
}

.user-info-text {
  display: flex;
  flex-direction: column;
  line-height: 1.1;
  text-align: left;
}

#currentUserName {
  font-size: 0.82rem;
  font-weight: 700;
}

.role-tag {
  font-size: 0.62rem;
  font-family: var(--font-mono);
  color: var(--accent-cyan);
  text-transform: uppercase;
}

/* Role Banner Notices */
.role-banner {
  display: flex;
  align-items: center;
  gap: 12px;
  padding: 12px 18px;
  border-radius: var(--radius-md);
  font-size: 0.82rem;
  border: 1px solid transparent;
}

.role-banner svg {
  width: 20px;
  height: 20px;
  flex-shrink: 0;
}

.role-banner.hidden {
  display: none !important;
}

.guest-banner {
  background: rgba(148, 163, 184, 0.08);
  border-color: rgba(148, 163, 184, 0.25);
  color: #cbd5e1;
}

.guarded-banner {
  background: rgba(245, 158, 11, 0.1);
  border-color: rgba(245, 158, 11, 0.3);
  color: #fbbf24;
}

/* Dashboard Grid */
.dashboard-grid {
  display: grid;
  grid-template-columns: 1.15fr 0.85fr;
  gap: 24px;
}

@media (max-width: 960px) {
  .dashboard-grid {
    grid-template-columns: 1fr;
  }
}

.grid-card {
  padding: 24px;
  display: flex;
  flex-direction: column;
  gap: 20px;
}

.card-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
}

.eyebrow {
  font-size: 0.68rem;
  font-family: var(--font-mono);
  font-weight: 700;
  letter-spacing: 0.08em;
  color: var(--accent-cyan);
  text-transform: uppercase;
  display: block;
  margin-bottom: 2px;
}

.card-title-group h2 {
  font-size: 1.22rem;
  font-weight: 700;
  letter-spacing: -0.01em;
}

/* State Badge */
.state-badge {
  padding: 6px 14px;
  border-radius: var(--radius-full);
  font-size: 0.78rem;
  font-family: var(--font-mono);
  font-weight: 700;
  display: flex;
  align-items: center;
  gap: 8px;
  border: 1px solid transparent;
  transition: all 0.3s ease;
}

.badge-idle {
  background: rgba(16, 185, 129, 0.12);
  color: #34d399;
  border-color: rgba(16, 185, 129, 0.3);
}

.badge-active {
  background: rgba(245, 158, 11, 0.18);
  color: #fbbf24;
  border-color: rgba(245, 158, 11, 0.45);
  box-shadow: 0 0 20px rgba(245, 158, 11, 0.3);
}

.badge-lockout {
  background: rgba(245, 158, 11, 0.15);
  color: #fbbf24;
  border-color: rgba(245, 158, 11, 0.4);
  box-shadow: 0 0 20px rgba(245, 158, 11, 0.25);
}

/* Radial Countdown Container */
.countdown-radial-container {
  position: relative;
  display: flex;
  align-items: center;
  justify-content: center;
  margin: 10px auto;
  width: 270px;
  height: 270px;
}

.radial-svg {
  width: 100%;
  height: 100%;
  transform: rotate(-90deg);
}

.radial-bg {
  fill: none;
  stroke: rgba(255, 255, 255, 0.05);
  stroke-width: 14;
}

.radial-progress {
  fill: none;
  stroke: url(#cyanGlow);
  stroke-width: 14;
  stroke-linecap: round;
  stroke-dasharray: 691;
  stroke-dashoffset: 0;
  transition: stroke-dashoffset 0.8s ease, stroke 0.5s ease;
  filter: drop-shadow(0 0 10px rgba(245, 158, 11, 0.45));
}

.radial-center-content {
  position: absolute;
  inset: 0;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  text-align: center;
  padding: 24px;
}

.relay-bulb-indicator {
  width: 48px;
  height: 48px;
  border-radius: 50%;
  background: rgba(255, 255, 255, 0.05);
  display: flex;
  align-items: center;
  justify-content: center;
  color: var(--text-muted);
  margin-bottom: 6px;
  transition: all 0.3s ease;
}

.relay-bulb-indicator.bulb-on {
  background: rgba(245, 158, 11, 0.2);
  color: var(--accent-cyan);
  box-shadow: 0 0 25px var(--accent-cyan-glow);
  transform: scale(1.05);
}

.relay-bulb-indicator svg {
  width: 26px;
  height: 26px;
}

.countdown-label {
  font-size: 0.68rem;
  font-family: var(--font-mono);
  font-weight: 700;
  letter-spacing: 0.06em;
  color: var(--text-secondary);
  text-transform: uppercase;
  margin-bottom: 3px;
}

.digital-clock {
  font-family: var(--font-mono);
  font-size: 1.12rem;
  font-weight: 700;
  letter-spacing: 0.02em;
  color: #fff;
  font-variant-numeric: tabular-nums;
  background: rgba(0, 0, 0, 0.45);
  border: 1px solid rgba(255, 255, 255, 0.08);
  border-radius: 8px;
  padding: 4px 10px;
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 2px;
  white-space: nowrap;
  box-shadow: 0 4px 12px rgba(0, 0, 0, 0.3);
}

.digital-clock .unit {
  font-size: 0.68rem;
  color: var(--accent-cyan);
  margin-right: 3px;
  font-weight: 600;
}

.sub-status {
  font-size: 0.68rem;
  color: var(--text-muted);
  margin-top: 5px;
  max-width: 190px;
  line-height: 1.25;
}

/* Hardware Status Tiles */
.hardware-tiles-row {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 12px;
}

@media (max-width: 580px) {
  .hardware-tiles-row {
    grid-template-columns: 1fr;
  }
}

.hw-tile {
  background: rgba(255, 255, 255, 0.025);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 12px 14px;
  display: flex;
  flex-direction: column;
  gap: 4px;
}

.hw-label {
  font-size: 0.65rem;
  font-family: var(--font-mono);
  font-weight: 700;
  color: var(--text-muted);
}

.hw-val-group {
  display: flex;
  align-items: center;
  gap: 8px;
}

.hw-val-group strong {
  font-size: 1.05rem;
  font-weight: 700;
}

.hw-sub {
  font-size: 0.68rem;
  color: var(--text-secondary);
}

.status-dot {
  width: 9px;
  height: 9px;
  border-radius: 50%;
}

.dot-off {
  background: var(--text-muted);
}

.dot-active {
  background: var(--accent-cyan);
  box-shadow: 0 0 10px var(--accent-cyan);
}

.dot-disabled {
  background: var(--text-muted);
}

.dot-warning {
  background: var(--accent-amber);
  box-shadow: 0 0 10px var(--accent-amber);
}

/* Glass Buttons */
.glass-button {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 8px;
  padding: 11px 18px;
  border-radius: var(--radius-md);
  font-family: var(--font-main);
  font-weight: 600;
  font-size: 0.88rem;
  cursor: pointer;
  border: 1px solid var(--border-subtle);
  background: rgba(255, 255, 255, 0.04);
  color: var(--text-primary);
  transition: all 0.2s cubic-bezier(0.16, 1, 0.3, 1);
  text-decoration: none;
}

.glass-button:hover:not(:disabled) {
  background: rgba(255, 255, 255, 0.09);
  border-color: rgba(255, 255, 255, 0.2);
  transform: translateY(-1px);
}

.glass-button:disabled {
  opacity: 0.35;
  cursor: not-allowed;
  pointer-events: none;
}

.glass-button svg {
  width: 18px;
  height: 18px;
}

.btn-accent {
  background: linear-gradient(135deg, #fbbf24, #d97706);
  border-color: rgba(251, 191, 36, 0.5);
  color: #08090c;
  font-weight: 800;
  box-shadow: 0 4px 18px rgba(245, 158, 11, 0.4);
}

.btn-accent:hover:not(:disabled) {
  background: linear-gradient(135deg, #f59e0b, #b45309);
  box-shadow: 0 6px 24px rgba(245, 158, 11, 0.6);
  color: #08090c;
}

.btn-primary {
  background: linear-gradient(135deg, #fbbf24, #f59e0b);
  border-color: rgba(251, 191, 36, 0.5);
  color: #08090c;
  font-weight: 800;
  box-shadow: 0 4px 18px rgba(245, 158, 11, 0.4);
}

.btn-danger {
  background: rgba(244, 63, 94, 0.12);
  border-color: rgba(244, 63, 94, 0.35);
  color: #fb7185;
}

.btn-warning {
  background: rgba(245, 158, 11, 0.12);
  border-color: rgba(245, 158, 11, 0.35);
  color: #fbbf24;
}

.btn-gold {
  background: linear-gradient(135deg, #d97706, #b45309);
  border-color: rgba(251, 191, 36, 0.5);
  color: #ffffff;
  box-shadow: 0 4px 18px rgba(217, 119, 6, 0.35);
}

.icon-btn-sm {
  background: none;
  border: none;
  color: var(--text-muted);
  cursor: pointer;
  padding: 4px;
  display: flex;
  align-items: center;
  justify-content: center;
  border-radius: var(--radius-sm);
  transition: all 0.2s;
}

.icon-btn-sm:hover {
  color: var(--text-primary);
  background: rgba(255, 255, 255, 0.1);
}

.icon-btn-sm svg {
  width: 16px;
  height: 16px;
}

.action-buttons-group {
  display: flex;
  flex-direction: column;
  gap: 10px;
}

/* MONTHLY ANALYTICS SECTION (Guest & All Users) */
.analytics-metrics-grid {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 12px;
}

@media (max-width: 580px) {
  .analytics-metrics-grid {
    grid-template-columns: 1fr;
  }
}

.metric-box {
  background: rgba(255, 255, 255, 0.025);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 16px 14px;
  display: flex;
  flex-direction: column;
  gap: 6px;
}

.metric-box.box-on {
  border-color: rgba(245, 158, 11, 0.35);
  background: rgba(245, 158, 11, 0.06);
}

.metric-box.box-off {
  border-color: rgba(148, 163, 184, 0.25);
  background: rgba(148, 163, 184, 0.03);
}

.metric-box.box-cycles {
  border-color: rgba(245, 158, 11, 0.3);
  background: rgba(245, 158, 11, 0.04);
}

.metric-icon {
  font-size: 1.25rem;
}

.metric-data {
  display: flex;
  align-items: baseline;
  gap: 4px;
}

.metric-num {
  font-family: var(--font-mono);
  font-size: 1.45rem;
  font-weight: 800;
  color: var(--text-primary);
}

.metric-unit {
  font-size: 0.72rem;
  color: var(--text-secondary);
  font-family: var(--font-mono);
}

.metric-label {
  font-size: 0.7rem;
  color: var(--text-muted);
}

/* Monthly Duty Cycle Ratio Bar */
.analytics-bar-wrapper {
  background: rgba(255, 255, 255, 0.02);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 14px 16px;
  display: flex;
  flex-direction: column;
  gap: 10px;
}

.bar-header {
  display: flex;
  justify-content: space-between;
  font-size: 0.8rem;
}

.bar-header strong {
  font-family: var(--font-mono);
  color: var(--accent-cyan);
}

.ratio-bar-track {
  width: 100%;
  height: 10px;
  border-radius: var(--radius-full);
  background: rgba(255, 255, 255, 0.08);
  display: flex;
  overflow: hidden;
}

.ratio-bar-fill.on-fill {
  background: linear-gradient(90deg, #fbbf24, #d97706);
  box-shadow: 0 0 10px rgba(245, 158, 11, 0.5);
  transition: width 0.6s ease;
}

.ratio-bar-fill.off-fill {
  background: #334155;
  transition: width 0.6s ease;
}

.ratio-bar-legend {
  display: flex;
  align-items: center;
  font-size: 0.7rem;
  color: var(--text-muted);
}

.legend-dot {
  width: 7px;
  height: 7px;
  border-radius: 50%;
  margin-right: 6px;
}

.dot-cyan {
  background: var(--accent-cyan);
  box-shadow: 0 0 6px var(--accent-cyan);
}

.dot-slate {
  background: #64748b;
}

/* Right Stack Cards */
.right-stack {
  display: flex;
  flex-direction: column;
  gap: 24px;
}

.info-badge {
  font-size: 0.7rem;
  font-family: var(--font-mono);
  background: rgba(255, 255, 255, 0.06);
  padding: 4px 10px;
  border-radius: var(--radius-full);
  color: var(--text-secondary);
}

/* Config Controls */
.config-controls {
  display: flex;
  flex-direction: column;
  gap: 18px;
}

.control-box {
  background: rgba(255, 255, 255, 0.02);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 16px;
}

.control-header {
  display: flex;
  justify-content: space-between;
  align-items: flex-start;
  margin-bottom: 12px;
}

.control-info label {
  font-size: 0.92rem;
  font-weight: 700;
  display: block;
}

.control-desc {
  font-size: 0.74rem;
  color: var(--text-secondary);
}

.number-display {
  font-family: var(--font-mono);
  font-size: 1.25rem;
  font-weight: 700;
  color: var(--accent-cyan);
}

.number-display .unit {
  font-size: 0.75rem;
  color: var(--text-secondary);
}

.slider-wrapper input[type="range"] {
  width: 100%;
  height: 6px;
  border-radius: 3px;
  background: rgba(255, 255, 255, 0.1);
  outline: none;
  -webkit-appearance: none;
  cursor: pointer;
}

.slider-wrapper input[type="range"]::-webkit-slider-thumb {
  -webkit-appearance: none;
  width: 20px;
  height: 20px;
  border-radius: 50%;
  background: var(--accent-cyan);
  box-shadow: 0 0 12px var(--accent-cyan-glow);
  cursor: pointer;
  transition: transform 0.1s;
}

.slider-ticks {
  display: flex;
  justify-content: space-between;
  font-family: var(--font-mono);
  font-size: 0.65rem;
  color: var(--text-muted);
  margin-top: 8px;
}

.slider-ticks .highlight {
  color: var(--accent-cyan);
  font-weight: 700;
}

/* User Database Table */
.user-quota-badge {
  font-family: var(--font-mono);
  font-size: 0.75rem;
  background: rgba(245, 158, 11, 0.15);
  color: var(--accent-cyan);
  padding: 4px 10px;
  border-radius: var(--radius-full);
}

.card-subtext {
  font-size: 0.8rem;
  color: var(--text-secondary);
  margin-top: -10px;
}

.user-table-wrap {
  overflow-x: auto;
}

.user-table {
  width: 100%;
  border-collapse: collapse;
  text-align: left;
  font-size: 0.84rem;
}

.user-table th {
  padding: 8px 12px;
  font-family: var(--font-mono);
  font-size: 0.68rem;
  font-weight: 700;
  color: var(--text-muted);
  text-transform: uppercase;
  border-bottom: 1px solid var(--border-subtle);
}

.user-table td {
  padding: 10px 12px;
  border-bottom: 1px solid rgba(255, 255, 255, 0.04);
}

.user-badge-role {
  font-family: var(--font-mono);
  font-size: 0.68rem;
  padding: 2px 7px;
  border-radius: var(--radius-full);
  text-transform: uppercase;
  font-weight: 700;
}

.role-admin-badge {
  background: rgba(251, 191, 36, 0.15);
  color: var(--accent-gold);
  border: 1px solid rgba(251, 191, 36, 0.3);
}

.role-guarded-badge {
  background: rgba(56, 189, 248, 0.12);
  color: var(--accent-cyan);
  border: 1px solid rgba(56, 189, 248, 0.25);
}

.role-guest-badge {
  background: rgba(148, 163, 184, 0.15);
  color: #94a3b8;
  border: 1px solid rgba(148, 163, 184, 0.25);
}

/* Footer Telemetry */
.system-footer {
  padding: 14px 24px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  flex-wrap: wrap;
  gap: 16px;
}

.footer-item {
  font-family: var(--font-mono);
  font-size: 0.74rem;
}

.ft-label {
  color: var(--text-muted);
  margin-right: 6px;
}

.ft-val {
  color: var(--text-primary);
  font-weight: 600;
}

/* Modals */
.modal-backdrop {
  position: fixed !important;
  inset: 0 !important;
  background: rgba(6, 8, 12, 0.92) !important;
  backdrop-filter: blur(14px) !important;
  -webkit-backdrop-filter: blur(14px) !important;
  display: flex !important;
  align-items: center !important;
  justify-content: center !important;
  z-index: 999999 !important;
  isolation: isolate !important;
  transform: translateZ(0) !important;
  -webkit-transform: translateZ(0) !important;
  padding: 16px !important;
}

.modal-backdrop.hidden {
  display: none !important;
}

.modal-card {
  position: relative !important;
  z-index: 1000000 !important;
  transform: translateZ(0) !important;
  -webkit-transform: translateZ(0) !important;
  width: 100%;
  max-width: 490px;
  padding: 28px;
  display: flex;
  flex-direction: column;
  gap: 18px;
  animation: modalIn 0.25s ease-out;
  box-shadow: 0 20px 60px rgba(0, 0, 0, 0.85), 0 0 30px rgba(245, 158, 11, 0.15);
}

@keyframes modalIn {
  from {
    opacity: 0;
    transform: scale(0.94);
  }

  to {
    opacity: 1;
    transform: scale(1);
  }
}

.modal-highlight-gold {
  border-color: rgba(251, 191, 36, 0.5);
  box-shadow: 0 0 45px rgba(217, 119, 6, 0.35);
}

.modal-header {
  display: flex;
  align-items: flex-start;
  gap: 12px;
  justify-content: space-between;
}

.auth-icon-badge {
  width: 44px;
  height: 44px;
  border-radius: var(--radius-md);
  background: rgba(251, 191, 36, 0.15);
  color: var(--accent-gold);
  border: 1px solid rgba(251, 191, 36, 0.3);
  display: flex;
  align-items: center;
  justify-content: center;
  flex-shrink: 0;
}

.auth-icon-badge svg {
  width: 22px;
  height: 22px;
}

.modal-subtitle {
  font-size: 0.78rem;
  color: var(--text-secondary);
  margin-top: 2px;
}

.close-btn {
  background: none;
  border: none;
  color: var(--text-muted);
  font-size: 1.1rem;
  cursor: pointer;
  padding: 4px;
}

.close-btn:hover {
  color: var(--text-primary);
}

/* Req Details Box for Admin Popup */
.req-details-box {
  background: rgba(251, 191, 36, 0.05);
  border: 1px solid rgba(251, 191, 36, 0.25);
  border-radius: var(--radius-md);
  padding: 14px 16px;
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.req-row {
  display: flex;
  justify-content: space-between;
  font-size: 0.82rem;
}

.req-label {
  color: var(--text-muted);
}

.badge-single-use {
  font-family: var(--font-mono);
  font-size: 0.65rem;
  padding: 2px 7px;
  border-radius: var(--radius-full);
  background: rgba(244, 63, 94, 0.15);
  color: #fb7185;
  border: 1px solid rgba(244, 63, 94, 0.3);
}

/* Radar Pulsing Animation for Waiting Modal */
.radar-spinner {
  position: relative;
  width: 100px;
  height: 100px;
  margin: 10px auto;
  display: flex;
  align-items: center;
  justify-content: center;
}

.radar-circle {
  position: absolute;
  border-radius: 50%;
  border: 2px solid var(--accent-cyan);
  opacity: 0;
  animation: radarPulse 2.4s infinite cubic-bezier(0.2, 0.8, 0.2, 1);
}

.circle-1 {
  width: 100%;
  height: 100%;
  animation-delay: 0s;
}

.circle-2 {
  width: 100%;
  height: 100%;
  animation-delay: 0.8s;
}

.circle-3 {
  width: 100%;
  height: 100%;
  animation-delay: 1.6s;
}

.radar-core {
  font-size: 1.8rem;
  z-index: 2;
}

@keyframes radarPulse {
  0% {
    transform: scale(0.2);
    opacity: 0.9;
  }

  100% {
    transform: scale(1.4);
    opacity: 0;
  }
}

/* Form Styles */
.form-group {
  display: flex;
  flex-direction: column;
  gap: 6px;
  margin-bottom: 14px;
}

.form-group label {
  font-size: 0.8rem;
  font-weight: 600;
  color: var(--text-secondary);
}

.form-group input,
.form-group select {
  background: rgba(255, 255, 255, 0.04);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-sm);
  padding: 10px 14px;
  font-family: var(--font-main);
  font-size: 0.88rem;
  color: var(--text-primary);
  outline: none;
  transition: all 0.2s;
}

.form-group input:focus,
.form-group select:focus {
  border-color: var(--accent-cyan);
  background: rgba(255, 255, 255, 0.08);
  box-shadow: 0 0 12px var(--accent-cyan-glow);
}

.preset-users-chips {
  display: flex;
  align-items: center;
  gap: 6px;
  flex-wrap: wrap;
  margin-bottom: 14px;
}

.chip-label {
  font-size: 0.72rem;
  color: var(--text-muted);
}

.preset-chip {
  background: rgba(255, 255, 255, 0.05);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-full);
  padding: 3px 10px;
  font-size: 0.72rem;
  color: var(--text-secondary);
  cursor: pointer;
  transition: all 0.2s;
}

.preset-chip:hover {
  background: rgba(245, 158, 11, 0.18);
  border-color: var(--accent-cyan);
  color: var(--accent-cyan);
}

.text-gold {
  color: var(--accent-gold) !important;
}

.text-center {
  text-align: center;
}

.modal-actions {
  display: flex;
  justify-content: flex-end;
  gap: 10px;
  margin-top: 10px;
}

/* Toast System */
.toast-container {
  position: fixed;
  bottom: 24px;
  right: 24px;
  display: flex;
  flex-direction: column;
  gap: 10px;
  z-index: 1000001 !important;
}

.toast {
  padding: 12px 18px;
  border-radius: var(--radius-md);
  font-size: 0.85rem;
  font-weight: 600;
  display: flex;
  align-items: center;
  gap: 10px;
  background: var(--bg-surface);
  border: 1px solid var(--border-subtle);
  box-shadow: 0 10px 25px rgba(0, 0, 0, 0.6);
  animation: toastIn 0.3s ease;
}

@keyframes toastIn {
  from {
    opacity: 0;
    transform: translateY(12px);
  }

  to {
    opacity: 1;
    transform: translateY(0);
  }
}

.toast-success {
  border-color: rgba(16, 185, 129, 0.5);
  color: #34d399;
}

.toast-error {
  border-color: rgba(244, 63, 94, 0.5);
  color: #fb7185;
}

.toast-info {
  border-color: rgba(245, 158, 11, 0.5);
  color: #fbbf24;
}

.toast-gold {
  border-color: rgba(251, 191, 36, 0.6);
  color: #fbbf24;
}

.w-full {
  width: 100%;
}

/* ========================================================================= */
/* AUTHENTICATION PORTAL (FULL SCREEN LOGIN / SIGN-IN VIEW)                   */
/* ========================================================================= */
.auth-wrapper {
  position: relative;
  z-index: 10;
  min-height: 100vh;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 20px;
  animation: authFadeIn 0.4s ease-out;
}

@keyframes authFadeIn {
  from {
    opacity: 0;
    transform: scale(0.97);
  }

  to {
    opacity: 1;
    transform: scale(1);
  }
}

.auth-card {
  width: 100%;
  max-width: 720px;
  padding: 38px 36px;
  border-radius: var(--radius-lg);
  border: 1px solid rgba(245, 158, 11, 0.28);
  box-shadow: 0 24px 60px rgba(0, 0, 0, 0.8), 0 0 45px rgba(245, 158, 11, 0.16), inset 0 1px 1px 0 rgba(255, 255, 255, 0.15);
  position: relative;
  overflow: hidden;
}

.auth-card::before {
  content: '';
  position: absolute;
  top: 0;
  left: 0;
  right: 0;
  height: 3px;
  background: linear-gradient(90deg, var(--accent-cyan), var(--accent-blue), var(--accent-purple));
}

.auth-brand {
  text-align: center;
  margin-bottom: 20px;
}

.auth-logo-badge {
  width: 58px;
  height: 58px;
  margin: 0 auto 12px;
  background: linear-gradient(135deg, rgba(245, 158, 11, 0.25), rgba(217, 119, 6, 0.15));
  border: 1px solid rgba(245, 158, 11, 0.45);
  border-radius: 16px;
  display: flex;
  align-items: center;
  justify-content: center;
  color: var(--accent-cyan);
  box-shadow: 0 0 20px rgba(245, 158, 11, 0.35);
}

.auth-logo-badge svg {
  width: 30px;
  height: 30px;
}

.auth-title {
  font-size: 1.45rem;
  font-weight: 800;
  letter-spacing: -0.02em;
  color: #fff;
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 8px;
}

.auth-subtitle {
  font-size: 0.8rem;
  color: var(--text-secondary);
  margin-top: 4px;
}

.auth-conn-bar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  background: rgba(255, 255, 255, 0.03);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-sm);
  padding: 8px 12px;
  margin-bottom: 18px;
}

.auth-bar-label {
  font-size: 0.75rem;
  font-weight: 600;
  color: var(--text-muted);
  text-transform: uppercase;
  letter-spacing: 0.04em;
}

.conn-mode-switcher.compact {
  padding: 2px;
  background: rgba(0, 0, 0, 0.3);
}

.conn-mode-switcher.compact .mode-btn {
  padding: 4px 10px;
  font-size: 0.72rem;
}

/* Tabs */
.auth-tabs {
  display: flex;
  gap: 6px;
  margin-bottom: 18px;
  background: rgba(0, 0, 0, 0.25);
  padding: 4px;
  border-radius: var(--radius-sm);
  border: 1px solid var(--border-subtle);
}

.auth-tab-btn {
  flex: 1;
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 6px;
  padding: 9px 12px;
  background: transparent;
  border: none;
  border-radius: 6px;
  color: var(--text-muted);
  font-family: var(--font-main);
  font-size: 0.82rem;
  font-weight: 600;
  cursor: pointer;
  transition: all 0.2s ease;
}

.auth-tab-btn svg {
  width: 15px;
  height: 15px;
}

.auth-tab-btn:hover {
  color: var(--text-primary);
}

.auth-tab-btn.active {
  background: rgba(245, 158, 11, 0.18);
  color: var(--accent-cyan);
  border: 1px solid rgba(245, 158, 11, 0.4);
  box-shadow: 0 0 10px rgba(245, 158, 11, 0.25);
}

.auth-tab-content {
  display: none;
}

.auth-tab-content.active {
  display: block;
  animation: authContentFade 0.25s ease-out;
}

@keyframes authContentFade {
  from {
    opacity: 0;
    transform: translateY(6px);
  }

  to {
    opacity: 1;
    transform: translateY(0);
  }
}

/* Input Icon Wrap */
.input-icon-wrap {
  position: relative;
  display: flex;
  align-items: center;
}

.input-icon-wrap svg {
  position: absolute;
  left: 12px;
  width: 16px;
  height: 16px;
  color: var(--text-muted);
  pointer-events: none;
}

.input-icon-wrap input,
.input-icon-wrap select {
  width: 100%;
  padding-left: 38px;
  padding-right: 38px;
}

.btn-toggle-eye {
  position: absolute;
  right: 10px;
  background: transparent;
  border: none;
  cursor: pointer;
  font-size: 0.95rem;
  opacity: 0.65;
  transition: opacity 0.2s;
  padding: 4px;
}

.btn-toggle-eye:hover {
  opacity: 1;
}

/* Role Login Quick Selectors (Admin Login / User Login / Guest Login) */
.role-select-section {
  margin-bottom: 16px;
}

.role-select-label {
  display: block;
  margin-bottom: 6px;
  font-size: 0.72rem;
  color: var(--text-muted);
  font-weight: 600;
  text-transform: uppercase;
  letter-spacing: 0.04em;
}

.role-select-grid {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 8px;
}

.role-select-btn {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  padding: 10px 6px;
  border-radius: var(--radius-sm);
  background: rgba(255, 255, 255, 0.03);
  border: 1px solid var(--border-subtle);
  color: var(--text-secondary);
  cursor: pointer;
  transition: all 0.2s ease;
  font-family: var(--font-main);
  text-align: center;
}

.role-select-btn .btn-icon {
  font-size: 1.15rem;
  margin-bottom: 3px;
}

.role-select-btn .btn-title {
  font-size: 0.74rem;
  font-weight: 700;
  color: var(--text-primary);
  white-space: nowrap;
}

.role-select-btn .btn-user {
  font-size: 0.62rem;
  color: var(--text-muted);
  margin-top: 1px;
}

.role-select-btn:hover {
  transform: translateY(-2px);
}

.role-select-btn.btn-admin:hover,
.role-select-btn.btn-admin.selected {
  background: rgba(251, 191, 36, 0.12);
  border-color: var(--accent-gold);
  box-shadow: 0 0 12px rgba(251, 191, 36, 0.25);
}

.role-select-btn.btn-admin.selected .btn-title {
  color: var(--accent-gold);
}

.role-select-btn.btn-user:hover,
.role-select-btn.btn-user.selected {
  background: rgba(245, 158, 11, 0.12);
  border-color: var(--accent-cyan);
  box-shadow: 0 0 12px rgba(245, 158, 11, 0.25);
}

.role-select-btn.btn-user.selected .btn-title {
  color: var(--accent-cyan);
}

.role-select-btn.btn-guest:hover,
.role-select-btn.btn-guest.selected {
  background: rgba(148, 163, 184, 0.12);
  border-color: #94a3b8;
  box-shadow: 0 0 12px rgba(148, 163, 184, 0.25);
}

.role-select-btn.btn-guest.selected .btn-title {
  color: #fff;
}

/* Checkbox and Forgot Password Row */
.form-checkbox-row {
  margin: 14px 0 18px;
}

.form-extra-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin: 12px 0 16px;
  flex-wrap: wrap;
  gap: 8px;
}

.btn-link-forgot {
  background: transparent;
  border: none;
  color: var(--accent-amber);
  font-family: var(--font-main);
  font-size: 0.78rem;
  font-weight: 600;
  cursor: pointer;
  padding: 2px 4px;
  transition: all 0.2s ease;
  text-decoration: underline;
  text-underline-offset: 3px;
}

.btn-link-forgot:hover {
  color: #fde047;
  text-shadow: 0 0 8px rgba(245, 158, 11, 0.4);
}

.custom-checkbox-label {
  display: flex;
  align-items: flex-start;
  gap: 10px;
  cursor: pointer;
  user-select: none;
}

.custom-checkbox-label input[type="checkbox"] {
  position: absolute;
  opacity: 0;
  pointer-events: none;
}

.checkbox-custom {
  width: 18px;
  height: 18px;
  flex-shrink: 0;
  border-radius: 4px;
  border: 1px solid rgba(245, 158, 11, 0.4);
  background: rgba(245, 158, 11, 0.08);
  display: flex;
  align-items: center;
  justify-content: center;
  margin-top: 2px;
  transition: all 0.2s ease;
}

.custom-checkbox-label input[type="checkbox"]:checked+.checkbox-custom {
  background: var(--accent-cyan);
  border-color: var(--accent-cyan);
  box-shadow: 0 0 8px var(--accent-cyan-glow);
}

.custom-checkbox-label input[type="checkbox"]:checked+.checkbox-custom::after {
  content: '✓';
  color: #07090e;
  font-size: 0.75rem;
  font-weight: 900;
}

.checkbox-text {
  display: flex;
  flex-direction: column;
  font-size: 0.82rem;
  color: var(--text-primary);
}

.checkbox-subtext {
  font-size: 0.72rem;
  color: var(--text-muted);
  margin-top: 1px;
}

.auth-submit-btn {
  padding: 12px;
  font-size: 0.9rem;
  font-weight: 700;
  letter-spacing: 0.03em;
  margin-top: 6px;
  box-shadow: 0 4px 20px rgba(245, 158, 11, 0.35);
}

.auth-footer-meta {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-top: 22px;
  padding-top: 14px;
  border-top: 1px solid var(--border-subtle);
  font-size: 0.7rem;
  color: var(--text-muted);
}

.security-badge {
  color: var(--accent-emerald);
  font-weight: 700;
  font-size: 0.68rem;
  letter-spacing: 0.04em;
}

/* Styled Logout Button */
.logout-btn-styled {
  display: inline-flex;
  align-items: center;
  gap: 5px;
  background: rgba(244, 63, 94, 0.12);
  border: 1px solid rgba(244, 63, 94, 0.3);
  color: #fb7185;
  border-radius: var(--radius-full);
  padding: 5px 11px;
  font-family: var(--font-main);
  font-size: 0.74rem;
  font-weight: 700;
  cursor: pointer;
  transition: all 0.2s ease;
  margin-left: 6px;
}

.logout-btn-styled svg {
  width: 14px;
  height: 14px;
}

.logout-btn-styled:hover {
  background: rgba(244, 63, 94, 0.22);
  border-color: #f43f5e;
  color: #fff;
  box-shadow: 0 0 10px rgba(244, 63, 94, 0.3);
}

/* Non-Intrusive Connection Assistance Banner */
.conn-help-banner {
  display: flex;
  align-items: center;
  justify-content: space-between;
  background: rgba(245, 158, 11, 0.12);
  border: 1px solid rgba(245, 158, 11, 0.35);
  border-radius: var(--radius-sm);
  padding: 9px 14px;
  margin-bottom: 14px;
  font-size: 0.8rem;
  color: #fde68a;
  animation: bannerSlide 0.3s ease-out;
}

@keyframes bannerSlide {
  from {
    opacity: 0;
    transform: translateY(-8px);
  }

  to {
    opacity: 1;
    transform: translateY(0);
  }
}

.conn-banner-left {
  display: flex;
  align-items: center;
  gap: 8px;
}

.pulsing-warn-dot {
  width: 8px;
  height: 8px;
  border-radius: 50%;
  background: var(--accent-amber);
  box-shadow: 0 0 8px var(--accent-amber);
  animation: warnPulse 1.4s infinite;
}

@keyframes warnPulse {

  0%,
  100% {
    opacity: 1;
    transform: scale(1);
  }

  50% {
    opacity: 0.4;
    transform: scale(0.85);
  }
}

.conn-banner-actions {
  display: flex;
  align-items: center;
  gap: 8px;
}

.btn-banner-action {
  background: rgba(245, 158, 11, 0.2);
  border: 1px solid rgba(245, 158, 11, 0.4);
  color: #fbbf24;
  border-radius: 6px;
  padding: 4px 9px;
  font-size: 0.72rem;
  font-weight: 700;
  cursor: pointer;
  transition: all 0.2s;
}

.btn-banner-action:hover {
  background: var(--accent-cyan);
  color: #07090e;
}

.btn-banner-dismiss {
  background: transparent;
  border: none;
  color: var(--text-muted);
  cursor: pointer;
  font-size: 0.9rem;
  padding: 2px 6px;
}

/* Settings Icon Button */
.icon-btn-settings {
  display: flex;
  align-items: center;
  justify-content: center;
  width: 36px;
  height: 36px;
  padding: 0;
  border-radius: 50%;
  color: var(--text-secondary);
}

.icon-btn-settings svg {
  width: 18px;
  height: 18px;
}

.icon-btn-settings:hover {
  color: var(--accent-cyan);
  border-color: var(--accent-cyan);
  box-shadow: 0 0 10px var(--accent-cyan-glow);
}

.field-hint {
  font-size: 0.68rem;
  color: var(--text-muted);
  margin-top: 3px;
}

.test-conn-row {
  display: flex;
  gap: 8px;
  margin-top: 10px;
}

.test-conn-row button {
  flex: 1;
  font-size: 0.75rem;
  padding: 7px;
}

@media (max-width: 680px) {
  .auth-wrapper {
    padding: 8px 6px;
  }

  .auth-card {
    padding: 22px 14px;
    width: 100%;
    max-width: 100%;
    border-radius: var(--radius-md);
  }

  .preset-users-chips .chip-group {
    grid-template-columns: 1fr;
  }

  .conn-help-banner {
    flex-direction: column;
    gap: 8px;
    align-items: flex-start;
  }

  .conn-banner-actions {
    width: 100%;
    justify-content: space-between;
  }

  /* Compact Top Bar for normal mobile phones (Prevents AP Button from covering 3-line hamburger) */
  .main-top-bar {
    padding: 6px 10px;
    height: 52px;
    min-height: 52px;
    gap: 8px;
    display: flex;
    align-items: center;
    justify-content: space-between;
    flex-wrap: nowrap;
    position: sticky;
    top: 0;
    z-index: 80;
  }

  .top-bar-left {
    display: flex;
    align-items: center;
    gap: 8px;
    flex-shrink: 0 !important;
    min-width: auto !important;
    z-index: 10;
  }

  .btn-toggle-sidebar {
    display: inline-flex !important;
    padding: 7px;
    width: 38px;
    height: 38px;
    min-width: 38px;
    flex-shrink: 0 !important;
    cursor: pointer;
    background: rgba(255, 255, 255, 0.08);
    border: 1px solid var(--border-subtle);
    border-radius: var(--radius-sm);
    z-index: 20;
  }

  .view-heading-group {
    min-width: 0;
  }

  .view-heading-group h1 {
    font-size: 0.95rem;
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
    line-height: 1.1;
  }

  .top-bar-right {
    display: flex;
    align-items: center;
    gap: 6px;
    flex-wrap: nowrap;
    flex-shrink: 1;
    min-width: 0;
    justify-content: flex-end;
  }

  .conn-mode-switcher {
    padding: 2px;
    flex-shrink: 0;
  }

  .mode-btn {
    padding: 4px 8px;
    font-size: 0.68rem;
  }

  .btn-quick-log {
    display: none !important;
  }

  .btn-log-text {
    display: none !important;
  }

  .hidden-mobile {
    display: none !important;
  }

  .status-pill {
    padding: 4px 8px;
    font-size: 0.65rem;
    gap: 4px;
    flex-shrink: 0;
  }

  .telemetry-beacon-group {
    display: none !important;
  }
}

/* ========================================================================= */
/* SIDEBAR NAVIGATION & MULTI-VIEW ARCHITECTURE (APPLE PRISM OBSIDIAN AMBER)  */
/* ========================================================================= */
.app-shell {
  display: flex;
  min-height: 100vh;
  position: relative;
  z-index: 1;
}

.sidebar-overlay {
  position: fixed;
  inset: 0;
  background: rgba(0, 0, 0, 0.65);
  backdrop-filter: blur(4px);
  -webkit-backdrop-filter: blur(4px);
  z-index: 90;
  display: none;
  opacity: 0;
  transition: opacity 0.25s ease;
}

.sidebar-overlay.active {
  display: block;
  opacity: 1;
}

.app-sidebar {
  width: 270px;
  flex-shrink: 0;
  background: rgba(14, 16, 23, 0.94);
  backdrop-filter: blur(16px);
  -webkit-backdrop-filter: blur(16px);
  border-right: 1px solid var(--border-subtle);
  display: flex;
  flex-direction: column;
  justify-content: space-between;
  position: sticky;
  top: 0;
  height: 100vh;
  z-index: 95;
  transition: transform 0.28s cubic-bezier(0.16, 1, 0.3, 1);
}

.sidebar-header {
  padding: 20px 18px 16px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  border-bottom: 1px solid rgba(255, 255, 255, 0.05);
}

.sidebar-brand {
  display: flex;
  align-items: center;
  gap: 12px;
}

.sidebar-brand .brand-icon {
  width: 38px;
  height: 38px;
}

.sidebar-brand h2 {
  font-size: 1.05rem;
  font-weight: 800;
  letter-spacing: -0.01em;
  line-height: 1.1;
}

.sidebar-brand .brand-tag {
  font-size: 0.62rem;
  font-family: var(--font-mono);
  color: var(--accent-amber);
}

.btn-close-sidebar {
  display: none;
  background: transparent;
  border: none;
  color: var(--text-muted);
  font-size: 1.25rem;
  cursor: pointer;
  padding: 4px;
}

.sidebar-nav {
  padding: 16px 12px;
  display: flex;
  flex-direction: column;
  gap: 6px;
  flex: 1;
  overflow-y: auto;
}

.nav-section-title {
  font-size: 0.65rem;
  font-family: var(--font-mono);
  font-weight: 700;
  letter-spacing: 0.06em;
  color: var(--text-muted);
  text-transform: uppercase;
  padding: 8px 10px 4px;
}

.nav-item {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 10px 14px;
  border-radius: var(--radius-md);
  color: var(--text-secondary);
  background: transparent;
  border: 1px solid transparent;
  cursor: pointer;
  font-family: var(--font-main);
  font-size: 0.84rem;
  font-weight: 600;
  text-align: left;
  transition: all 0.2s cubic-bezier(0.16, 1, 0.3, 1);
  width: 100%;
}

.nav-item-left {
  display: flex;
  align-items: center;
  gap: 11px;
}

.nav-item svg {
  width: 18px;
  height: 18px;
  color: var(--text-muted);
  transition: color 0.2s;
}

.nav-item:hover {
  color: var(--text-primary);
  background: rgba(255, 255, 255, 0.04);
  border-color: rgba(255, 255, 255, 0.06);
}

.nav-item:hover svg {
  color: var(--accent-cyan);
}

.nav-item.active {
  background: rgba(245, 158, 11, 0.14);
  border-color: rgba(251, 191, 36, 0.35);
  color: #fbbf24;
  box-shadow: inset 0 1px 1px 0 rgba(255, 255, 255, 0.1), 0 0 16px rgba(245, 158, 11, 0.15);
}

.nav-item.active svg {
  color: var(--accent-cyan);
}

.nav-badge {
  font-size: 0.65rem;
  font-family: var(--font-mono);
  font-weight: 700;
  padding: 2px 7px;
  border-radius: var(--radius-full);
  background: rgba(255, 255, 255, 0.06);
  color: var(--text-muted);
}

.nav-item.active .nav-badge {
  background: rgba(245, 158, 11, 0.25);
  color: #fbbf24;
}

.sidebar-footer {
  padding: 14px 16px;
  border-top: 1px solid rgba(255, 255, 255, 0.05);
  background: rgba(8, 9, 12, 0.4);
}

.sidebar-user-box {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
}

.sidebar-user-info {
  display: flex;
  align-items: center;
  gap: 10px;
}

/* Main Content Area */
.app-main-content {
  flex: 1;
  display: flex;
  flex-direction: column;
  min-width: 0;
  min-height: 100vh;
  overflow-anchor: none;
}

.main-top-bar {
  padding: 14px 24px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 14px;
  border-bottom: 1px solid rgba(255, 255, 255, 0.06);
  background: rgba(14, 16, 23, 0.85);
  backdrop-filter: blur(12px);
  -webkit-backdrop-filter: blur(12px);
  position: sticky;
  top: 0;
  z-index: 80;
}

.top-bar-left {
  display: flex;
  align-items: center;
  gap: 14px;
}

.btn-toggle-sidebar {
  display: none;
  background: rgba(255, 255, 255, 0.05);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-sm);
  color: var(--text-primary);
  padding: 8px;
  cursor: pointer;
  align-items: center;
  justify-content: center;
}

.btn-toggle-sidebar svg {
  width: 20px;
  height: 20px;
}

.view-heading-group h1 {
  font-size: 1.25rem;
  font-weight: 800;
  letter-spacing: -0.01em;
  display: flex;
  align-items: center;
  gap: 8px;
}

.view-subheading {
  font-size: 0.74rem;
  color: var(--text-muted);
}

.top-bar-right {
  display: flex;
  align-items: center;
  gap: 10px;
  flex-wrap: wrap;
}

/* Real Telemetry Badges (Real ESP Ping & RSSI) */
.telemetry-beacon-group {
  display: flex;
  align-items: center;
  gap: 6px;
}

.diag-pill {
  display: flex;
  align-items: center;
  gap: 5px;
  padding: 5px 10px;
  border-radius: var(--radius-full);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  font-weight: 700;
  background: rgba(255, 255, 255, 0.04);
  border: 1px solid rgba(255, 255, 255, 0.08);
  color: var(--text-secondary);
}

.diag-pill.ping-good {
  color: #34d399;
  border-color: rgba(52, 211, 153, 0.3);
}

.diag-pill.ping-mid {
  color: #fbbf24;
  border-color: rgba(251, 191, 36, 0.3);
}

.diag-pill.ping-slow {
  color: #f87171;
  border-color: rgba(248, 113, 113, 0.3);
}

.diag-pill.rssi-good {
  color: #fbbf24;
  border-color: rgba(251, 191, 36, 0.3);
}

.btn-quick-log {
  display: inline-flex;
  align-items: center;
  gap: 6px;
  background: rgba(245, 158, 11, 0.12);
  border: 1px solid rgba(251, 191, 36, 0.35);
  color: #fbbf24;
  border-radius: var(--radius-full);
  padding: 6px 13px;
  font-family: var(--font-mono);
  font-size: 0.74rem;
  font-weight: 700;
  cursor: pointer;
  transition: all 0.2s ease;
}

.btn-quick-log:hover {
  background: rgba(245, 158, 11, 0.22);
  box-shadow: 0 0 14px rgba(245, 158, 11, 0.3);
}

.btn-quick-log svg {
  width: 14px;
  height: 14px;
}

/* Page Views Container */
.views-container {
  padding: 24px 28px 40px;
  max-width: 1240px;
  width: 100%;
  margin: 0 auto;
  overflow-anchor: none;
}

.view-page {
  display: none;
  animation: pageViewFadeIn 0.24s cubic-bezier(0.16, 1, 0.3, 1);
  overflow-anchor: none;
}

.view-page.active {
  display: block;
}

@keyframes pageViewFadeIn {
  from {
    opacity: 0;
    transform: translateY(8px);
  }

  to {
    opacity: 1;
    transform: translateY(0);
  }
}

/* ========================================================================= */
/* EXTEND RUNNING RELAY TIMER PANEL (FOR ADMIN)                              */
/* ========================================================================= */
.extend-timer-panel {
  margin-top: 18px;
  background: rgba(245, 158, 11, 0.06);
  border: 1px solid rgba(251, 191, 36, 0.25);
  border-radius: var(--radius-md);
  padding: 16px 18px;
  box-shadow: inset 0 1px 1px rgba(255, 255, 255, 0.08);
}

.extend-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
  margin-bottom: 12px;
}

.extend-title {
  font-size: 0.8rem;
  font-family: var(--font-mono);
  font-weight: 700;
  color: #fbbf24;
  display: flex;
  align-items: center;
  gap: 7px;
  text-transform: uppercase;
  letter-spacing: 0.04em;
}

.extend-chips-grid {
  display: grid;
  grid-template-columns: repeat(4, 1fr);
  gap: 8px;
  margin-bottom: 12px;
}

.btn-extend-chip {
  background: rgba(255, 255, 255, 0.05);
  border: 1px solid rgba(251, 191, 36, 0.3);
  color: #f8fafc;
  padding: 8px 10px;
  border-radius: var(--radius-sm);
  font-family: var(--font-mono);
  font-size: 0.8rem;
  font-weight: 700;
  cursor: pointer;
  transition: all 0.2s ease;
  text-align: center;
}

.btn-extend-chip:hover {
  background: rgba(245, 158, 11, 0.25);
  color: #fbbf24;
  border-color: #fbbf24;
  box-shadow: 0 0 10px rgba(245, 158, 11, 0.35);
  transform: translateY(-1px);
}

.extend-custom-row {
  display: flex;
  align-items: center;
  gap: 8px;
}

.extend-custom-row input {
  flex: 1;
  padding: 8px 12px;
  font-family: var(--font-mono);
  font-size: 0.8rem;
}

.extend-custom-row button {
  padding: 8px 16px;
  font-size: 0.8rem;
  font-weight: 700;
  white-space: nowrap;
}

/* ========================================================================= */
/* FIREBASE CLOUD LOG CONSOLE & INSPECTOR                                    */
/* ========================================================================= */
.cloud-log-container {
  display: flex;
  flex-direction: column;
  gap: 16px;
}

.cloud-target-box {
  background: rgba(0, 0, 0, 0.35);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 14px 18px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  flex-wrap: wrap;
  gap: 12px;
}

.cloud-target-url {
  font-family: var(--font-mono);
  font-size: 0.78rem;
  color: var(--accent-cyan);
  word-break: break-all;
}

.cloud-log-terminal {
  background: #040507;
  border: 1px solid rgba(255, 255, 255, 0.08);
  border-radius: var(--radius-md);
  padding: 16px;
  height: 420px;
  overflow-y: auto;
  font-family: var(--font-mono);
  font-size: 0.74rem;
  line-height: 1.6;
  color: #cbd5e1;
  box-shadow: inset 0 2px 8px rgba(0, 0, 0, 0.8);
}

.terminal-line {
  display: flex;
  align-items: flex-start;
  gap: 8px;
  margin-bottom: 5px;
  border-bottom: 1px solid rgba(255, 255, 255, 0.02);
  padding-bottom: 4px;
}

.term-time {
  color: var(--text-muted);
  flex-shrink: 0;
}

.term-tag {
  font-weight: 800;
  padding: 1px 6px;
  border-radius: 3px;
  font-size: 0.65rem;
  flex-shrink: 0;
}

.tag-poll {
  background: rgba(59, 130, 246, 0.2);
  color: #60a5fa;
}

.tag-cmd {
  background: rgba(245, 158, 11, 0.25);
  color: #fbbf24;
}

.tag-sync {
  background: rgba(16, 185, 129, 0.2);
  color: #34d399;
}

.tag-err {
  background: rgba(244, 63, 94, 0.25);
  color: #fb7185;
}

.term-msg {
  flex: 1;
  word-break: break-all;
}

.cloud-log-actions {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  flex-wrap: wrap;
}

/* ========================================================================= */
/* USER STATUS TOGGLES (ACTIVE / SUSPENDED BY ADMIN)                         */
/* ========================================================================= */
.user-status-pill {
  font-family: var(--font-mono);
  font-size: 0.7rem;
  font-weight: 700;
  padding: 3px 8px;
  border-radius: var(--radius-full);
  display: inline-flex;
  align-items: center;
  gap: 4px;
}

.user-status-pill.status-active {
  background: rgba(16, 185, 129, 0.15);
  color: #34d399;
  border: 1px solid rgba(16, 185, 129, 0.3);
}

.user-status-pill.status-disabled {
  background: rgba(244, 63, 94, 0.18);
  color: #fb7185;
  border: 1px solid rgba(244, 63, 94, 0.35);
}

.btn-status-action {
  background: rgba(255, 255, 255, 0.05);
  border: 1px solid var(--border-subtle);
  border-radius: 6px;
  font-size: 0.72rem;
  font-weight: 700;
  padding: 4px 10px;
  cursor: pointer;
  transition: all 0.2s;
}

.btn-disable-action {
  color: #fb7185;
  border-color: rgba(244, 63, 94, 0.3);
}

.btn-disable-action:hover {
  background: rgba(244, 63, 94, 0.2);
}

.btn-enable-action {
  color: #34d399;
  border-color: rgba(16, 185, 129, 0.3);
}

.btn-enable-action:hover {
  background: rgba(16, 185, 129, 0.2);
}

/* ========================================================================= */
/* RESPONSIVE BREAKPOINTS FOR SIDEBAR                                        */
/* ========================================================================= */
@media (max-width: 900px) {
  .app-sidebar {
    position: fixed;
    top: 0;
    left: 0;
    bottom: 0;
    transform: translateX(-100%);
    box-shadow: 10px 0 30px rgba(0, 0, 0, 0.7);
  }

  .app-sidebar.open {
    transform: translateX(0);
  }

  .btn-close-sidebar {
    display: block;
  }

  .btn-toggle-sidebar {
    display: inline-flex;
  }

  .views-container {
    padding: 16px 14px 30px;
  }

  .telemetry-beacon-group {
    display: none;
  }
}

/* ========================================================================= */
/* GLOBAL TOUCH-HOLD & CONTEXT MENU PREVENTION                               */
/* Prevents browser text-selection & context popup from rendering over UI    */
/* ========================================================================= */
*,
*::before,
*::after {
  -webkit-touch-callout: none;
}

html,
body {
  -webkit-touch-callout: none !important;
  -webkit-user-select: none !important;
  user-select: none !important;
}

input,
textarea,
[contenteditable="true"] {
  -webkit-touch-callout: default !important;
  -webkit-user-select: text !important;
  user-select: text !important;
}

/* ========================================================================= */
/* DYNAMIC MULTI-RELAY CHANNEL TABS & INDEPENDENT COUNTDOWNS                 */
/* ========================================================================= */
.relay-channels-nav {
  margin-bottom: 16px;
  width: 100%;
}

.relay-tabs-scroll {
  display: flex;
  align-items: center;
  gap: 8px;
  overflow-x: auto;
  padding: 4px 2px 8px;
  scrollbar-width: thin;
}

.relay-tab-btn {
  display: inline-flex;
  align-items: center;
  gap: 8px;
  padding: 8px 16px;
  background: rgba(255, 255, 255, 0.04);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-full);
  color: var(--text-secondary);
  font-family: var(--font-mono);
  font-size: 0.8rem;
  font-weight: 700;
  cursor: pointer;
  white-space: nowrap;
  transition: all 0.2s ease;
}

.relay-tab-btn:hover {
  background: rgba(255, 255, 255, 0.09);
  color: var(--text-primary);
  border-color: rgba(255, 255, 255, 0.2);
}

.relay-tab-btn.active {
  background: linear-gradient(135deg, rgba(245, 158, 11, 0.25), rgba(217, 119, 6, 0.15));
  border-color: var(--accent-amber);
  color: var(--accent-amber);
  box-shadow: 0 0 15px rgba(245, 158, 11, 0.25);
}

.relay-tab-pin-tag {
  font-size: 0.65rem;
  padding: 2px 6px;
  border-radius: var(--radius-full);
  background: rgba(0, 0, 0, 0.4);
  color: var(--text-muted);
}

.relay-tab-btn.active .relay-tab-pin-tag {
  background: rgba(245, 158, 11, 0.3);
  color: #fff;
}

.btn-add-relay-pill {
  display: inline-flex;
  align-items: center;
  gap: 6px;
  padding: 8px 14px;
  border: 1px dashed var(--border-subtle);
  border-radius: var(--radius-full);
  background: transparent;
  color: var(--accent-cyan);
  font-size: 0.76rem;
  font-family: var(--font-mono);
  cursor: pointer;
  white-space: nowrap;
  transition: all 0.2s ease;
}

.btn-add-relay-pill:hover {
  border-color: var(--accent-cyan);
  background: rgba(6, 182, 212, 0.1);
}

/* Direct Power Toggle Button */
.btn-power-toggle {
  background: linear-gradient(135deg, #10b981, #059669);
  border-color: rgba(16, 185, 129, 0.6);
  color: #fff !important;
  font-weight: 800;
  font-size: 0.95rem;
  box-shadow: 0 4px 18px rgba(16, 185, 129, 0.35);
  padding: 12px 20px;
}

.btn-power-toggle.is-active {
  background: linear-gradient(135deg, #ef4444, #dc2626);
  border-color: rgba(239, 68, 68, 0.6);
  box-shadow: 0 4px 18px rgba(239, 68, 68, 0.35);
}

/* Notification Bell & Drawer */
.btn-quick-log {
  position: relative;
}

.notif-badge-pill {
  position: absolute;
  top: -4px;
  right: -4px;
  background: #ef4444;
  color: #fff;
  font-size: 0.62rem;
  font-weight: 800;
  padding: 1px 5px;
  border-radius: var(--radius-full);
  border: 1px solid #07090e;
  line-height: 1.2;
}

.notifications-list {
  max-height: 360px;
  overflow-y: auto;
  display: flex;
  flex-direction: column;
  gap: 8px;
  padding-right: 4px;
}

.notif-item {
  display: flex;
  align-items: flex-start;
  gap: 12px;
  padding: 12px 14px;
  background: rgba(255, 255, 255, 0.03);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  transition: all 0.2s ease;
}

.notif-item:hover {
  background: rgba(255, 255, 255, 0.06);
}

.notif-icon {
  font-size: 1.25rem;
  line-height: 1;
}

.notif-content {
  flex: 1;
}

.notif-title {
  font-weight: 700;
  font-size: 0.85rem;
  color: var(--text-primary);
  margin-bottom: 2px;
}

.notif-desc {
  font-size: 0.75rem;
  color: var(--text-secondary);
}

.notif-time {
  font-size: 0.68rem;
  font-family: var(--font-mono);
  color: var(--text-muted);
  margin-top: 4px;
}

.notif-empty {
  text-align: center;
  padding: 30px 10px;
  color: var(--text-muted);
  font-size: 0.85rem;
}

/* Dynamic Relay Management Section in Settings */
.relay-mgmt-card {
  margin-top: 20px;
}

.relay-card-list {
  display: grid;
  grid-template-columns: repeat(auto-fill, minmax(280px, 1fr));
  gap: 12px;
  margin-top: 14px;
}

.relay-card-item {
  background: rgba(255, 255, 255, 0.025);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 14px 16px;
  display: flex;
  flex-direction: column;
  gap: 10px;
  transition: all 0.2s ease;
}

.relay-card-item.is-active {
  border-color: rgba(16, 185, 129, 0.5);
  background: rgba(16, 185, 129, 0.04);
}

.relay-card-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.relay-card-name {
  font-weight: 700;
  font-size: 0.95rem;
  display: flex;
  align-items: center;
  gap: 6px;
}

.relay-card-grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 6px;
  font-size: 0.72rem;
  font-family: var(--font-mono);
}

.relay-card-row {
  display: flex;
  flex-direction: column;
}

.relay-card-label {
  color: var(--text-muted);
  font-size: 0.64rem;
}

.relay-card-val {
  color: var(--text-primary);
  font-weight: 600;
}

.relay-card-actions {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-top: 4px;
}


/* -----------------------------------------------------------------------------
 * CONNECTION ACKNOWLEDGE & WIRELESS LOGS
 * -------------------------------------------------------------------------- */
.ack-pipeline-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
  gap: 14px;
  margin-top: 14px;
}

.ack-step-card {
  background: rgba(255, 255, 255, 0.03);
  border: 1px solid var(--border-glass);
  border-radius: var(--radius-sm);
  padding: 14px;
  display: flex;
  flex-direction: column;
  gap: 6px;
  transition: all 0.2s ease;
}

.ack-step-card.is-active {
  border-color: rgba(6, 182, 212, 0.4);
  background: rgba(6, 182, 212, 0.05);
}

.ack-step-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.ack-step-num {
  font-family: var(--font-mono);
  font-size: 0.65rem;
  letter-spacing: 0.1em;
  color: var(--color-cyan);
  font-weight: 700;
}

.ack-step-title {
  font-weight: 700;
  font-size: 0.92rem;
  color: var(--text-primary);
}

.ack-step-desc {
  font-size: 0.78rem;
  color: var(--text-muted);
  font-family: var(--font-mono);
}

.ack-step-detail {
  font-size: 0.72rem;
  color: var(--color-emerald);
  font-weight: 600;
}

.ack-action-banner {
  background: rgba(6, 182, 212, 0.06);
  border: 1px solid rgba(6, 182, 212, 0.25);
  border-radius: var(--radius-sm);
  padding: 14px 18px;
  margin-top: 16px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 14px;
  flex-wrap: wrap;
}

.ack-banner-left {
  display: flex;
  align-items: center;
  gap: 12px;
}

.ack-banner-icon {
  font-size: 1.6rem;
}

.ack-banner-title {
  font-weight: 700;
  font-size: 0.92rem;
  color: var(--text-primary);
}

.ack-banner-subtitle {
  font-size: 0.78rem;
  color: var(--text-muted);
}

.system-logs-container {
  background: #060911;
  border: 1px solid var(--border-glass);
  border-radius: var(--radius-sm);
  padding: 12px 14px;
  max-height: 320px;
  overflow-y: auto;
  font-family: var(--font-mono);
  font-size: 0.75rem;
  display: flex;
  flex-direction: column;
  gap: 6px;
}

.syslog-row {
  display: flex;
  align-items: baseline;
  gap: 10px;
  padding: 4px 0;
  border-bottom: 1px solid rgba(255, 255, 255, 0.04);
}

.syslog-uptime {
  color: var(--text-muted);
  font-size: 0.68rem;
  min-width: 55px;
}

.syslog-tag {
  display: inline-block;
  padding: 1px 6px;
  border-radius: 3px;
  font-size: 0.65rem;
  font-weight: 700;
  letter-spacing: 0.05em;
  background: rgba(255, 255, 255, 0.08);
  color: var(--text-secondary);
  min-width: 65px;
  text-align: center;
}

.syslog-tag.tag-boot {
  background: rgba(59, 130, 246, 0.2);
  color: #60a5fa;
}

.syslog-tag.tag-wifi {
  background: rgba(16, 185, 129, 0.2);
  color: #34d399;
}

.syslog-tag.tag-ack {
  background: rgba(245, 158, 11, 0.25);
  color: #fbbf24;
}

.syslog-tag.tag-cloud {
  background: rgba(6, 182, 212, 0.2);
  color: #38bdf8;
}

.syslog-msg {
  color: var(--text-primary);
  word-break: break-all;
  flex: 1;
}


/* -----------------------------------------------------------------------------
 * CONNECTION ACKNOWLEDGE & WIRELESS LOGS
 * -------------------------------------------------------------------------- */
.ack-pipeline-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(220px, 1fr));
  gap: 14px;
  margin-top: 14px;
}

.ack-step-card {
  background: rgba(255, 255, 255, 0.03);
  border: 1px solid var(--border-glass);
  border-radius: var(--radius-sm);
  padding: 14px;
  display: flex;
  flex-direction: column;
  gap: 6px;
  transition: all 0.2s ease;
}

.ack-step-card.is-active {
  border-color: rgba(6, 182, 212, 0.4);
  background: rgba(6, 182, 212, 0.05);
}

.ack-step-header {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.ack-step-num {
  font-family: var(--font-mono);
  font-size: 0.65rem;
  letter-spacing: 0.1em;
  color: var(--color-cyan);
  font-weight: 700;
}

.ack-step-title {
  font-weight: 700;
  font-size: 0.92rem;
  color: var(--text-primary);
}

.ack-step-desc {
  font-size: 0.78rem;
  color: var(--text-muted);
  font-family: var(--font-mono);
}

.ack-step-detail {
  font-size: 0.72rem;
  color: var(--color-emerald);
  font-weight: 600;
}

.ack-action-banner {
  background: rgba(6, 182, 212, 0.06);
  border: 1px solid rgba(6, 182, 212, 0.25);
  border-radius: var(--radius-sm);
  padding: 14px 18px;
  margin-top: 16px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 14px;
  flex-wrap: wrap;
}

.ack-banner-left {
  display: flex;
  align-items: center;
  gap: 12px;
}

.ack-banner-icon {
  font-size: 1.6rem;
}

.ack-banner-title {
  font-weight: 700;
  font-size: 0.92rem;
  color: var(--text-primary);
}

.ack-banner-subtitle {
  font-size: 0.78rem;
  color: var(--text-muted);
}

.system-logs-container {
  background: #060911;
  border: 1px solid var(--border-glass);
  border-radius: var(--radius-sm);
  padding: 12px 14px;
  max-height: 320px;
  overflow-y: auto;
  font-family: var(--font-mono);
  font-size: 0.75rem;
  display: flex;
  flex-direction: column;
  gap: 6px;
}

.syslog-row {
  display: flex;
  align-items: baseline;
  gap: 10px;
  padding: 4px 0;
  border-bottom: 1px solid rgba(255, 255, 255, 0.04);
}

.syslog-uptime {
  color: var(--text-muted);
  font-size: 0.68rem;
  min-width: 55px;
}

.syslog-tag {
  display: inline-block;
  padding: 1px 6px;
  border-radius: 3px;
  font-size: 0.65rem;
  font-weight: 700;
  letter-spacing: 0.05em;
  background: rgba(255, 255, 255, 0.08);
  color: var(--text-secondary);
  min-width: 65px;
  text-align: center;
}

.syslog-tag.tag-boot {
  background: rgba(59, 130, 246, 0.2);
  color: #60a5fa;
}

.syslog-tag.tag-wifi {
  background: rgba(16, 185, 129, 0.2);
  color: #34d399;
}

.syslog-tag.tag-ack {
  background: rgba(245, 158, 11, 0.25);
  color: #fbbf24;
}

.syslog-tag.tag-cloud {
  background: rgba(6, 182, 212, 0.2);
  color: #38bdf8;
}

.syslog-msg {
  color: var(--text-primary);
  word-break: break-all;
  flex: 1;
}


/* -----------------------------------------------------------------------------
 * INTERACTIVE LIVE CONSOLE
 * -------------------------------------------------------------------------- */
.live-stream-indicator {
  display: inline-flex;
  align-items: center;
  gap: 6px;
  font-family: var(--font-mono);
  font-size: 0.72rem;
  font-weight: 700;
  color: #34d399;
  background: rgba(16, 185, 129, 0.15);
  border: 1px solid rgba(16, 185, 129, 0.35);
  padding: 3px 10px;
  border-radius: var(--radius-full);
}

.pulse-dot {
  width: 7px;
  height: 7px;
  background-color: #34d399;
  border-radius: 50%;
  animation: pulseDotAnim 1.6s infinite ease-in-out;
}

@keyframes pulseDotAnim {
  0% { transform: scale(0.9); opacity: 0.5; box-shadow: 0 0 0 0 rgba(52, 211, 153, 0.7); }
  50% { transform: scale(1.1); opacity: 1; box-shadow: 0 0 0 5px rgba(52, 211, 153, 0); }
  100% { transform: scale(0.9); opacity: 0.5; box-shadow: 0 0 0 0 rgba(52, 211, 153, 0); }
}

.console-key-banner {
  background: rgba(6, 182, 212, 0.06);
  border: 1px solid rgba(6, 182, 212, 0.22);
  border-radius: var(--radius-sm);
  padding: 10px 14px;
  margin-top: 12px;
  display: flex;
  align-items: center;
  gap: 12px;
  flex-wrap: wrap;
}

.key-banner-icon { font-size: 1.4rem; }
.key-banner-content { flex: 1; font-size: 0.8rem; }
.key-banner-title { color: var(--text-primary); }
.key-banner-sub { color: var(--text-muted); font-size: 0.72rem; font-family: var(--font-mono); margin-top: 2px; }
.key-banner-sub code { color: var(--color-cyan); }

.console-toolbar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  margin-top: 14px;
  flex-wrap: wrap;
}

.console-filters {
  display: flex;
  align-items: center;
  gap: 4px;
  flex-wrap: wrap;
}

.console-filter-btn {
  background: rgba(255, 255, 255, 0.05);
  border: 1px solid var(--border-glass);
  color: var(--text-muted);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  font-weight: 700;
  padding: 4px 10px;
  border-radius: var(--radius-xs);
  cursor: pointer;
  transition: all 0.2s ease;
}

.console-filter-btn.active, .console-filter-btn:hover {
  background: rgba(6, 182, 212, 0.2);
  color: var(--color-cyan);
  border-color: rgba(6, 182, 212, 0.45);
}

.console-controls {
  display: flex;
  align-items: center;
  gap: 6px;
}

.console-quick-bar {
  display: flex;
  align-items: center;
  gap: 6px;
  margin-top: 10px;
  flex-wrap: wrap;
}

.quick-label {
  font-family: var(--font-mono);
  font-size: 0.65rem;
  color: var(--text-muted);
  font-weight: 700;
}

.quick-pill {
  background: rgba(255, 255, 255, 0.04);
  border: 1px solid rgba(255, 255, 255, 0.08);
  color: var(--text-secondary);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  padding: 3px 8px;
  border-radius: 4px;
  cursor: pointer;
  transition: all 0.15s ease;
}

.quick-pill:hover {
  background: rgba(6, 182, 212, 0.15);
  color: var(--color-cyan);
  border-color: rgba(6, 182, 212, 0.35);
}

.live-terminal-window {
  background: #04060d;
  border: 1px solid rgba(255, 255, 255, 0.1);
  border-radius: var(--radius-sm);
  padding: 14px;
  height: 420px;
  overflow-y: auto;
  font-family: var(--font-mono);
  font-size: 0.76rem;
  line-height: 1.6;
  color: #e2e8f0;
  margin-top: 10px;
  box-shadow: inset 0 2px 10px rgba(0, 0, 0, 0.85);
}

.terminal-prompt-form {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-top: 12px;
  background: #080c18;
  border: 1px solid var(--border-glass);
  border-radius: var(--radius-sm);
  padding: 6px 10px;
}

.prompt-sym {
  font-family: var(--font-mono);
  font-weight: 800;
  font-size: 0.8rem;
  color: var(--color-cyan);
  white-space: nowrap;
}

.prompt-input {
  flex: 1;
  background: transparent !important;
  border: none !important;
  outline: none !important;
  color: var(--text-primary);
  font-family: var(--font-mono);
  font-size: 0.82rem;
  padding: 4px 6px;
}

.prompt-input::placeholder {
  color: var(--text-muted);
}

.term-tag.tag-tel { background: rgba(59, 130, 246, 0.25); color: #60a5fa; }
.term-tag.tag-hw { background: rgba(168, 85, 247, 0.25); color: #c084fc; }
.term-tag.tag-in { background: rgba(245, 158, 11, 0.25); color: #fbbf24; }
.term-tag.tag-out { background: rgba(16, 185, 129, 0.25); color: #34d399; }
.term-tag.tag-ack { background: rgba(234, 179, 8, 0.3); color: #fde047; }
.term-tag.tag-cloud { background: rgba(249, 115, 22, 0.25); color: #fb923c; }

/* ========================================================================= */
/* CENTER RADIAL COUNTDOWN GAUGE & BULB ANIMATIONS                          */
/* ========================================================================= */
.countdown-radial-container {
  position: relative;
  display: flex;
  align-items: center;
  justify-content: center;
  margin: 15px auto;
  width: 280px;
  max-width: 90vw;
  height: 280px;
}

.radial-svg {
  width: 100%;
  height: 100%;
  transform: rotate(-90deg);
  overflow: visible;
}

.radial-bg {
  fill: none;
  stroke: rgba(255, 255, 255, 0.05);
  stroke-width: 14;
}

.radial-progress {
  fill: none;
  stroke: url(#cyanGlow);
  stroke-width: 14;
  stroke-linecap: round;
  stroke-dasharray: 691.15;
  stroke-dashoffset: 0;
  transition: stroke-dashoffset 0.8s ease, stroke 0.5s ease;
  filter: drop-shadow(0 0 12px rgba(245, 158, 11, 0.5));
}

.radial-center-content {
  position: absolute;
  inset: 0;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  text-align: center;
  padding: 16px;
  pointer-events: none;
}

.digital-clock {
  font-family: var(--font-mono);
  font-size: 1.05rem;
  font-weight: 700;
  letter-spacing: 0.01em;
  color: #fff;
  font-variant-numeric: tabular-nums;
  background: rgba(4, 8, 18, 0.75);
  border: 1px solid rgba(255, 255, 255, 0.12);
  border-radius: 8px;
  padding: 4px 8px;
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 2px;
  white-space: nowrap;
  box-shadow: 0 4px 16px rgba(0, 0, 0, 0.45);
  margin-top: 4px;
}

.bulb-charging-active {
  background: rgba(245, 158, 11, 0.25) !important;
  color: #fbbf24 !important;
  box-shadow: 0 0 30px rgba(251, 191, 36, 0.6) !important;
  animation: chargingBulbPulse 1.8s infinite ease-in-out;
}

.bulb-cooldown {
  background: rgba(59, 130, 246, 0.15) !important;
  color: #60a5fa !important;
  box-shadow: 0 0 20px rgba(59, 130, 246, 0.3) !important;
  animation: cooldownBreathe 3s infinite ease-in-out;
}

.bulb-ready {
  background: rgba(16, 185, 129, 0.2) !important;
  color: #34d399 !important;
  box-shadow: 0 0 25px rgba(52, 211, 153, 0.5) !important;
  animation: readyPulse 2s infinite ease-in-out;
}

@keyframes chargingBulbPulse {
  0%, 100% { transform: scale(1); filter: drop-shadow(0 0 8px rgba(245, 158, 11, 0.4)); }
  50% { transform: scale(1.08); filter: drop-shadow(0 0 24px rgba(245, 158, 11, 0.9)); }
}

@keyframes cooldownBreathe {
  0%, 100% { transform: scale(1); opacity: 0.85; }
  50% { transform: scale(1.05); opacity: 1; }
}

@keyframes readyPulse {
  0%, 100% { transform: scale(1); box-shadow: 0 0 15px rgba(52, 211, 153, 0.4); }
  50% { transform: scale(1.06); box-shadow: 0 0 30px rgba(52, 211, 153, 0.85); }
}

.btn-ready-pulse {
  animation: btnGlowPulse 2.2s infinite ease-in-out;
  border-color: rgba(52, 211, 153, 0.6) !important;
  color: #34d399 !important;
}

@keyframes btnGlowPulse {
  0%, 100% { box-shadow: 0 0 8px rgba(52, 211, 153, 0.3); }
  50% { box-shadow: 0 0 22px rgba(52, 211, 153, 0.7); }
}

.btn-locked {
  opacity: 0.55 !important;
  cursor: not-allowed !important;
  filter: grayscale(0.6);
}

/* User Flow: Vibrant Green Start Button when Cooldown ends */
.btn-green-start {
  background: linear-gradient(135deg, #10b981, #059669) !important;
  color: #ffffff !important;
  border-color: #34d399 !important;
  font-weight: 700 !important;
  box-shadow: 0 0 24px rgba(16, 185, 129, 0.65) !important;
  animation: greenPulse 1.8s infinite ease-in-out !important;
}

@keyframes greenPulse {
  0%, 100% { transform: scale(1); box-shadow: 0 0 16px rgba(16, 185, 129, 0.5); }
  50% { transform: scale(1.03); box-shadow: 0 0 32px rgba(16, 185, 129, 0.9); }
}

/* User Flow: Days Cooldown Blue Mode */
.badge-blue-cooldown {
  background: rgba(59, 130, 246, 0.2) !important;
  color: #60a5fa !important;
  border: 1px solid rgba(59, 130, 246, 0.45) !important;
}

.clock-blue {
  color: #60a5fa !important;
  text-shadow: 0 0 16px rgba(59, 130, 246, 0.6) !important;
}

/* Cooldown Tamper Siren Warning Banner */
.siren-alert-banner {
  display: flex;
  align-items: center;
  gap: 16px;
  background: linear-gradient(135deg, rgba(239, 68, 68, 0.3), rgba(185, 28, 28, 0.4));
  border: 2px solid #ef4444;
  border-radius: 14px;
  padding: 14px 18px;
  margin-bottom: 18px;
  box-shadow: 0 0 30px rgba(239, 68, 68, 0.5);
  animation: sirenFlash 1s infinite alternate;
}

@keyframes sirenFlash {
  0% { border-color: #ef4444; box-shadow: 0 0 15px rgba(239, 68, 68, 0.4); }
  100% { border-color: #fca5a5; box-shadow: 0 0 35px rgba(239, 68, 68, 0.85); }
}

.siren-alert-icon {
  font-size: 28px;
  animation: sirenShake 0.4s infinite alternate;
}

@keyframes sirenShake {
  0% { transform: rotate(-10deg) scale(1); }
  100% { transform: rotate(10deg) scale(1.15); }
}

.siren-alert-info {
  flex: 1;
}

.siren-alert-info strong {
  color: #fecaca;
  font-size: 15px;
  letter-spacing: 0.5px;
}

.siren-alert-info p {
  color: #f87171;
  font-size: 13px;
  margin: 2px 0 0 0;
}

.btn-silence {
  background: rgba(239, 68, 68, 0.85) !important;
  color: #ffffff !important;
  border: 1px solid #f87171 !important;
  font-weight: 600;
  padding: 8px 16px;
  border-radius: 8px;
  cursor: pointer;
  white-space: nowrap;
}

.btn-silence:hover {
  background: #dc2626 !important;
}

/* Time Sync Wait Banner & Live Clock/Schedule Bar */
.time-sync-banner {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 14px;
  background: linear-gradient(135deg, rgba(59, 130, 246, 0.22), rgba(37, 99, 235, 0.32));
  border: 1px solid rgba(96, 165, 250, 0.5);
  border-radius: 14px;
  padding: 12px 16px;
  margin-bottom: 16px;
  flex-wrap: wrap;
}

.time-sync-left {
  display: flex;
  align-items: center;
  gap: 12px;
  flex: 1;
}

.time-sync-icon {
  font-size: 24px;
}

.time-sync-left strong {
  color: #bfdbfe;
  font-size: 0.92rem;
}

.time-sync-left p {
  color: #93c5fd;
  font-size: 0.78rem;
  margin: 2px 0 0 0;
}

.clock-schedule-bar {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(170px, 1fr));
  gap: 10px;
  background: rgba(15, 23, 42, 0.55);
  border: 1px solid rgba(148, 163, 184, 0.16);
  border-radius: 12px;
  padding: 10px 14px;
  margin-bottom: 14px;
}

.cs-item {
  display: flex;
  flex-direction: column;
  gap: 2px;
}

.cs-label {
  font-size: 0.65rem;
  letter-spacing: 0.08em;
  color: var(--text-muted);
  text-transform: uppercase;
}

.cs-item strong {
  font-size: 0.82rem;
  color: #e2e8f0;
}

.extra-time-panel {
  border: 1px solid rgba(245, 158, 11, 0.35) !important;
  background: rgba(245, 158, 11, 0.08) !important;
  margin-top: 14px;
}

/* -----------------------------------------------------------------------------
 * INTERACTIVE LIVE CONSOLE
 * -------------------------------------------------------------------------- */
.live-stream-indicator {
  display: inline-flex;
  align-items: center;
  gap: 6px;
  font-family: var(--font-mono);
  font-size: 0.72rem;
  font-weight: 700;
  color: #34d399;
  background: rgba(16, 185, 129, 0.15);
  border: 1px solid rgba(16, 185, 129, 0.35);
  padding: 3px 10px;
  border-radius: var(--radius-full);
}

.pulse-dot {
  width: 7px;
  height: 7px;
  background-color: #34d399;
  border-radius: 50%;
  animation: pulseDotAnim 1.6s infinite ease-in-out;
}

@keyframes pulseDotAnim {
  0% { transform: scale(0.9); opacity: 0.5; box-shadow: 0 0 0 0 rgba(52, 211, 153, 0.7); }
  50% { transform: scale(1.1); opacity: 1; box-shadow: 0 0 0 5px rgba(52, 211, 153, 0); }
  100% { transform: scale(0.9); opacity: 0.5; box-shadow: 0 0 0 0 rgba(52, 211, 153, 0); }
}

.console-key-banner {
  background: rgba(6, 182, 212, 0.06);
  border: 1px solid rgba(6, 182, 212, 0.22);
  border-radius: var(--radius-sm);
  padding: 10px 14px;
  margin-top: 12px;
  display: flex;
  align-items: center;
  gap: 12px;
  flex-wrap: wrap;
}

.key-banner-icon { font-size: 1.4rem; }
.key-banner-content { flex: 1; font-size: 0.8rem; }
.key-banner-title { color: var(--text-primary); }
.key-banner-sub { color: var(--text-muted); font-size: 0.72rem; font-family: var(--font-mono); margin-top: 2px; }
.key-banner-sub code { color: var(--color-cyan); }

.console-toolbar {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  margin-top: 14px;
  flex-wrap: wrap;
}

.console-filters {
  display: flex;
  align-items: center;
  gap: 4px;
  flex-wrap: wrap;
}

.console-filter-btn {
  background: rgba(255, 255, 255, 0.05);
  border: 1px solid var(--border-glass);
  color: var(--text-muted);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  font-weight: 700;
  padding: 4px 10px;
  border-radius: var(--radius-xs);
  cursor: pointer;
  transition: all 0.2s ease;
}

.console-filter-btn.active, .console-filter-btn:hover {
  background: rgba(6, 182, 212, 0.2);
  color: var(--color-cyan);
  border-color: rgba(6, 182, 212, 0.45);
}

.console-controls {
  display: flex;
  align-items: center;
  gap: 6px;
}

.console-quick-bar {
  display: flex;
  align-items: center;
  gap: 6px;
  margin-top: 10px;
  flex-wrap: wrap;
}

.quick-label {
  font-family: var(--font-mono);
  font-size: 0.65rem;
  color: var(--text-muted);
  font-weight: 700;
}

.quick-pill {
  background: rgba(255, 255, 255, 0.04);
  border: 1px solid rgba(255, 255, 255, 0.08);
  color: var(--text-secondary);
  font-family: var(--font-mono);
  font-size: 0.7rem;
  padding: 3px 8px;
  border-radius: 4px;
  cursor: pointer;
  transition: all 0.15s ease;
}

.quick-pill:hover {
  background: rgba(6, 182, 212, 0.15);
  color: var(--color-cyan);
  border-color: rgba(6, 182, 212, 0.35);
}

.live-terminal-window {
  background: #04060d;
  border: 1px solid rgba(255, 255, 255, 0.1);
  border-radius: var(--radius-sm);
  padding: 14px;
  height: 420px;
  overflow-y: auto;
  font-family: var(--font-mono);
  font-size: 0.76rem;
  line-height: 1.6;
  color: #e2e8f0;
  margin-top: 10px;
  box-shadow: inset 0 2px 10px rgba(0, 0, 0, 0.85);
}

.terminal-prompt-form {
  display: flex;
  align-items: center;
  gap: 8px;
  margin-top: 12px;
  background: #080c18;
  border: 1px solid var(--border-glass);
  border-radius: var(--radius-sm);
  padding: 6px 10px;
}

.prompt-sym {
  font-family: var(--font-mono);
  font-weight: 800;
  font-size: 0.8rem;
  color: var(--color-cyan);
  white-space: nowrap;
}

.prompt-input {
  flex: 1;
  background: transparent !important;
  border: none !important;
  outline: none !important;
  color: var(--text-primary);
  font-family: var(--font-mono);
  font-size: 0.82rem;
  padding: 4px 6px;
}

.prompt-input::placeholder {
  color: var(--text-muted);
}

.term-tag.tag-tel { background: rgba(59, 130, 246, 0.25); color: #60a5fa; }
.term-tag.tag-hw { background: rgba(168, 85, 247, 0.25); color: #c084fc; }
.term-tag.tag-in { background: rgba(245, 158, 11, 0.25); color: #fbbf24; }
.term-tag.tag-out { background: rgba(16, 185, 129, 0.25); color: #34d399; }
.term-tag.tag-ack { background: rgba(234, 179, 8, 0.3); color: #fde047; }
.term-tag.tag-cloud { background: rgba(249, 115, 22, 0.25); color: #fb923c; }

/* ========================================================================= */
/* CENTER RADIAL COUNTDOWN GAUGE & BULB ANIMATIONS                          */
/* ========================================================================= */
.countdown-radial-container {
  position: relative;
  display: flex;
  align-items: center;
  justify-content: center;
  margin: 15px auto;
  width: 280px;
  max-width: 90vw;
  height: 280px;
}

.radial-svg {
  width: 100%;
  height: 100%;
  transform: rotate(-90deg);
  overflow: visible;
}

.radial-bg {
  fill: none;
  stroke: rgba(255, 255, 255, 0.05);
  stroke-width: 14;
}

.radial-progress {
  fill: none;
  stroke: url(#cyanGlow);
  stroke-width: 14;
  stroke-linecap: round;
  stroke-dasharray: 691.15;
  stroke-dashoffset: 0;
  transition: stroke-dashoffset 0.8s ease, stroke 0.5s ease;
  filter: drop-shadow(0 0 12px rgba(245, 158, 11, 0.5));
}

.radial-center-content {
  position: absolute;
  inset: 0;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  text-align: center;
  padding: 16px;
  pointer-events: none;
}

.digital-clock {
  font-family: var(--font-mono);
  font-size: 1.05rem;
  font-weight: 700;
  letter-spacing: 0.01em;
  color: #fff;
  font-variant-numeric: tabular-nums;
  background: rgba(4, 8, 18, 0.75);
  border: 1px solid rgba(255, 255, 255, 0.12);
  border-radius: 8px;
  padding: 4px 8px;
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 2px;
  white-space: nowrap;
  box-shadow: 0 4px 16px rgba(0, 0, 0, 0.45);
  margin-top: 4px;
}

.bulb-charging-active {
  background: rgba(245, 158, 11, 0.25) !important;
  color: #fbbf24 !important;
  box-shadow: 0 0 30px rgba(251, 191, 36, 0.6) !important;
  animation: chargingBulbPulse 1.8s infinite ease-in-out;
}

.bulb-cooldown {
  background: rgba(59, 130, 246, 0.15) !important;
  color: #60a5fa !important;
  box-shadow: 0 0 20px rgba(59, 130, 246, 0.3) !important;
  animation: cooldownBreathe 3s infinite ease-in-out;
}

.bulb-ready {
  background: rgba(16, 185, 129, 0.2) !important;
  color: #34d399 !important;
  box-shadow: 0 0 25px rgba(52, 211, 153, 0.5) !important;
  animation: readyPulse 2s infinite ease-in-out;
}

@keyframes chargingBulbPulse {
  0%, 100% { transform: scale(1); filter: drop-shadow(0 0 8px rgba(245, 158, 11, 0.4)); }
  50% { transform: scale(1.08); filter: drop-shadow(0 0 24px rgba(245, 158, 11, 0.9)); }
}

@keyframes cooldownBreathe {
  0%, 100% { transform: scale(1); opacity: 0.85; }
  50% { transform: scale(1.05); opacity: 1; }
}

@keyframes readyPulse {
  0%, 100% { transform: scale(1); box-shadow: 0 0 15px rgba(52, 211, 153, 0.4); }
  50% { transform: scale(1.06); box-shadow: 0 0 30px rgba(52, 211, 153, 0.85); }
}

.btn-ready-pulse {
  animation: btnGlowPulse 2.2s infinite ease-in-out;
  border-color: rgba(52, 211, 153, 0.6) !important;
  color: #34d399 !important;
}

@keyframes btnGlowPulse {
  0%, 100% { box-shadow: 0 0 8px rgba(52, 211, 153, 0.3); }
  50% { box-shadow: 0 0 22px rgba(52, 211, 153, 0.7); }
}

.btn-locked {
  opacity: 0.55 !important;
  cursor: not-allowed !important;
  filter: grayscale(0.6);
}

/* User Flow: Vibrant Green Start Button when Cooldown ends */
.btn-green-start {
  background: linear-gradient(135deg, #10b981, #059669) !important;
  color: #ffffff !important;
  border-color: #34d399 !important;
  font-weight: 700 !important;
  box-shadow: 0 0 24px rgba(16, 185, 129, 0.65) !important;
  animation: greenPulse 1.8s infinite ease-in-out !important;
}

@keyframes greenPulse {
  0%, 100% { transform: scale(1); box-shadow: 0 0 16px rgba(16, 185, 129, 0.5); }
  50% { transform: scale(1.03); box-shadow: 0 0 32px rgba(16, 185, 129, 0.9); }
}

/* User Flow: Days Cooldown Blue Mode */
.badge-blue-cooldown {
  background: rgba(59, 130, 246, 0.2) !important;
  color: #60a5fa !important;
  border: 1px solid rgba(59, 130, 246, 0.45) !important;
}

.clock-blue {
  color: #60a5fa !important;
  text-shadow: 0 0 16px rgba(59, 130, 246, 0.6) !important;
}

/* Cooldown Tamper Siren Warning Banner */
.siren-alert-banner {
  display: flex;
  align-items: center;
  gap: 16px;
  background: linear-gradient(135deg, rgba(239, 68, 68, 0.3), rgba(185, 28, 28, 0.4));
  border: 2px solid #ef4444;
  border-radius: 14px;
  padding: 14px 18px;
  margin-bottom: 18px;
  box-shadow: 0 0 30px rgba(239, 68, 68, 0.5);
  animation: sirenFlash 1s infinite alternate;
}

@keyframes sirenFlash {
  0% { border-color: #ef4444; box-shadow: 0 0 15px rgba(239, 68, 68, 0.4); }
  100% { border-color: #fca5a5; box-shadow: 0 0 35px rgba(239, 68, 68, 0.85); }
}

.siren-alert-icon {
  font-size: 28px;
  animation: sirenShake 0.4s infinite alternate;
}

@keyframes sirenShake {
  0% { transform: rotate(-10deg) scale(1); }
  100% { transform: rotate(10deg) scale(1.15); }
}

.siren-alert-info {
  flex: 1;
}

.siren-alert-info strong {
  color: #fecaca;
  font-size: 15px;
  letter-spacing: 0.5px;
}

.siren-alert-info p {
  color: #f87171;
  font-size: 13px;
  margin: 2px 0 0 0;
}

.btn-silence {
  background: rgba(239, 68, 68, 0.85) !important;
  color: #ffffff !important;
  border: 1px solid #f87171 !important;
  font-weight: 600;
  padding: 8px 16px;
  border-radius: 8px;
  cursor: pointer;
  white-space: nowrap;
}

.btn-silence:hover {
  background: #dc2626 !important;
}

/* Time Sync Wait Banner & Live Clock/Schedule Bar */
.time-sync-banner {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 14px;
  background: linear-gradient(135deg, rgba(59, 130, 246, 0.22), rgba(37, 99, 235, 0.32));
  border: 1px solid rgba(96, 165, 250, 0.5);
  border-radius: 14px;
  padding: 12px 16px;
  margin-bottom: 16px;
  flex-wrap: wrap;
}

.time-sync-left {
  display: flex;
  align-items: center;
  gap: 12px;
  flex: 1;
}

.time-sync-icon {
  font-size: 24px;
}

.time-sync-left strong {
  color: #bfdbfe;
  font-size: 0.92rem;
}

.time-sync-left p {
  color: #93c5fd;
  font-size: 0.78rem;
  margin: 2px 0 0 0;
}

.clock-schedule-bar {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(170px, 1fr));
  gap: 10px;
  background: rgba(15, 23, 42, 0.55);
  border: 1px solid rgba(148, 163, 184, 0.16);
  border-radius: 12px;
  padding: 10px 14px;
  margin-bottom: 14px;
}

.cs-item {
  display: flex;
  flex-direction: column;
  gap: 2px;
}

.cs-label {
  font-size: 0.65rem;
  letter-spacing: 0.08em;
  color: var(--text-muted);
  text-transform: uppercase;
}

.cs-item strong {
  font-size: 0.82rem;
  color: #e2e8f0;
}

.extra-time-panel {
  border: 1px solid rgba(245, 158, 11, 0.35) !important;
  background: rgba(245, 158, 11, 0.08) !important;
  margin-top: 14px;
}

/* ========================================================================= */
/* 1. MOBILE SCREEN BUTTON OVERFLOW, TOPBAR FIT & MODE COLORS (REQ 1, 3)    */
/* ========================================================================= */
html,
body,
.app-shell,
.app-main-content,
.views-container,
.view-page,
.grid-card {
  max-width: 100% !important;
  overflow-x: clip !important;
}

.glass-button {
  max-width: 100%;
  box-sizing: border-box;
  white-space: normal;
  word-break: break-word;
  text-align: center;
  line-height: 1.25;
}

/* Topbar AP & Cloud Yellow-to-Green Active/Connected Badges (Req 3) */
.mode-dot {
  width: 7px;
  height: 7px;
  border-radius: 50%;
  display: inline-block;
  margin-right: 4px;
  background: currentColor;
  flex-shrink: 0;
}

.mode-btn {
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 2px;
  white-space: nowrap;
}

.mode-btn.state-connecting,
.mode-btn.active.state-connecting {
  background: linear-gradient(135deg, #facc15, #eab308) !important;
  color: #111827 !important;
  font-weight: 800;
  box-shadow: 0 0 12px rgba(250, 204, 21, 0.55) !important;
  border: 1px solid rgba(254, 240, 138, 0.85) !important;
}

.mode-btn.state-connected,
.mode-btn.active.state-connected {
  background: linear-gradient(135deg, #10b981, #059669) !important;
  color: #ffffff !important;
  font-weight: 800;
  box-shadow: 0 0 14px rgba(16, 185, 129, 0.6) !important;
  border: 1px solid rgba(110, 231, 183, 0.9) !important;
}

.extend-chips-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(92px, 1fr)) !important;
  gap: 8px;
}

.extend-custom-row {
  display: grid !important;
  grid-template-columns: repeat(auto-fit, minmax(110px, 1fr)) !important;
  align-items: center;
  gap: 8px;
}

.extend-custom-row input,
.extend-custom-row select,
.compact-custom-row input,
.compact-custom-row select,
input:not([type="checkbox"]):not([type="radio"]):not([type="range"]):not([type="file"]),
select.custom-select {
  height: 38px !important;
  min-height: 38px !important;
  max-height: 40px !important;
  padding: 6px 10px !important;
  background: rgba(15, 23, 42, 0.88) !important;
  color: #f8fafc !important;
  border: 1px solid rgba(255, 255, 255, 0.18) !important;
  border-radius: 9px !important;
  font-size: 0.82rem !important;
  line-height: normal !important;
  flex: none !important;
  min-width: 0;
  max-width: 100%;
  box-sizing: border-box;
}

.input-icon-wrap input {
  padding-left: 38px !important;
}

.extend-custom-row button {
  height: 38px;
  white-space: normal !important;
}

@media (max-width: 680px) {
  .main-top-bar {
    padding: 6px 8px !important;
    height: auto !important;
    min-height: 50px;
    gap: 6px !important;
    flex-wrap: wrap !important;
    overflow: visible !important;
  }

  .top-bar-left {
    gap: 6px !important;
    flex: 1 1 auto;
    min-width: 0 !important;
  }

  .view-heading-group h1 {
    font-size: 0.9rem !important;
  }

  .top-bar-right {
    gap: 4px !important;
    flex-wrap: nowrap !important;
    flex: 0 1 auto;
    max-width: 100%;
  }

  .conn-mode-switcher {
    padding: 2px !important;
    flex-shrink: 0;
  }

  .mode-btn {
    padding: 4px 7px !important;
    font-size: 0.66rem !important;
  }

  .status-pill,
  .conn-status-pill {
    padding: 4px 7px !important;
    font-size: 0.64rem !important;
    max-width: 118px;
    overflow: hidden;
    text-overflow: ellipsis;
    white-space: nowrap;
  }

  .views-container {
    padding: 12px 10px 28px !important;
  }

  .grid-card {
    padding: 16px 12px !important;
    gap: 14px !important;
  }

  .card-header {
    flex-wrap: wrap;
    gap: 8px;
  }

  .action-buttons-group .glass-button {
    width: 100%;
    padding: 11px 12px;
    font-size: 0.85rem;
  }

  .modal-card {
    width: calc(100vw - 20px) !important;
    max-width: 96vw !important;
    max-height: 90vh;
    overflow-y: auto;
    padding: 16px 14px !important;
  }

  .modal-actions {
    flex-wrap: wrap;
    gap: 8px;
  }

  .modal-actions .glass-button {
    flex: 1 1 120px;
  }

  .terminal-prompt-form {
    flex-wrap: wrap;
  }

  .extend-custom-row {
    grid-template-columns: 1fr !important;
  }

  .extend-custom-row input,
  .extend-custom-row select,
  .extend-custom-row button {
    width: 100%;
    height: 38px !important;
    min-height: 38px !important;
  }
}

/* ========================================================================= */
/* 2. LUXURY OBSIDIAN LOGO, COMPACT TIME PANEL, EXTRA BANK & 4x4/4x6 WIDGET  */
/* ========================================================================= */
.ev-obsidian-logo {
  background: linear-gradient(155deg, #161b22 0%, #0a0e14 100%) !important;
  border: 1.5px solid rgba(0, 245, 160, 0.45) !important;
  border-radius: 18px !important;
  padding: 6px !important;
  box-shadow: 0 8px 22px rgba(0, 0, 0, 0.55), 0 0 16px rgba(0, 245, 160, 0.22) !important;
  display: flex;
  align-items: center;
  justify-content: center;
}

.auth-logo-badge.ev-obsidian-logo {
  width: 68px !important;
  height: 68px !important;
}

.brand-icon.ev-obsidian-logo {
  width: 44px !important;
  height: 44px !important;
}

.ev-obsidian-logo svg {
  width: 100% !important;
  height: 100% !important;
}

/* Compact Admin Time Grant Panel (Fixed Giant White Inputs Bug, Req 3 & 4) */
.compact-time-panel {
  padding: 10px 12px !important;
  margin-top: 10px !important;
}

.compact-chips-grid {
  display: grid !important;
  grid-template-columns: repeat(6, 1fr) !important;
  gap: 6px !important;
}

.compact-chips-grid .btn-extend-chip {
  padding: 6px 4px !important;
  font-size: 0.74rem !important;
  font-weight: 700 !important;
  min-width: 0;
}

.compact-custom-row {
  display: grid !important;
  grid-template-columns: 74px 70px 1fr auto !important;
  align-items: center !important;
  gap: 6px !important;
  margin-top: 8px !important;
}

.compact-num-in,
.compact-unit-sel,
.compact-reason-in {
  height: 36px !important;
  min-height: 36px !important;
  max-height: 36px !important;
  padding: 4px 8px !important;
  font-size: 0.78rem !important;
  width: 100% !important;
}

.compact-apply-btn {
  height: 36px !important;
  padding: 0 14px !important;
  font-size: 0.78rem !important;
  white-space: nowrap !important;
}

@media (max-width: 560px) {
  .compact-chips-grid {
    grid-template-columns: repeat(3, 1fr) !important;
  }
  .compact-custom-row {
    grid-template-columns: 1fr 1fr !important;
  }
  .compact-reason-in {
    grid-column: span 2;
  }
  .compact-apply-btn {
    grid-column: span 2;
    width: 100%;
  }
}

.dual-start-banner {
  font-size: 0.76rem;
  color: #a5f3fc;
  background: rgba(6, 182, 212, 0.10);
  border: 1px dashed rgba(34, 211, 238, 0.35);
  border-radius: 10px;
  padding: 8px 12px;
  margin-bottom: 10px;
  text-align: center;
}

.extra-bank-card {
  border: 1px solid rgba(16, 185, 129, 0.45) !important;
  background: linear-gradient(145deg, rgba(16, 185, 129, 0.12), rgba(6, 182, 212, 0.08)) !important;
}

.extra-bank-clock-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  flex-wrap: wrap;
  gap: 12px;
}

.extra-bank-timer {
  font-family: var(--font-mono);
  font-size: 1.55rem;
  font-weight: 800;
  color: #34d399;
  text-shadow: 0 0 18px rgba(52, 211, 153, 0.45);
}

.extra-bank-meta {
  display: flex;
  flex-direction: column;
  gap: 4px;
  font-size: 0.78rem;
  color: var(--text-secondary);
}

.extra-offline-tag {
  font-size: 0.7rem;
  color: #67e8f9;
  font-family: var(--font-mono);
}

.extra-bank-actions {
  display: flex;
  flex-wrap: wrap;
  gap: 10px;
  margin-top: 10px;
}

.extra-bank-actions .glass-button {
  flex: 1 1 200px;
}

.extra-admin-controls {
  margin-top: 14px;
  padding: 12px;
  border-radius: 12px;
  background: rgba(15, 23, 42, 0.52);
  border: 1px solid rgba(251, 191, 36, 0.3);
}

.btn-chip-danger {
  background: rgba(239, 68, 68, 0.22) !important;
  border-color: rgba(239, 68, 68, 0.6) !important;
  color: #fca5a5 !important;
  font-weight: 700;
}

.ola-energy-card {
  border-color: rgba(56, 189, 248, 0.3) !important;
}

.ola-formula-strip {
  margin-top: 10px;
  padding: 10px 14px;
  border-radius: 10px;
  background: rgba(6, 182, 212, 0.1);
  border: 1px solid rgba(56, 189, 248, 0.25);
  font-size: 0.8rem;
  color: #bae6fd;
  text-align: center;
}

/* 4x4 & 4x6 App Extension Widget Grid (Req 3) */
.widget-4x4-card {
  border-color: rgba(16, 185, 129, 0.35) !important;
}

.widget-4x4-board {
  display: grid;
  grid-template-columns: repeat(2, 1fr);
  gap: 10px;
  cursor: pointer;
}

.w4-cell {
  background: rgba(255, 255, 255, 0.04);
  border: 1px solid rgba(255, 255, 255, 0.12);
  border-radius: 14px;
  padding: 12px 10px;
  display: flex;
  flex-direction: column;
  gap: 3px;
  transition: transform 0.2s ease, border-color 0.2s ease;
}

.w4-cell:hover {
  transform: translateY(-2px);
  border-color: var(--accent-cyan);
}

.w4-lbl {
  font-size: 0.62rem;
  font-family: var(--font-mono);
  color: var(--text-muted);
  letter-spacing: 0.06em;
  text-transform: uppercase;
}

.w4-val {
  font-size: 1.05rem;
  font-family: var(--font-mono);
  font-weight: 800;
  color: var(--accent-cyan);
  word-break: break-word;
}

.w4-sub {
  font-size: 0.68rem;
  color: var(--text-secondary);
}

/* Theme Selector Pill / Controls */
.sidebar-theme-box {
  margin-bottom: 10px;
  display: flex;
  flex-direction: column;
  gap: 5px;
}

.theme-picker-label {
  font-size: 0.68rem;
  font-family: var(--font-mono);
  color: var(--text-muted);
  text-transform: uppercase;
  letter-spacing: 0.06em;
}

.theme-mini-select {
  padding: 6px 10px !important;
  font-size: 0.74rem !important;
  border-radius: 10px !important;
  background: rgba(15, 23, 42, 0.75) !important;
  color: var(--text-primary) !important;
  border: 1px solid rgba(255, 255, 255, 0.18) !important;
  max-width: 100%;
}

/* ========================================================================= */
/* 3. HARMONIOUS DARK BACKGROUNDS & THEME PALETTES (REQ 5)                   */
/* (Default Obsidian Amber kept untouched; orbs hidden for crisp dark UI)    */
/* ========================================================================= */
.liquid-orbs-layer {
  display: none !important;
}

/* THEME A: Full Transparent Glass — Crisp Deep Ink Backdrop + Frosted Ice Cyan Accents */
body.theme-liquid-glass {
  background: #070b12 !important;
  --accent-cyan: #38bdf8;
  --accent-amber: #7dd3fc;
  --border-subtle: rgba(186, 230, 253, 0.24);
}

body.theme-liquid-glass .ambient-glow {
  display: none !important;
}

body.theme-liquid-glass .glass-card,
body.theme-liquid-glass .app-sidebar,
body.theme-liquid-glass .modal-card {
  background: rgba(15, 23, 42, 0.34) !important;
  backdrop-filter: blur(22px) saturate(160%) !important;
  -webkit-backdrop-filter: blur(22px) saturate(160%) !important;
  border: 1px solid rgba(186, 230, 253, 0.26) !important;
  box-shadow: 0 14px 32px rgba(0, 0, 0, 0.35), inset 0 1px 0 rgba(255, 255, 255, 0.22) !important;
}

body.theme-liquid-glass .main-top-bar {
  background: rgba(10, 16, 28, 0.88) !important;
  border-bottom: 1px solid rgba(186, 230, 253, 0.26) !important;
}

body.theme-liquid-glass .hw-tile,
body.theme-liquid-glass .metric-box,
body.theme-liquid-glass .clock-schedule-bar,
body.theme-liquid-glass .w4-cell {
  background: rgba(255, 255, 255, 0.05) !important;
  border-color: rgba(186, 230, 253, 0.18) !important;
}

/* THEME B: Ola EV Pearl & Emerald (Deep Graphite + Emerald #00e676 + Ice Silver) */
body.theme-ola-neon {
  background: #080c0f !important;
  --accent-cyan: #00e676;
  --accent-amber: #38bdf8;
  --text-primary: #f8fafc;
  --text-secondary: #cbd5e1;
  --border-subtle: rgba(0, 230, 118, 0.24);
}

body.theme-ola-neon .glass-card,
body.theme-ola-neon .app-sidebar,
body.theme-ola-neon .modal-card {
  background: rgba(14, 21, 26, 0.90) !important;
  border-color: rgba(0, 230, 118, 0.26) !important;
}

body.theme-ola-neon .main-top-bar {
  background: rgba(10, 16, 20, 0.96) !important;
  border-bottom: 1px solid rgba(0, 230, 118, 0.35) !important;
}

/* THEME C: Midnight Prism (Deep Obsidian Indigo + Lavender Purple + Cyan) */
body.theme-midnight-violet {
  background: #090612 !important;
  --accent-cyan: #c084fc;
  --accent-amber: #38bdf8;
  --border-subtle: rgba(192, 132, 252, 0.26);
}

body.theme-midnight-violet .glass-card,
body.theme-midnight-violet .app-sidebar,
body.theme-midnight-violet .modal-card {
  background: rgba(18, 12, 34, 0.88) !important;
  border-color: rgba(192, 132, 252, 0.30) !important;
}

body.theme-midnight-violet .main-top-bar {
  background: rgba(14, 9, 28, 0.96) !important;
  backdrop-filter: none !important;
  -webkit-backdrop-filter: none !important;
  border-bottom: 1px solid rgba(192, 132, 252, 0.45) !important;
  z-index: 120 !important;
}

body.theme-midnight-violet .btn-toggle-sidebar,
body.theme-midnight-violet .conn-mode-switcher,
body.theme-midnight-violet .btn-quick-log,
body.theme-midnight-violet .diag-pill,
body.theme-midnight-violet #connStatusPill {
  background: rgba(46, 26, 84, 0.92) !important;
  color: #f5d0fe !important;
  border: 1px solid rgba(192, 132, 252, 0.55) !important;
  opacity: 1 !important;
  visibility: visible !important;
}

body.theme-midnight-violet .mode-btn:not(.state-connecting):not(.state-connected) {
  background: rgba(30, 18, 56, 0.85) !important;
  color: #e9d5ff !important;
}

/* THEME D: Hacker Terminal / Matrix Cyber Grid */
body.theme-hacker {
  background-color: #020602 !important;
  background-image:
    linear-gradient(rgba(0, 255, 65, 0.05) 1px, transparent 1px),
    linear-gradient(90deg, rgba(0, 255, 65, 0.05) 1px, transparent 1px) !important;
  background-size: 24px 24px !important;
  --accent-cyan: #00ff41;
  --accent-amber: #22c55e;
  --text-primary: #dcfce7;
  --text-secondary: #86efac;
  --text-muted: #4ade80;
  --border-subtle: rgba(0, 255, 65, 0.30);
  font-family: var(--font-mono) !important;
}

body.theme-hacker .glass-card,
body.theme-hacker .app-sidebar,
body.theme-hacker .modal-card {
  background: rgba(2, 14, 5, 0.92) !important;
  border: 1px solid rgba(0, 255, 65, 0.38) !important;
  box-shadow: 0 0 22px rgba(0, 255, 65, 0.12), inset 0 0 12px rgba(0, 255, 65, 0.05) !important;
  backdrop-filter: none !important;
}

body.theme-hacker .main-top-bar {
  background: rgba(2, 12, 4, 0.96) !important;
  border-bottom: 1px solid #00ff41 !important;
  backdrop-filter: none !important;
}

body.theme-hacker .btn-toggle-sidebar,
body.theme-hacker .conn-mode-switcher,
body.theme-hacker .btn-quick-log,
body.theme-hacker .diag-pill,
body.theme-hacker .w4-cell,
body.theme-hacker .hw-tile,
body.theme-hacker .metric-box {
  background: rgba(0, 24, 8, 0.92) !important;
  border-color: rgba(0, 255, 65, 0.42) !important;
  color: #4ade80 !important;
}

body.theme-hacker .digital-clock,
body.theme-hacker .extra-bank-timer,
body.theme-hacker .w4-val {
  color: #00ff41 !important;
  text-shadow: 0 0 12px rgba(0, 255, 65, 0.6) !important;
}

body.theme-hacker .glass-button:not(.btn-danger):not(.btn-warning):not(.state-connecting):not(.state-connected) {
  border-color: rgba(0, 255, 65, 0.48) !important;
  color: #dcfce7 !important;
}






</style>
</head>

<body>
  <!-- Ambient background glow elements -->
  <div class="ambient-glow glow-1"></div>
  <div class="ambient-glow glow-2"></div>
  <div class="ambient-glow glow-3"></div>

  <!-- Moving 3-Orb Liquid Glass Layer (Active in Apple Liquid Glass & Multi-Themes) -->
  <div class="liquid-orbs-layer" aria-hidden="true">
    <div class="liquid-orb liquid-orb-1"></div>
    <div class="liquid-orb liquid-orb-2"></div>
    <div class="liquid-orb liquid-orb-3"></div>
  </div>

  <!-- ========================================================================= -->
  <!-- 1. FULL-SCREEN LOGIN & SIGN-IN PORTAL (First Screen for Authentication)    -->
  <!-- ========================================================================= -->
  <div id="loginSection" class="auth-wrapper">
    <div class="auth-card glass-card">

      <!-- Brand & Header (Unique Luxury Hex-Infinity Bolt Logo, Req 1) -->
      <div class="auth-brand">
        <div class="auth-logo-badge ev-obsidian-logo">
          <svg viewBox="0 0 64 64" fill="none">
            <defs>
              <linearGradient id="hexBoltGrad1" x1="8" y1="8" x2="56" y2="56" gradientUnits="userSpaceOnUse">
                <stop offset="0%" stop-color="#00f5a0"/>
                <stop offset="100%" stop-color="#00d9f5"/>
              </linearGradient>
            </defs>
            <path d="M32 6L54 19v26L32 58L10 45V19z" stroke="url(#hexBoltGrad1)" stroke-width="3.2" fill="rgba(0,245,160,0.06)"/>
            <path d="M18 32c0-5 4-8.5 8.5-8.5 4.8 0 7.5 4.2 11 8.5s6.2 8.5 11 8.5c4.5 0 8.5-3.5 8.5-8.5s-4-8.5-8.5-8.5c-4.8 0-7.5 4.2-11 8.5s-6.2 8.5-11 8.5C22 40.5 18 37 18 32z" stroke="url(#hexBoltGrad1)" stroke-width="3.4" stroke-linecap="round"/>
            <path d="M36 14L27 32h7l-4 17 11-19h-7z" fill="url(#hexBoltGrad1)" stroke="#0f172a" stroke-width="1.4" stroke-linejoin="round"/>
          </svg>
        </div>
        <h1 class="auth-title">CYBER-RELAY <span class="badge-rtos">EV RTOS</span></h1>
        <p class="auth-subtitle">Smart EV Energy &amp; Worldwide Cloud Portal</p>
      </div>

      <!-- Network Mode & Theme Quick Switcher -->
      <div class="auth-conn-bar" style="flex-wrap: wrap; gap: 8px;">
        <span class="auth-bar-label">Network:</span>
        <div class="conn-mode-switcher compact">
          <button id="authBtnLocal" class="mode-btn active" type="button" onclick="App.setConnectionMode('local')"><span class="mode-dot"></span>AP</button>
          <button id="authBtnCloud" class="mode-btn" type="button" onclick="App.setConnectionMode('cloud')"><span class="mode-dot"></span>Cloud</button>
        </div>
        <select id="loginThemeSelect" class="custom-select theme-mini-select" onchange="App.setTheme(this.value)" title="Select App Theme">
          <option value="default">Obsidian Amber (Default)</option>
          <option value="liquid-glass">Full Transparent Glass</option>
          <option value="ola-neon">Ola EV Hyper-Mint</option>
          <option value="midnight-violet">Midnight Prism</option>
          <option value="hacker">Hacker Terminal (Matrix)</option>
        </select>
      </div>

      <!-- Tabs: Sign In / Register / QR Pass (Req 2) -->
      <div class="auth-tabs">
        <button id="tabBtnSignIn" class="auth-tab-btn active" type="button" onclick="App.switchAuthTab('signin')">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <path d="M15 3h4a2 2 0 0 1 2 2v14a2 2 0 0 1-2 2h-4M10 17l5-5-5-5M15 12H3" />
          </svg>
          <span>Sign In</span>
        </button>
        <button id="tabBtnRegister" class="auth-tab-btn" type="button" onclick="App.switchAuthTab('register')">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <path d="M16 21v-2a4 4 0 0 0-4-4H5a4 4 0 0 0-4 4v2" />
            <circle cx="8.5" cy="7" r="4" />
            <line x1="20" y1="8" x2="20" y2="14" />
            <line x1="23" y1="11" x2="17" y2="11" />
          </svg>
          <span>Register</span>
        </button>
        <button id="tabBtnQrLogin" class="auth-tab-btn" type="button" onclick="App.switchAuthTab('qr')">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <rect x="3" y="3" width="7" height="7" />
            <rect x="14" y="3" width="7" height="7" />
            <rect x="3" y="14" width="7" height="7" />
            <path d="M14 14h3v3h-3zM17 17h4v4h-4z" />
          </svg>
          <span>QR Pass</span>
        </button>
      </div>

      <!-- TAB 1: SIGN IN FORM -->
      <div id="tabContentSignIn" class="auth-tab-content active">
        <!-- Role Login Selectors (No auto password filling) -->
        <div class="role-select-section">
          <span class="role-select-label">Choose Account to Sign In:</span>
          <div class="role-select-grid">
            <button type="button" id="btnSelectAdmin" class="role-select-btn btn-admin selected"
              onclick="App.selectRoleLogin('admin')">
              <span class="btn-icon">🛡️</span>
              <span class="btn-title">Admin Login</span>
              <span class="btn-user">Yash_Gajjar</span>
            </button>
            <button type="button" id="btnSelectUser" class="role-select-btn btn-user"
              onclick="App.selectRoleLogin('user')">
              <span class="btn-icon">⚡</span>
              <span class="btn-title">User Login</span>
              <span class="btn-user">Mahi_Gajjar</span>
            </button>
            <button type="button" id="btnSelectGuest" class="role-select-btn btn-guest"
              onclick="App.selectRoleLogin('guest')">
              <span class="btn-icon">👁️</span>
              <span class="btn-title">Guest Login</span>
              <span class="btn-user">Analytics Only</span>
            </button>
          </div>
        </div>

        <form id="signInForm" onsubmit="event.preventDefault(); App.handleSignInSubmit();">
          <div class="form-group">
            <label for="inputUsername">Username</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <path d="M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2" />
                <circle cx="12" cy="7" r="4" />
              </svg>
              <input type="text" id="inputUsername" value="Yash_Gajjar" placeholder="e.g. Yash_Gajjar" required
                autocomplete="username">
            </div>
          </div>

          <div class="form-group">
            <label for="inputPassword">Password</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <rect x="3" y="11" width="18" height="11" rx="2" ry="2" />
                <path d="M7 11V7a5 5 0 0 1 10 0v4" />
              </svg>
              <input type="password" id="inputPassword" placeholder="Enter password to sign in" required
                autocomplete="current-password">
              <button type="button" class="btn-toggle-eye" onclick="App.togglePasswordVisibility('inputPassword')"
                title="Show/Hide Password">👁️</button>
            </div>
          </div>

          <!-- Permanent Session Checkbox (Forever on Phone) & Forgot Password -->
          <div class="form-extra-row">
            <label class="custom-checkbox-label">
              <input type="checkbox" id="checkRememberSession" checked>
              <span class="checkbox-custom"></span>
              <span class="checkbox-text">
                <strong>Remember session forever</strong>
                <span class="checkbox-subtext">Auto-login on app launch</span>
              </span>
            </label>
            <button type="button" class="btn-link-forgot" onclick="App.openForgotPasswordModal()">Forgot
              Password?</button>
          </div>

          <button type="submit" id="btnSubmitSignIn" class="glass-button btn-accent w-full auth-submit-btn">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <polyline points="20 6 9 17 4 12" />
            </svg>
            <span>SIGN IN &amp; CONNECT</span>
          </button>
        </form>
      </div>

      <!-- TAB 2: REGISTER OPERATOR FORM -->
      <div id="tabContentRegister" class="auth-tab-content">
        <form id="registerForm" onsubmit="event.preventDefault(); App.handleRegisterSubmit();">
          <div class="form-group">
            <label for="regUsername">Desired Username</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <path d="M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2" />
                <circle cx="12" cy="7" r="4" />
              </svg>
              <input type="text" id="regUsername" placeholder="e.g. Operator_1" required autocomplete="off">
            </div>
          </div>

          <div class="form-group">
            <label for="regPassword">Create Password</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <rect x="3" y="11" width="18" height="11" rx="2" ry="2" />
                <path d="M7 11V7a5 5 0 0 1 10 0v4" />
              </svg>
              <input type="password" id="regPassword" placeholder="Min. 6 characters" required
                autocomplete="new-password">
              <button type="button" class="btn-toggle-eye"
                onclick="App.togglePasswordVisibility('regPassword')">👁️</button>
            </div>
          </div>

          <div class="form-group">
            <label for="regRole">Privilege Tier</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <polygon
                  points="12 2 15.09 8.26 22 9.27 17 14.14 18.18 21.02 12 17.77 5.82 21.02 7 14.14 2 9.27 8.91 8.26 12 2" />
              </svg>
              <select id="regRole" class="custom-select">
                <option value="admin">Level 1: Super Administrator (Full Control &amp; Bypasses)</option>
                <option value="guarded_operator" selected>Level 2: Guarded Operator (1-Time Session Grants)</option>
                <option value="guest_analytics">Level 3: Guest Analytics (Read-Only Live Analytics)</option>
              </select>
            </div>
          </div>

          <div class="form-checkbox-row">
            <label class="custom-checkbox-label">
              <input type="checkbox" id="checkRegRememberSession" checked>
              <span class="checkbox-custom"></span>
              <span class="checkbox-text">
                <strong>Remember session forever on this device</strong>
              </span>
            </label>
          </div>

          <button type="submit" id="btnSubmitRegister" class="glass-button btn-primary w-full auth-submit-btn">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M16 21v-2a4 4 0 0 0-4-4H5a4 4 0 0 0-4 4v2" />
              <circle cx="8.5" cy="7" r="4" />
              <polyline points="17 11 19 13 23 9" />
            </svg>
            <span>ENROLL &amp; ENTER SYSTEM</span>
          </button>
        </form>
      </div>

      <!-- TAB 3: DIRECT QR CODE ACCOUNT ACCESS (Req 2) -->
      <div id="tabContentQrLogin" class="auth-tab-content">
        <div class="console-key-banner" style="margin-top:0; margin-bottom:12px;">
          <div class="key-banner-icon">📷</div>
          <div class="key-banner-content">
            <div class="key-banner-title">Direct Account Access via Admin QR Pass</div>
            <div class="key-banner-sub">Scan a QR image generated by Admin or paste your QR Access Pass token to enter directly.</div>
          </div>
        </div>
        <div class="form-group">
          <label for="qrImageFileInput">Scan / Upload Admin QR Code Image</label>
          <input type="file" id="qrImageFileInput" accept="image/*" capture="environment" onchange="App.scanQrImageFile(this)"
            style="padding: 10px; border: 1px dashed var(--accent-cyan); border-radius: 10px; background: rgba(255,255,255,0.03); width: 100%; color: var(--text-primary);">
        </div>
        <div class="form-group">
          <label for="inputQrAccessToken">Or Paste QR Pass Token (CYBER_QR:...)</label>
          <textarea id="inputQrAccessToken" rows="2" placeholder="Paste CYBER_QR:... token copied from Admin QR Generator"
            style="width:100%; padding:10px; border-radius:10px; background:rgba(0,0,0,0.35); border:1px solid var(--border-subtle); color:var(--text-primary); font-family:var(--font-mono); font-size:0.78rem;"></textarea>
        </div>
        <button type="button" class="glass-button btn-green-start w-full auth-submit-btn" onclick="App.handleQrTokenLogin()">
          <span>🔓 DIRECT ACCESS ACCOUNT</span>
        </button>
      </div>

      <!-- App Info Footer inside Auth Card -->
      <div class="auth-footer-meta">
        <span>Protected by Hardware RTOS &amp; AES Session Engine</span>
        <span class="security-badge">● ENCRYPTED</span>
      </div>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- 2. MAIN CYBER-RELAY RTOS DASHBOARD (Shown when Authenticated)             -->
  <!-- ========================================================================= -->
  <!-- ========================================================================= -->
  <!-- 2. MAIN CYBER-RELAY RTOS APP SHELL (SIDEBAR + MULTI-VIEW ARCHITECTURE)    -->
  <!-- ========================================================================= -->
  <div id="dashboardSection" class="app-shell hidden" style="display: none;">

    <!-- Mobile Sidebar Backdrop Overlay -->
    <div class="sidebar-overlay" id="sidebarOverlay" onclick="App.closeSidebar()"></div>

    <!-- Apple Glassy Prism Sidebar Navigation -->
    <aside class="app-sidebar" id="appSidebar">
      <div class="sidebar-header">
        <div class="sidebar-brand">
          <div class="brand-icon ev-obsidian-logo">
            <svg viewBox="0 0 64 64" fill="none">
              <path d="M32 6L54 19v26L32 58L10 45V19z" stroke="#00f5a0" stroke-width="3.4" fill="rgba(0,245,160,0.08)"/>
              <path d="M19 32c0-4.5 3.6-7.5 7.5-7.5 4.2 0 6.8 3.6 9.5 7.5s5.3 7.5 9.5 7.5c3.9 0 7.5-3 7.5-7.5" stroke="#00d9f5" stroke-width="3.2" stroke-linecap="round"/>
              <path d="M36 14L27 32h7l-4 17 11-19h-7z" fill="#00f5a0"/>
            </svg>
          </div>
          <div>
            <h2>CYBER-RELAY</h2>
            <span class="brand-tag">EV RTOS v3.5</span>
          </div>
        </div>
        <button class="btn-close-sidebar" type="button" onclick="App.closeSidebar()"
          aria-label="Close Sidebar">✕</button>
      </div>

      <!-- Navigation Links -->
      <nav class="sidebar-nav">
        <span class="nav-section-title">CONTROL &amp; TIMERS</span>

        <button type="button" class="nav-item active" id="navControl" onclick="App.switchView('control')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M13 2L3 14h9l-1 8 10-12h-9l1-8z" />
            </svg>
            <span>Relay Control</span>
          </div>
          <span class="nav-badge" id="navRelayBadge">READY</span>
        </button>

        <button type="button" class="nav-item" id="navTimers" onclick="App.switchView('timers')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <circle cx="12" cy="12" r="10" />
              <polyline points="12 6 12 12 16 14" />
            </svg>
            <span>Timer Calibrations</span>
          </div>
          <span class="nav-badge" id="navTimersBadge">8h / 6d</span>
        </button>

        <span class="nav-section-title">INSIGHTS &amp; SECURITY</span>

        <button type="button" class="nav-item" id="navAnalytics" onclick="App.switchView('analytics')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M18 20V10M12 20V4M6 20v-6" />
            </svg>
            <span>Monthly Analytics</span>
          </div>
          <span class="nav-badge" id="navDutyBadge">16.8%</span>
        </button>

        <button type="button" class="nav-item" id="navUsers" onclick="App.switchView('users')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M17 21v-2a4 4 0 0 0-4-4H5a4 4 0 0 0-4 4v2" />
              <circle cx="9" cy="7" r="4" />
              <path d="M23 21v-2a4 4 0 0 0-3-3.87" />
              <path d="M16 3.13a4 4 0 0 1 0 7.75" />
            </svg>
            <span>User Accounts</span>
          </div>
          <span class="nav-badge" id="navUsersBadge">3 Active</span>
        </button>

        <button type="button" class="nav-item" id="navOtp" onclick="App.switchView('otp')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <rect x="3" y="11" width="18" height="11" rx="2" ry="2" />
              <path d="M7 11V7a5 5 0 0 1 10 0v4" />
            </svg>
            <span>OTP &amp; QR Access</span>
          </div>
          <span class="nav-badge" id="navOtpBadge" style="background: rgba(16, 185, 129, 0.2); color: #34d399;">SECURITY</span>
        </button>

        <span class="nav-section-title">SYSTEM &amp; CLOUD</span>

        <button type="button" class="nav-item" id="navCloud" onclick="App.switchView('cloud')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M18 10h-1.26A8 8 0 1 0 9 20h9a5 5 0 0 0 0-10z" />
            </svg>
            <span>Firebase Cloud &amp; Logs</span>
          </div>
          <span class="nav-badge" id="navCloudBadge">Online</span>
        </button>

        <button type="button" class="nav-item" id="navConsole" onclick="App.switchView('console')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <polyline points="4 17 10 11 4 5" />
              <line x1="12" y1="19" x2="20" y2="19" />
            </svg>
            <span>Live Console</span>
          </div>
          <span class="nav-badge" id="navConsoleBadge" style="background: rgba(16, 185, 129, 0.2); color: #34d399;">LIVE</span>
        </button>

        <button type="button" class="nav-item" id="navAcknowledge" onclick="App.switchView('acknowledge')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z"/>
              <path d="m9 12 2 2 4-4"/>
            </svg>
            <span>Connection ACK &amp; Logs</span>
          </div>
          <span class="nav-badge" id="navAckBadge">READY</span>
        </button>

        <button type="button" class="nav-item" id="navNotifications" onclick="App.openNotificationsModal()">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M18 8A6 6 0 0 0 6 8c0 7-3 9-3 9h18s-3-2-3-9" />
              <path d="M13.73 21a2 2 0 0 1-3.46 0" />
            </svg>
            <span>Alerts &amp; Notifications</span>
          </div>
          <span class="nav-badge" id="navNotifBadge">0 New</span>
        </button>

        <button type="button" class="nav-item" id="navSettings" onclick="App.switchView('settings')">
          <div class="nav-item-left">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <circle cx="12" cy="12" r="3" />
              <path
                d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 0 1 0 2.83 2 2 0 0 1-2.83 0l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-2 2 2 2 0 0 1-2-2v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 0 1-2.83 0 2 2 0 0 1 0-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1-2-2 2 2 0 0 1 2-2h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 0 1 0-2.83 2 2 0 0 1 2.83 0l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 2-2 2 2 0 0 1 2 2v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 0 1 2.83 0 2 2 0 0 1 0 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 2 2 2 2 0 0 1-2 2h-.09a1.65 1.65 0 0 0-1.51 1z" />
            </svg>
            <span>Device Diagnostics</span>
          </div>
          <span class="nav-badge" id="navPingBadge">-- ms</span>
        </button>
      </nav>

      <!-- Sidebar Theme Switcher & User Profile Footer -->
      <div class="sidebar-footer">
        <div class="sidebar-theme-box">
          <label for="sidebarThemeSelect" class="theme-picker-label">🎨 App Theme</label>
          <select id="sidebarThemeSelect" class="custom-select theme-mini-select" onchange="App.setTheme(this.value)">
            <option value="default">Obsidian Amber (Default)</option>
            <option value="liquid-glass">Full Transparent Glass</option>
            <option value="ola-neon">Ola EV Hyper-Mint</option>
            <option value="midnight-violet">Midnight Prism</option>
            <option value="hacker">Hacker Terminal (Matrix)</option>
          </select>
        </div>
        <div class="sidebar-user-box">
          <div class="sidebar-user-info">
            <div class="avatar-ring" id="sidebarAvatarRing">
              <span id="sidebarUserInitial">Y</span>
            </div>
            <div class="user-info-text">
              <span id="sidebarUserName">Yash_Gajjar</span>
              <span id="sidebarUserRole" class="role-tag">SUPER ADMIN</span>
            </div>
          </div>
          <button id="sidebarLogoutBtn" class="logout-btn-styled" title="Log Out / Switch Account" type="button"
            onclick="App.logout()">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M9 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h4M16 17l5-5-5-5M21 12H9" />
            </svg>
            <span class="logout-text">Exit</span>
          </button>
        </div>
      </div>
    </aside>

    <!-- Main Content Canvas -->
    <div class="app-main-content">

      <!-- Top Dynamic Header Bar with Real Diagnostics & Mode Switcher -->
      <header class="main-top-bar glass-card">
        <div class="top-bar-left">
          <button type="button" class="btn-toggle-sidebar" id="btnToggleSidebar" onclick="App.openSidebar()"
            aria-label="Toggle Navigation">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <line x1="3" y1="12" x2="21" y2="12" />
              <line x1="3" y1="6" x2="21" y2="6" />
              <line x1="3" y1="18" x2="21" y2="18" />
            </svg>
          </button>
          <div class="view-heading-group">
            <h1 id="headerViewTitle">Relay Control</h1>
            <span class="view-subheading hidden-mobile" id="headerViewSubtitle">Channel 1</span>
          </div>
        </div>

        <div class="top-bar-right">
          <!-- Connection Mode Switcher (Yellow = Searching/Pending, Green = Connected) -->
          <div class="conn-mode-switcher" title="Switch Local AP or Worldwide Cloud">
            <button id="btnModeLocal" class="mode-btn active state-connecting" type="button"
              onclick="App.setConnectionMode('local')"><span class="mode-dot"></span>AP</button>
            <button id="btnModeCloud" class="mode-btn" type="button"
              onclick="App.setConnectionMode('cloud')"><span class="mode-dot"></span>Cloud</button>
          </div>

          <!-- Real Telemetry Diagnostic Group (Real Ping & RSSI) -->
          <div class="telemetry-beacon-group">
            <div class="diag-pill ping-good" id="headerPingPill" title="Actual Round-Trip Ping">
              <span>⚡</span>
              <span id="headerPingVal">-- ms</span>
            </div>
            <div class="diag-pill rssi-good" id="headerRssiPill" title="Wi-Fi RSSI Signal Strength"
              style="display: none;">
              <span>📶</span>
              <span id="headerRssiVal">-- dBm</span>
            </div>
          </div>

          <!-- Cloud Log Launcher Button -->
          <button id="btnOpenCloudLog" class="btn-quick-log" type="button" title="Firebase Logs"
            onclick="App.switchView('cloud')">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M18 10h-1.26A8 8 0 1 0 9 20h9a5 5 0 0 0 0-10z" />
            </svg>
            <span class="btn-log-text">Logs</span>
          </button>

          <!-- Notifications Bell Button -->
          <button id="btnTopNotifications" class="btn-quick-log" type="button" title="Switch Alerts &amp; Notifications"
            onclick="App.openNotificationsModal()">
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
              <path d="M18 8A6 6 0 0 0 6 8c0 7-3 9-3 9h18s-3-2-3-9" />
              <path d="M13.73 21a2 2 0 0 1-3.46 0" />
            </svg>
            <span class="notif-badge-pill" id="topNotifBadge" style="display:none;">0</span>
          </button>

          <!-- Status Pill -->
          <div id="connStatusPill" class="status-pill online" title="ESP Status">
            <span class="pulsing-dot"></span>
            <span id="connStatusText">ONLINE</span>
          </div>
        </div>
      </header>

      <!-- Connection & Role Banners -->
      <div id="connNoticeBanner" class="conn-help-banner hidden">
        <div class="conn-banner-left">
          <span class="pulsing-warn-dot"></span>
          <span id="connNoticeText">Connecting to ESP8266 Local AP (192.168.4.1)...</span>
        </div>
        <div class="conn-banner-actions">
          <button type="button" class="btn-banner-action" onclick="App.setConnectionMode('cloud')">Switch to Firebase
            Cloud</button>
          <button type="button" class="btn-banner-dismiss" onclick="App.dismissConnNotice()">✕</button>
        </div>
      </div>

      <div id="guestNoticeBanner" class="role-banner guest-banner hidden">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
          <circle cx="12" cy="12" r="10" />
          <line x1="12" y1="16" x2="12" y2="12" />
          <line x1="12" y1="8" x2="12.01" y2="8" />
        </svg>
        <span><strong>Guest Mode Active:</strong> You have read-only access to view live countdowns and Monthly Switch
          Analytics. Hardware controls and calibrations are disabled.</span>
      </div>

      <div id="guardedNoticeBanner" class="role-banner guarded-banner hidden">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
          <polygon points="7.86 2 16.14 2 22 7.86 22 16.14 16.14 22 7.86 22 2 16.14 2 7.86 7.86 2" />
          <line x1="12" y1="8" x2="12" y2="12" />
          <line x1="12" y1="16" x2="12.01" y2="16" />
        </svg>
        <span><strong>Guarded Operator (Mahi_Gajjar):</strong> Any trigger or system write requires instant 1-time
          approval from Yash_Gajjar (Admin). Session destroys after 1 use.</span>
      </div>

      <!-- VIEWS CONTAINER -->
      <main class="views-container">

        <!-- =================================================================== -->
        <!-- VIEW 1: RELAY CONTROL & EXTEND TIMER                                 -->
        <!-- =================================================================== -->
        <section id="viewControl" class="view-page active">
          <!-- Multi-Relay Channel Selector Navigation Tabs -->
          <div class="relay-channels-nav" id="relayTabsContainer">
            <div class="relay-tabs-scroll" id="relayTabsList">
              <!-- Dynamically populated relay channels -->
            </div>
          </div>

          <!-- Date & Time Sync Wait Banner (Req 1, 2, 3) -->
          <div id="timeSyncBanner" class="time-sync-banner" style="display: none;">
            <div class="time-sync-left">
              <span class="time-sync-icon">🕒</span>
              <div>
                <strong>ESP8266 Waiting for Phone Date &amp; Time Sync</strong>
                <p id="timeSyncSubText">Tap to push your phone's real date &amp; time so the Sunday-to-Sunday schedule &amp; power-loss timer calculate accurately.</p>
              </div>
            </div>
            <button type="button" class="glass-button btn-primary" onclick="App.syncPhoneTimeToEsp(true)">Sync Date &amp; Time Now</button>
          </div>

          <!-- Cooldown Suspicious Touch 30s Siren Warning Banner (Req 4) -->
          <div id="sirenAlertBanner" class="siren-alert-banner" style="display: none;">
            <div class="siren-alert-icon">🚨</div>
            <div class="siren-alert-info">
              <strong id="sirenAlertTitle">SUSPICIOUS ACTIVITY: 30s SIREN ACTIVE!</strong>
              <p id="sirenAlertText">Unauthorized touch detected on D2 during cooldown! 30-second alarm active &amp; broadcast to all connected phones.</p>
            </div>
            <button type="button" class="glass-button btn-silence" onclick="App.silenceSiren()">Silence Siren</button>
          </div>

          <div class="grid-card glass-card state-hero-card">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow" id="relayChannelBadge">CHANNEL 1 // PIN D1 (GPIO5)</span>
                <h2 id="relayCardTitle">Relay 1 Operational State</h2>
              </div>
              <div id="sysStateBadge" class="state-badge badge-idle">
                <span class="state-icon">●</span>
                <span id="sysStateText">IDLE / READY</span>
              </div>
            </div>

            <!-- Live Clock & Sunday-to-Sunday Schedule Summary Bar (Req 1, 2, 3) -->
            <div class="clock-schedule-bar">
              <div class="cs-item">
                <span class="cs-label">ESP REAL CLOCK</span>
                <strong id="espClockDisplay">Waiting Phone Sync...</strong>
              </div>
              <div class="cs-item">
                <span class="cs-label">WEEKLY SCHEDULE</span>
                <strong id="espScheduleRule">Sunday → Sunday (7d)</strong>
              </div>
              <div class="cs-item cs-note-item">
                <span class="cs-label">SCHEDULE STATUS / TARGET</span>
                <strong id="espScheduleNote">Syncing with controller...</strong>
              </div>
            </div>

            <!-- Radial Countdown Visualizer -->
            <div class="countdown-radial-container">
              <svg class="radial-svg" viewBox="0 0 260 260">
                <defs>
                  <linearGradient id="cyanGlow" x1="0%" y1="0%" x2="100%" y2="100%">
                    <stop offset="0%" stop-color="#fbbf24" />
                    <stop offset="100%" stop-color="#f59e0b" />
                  </linearGradient>
                  <linearGradient id="amberGlow" x1="0%" y1="0%" x2="100%" y2="100%">
                    <stop offset="0%" stop-color="#f59e0b" />
                    <stop offset="100%" stop-color="#d97706" />
                  </linearGradient>
                  <linearGradient id="emeraldGlow" x1="0%" y1="0%" x2="100%" y2="100%">
                    <stop offset="0%" stop-color="#10b981" />
                    <stop offset="100%" stop-color="#059669" />
                  </linearGradient>
                  <linearGradient id="blueGlow" x1="0%" y1="0%" x2="100%" y2="100%">
                    <stop offset="0%" stop-color="#3b82f6" />
                    <stop offset="100%" stop-color="#1d4ed8" />
                  </linearGradient>
                </defs>
                <circle class="radial-bg" cx="130" cy="130" r="110"></circle>
                <circle id="radialProgress" class="radial-progress" cx="130" cy="130" r="110"></circle>
              </svg>

              <!-- Inside Radial Gauge -->
              <div class="radial-center-content">
                <div class="relay-bulb-indicator" id="relayBulb">
                  <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                    <path
                      d="M12 2v4M12 18v4M4.93 4.93l2.83 2.83M16.24 16.24l2.83 2.83M2 12h4M18 12h4M4.93 19.07l2.83-2.83M16.24 7.76l2.83-2.83" />
                  </svg>
                </div>
                <div class="countdown-label" id="countdownLabel">READY FOR TOUCH</div>
                <div class="digital-clock" id="digitalClock">
                  <span id="clockDays">00</span><span class="unit">d</span> :
                  <span id="clockHours">00</span><span class="unit">h</span> :
                  <span id="clockMins">00</span><span class="unit">m</span> :
                  <span id="clockSecs">00</span><span class="unit">s</span>
                </div>
                <div class="sub-status" id="countdownSubtext">Tap touch sensor to engage 8.0h duty cycle</div>
              </div>
            </div>

            <!-- Quick Hardware Status Tiles -->
            <div class="hardware-tiles-row">
              <div class="hw-tile">
                <span class="hw-label">RELAY PIN</span>
                <div class="hw-val-group">
                  <span id="relayStatusDot" class="status-dot dot-off"></span>
                  <strong id="relayStatusText">OFF</strong>
                </div>
                <span class="hw-sub" id="relayPinInfo">GPIO5 (D1) / GPIO1 (TX)</span>
              </div>

              <div class="hw-tile">
                <span class="hw-label">TOUCH SENSOR</span>
                <div class="hw-val-group">
                  <span id="touchStatusDot" class="status-dot dot-active"></span>
                  <strong id="touchStatusText">READY</strong>
                </div>
                <span class="hw-sub" id="touchPinInfo">TTP223 Active</span>
              </div>

              <div class="hw-tile">
                <span class="hw-label">LOCKOUT FILTER</span>
                <div class="hw-val-group">
                  <span id="lockoutStatusDot" class="status-dot dot-disabled"></span>
                  <strong id="lockoutStatusText">UNLOCKED</strong>
                </div>
                <span class="hw-sub" id="lockoutDesc">Triggers allowed</span>
              </div>
            </div>

            <!-- Action Controls (Req 4: 2 Start Options — Hardware D2 Touch OR App Button) -->
            <div class="dual-start-banner" id="dualStartBanner">
              <span>⚡ <strong>2 Start Options:</strong> Touch Hardware <strong>D2 Sensor</strong> OR press the App Start button below to start/stop relay:</span>
            </div>
            <div class="action-buttons-group" id="controlsGroup">
              <!-- Direct ON/OFF Master Toggle Button -->
              <button id="btnDirectToggle" class="glass-button btn-power-toggle" type="button"
                onclick="App.handleToggleClick()">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <path d="M18.36 6.64a9 9 0 1 1-12.73 0" />
                  <line x1="12" y1="2" x2="12" y2="12" />
                </svg>
                <span id="directToggleText">Switch Relay ON</span>
              </button>

              <!-- Option 2 Fallback: App Virtual D2 Touch Button -->
              <button id="btnVirtualTouchStart" class="glass-button btn-green-start" type="button"
                onclick="App.triggerVirtualTouch()">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <path d="M18 11V6a2 2 0 0 0-2-2v0a2 2 0 0 0-2 2v0" />
                  <path d="M14 10V4a2 2 0 0 0-2-2v0a2 2 0 0 0-2 2v2" />
                  <path d="M10 10.5V6a2 2 0 0 0-2-2v0a2 2 0 0 0-2 2v8" />
                  <path d="M18 8a2 2 0 1 1 4 0v6a8 8 0 0 1-8 8h-2c-2.8 0-4.5-.86-5.99-2.34l-3.6-3.6a2 2 0 0 1 2.83-2.82L7 15" />
                </svg>
                <span id="virtualTouchBtnText">👆 App Start (D2 Touch Fallback)</span>
              </button>

              <button id="btnManualTrigger" class="glass-button btn-accent" type="button"
                onclick="App.handleTriggerClick()">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <polygon points="5 3 19 12 5 21 5 3" />
                </svg>
                <span id="triggerBtnText">Trigger Relay Cycle Now</span>
              </button>
              <button id="btnCancelCycle" class="glass-button btn-danger" type="button" onclick="App.cancelCycle()"
                disabled>
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <rect x="3" y="3" width="18" height="18" rx="2" ry="2" />
                </svg>
                <span>Emergency Cutoff</span>
              </button>
              <button id="btnResetLockout" class="glass-button btn-warning" type="button" onclick="App.resetLockout()"
                disabled title="Admin Only">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <path d="M3 12a9 9 0 1 0 9-9 9.75 9.75 0 0 0-6.74 2.74L3 8" />
                  <path d="M3 3v5h5" />
                </svg>
                <span>Bypass Lockout (Admin Only)</span>
              </button>
            </div>

            <!-- COMPACT UNIFIED ADMIN TIME GRANT CONTAINER (Req 4 Fixed & Bug-Free) -->
            <div id="adminTimeGrantContainer" class="extend-timer-panel extra-time-panel compact-time-panel">
              <div class="extend-header" style="margin-bottom: 6px;">
                <span class="extend-title" style="font-size: 0.82rem;">
                  ⏱️ Admin Time Reserve &amp; Extend
                </span>
                <span class="badge-single-use" style="font-size: 0.62rem;">Touch/Start Ready</span>
              </div>
              <div class="extend-chips-grid compact-chips-grid">
                <button type="button" class="btn-extend-chip" onclick="App.grantUnifiedTime(15)">+15m</button>
                <button type="button" class="btn-extend-chip" onclick="App.grantUnifiedTime(30)">+30m</button>
                <button type="button" class="btn-extend-chip" onclick="App.grantUnifiedTime(60)">+1h</button>
                <button type="button" class="btn-extend-chip" onclick="App.grantUnifiedTime(180)">+3h</button>
                <button type="button" class="btn-extend-chip" onclick="App.grantUnifiedTime(240)">+4h</button>
                <button type="button" class="btn-extend-chip" onclick="App.grantUnifiedTime(300)">+5h</button>
              </div>
              <div class="extend-custom-row compact-custom-row">
                <input type="number" id="inputUnifiedTimeVal" placeholder="Amt" min="0.5" max="720" step="0.5" value="3.5" class="compact-num-in">
                <select id="selectUnifiedTimeUnit" class="custom-select compact-unit-sel">
                  <option value="hours" selected>Hrs</option>
                  <option value="minutes">Min</option>
                </select>
                <input type="text" id="inputExtraReason" placeholder="Reason" value="Out of Battery" class="compact-reason-in">
                <button type="button" class="glass-button btn-warning compact-apply-btn" onclick="App.grantUnifiedTimeCustom()">+ Apply</button>
              </div>
            </div>

          </div>

          <!-- SEPARATE REMAINING EXTRA TIME BANK CONTAINER FOR ALL USERS + ADMIN REDUCE/STOP (Req 2, 3, 4, 5) -->
          <div id="extraTimeBankCard" class="grid-card glass-card extra-bank-card" style="display: none; margin-top: 18px;">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">USER EXTRA TIME BANK (LOCAL + CLOUD SYNCED)</span>
                <h2>🔋 Remaining Extra Time Reserve</h2>
              </div>
              <span class="state-badge badge-active" id="extraBankStatusBadge">READY</span>
            </div>

            <div class="extra-bank-body">
              <div class="extra-bank-clock-row">
                <div>
                  <span class="cs-label">REMAINING AVAILABLE TIME</span>
                  <div class="extra-bank-timer" id="extraBankTimerDisplay">00h : 00m : 00s</div>
                </div>
                <div class="extra-bank-meta">
                  <span id="extraBankGrantedMeta">Granted by: Yash_Gajjar (Out of Battery)</span>
                  <span id="extraBankOfflineMeta" class="extra-offline-tag">💾 Stored Locally on ESP &amp; App — D2 Touch Works Offline</span>
                </div>
              </div>

              <div class="ratio-bar-track" style="height: 10px; margin: 10px 0;">
                <div id="extraBankProgressBar" class="ratio-bar-fill on-fill" style="width: 100%; background: linear-gradient(90deg, #10b981, #06b6d4);"></div>
              </div>

              <div class="extra-bank-actions">
                <button id="btnStartExtraBank" type="button" class="glass-button btn-green-start" onclick="App.startExtraTimeBank()">
                  ⚡ Start Relay with Remaining Extra Time
                </button>
                <button id="btnPauseExtraBank" type="button" class="glass-button btn-danger" style="display:none;" onclick="App.cancelCycle()">
                  ⏸️ Stop &amp; Save Remaining Extra Time
                </button>
              </div>

              <!-- Admin-Only Edit / Reduce / Immediate Stop Controls (Req 5) -->
              <div id="extraBankAdminControls" class="extra-admin-controls" style="display:none;">
                <span class="cs-label" style="display:block; margin-bottom:6px; color:#fbbf24;">🛡️ ADMIN OVERRIDE: REDUCE OR STOP EXTRA TIME</span>
                <div class="extend-chips-grid" style="margin-bottom:8px;">
                  <button type="button" class="btn-extend-chip" onclick="App.adjustExtraTimeBank(-30)">-30 min</button>
                  <button type="button" class="btn-extend-chip" onclick="App.adjustExtraTimeBank(-60)">-1 Hour</button>
                  <button type="button" class="btn-extend-chip btn-chip-danger" onclick="App.clearExtraTimeBankNow()">⏹ Stop &amp; Clear Now</button>
                </div>
                <div class="extend-custom-row">
                  <input type="number" id="inputEditExtraHours" placeholder="Set Exact Hours (e.g. 1.5)" min="0" max="12" step="0.25" value="1.5">
                  <button type="button" class="glass-button btn-warning" onclick="App.updateExtraTimeBankCustom()">Set Less / Update Timer</button>
                </div>
              </div>
            </div>
          </div>

          <!-- OLA EV 4.0 kWh BATTERY & WEEKLY ENERGY CALCULATOR CARD (Req 9) -->
          <div id="olaEnergyCard" class="grid-card glass-card ola-energy-card" style="margin-top: 18px;">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">OLA EV 4.0 kWh BACKEND ENERGY TELEMETRY</span>
                <h2>🛵 Battery &amp; Weekly Hours Calculation</h2>
              </div>
              <span class="info-badge" id="olaChargerRateBadge">0.571 kW Rate</span>
            </div>

            <div class="analytics-metrics-grid">
              <div class="metric-box box-on">
                <span class="eyebrow">BASE FULL CHARGE</span>
                <div class="metric-data">
                  <span class="metric-num" id="olaBaseHours">7.0</span>
                  <span class="metric-unit">hrs</span>
                </div>
                <span class="metric-label" id="olaBaseKwhDesc">4.0 kWh Battery Pack</span>
              </div>

              <div class="metric-box">
                <span class="eyebrow">EXTRA TIME ADDED</span>
                <div class="metric-data">
                  <span class="metric-num" id="olaExtraHours">+0.0</span>
                  <span class="metric-unit">hrs</span>
                </div>
                <span class="metric-label" id="olaExtraKwhDesc">+0.00 kWh Extra</span>
              </div>

              <div class="metric-box box-cycles">
                <span class="eyebrow">WEEKLY TOTAL (7 + EXTRA)</span>
                <div class="metric-data">
                  <span class="metric-num" id="olaTotalWeekHours">7.0</span>
                  <span class="metric-unit">hrs/wk</span>
                </div>
                <span class="metric-label" id="olaTotalWeekKwhDesc">4.00 kWh/week Total</span>
              </div>
            </div>

            <div class="ola-formula-strip" id="olaFormulaBanner">
              ⚡ Weekly Charge Summary: <strong>7.0h (4.00 kWh) + 0.0h = 7.0 hrs/week</strong> • Live Session: 0.00 kWh
            </div>

            <!-- ESP8266 Module Own Board Voltage (V) & Amps (A) Telemetry (Req 6) -->
            <span class="cs-label" style="display:block; margin-top: 14px; margin-bottom: 6px; color: #34d399;">🔌 ESP8266 BOARD POWER CONSUMPTION (MCU + WI-FI CHIP)</span>
            <div class="analytics-metrics-grid">
              <div class="metric-box">
                <span class="eyebrow">ESP CORE VOLTS</span>
                <div class="metric-data">
                  <span class="metric-num" id="espCoreVoltsVal">3.30</span>
                  <span class="metric-unit">V</span>
                </div>
                <span class="metric-label" id="espVinLabel">5.00V USB VIN Rail</span>
              </div>
              <div class="metric-box box-on">
                <span class="eyebrow">ESP BOARD AMPS</span>
                <div class="metric-data">
                  <span class="metric-num" id="espAmpsVal">0.150</span>
                  <span class="metric-unit">A</span>
                </div>
                <span class="metric-label" id="espMaLabel">150 mA (MCU + Wi-Fi)</span>
              </div>
              <div class="metric-box box-cycles">
                <span class="eyebrow">ESP BOARD WATTS</span>
                <div class="metric-data">
                  <span class="metric-num" id="espWattsVal">0.50</span>
                  <span class="metric-unit">W</span>
                </div>
                <span class="metric-label">3.30V × ESP Amps</span>
              </div>
            </div>
            <div class="ola-formula-strip" id="espBoardPowerFormula" style="margin-top: 8px;">
              🧠 ESP8266 Chip Supply: 3.30 V Core (5.00V VIN) × 0.150 A (150 mA) = 0.50 W
            </div>

            <!-- Live Relay Output Charger Load: AC Voltage (V), Amps (A), Watts (W = V * A) -->
            <span class="cs-label" style="display:block; margin-top: 14px; margin-bottom: 6px; color: #38bdf8;">⚡ CHARGER OUTPUT LOAD (RELAY SWITCHED AC MAINS)</span>
            <div class="analytics-metrics-grid">
              <div class="metric-box">
                <span class="eyebrow">AC VOLTAGE</span>
                <div class="metric-data">
                  <span class="metric-num" id="liveVoltageVal">230.0</span>
                  <span class="metric-unit">V</span>
                </div>
                <span class="metric-label">Mains Supply</span>
              </div>
              <div class="metric-box box-on">
                <span class="eyebrow">CHARGER CURRENT</span>
                <div class="metric-data">
                  <span class="metric-num" id="liveAmpsVal">0.00</span>
                  <span class="metric-unit">A</span>
                </div>
                <span class="metric-label">Charger Load Amps</span>
              </div>
              <div class="metric-box box-cycles">
                <span class="eyebrow">LOAD WATTS</span>
                <div class="metric-data">
                  <span class="metric-num" id="liveWattsVal">0.0</span>
                  <span class="metric-unit">W</span>
                </div>
                <span class="metric-label">Real-Time W = V × A</span>
              </div>
            </div>
            <div class="ola-formula-strip" id="livePowerFormula" style="margin-top: 8px;">
              ⚡ Standby Load: 230.0 V AC × 0.00 A = 0.0 W
            </div>
          </div>

          <!-- 4x4 / 4x6 APP EXTENSION WIDGET TILE CONTAINER (Req 3) -->
          <div id="extension4x4Card" class="grid-card glass-card widget-4x4-card" style="margin-top: 18px;">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">4x4 / 4x6 APP EXTENSION WIDGET &amp; BACKGROUND CONTROLS</span>
                <h2>🧩 Smart Widget Dock (4x4 / 4x6)</h2>
              </div>
              <div style="display:flex; gap:6px; flex-wrap:wrap;">
                <select id="widgetSizeSelect" class="custom-select theme-mini-select" onchange="App.setWidgetSize(this.value)" title="Select Widget Grid Size">
                  <option value="4x4">Size: 4x4 Grid</option>
                  <option value="4x6">Size: 4x6 Expanded</option>
                </select>
                <select id="widgetMetricSelect" class="custom-select theme-mini-select" onchange="App.setWidgetMetric(this.value)" title="Select Widget Primary Display">
                  <option value="all_4x4">All Telemetry</option>
                  <option value="countdown">Countdown Focus</option>
                  <option value="extra_bank">Extra Time Bank</option>
                  <option value="ola_energy">Ola 4kWh Energy</option>
                  <option value="esp_va">ESP8266 Volts &amp; Amps</option>
                  <option value="power_va">Charger Load V / A / W</option>
                  <option value="hardware_d2">D2 Touch &amp; Relay</option>
                </select>
              </div>
            </div>

            <div class="widget-4x4-board" id="widget4x4Board" onclick="App.openWidgetQuickFocus()">
              <div class="w4-cell" id="w4Cell1">
                <span class="w4-lbl" id="w4Lbl1">COUNTDOWN</span>
                <strong class="w4-val" id="w4Val1">00:00:00</strong>
                <span class="w4-sub" id="w4Sub1">Relay Ready</span>
              </div>
              <div class="w4-cell" id="w4Cell2">
                <span class="w4-lbl" id="w4Lbl2">EXTRA BANK</span>
                <strong class="w4-val" id="w4Val2">0.0 hrs</strong>
                <span class="w4-sub" id="w4Sub2">Standby</span>
              </div>
              <div class="w4-cell" id="w4Cell3">
                <span class="w4-lbl" id="w4Lbl3">OLA 4kWh WEEK</span>
                <strong class="w4-val" id="w4Val3">7.0 hrs</strong>
                <span class="w4-sub" id="w4Sub3">4.00 kWh</span>
              </div>
              <div class="w4-cell" id="w4Cell4">
                <span class="w4-lbl" id="w4Lbl4">LIVE WATT (V×A)</span>
                <strong class="w4-val" id="w4Val4">0.0 W</strong>
                <span class="w4-sub" id="w4Sub4">230V × 0.00A</span>
              </div>
              <div class="w4-cell w4-extra-4x6" id="w4Cell5" style="display:none;">
                <span class="w4-lbl" id="w4Lbl5">SCHEDULE</span>
                <strong class="w4-val" id="w4Val5">SUN → SUN</strong>
                <span class="w4-sub" id="w4Sub5">Synced</span>
              </div>
              <div class="w4-cell w4-extra-4x6" id="w4Cell6" style="display:none;">
                <span class="w4-lbl" id="w4Lbl6">RELAY &amp; D2</span>
                <strong class="w4-val" id="w4Val6">READY</strong>
                <span class="w4-sub" id="w4Sub6">App Touch Active</span>
              </div>
            </div>

            <div class="extra-bank-actions" style="margin-top: 10px;">
              <button type="button" class="glass-button btn-primary" onclick="App.onAppResume()">🔄 Auto-Fetch ESP Now</button>
              <button type="button" class="glass-button btn-green-start" onclick="App.enableBrowserPushPermission()">📲 Send Phone Push Alert</button>
            </div>

            <p class="card-subtext" style="margin-top: 8px; font-size: 0.71rem; line-height: 1.45;">
              <strong>Note on Android Home Screen Widget:</strong> Prebuilt APKs patched without Android SDK contain in-app <strong>4x4 / 4x6 Dock</strong> &amp; Browser <em>"Add to Home screen"</em> shortcut. To pin the native OS Home Widget from Android's Widget Drawer (resizable 4x4 &amp; 4x6), compile <code>android_app/</code> once in Android Studio / Gradle.
            </p>
          </div>
        </section>

        <!-- =================================================================== -->
        <!-- VIEW 2: TIMER CALIBRATIONS                                          -->
        <!-- =================================================================== -->
        <section id="viewTimers" class="view-page">
          <div class="grid-card glass-card" id="calibrationCard">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">CUSTOM PARAMETERS</span>
                <h2>Timing Calibration</h2>
              </div>
              <span class="info-badge">RTOS Synced</span>
            </div>

            <div class="config-controls">
              <!-- Relay ON Duration Setting -->
              <div class="control-box">
                <div class="control-header">
                  <div class="control-info">
                    <label for="onHoursSlider">Relay Active Duration</label>
                    <p class="control-desc">Time relay remains energized when triggered</p>
                  </div>
                  <div class="number-display">
                    <span id="onHoursDisplay">8.0</span> <span class="unit">hours</span>
                  </div>
                </div>
                <div class="slider-wrapper">
                  <input type="range" id="onHoursSlider" min="1" max="24" step="0.5" value="8"
                    oninput="App.onTimerInput('on')">
                  <div class="slider-ticks">
                    <span>1h</span>
                    <span>7h</span>
                    <span class="highlight">8h (Default)</span>
                    <span>16h</span>
                    <span>24h</span>
                  </div>
                </div>
              </div>

              <!-- Lockout Cooldown Duration Setting -->
              <div class="control-box">
                <div class="control-header">
                  <div class="control-info">
                    <label for="lockoutDaysSlider">Lockout Cooldown Duration</label>
                    <p class="control-desc">Touch sensor completely ignored until countdown expires</p>
                  </div>
                  <div class="number-display">
                    <span id="lockoutDaysDisplay">6.0</span> <span class="unit">days</span>
                  </div>
                </div>
                <div class="slider-wrapper">
                  <input type="range" id="lockoutDaysSlider" min="1" max="30" step="0.5" value="7"
                    oninput="App.onTimerInput('lockout')">
                  <div class="slider-ticks">
                    <span>1d</span>
                    <span>5d</span>
                    <span class="highlight">7d (Sun→Sun)</span>
                    <span>14d</span>
                    <span>30d</span>
                  </div>
                </div>
              </div>

              <!-- Fixed Sunday-to-Sunday Schedule Toggle -->
              <div class="control-box" style="padding: 12px 14px;">
                <label class="custom-checkbox-label">
                  <input type="checkbox" id="checkSundaySchedule" checked>
                  <span class="checkbox-custom"></span>
                  <span class="checkbox-text">
                    <strong>Fixed Weekly Schedule (Sunday → Sunday)</strong>
                    <span class="checkbox-subtext">On power recovery (e.g. Friday), automatically subtracts elapsed days until Sunday.</span>
                  </span>
                </label>
              </div>

              <button id="btnSaveConfig" class="glass-button btn-primary w-full" type="button"
                onclick="App.saveTimers()">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <path d="M19 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h11l5 5v11a2 2 0 0 1-2 2z" />
                  <polyline points="17 21 17 13 7 13 7 21" />
                  <polyline points="7 3 7 8 15 8" />
                </svg>
                <span>Save &amp; Flash to ESP8266 Memory</span>
              </button>
            </div>
          </div>
        </section>

        <!-- =================================================================== -->
        <!-- VIEW 3: MONTHLY USAGE ANALYTICS                                     -->
        <!-- =================================================================== -->
        <section id="viewAnalytics" class="view-page">
          <div class="grid-card glass-card analytics-card">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">MONTHLY USAGE ANALYTICS</span>
                <h2>Switch Runtime &amp; Analysis</h2>
              </div>
              <span class="info-badge" id="analyticsMonthBadge">November 2026</span>
            </div>

            <p class="card-subtext">Comprehensive historical tracking of switch on/off durations and monthly cycles.</p>

            <!-- Metrics summary tiles -->
            <div class="analytics-metrics-grid">
              <div class="metric-box box-on">
                <div class="metric-icon">⚡</div>
                <div class="metric-data">
                  <span class="metric-num" id="anTotalOnHours">48.5</span>
                  <span class="metric-unit">hours ON</span>
                </div>
                <span class="metric-label">Total Switch Energized</span>
              </div>

              <div class="metric-box box-off">
                <div class="metric-icon">💤</div>
                <div class="metric-data">
                  <span class="metric-num" id="anTotalOffHours">240.2</span>
                  <span class="metric-unit">hours OFF</span>
                </div>
                <span class="metric-label">Total Inactive / Lockout</span>
              </div>

              <div class="metric-box box-cycles">
                <div class="metric-icon">🔄</div>
                <div class="metric-data">
                  <span class="metric-num" id="anTotalCycles">6</span>
                  <span class="metric-unit">cycles</span>
                </div>
                <span class="metric-label">Completed Runs</span>
              </div>
            </div>

            <!-- Monthly Duty Cycle Comparison Bar -->
            <div class="analytics-bar-wrapper">
              <div class="bar-header">
                <span>Monthly Duty Cycle Ratio</span>
                <strong id="dutyRatioPercent">16.8% ON</strong>
              </div>
              <div class="ratio-bar-track">
                <div id="ratioBarOn" class="ratio-bar-fill on-fill" style="width: 16.8%;"></div>
                <div id="ratioBarOff" class="ratio-bar-fill off-fill" style="width: 83.2%;"></div>
              </div>
              <div class="ratio-bar-legend">
                <span class="legend-dot dot-cyan"></span> Active Hours
                <span class="legend-dot dot-slate" style="margin-left: 14px;"></span> Lockout / Standby
              </div>
            </div>
          </div>

          <!-- Month-End Brief Compliance Report & Extra Time Audit Log (Req 7) -->
          <div class="grid-card glass-card" style="margin-top: 20px;">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">MONTH-END COMPLIANCE BRIEF REPORT</span>
                <h2>Schedule Adherence &amp; Extra Time Audit</h2>
              </div>
              <span class="state-badge badge-active" id="complianceBadge">SCHEDULE FOLLOWED</span>
            </div>

            <div class="analytics-metrics-grid">
              <div class="metric-box">
                <span class="eyebrow">EXTRA TIME GRANTS</span>
                <div class="metric-data">
                  <span class="metric-num" id="anExtraGrantsCount">0</span>
                  <span class="metric-unit">times</span>
                </div>
                <span class="metric-label">This Month Overrides</span>
              </div>

              <div class="metric-box">
                <span class="eyebrow">EXTRA TIME TOTAL</span>
                <div class="metric-data">
                  <span class="metric-num" id="anExtraTotalHours">0.0</span>
                  <span class="metric-unit">hours</span>
                </div>
                <span class="metric-label">3–5h Battery Grants</span>
              </div>

              <div class="metric-box">
                <span class="eyebrow">SUSPICIOUS TOUCHES</span>
                <div class="metric-data">
                  <span class="metric-num" id="anSuspiciousTouchCount">0</span>
                  <span class="metric-unit">alerts</span>
                </div>
                <span class="metric-label">30s Cooldown Sirens</span>
              </div>
            </div>

            <div class="console-key-banner" style="margin-top: 14px;" id="lastMonthReportBox">
              <div class="key-banner-icon">📄</div>
              <div class="key-banner-content">
                <div class="key-banner-title">Brief Report (<span id="briefReportMonthLabel">Current &amp; Previous Month</span>)</div>
                <div class="key-banner-sub" id="briefReportSummaryText">
                  Calculating schedule compliance from ESP8266 storage...
                </div>
              </div>
              <button type="button" class="glass-button btn-secondary" style="font-size:0.75rem; padding: 6px 12px;" onclick="App.copyBriefReport()">📋 Copy Brief Report</button>
            </div>

            <div class="user-table-wrap" style="margin-top: 14px;">
              <table class="user-table">
                <thead>
                  <tr>
                    <th>Date &amp; Time</th>
                    <th>Extra Duration</th>
                    <th>Reason</th>
                    <th>Approved By</th>
                  </tr>
                </thead>
                <tbody id="extraTimeLogsBody">
                  <tr><td colspan="4" style="color:var(--text-muted); text-align:center;">No extra time grants logged in ESP8266 storage. Strict schedule followed.</td></tr>
                </tbody>
              </table>
            </div>
          </div>
        </section>

        <!-- =================================================================== -->
        <!-- VIEW 4: USER SECURITY & ACCESS (WITH ADMIN DISABLE POWER)           -->
        <!-- =================================================================== -->
        <section id="viewUsers" class="view-page">
          <div class="grid-card glass-card" id="userManagementCard">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">3-TIER ACCESS MATRIX</span>
                <h2>Enrolled User Database</h2>
              </div>
              <div class="user-quota-badge">
                <span id="userCountText">3 Active</span> Accounts
              </div>
            </div>

            <p class="card-subtext">Predefined credentials with 3 discrete privilege levels. Administrators have
              authority to temporarily disable or enable user accounts.</p>

            <div class="user-table-wrap">
              <table class="user-table">
                <thead>
                  <tr>
                    <th>Username</th>
                    <th>Privilege Tier</th>
                    <th>Status</th>
                    <th>Admin Authority</th>
                  </tr>
                </thead>
                <tbody id="userTableBody">
                  <!-- Dynamically populated -->
                </tbody>
              </table>
            </div>
          </div>
        </section>

        <!-- =================================================================== -->
        <!-- VIEW 4B: OTP & QR ACCESS SECURITY DESK (SIDEBAR NAVIGATION, REQ 4)  -->
        <!-- =================================================================== -->
        <section id="viewOtp" class="view-page">
          <div id="otpDeskNonAdminNote" class="grid-card glass-card" style="display: none;">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">USER OTP VERIFICATION &amp; QR ACCESS</span>
                <h2>🔐 Account Security Verification</h2>
              </div>
              <span class="info-badge">Operator View</span>
            </div>
            <p class="card-subtext">
              Your account uses <strong>Admin-Issued OTP Verification</strong> or <strong>QR Direct Access Pass</strong>. Ask Super Administrator <strong>Yash_Gajjar</strong> to issue a 6-digit OTP or generate your QR Code from the Admin OTP Desk.
            </p>
            <div class="hw-tile" style="padding: 14px; margin-top: 10px;">
              <span class="hw-label">ACTIVE LOGGED IN OPERATOR</span>
              <strong id="otpViewActiveUser">--</strong>
              <span class="hw-sub">Switch to Admin (Yash_Gajjar) to issue OTPs or generate QR Access Passes.</span>
            </div>
          </div>

          <!-- SEPARATE ADMIN OTP ISSUER & DIRECT QR ACCESS PASS GENERATOR (Req 2, 4) -->
          <div id="adminOtpQrCard" class="grid-card glass-card" style="display: none;">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">SEPARATE USER VERIFICATION &amp; QR ACCESS DESK</span>
                <h2>🔐 Issue User OTP &amp; Direct Login QR Code</h2>
              </div>
              <span class="info-badge">Admin Only</span>
            </div>

            <p class="card-subtext">
              Generate a <strong>6-digit Admin OTP</strong> for a user to type into their app login prompt, or generate a <strong>Direct Access QR Code</strong> so the user can scan/enter directly without typing passwords.
            </p>

            <div class="extend-custom-row" style="margin-top: 8px;">
              <select id="selectAdminOtpUser" class="custom-select" style="flex: 1 1 180px;">
                <option value="Mahi_Gajjar">Mahi_Gajjar (guarded_operator)</option>
                <option value="Guest">Guest (guest_analytics)</option>
              </select>
              <button type="button" class="glass-button btn-warning" onclick="App.adminIssueUserOtp()">🔑 Issue 6-Digit OTP</button>
              <button type="button" class="glass-button btn-green-start" onclick="App.generateAccountQrCode()">📷 Generate Access QR</button>
            </div>

            <div class="admin-otp-qr-grid" style="display: grid; grid-template-columns: repeat(auto-fit, minmax(220px, 1fr)); gap: 14px; margin-top: 14px;">
              <div class="hw-tile" style="padding: 14px; align-items: flex-start;">
                <span class="hw-label">ACTIVE ADMIN-ISSUED USER OTP</span>
                <strong id="adminIssuedOtpDisplay" style="font-size: 1.65rem; font-family: var(--font-mono); letter-spacing: 0.25em; color: #34d399; margin: 6px 0;">------</strong>
                <span class="hw-sub" id="adminIssuedOtpMeta">Click "Issue 6-Digit OTP" and share code with user.</span>
              </div>

              <div class="hw-tile" id="adminQrOutputBox" style="padding: 14px; align-items: center; text-align: center; display: none;">
                <span class="hw-label" style="margin-bottom: 8px;">SCANNABLE DIRECT LOGIN QR CODE</span>
                <canvas id="adminQrCanvas" width="180" height="180" style="background:#ffffff; padding:8px; border-radius:12px;"></canvas>
                <input type="text" id="adminQrTokenOut" readonly style="margin-top:8px; width:100%; font-size:0.7rem; font-family:var(--font-mono); padding:6px; border-radius:8px; background:rgba(0,0,0,0.4); color:#bae6fd; border:1px solid rgba(255,255,255,0.14);">
                <div style="display:flex; gap:8px; margin-top:8px; width:100%;">
                  <button type="button" class="glass-button btn-secondary" style="flex:1; padding:6px;" onclick="App.copyAccountQrToken()">📋 Copy Token</button>
                  <button type="button" class="glass-button btn-primary" style="flex:1; padding:6px;" onclick="App.downloadAccountQr()">💾 Save QR</button>
                </div>
              </div>
            </div>
          </div>
        </section>

        <!-- =================================================================== -->
        <!-- VIEW 5: FIREBASE CLOUD & REAL-TIME LOG VIEWER                       -->
        <!-- =================================================================== -->
        <section id="viewCloud" class="view-page">
          <div class="grid-card glass-card">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">WORLDWIDE CLOUD (MQTT + FIREBASE + NTFY)</span>
                <h2>Cloud Stream &amp; Controller Logs</h2>
              </div>
              <span class="info-badge" id="cloudSyncStatusBadge">Connected</span>
            </div>

            <div class="cloud-log-container">
              <!-- Target and Node details -->
              <div class="cloud-target-box">
                <div>
                  <span class="eyebrow">ACTIVE CLOUD TRANSPORT</span>
                  <div class="cloud-target-url" id="lblFirebaseTarget">
                    MQTT Worldwide: wss://broker.hivemq.com:8884/mqtt (Topic: cyberrelay/yash_gajjar_8266)</div>
                  <div style="font-size:0.72rem; color:var(--text-muted); margin-top:4px;">
                    Multi-Phone Push Alert Topic: <code id="lblNtfyTopic">https://ntfy.sh/cyberrelay_yash_8266_alerts</code>
                  </div>
                </div>
                <div style="display:flex; gap:8px;">
                  <button type="button" class="glass-button btn-secondary" onclick="App.testCloudConnection()">Test
                    Ping</button>
                  <button type="button" class="glass-button btn-primary" onclick="App.openCloudConfigModal()">Edit
                    Config</button>
                </div>
              </div>

              <!-- Terminal Stream -->
              <div class="cloud-log-terminal" id="cloudLogTerminal">
                <!-- Log entries added dynamically -->
              </div>

              <!-- Terminal actions -->
              <div class="cloud-log-actions">
                <span class="card-subtext">Live feed of read/write sync operations, controller origins, and command
                  latency.</span>
                <div style="display:flex; gap:8px;">
                  <button type="button" class="glass-button btn-secondary" onclick="App.clearCloudLogs()">Clear
                    Console</button>
                  <button type="button" class="glass-button btn-primary" onclick="App.fetchStatus()">Force Sync
                    Now</button>
                </div>
              </div>
            </div>
          </div>
        </section>

        <!-- =================================================================== -->
        <!-- VIEW 6: DEVICE & DIAGNOSTICS                                        -->
        <!-- =================================================================== -->
        <section id="viewSettings" class="view-page">
          <div class="grid-card glass-card">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">HARDWARE &amp; RF TELEMETRY</span>
                <h2>Device &amp; Diagnostics</h2>
              </div>
              <span class="info-badge">RTOS v3.0</span>
            </div>

            <div class="analytics-metrics-grid">
              <div class="metric-box">
                <span class="eyebrow">REAL RF SIGNAL</span>
                <div class="metric-data">
                  <span class="metric-num" id="diagRssiNum">--</span>
                  <span class="metric-unit">dBm</span>
                </div>
                <span class="metric-label" id="diagSignalQuality">Checking...</span>
              </div>

              <div class="metric-box">
                <span class="eyebrow">ROUND-TRIP PING</span>
                <div class="metric-data">
                  <span class="metric-num" id="diagPingNum">--</span>
                  <span class="metric-unit">ms</span>
                </div>
                <span class="metric-label">Latency</span>
              </div>

              <div class="metric-box">
                <span class="eyebrow">ESP8266 HEAP</span>
                <div class="metric-data">
                  <span class="metric-num" id="diagHeapNum">--</span>
                  <span class="metric-unit">bytes</span>
                </div>
                <span class="metric-label">RAM Free</span>
              </div>
            </div>

            <div class="config-controls" style="margin-top: 18px;">
              <div class="test-conn-row">
                <button type="button" class="glass-button btn-secondary" onclick="App.testLocalConnection()">Test ESP
                  Ping</button>
                <button type="button" class="glass-button btn-secondary" onclick="App.testCloudConnection()">Test
                  Firebase Ping</button>
                <button type="button" class="glass-button btn-warning" onclick="App.openCloudConfigModal()">Network
                  Settings</button>
              </div>
            </div>
          </div>

          <!-- Dynamic Multi-Relay Configuration Card -->
          <div class="grid-card glass-card relay-mgmt-card">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">HARDWARE EXTENSION</span>
                <h2>Dynamic Multi-Relay &amp; Pin Bindings</h2>
                <p class="card-subtext">Add separate relays with dedicated ESP8266 GPIO pins, independent ON timers, and
                  custom lockout durations.</p>
              </div>
              <button type="button" class="glass-button btn-primary" onclick="App.openAddRelayModal()">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                  <line x1="12" y1="5" x2="12" y2="19" />
                  <line x1="5" y1="12" x2="19" y2="12" />
                </svg>
                <span>Add Relay</span>
              </button>
            </div>

            <div class="relay-card-list" id="settingsRelaysList">
              <!-- Dynamically populated relay cards -->
            </div>
          </div>

          <!-- Hardware Alarm Buzzer Feedback Card -->
          <div class="grid-card glass-card" style="margin-top: 20px;">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">ACOUSTIC TELEMETRY</span>
                <h2>Hardware Alarm Buzzer (NodeMCU D8 / GPIO15)</h2>
                <p class="card-subtext">Audible feedback sounds on D8 whenever any relay switches ON (double beep) or
                  OFF (single long tone).</p>
              </div>
              <span class="state-badge badge-active">BUZZER ON D8</span>
            </div>

            <div style="display: flex; gap: 10px; align-items: center; margin-top: 12px;">
              <button type="button" class="glass-button btn-secondary" onclick="App.testBuzzerSound()">
                <span>🔊 Test Buzzer Sound</span>
              </button>
              <span style="font-size: 0.75rem; color: var(--text-muted);">Plays immediate acoustic chime for hardware
                verification.</span>
            </div>
          </div>
        </section>

        <!-- =================================================================== -->
        <!-- VIEW 7: CONNECTION ACKNOWLEDGE & WIRELESS LOGS                      -->
        <!-- =================================================================== -->
        <section id="viewAcknowledge" class="view-page">
          <div class="grid-card glass-card">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">PIPELINE VERIFICATION &amp; HARDWARE BUZZER</span>
                <h2>Connection Acknowledge (3-Beep Chime)</h2>
              </div>
              <span class="state-badge badge-active" id="ackVerifiedBadge">ACK READY</span>
            </div>

            <!-- 3-Stage Handshake Pipeline Visualizer -->
            <div class="ack-pipeline-grid">
              <div class="ack-step-card is-active" id="ackStep1">
                <div class="ack-step-header">
                  <span class="ack-step-num">STAGE 1</span>
                  <span class="status-dot dot-active" id="ackStep1Dot"></span>
                </div>
                <div class="ack-step-title">🔌 Device Boot &amp; Restart</div>
                <div class="ack-step-desc" id="ackStep1Desc">Boot Reason: Power On</div>
                <div class="ack-step-detail" id="ackStep1Detail">System RTOS Initialized</div>
              </div>

              <div class="ack-step-card is-active" id="ackStep2">
                <div class="ack-step-header">
                  <span class="ack-step-num">STAGE 2</span>
                  <span class="status-dot dot-active" id="ackStep2Dot"></span>
                </div>
                <div class="ack-step-title">📶 SoftAP &amp; Wi-Fi Network</div>
                <div class="ack-step-desc" id="ackStep2Desc">AP: Xenithra_Tech_Wifi</div>
                <div class="ack-step-detail" id="ackStep2Detail">IP: 192.168.4.1</div>
              </div>

              <div class="ack-step-card is-active" id="ackStep3">
                <div class="ack-step-header">
                  <span class="ack-step-num">STAGE 3</span>
                  <span class="status-dot dot-active" id="ackStep3Dot"></span>
                </div>
                <div class="ack-step-title">☁️ Firebase Cloud Sync</div>
                <div class="ack-step-desc" id="ackStep3Desc">Realtime Stream Active</div>
                <div class="ack-step-detail" id="ackStep3Detail">3-Beep Audio Handshake</div>
              </div>
            </div>

            <!-- Handshake Action Banner -->
            <div class="ack-action-banner">
              <div class="ack-banner-left">
                <div class="ack-banner-icon">🔔</div>
                <div>
                  <div class="ack-banner-title" id="ackBannerStatusTitle">Handshake Acknowledged &amp; Confirmed</div>
                  <div class="ack-banner-subtitle" id="ackBannerStatusSub">ESP8266 sounds D8 buzzer 3 times when device joins Wi-Fi and connects to Firebase.</div>
                </div>
              </div>
              <button class="glass-button btn-accent" id="btnTestAckHandshake" type="button" onclick="App.triggerAckHandshake()">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" width="16" height="16">
                  <polygon points="11 5 6 9 2 9 2 15 6 15 11 19 11 5"/>
                  <path d="M19.07 4.93a10 10 0 0 1 0 14.14M15.54 8.46a5 5 0 0 1 0 7.07"/>
                </svg>
                <span>Verify &amp; Sound 3-Beep ACK</span>
              </button>
            </div>
          </div>

          <!-- Wireless & Device System Logs Card -->
          <div class="grid-card glass-card" style="margin-top: 20px;">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">HARDWARE EVENT STREAM</span>
                <h2>Wireless &amp; Device System Logs</h2>
              </div>
              <div style="display: flex; gap: 8px;">
                <button class="glass-button btn-secondary" style="font-size:0.75rem; padding: 6px 12px;" type="button" onclick="App.fetchStatus()">Refresh Logs</button>
              </div>
            </div>

            <div class="system-logs-container" id="systemLogsList">
              <div class="terminal-line" style="color:var(--text-muted);">Awaiting device system events...</div>
            </div>
          </div>
        </section>

        <!-- =================================================================== -->
        <!-- VIEW 8: INTERACTIVE LIVE CONSOLE                                   -->
        <!-- =================================================================== -->
        <section id="viewConsole" class="view-page">
          <div class="grid-card glass-card">
            <div class="card-header">
              <div class="card-title-group">
                <span class="eyebrow">BIDIRECTIONAL REAL-TIME STREAM</span>
                <h2>⚡ Interactive RTOS &amp; Cloud Live Console</h2>
              </div>
              <div style="display:flex; align-items:center; gap:8px;">
                <span class="live-stream-indicator" id="consoleLiveIndicator">
                  <span class="pulse-dot"></span> LIVE STREAMING
                </span>
                <span class="info-badge" id="consoleConnBadge">ESP8266 LINKED</span>
              </div>
            </div>

            <!-- Firebase Key & Connection Info Banner -->
            <div class="console-key-banner">
              <div class="key-banner-icon">🔑</div>
              <div class="key-banner-content">
                <div class="key-banner-title">Firebase Service Account Connected: <strong id="lblConsoleProject">cyber-relay-rtos-default-rtdb</strong></div>
                <div class="key-banner-sub">Key ID: <code>b7a22fa5...</code> | Client: <code>firebase-adminsdk-fbsvc@cyber-relay-rtos-default-rtdb.iam.gserviceaccount.com</code></div>
              </div>
              <button type="button" class="glass-button btn-secondary" style="font-size:0.75rem; padding:5px 10px;" onclick="App.openCloudConfigModal()">Cloud Config</button>
            </div>

            <!-- Filter and Control Bar -->
            <div class="console-toolbar">
              <div class="console-filters">
                <button type="button" class="console-filter-btn active" data-filter="all" onclick="App.setConsoleFilter('all')">ALL</button>
                <button type="button" class="console-filter-btn" data-filter="cmd" onclick="App.setConsoleFilter('cmd')">COMMANDS</button>
                <button type="button" class="console-filter-btn" data-filter="tel" onclick="App.setConsoleFilter('tel')">TELEMETRY</button>
                <button type="button" class="console-filter-btn" data-filter="hw" onclick="App.setConsoleFilter('hw')">HARDWARE</button>
                <button type="button" class="console-filter-btn" data-filter="err" onclick="App.setConsoleFilter('err')">ERRORS</button>
              </div>

              <div class="console-controls">
                <button type="button" class="glass-button btn-secondary" style="font-size:0.75rem; padding: 5px 10px;" id="btnToggleStreaming" onclick="App.toggleConsoleStreaming()">Pause Stream</button>
                <button type="button" class="glass-button btn-secondary" style="font-size:0.75rem; padding: 5px 10px;" onclick="App.clearConsoleLogs()">Clear</button>
                <button type="button" class="glass-button btn-secondary" style="font-size:0.75rem; padding: 5px 10px;" onclick="App.copyConsoleLogs()">Copy All</button>
              </div>
            </div>

            <!-- Quick Command Pills -->
            <div class="console-quick-bar">
              <span class="quick-label">QUICK COMMANDS:</span>
              <button type="button" class="quick-pill" onclick="App.sendQuickCommand('help')">help</button>
              <button type="button" class="quick-pill" onclick="App.sendQuickCommand('status')">status</button>
              <button type="button" class="quick-pill" onclick="App.sendQuickCommand('relays')">relays</button>
              <button type="button" class="quick-pill" onclick="App.sendQuickCommand('toggle 1')">toggle 1</button>
              <button type="button" class="quick-pill" onclick="App.sendQuickCommand('ack')">ack (3-beep)</button>
              <button type="button" class="quick-pill" onclick="App.sendQuickCommand('buzzer')">buzzer</button>
              <button type="button" class="quick-pill" onclick="App.sendQuickCommand('heap')">heap</button>
              <button type="button" class="quick-pill" onclick="App.sendQuickCommand('sync')">sync</button>
            </div>

            <!-- Terminal Output Window -->
            <div class="live-terminal-window" id="liveConsoleTerminal">
              <!-- Dynamically populated -->
            </div>

            <!-- Interactive Command Prompt -->
            <form class="terminal-prompt-form" onsubmit="event.preventDefault(); App.handleConsoleInputSubmit();">
              <span class="prompt-sym">CYBER-RELAY&gt;</span>
              <input type="text" id="consoleCmdInput" class="prompt-input" placeholder="Type command here (e.g. status, trigger 1, toggle 1, ack, buzzer, heap, help)..." autocomplete="off" spellcheck="false">
              <button type="submit" class="glass-button btn-accent" style="padding: 8px 18px;">SEND</button>
            </form>
          </div>
        </section>

      </main>

      <!-- System Footer -->
      <footer class="system-footer glass-card">
        <div class="footer-item">
          <span class="ft-label">RTOS KERNEL:</span>
          <span class="ft-val">FreeRTOS Tasks</span>
        </div>
        <div class="footer-item">
          <span class="ft-label">CLOUD SYNC:</span>
          <span id="ftCloudStatus" class="ft-val" style="color:var(--accent-cyan)">Firebase Active</span>
        </div>
        <div class="footer-item">
          <span class="ft-label">TOUCH LOCK:</span>
          <span class="ft-val">Hardware Filter</span>
        </div>
        <div class="footer-item">
          <span class="ft-label">UPTIME:</span>
          <span id="espUptime" class="ft-val">00:00:00</span>
        </div>
      </footer>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 1: Real-Time Admin Confirmation Popup for Mahi_Gajjar 1-Time Access -->
  <!-- ========================================================================= -->
  <div id="adminOneTimeApprovalModal" class="modal-backdrop hidden">
    <div class="modal-card glass-card modal-highlight-gold">
      <div class="modal-header">
        <div class="auth-icon-badge">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <path d="M10.29 3.86L1.82 18a2 2 0 0 0 1.71 3h16.94a2 2 0 0 0 1.71-3L13.71 3.86a2 2 0 0 0-3.42 0z" />
            <line x1="12" y1="9" x2="12" y2="13" />
            <line x1="12" y1="17" x2="12.01" y2="17" />
          </svg>
        </div>
        <div>
          <h3>User Authorization Request</h3>
          <p class="modal-subtitle">Level 2 user <strong>Mahi_Gajjar</strong> is requesting permission.</p>
        </div>
        <button class="close-btn" type="button" onclick="App.dismissAdminApprovalModal()">✕</button>
      </div>

      <div class="modal-body">
        <div class="req-details-box">
          <div class="req-row">
            <span class="req-label">Requesting User:</span>
            <strong class="text-gold" id="popupReqUser">Mahi_Gajjar</strong>
          </div>
          <div class="req-row">
            <span class="req-label">Requested Action:</span>
            <strong id="popupReqAction">Trigger Relay Active Cycle (8.0h)</strong>
          </div>
          <div class="req-row">
            <span class="req-label">Session Policy:</span>
            <span class="badge-single-use">1-Time Only (Destroy Session Immediately)</span>
          </div>
        </div>

        <form onsubmit="event.preventDefault(); App.submitAdminApproval();">
          <div class="form-group" style="margin-top: 14px;">
            <label class="text-gold">Enter Yash_Gajjar Admin Password to Grant Access:</label>
            <input type="password" id="popupAdminPassword" placeholder="Enter password to approve" required>
          </div>

          <div class="modal-actions">
            <button type="button" class="glass-button btn-secondary" onclick="App.rejectAdminApproval()">Deny
              Access</button>
            <button type="submit" class="glass-button btn-gold">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <polyline points="20 6 9 17 4 12" />
              </svg>
              <span>Grant 1-Time Access</span>
            </button>
          </div>
        </form>
      </div>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 2: Mahi_Gajjar Waiting for Admin Approval Radar Modal                -->
  <!-- ========================================================================= -->
  <div id="userWaitingApprovalModal" class="modal-backdrop hidden">
    <div class="modal-card glass-card text-center">
      <div class="radar-spinner">
        <div class="radar-circle circle-1"></div>
        <div class="radar-circle circle-2"></div>
        <div class="radar-circle circle-3"></div>
        <div class="radar-core">🔒</div>
      </div>
      <h3 style="margin-top: 16px;">Waiting for Admin Confirmation</h3>
      <p class="modal-subtitle" style="margin: 8px auto 16px; max-width: 320px;">
        A real-time authorization popup has been sent to <strong>Yash_Gajjar</strong>. Your 1-time session will execute
        immediately once approved.
      </p>
      <button class="glass-button btn-secondary" type="button" onclick="App.cancelWaitingRequest()">Cancel
        Request</button>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 3: Firebase Cloud &amp; Local Network Settings Modal                    -->
  <!-- ========================================================================= -->
  <div id="cloudConfigModal" class="modal-backdrop hidden">
    <div class="modal-card glass-card">
      <div class="modal-header">
        <div class="auth-icon-badge" style="background: rgba(6,182,212,0.15); color: var(--accent-cyan);">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <circle cx="12" cy="12" r="3" />
            <path
              d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 0 1 0 2.83 2 2 0 0 1-2.83 0l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-2 2 2 2 0 0 1-2-2v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 0 1-2.83 0 2 2 0 0 1 0-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1-2-2 2 2 0 0 1 2-2h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 0 1 0-2.83 2 2 0 0 1 2.83 0l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 2-2 2 2 0 0 1 2 2v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 0 1 2.83 0 2 2 0 0 1 0 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 2 2 2 2 0 0 1-2 2h-.09a1.65 1.65 0 0 0-1.51 1z" />
          </svg>
        </div>
        <div>
          <h3>Network &amp; Firebase Cloud Config</h3>
          <p class="modal-subtitle">Configure worldwide Firebase sync and Local ESP address.</p>
        </div>
        <button class="close-btn" type="button" onclick="App.closeCloudConfigModal()">✕</button>
      </div>

      <div class="modal-body">
        <div class="console-key-banner" style="margin-bottom: 14px; margin-top: 0;">
          <div class="key-banner-icon">🔑</div>
          <div class="key-banner-content">
            <div class="key-banner-title">Service Account: <strong style="color:var(--color-cyan);">cyber-relay-rtos-default-rtdb</strong></div>
            <div class="key-banner-sub">Key loaded from <code>/Firebase_Auth_Keys</code> folder.</div>
          </div>
          <span class="state-badge badge-active" style="font-size:0.65rem;">KEY VALIDATED</span>
        </div>
        <form onsubmit="event.preventDefault(); App.saveCloudSettings();">
          <div class="form-group">
            <label for="cfgCloudProvider">Worldwide Cloud Engine</label>
            <select id="cfgCloudProvider" class="custom-select">
              <option value="mqtt" selected>Alternate MQTT Worldwide (HiveMQ / EMQX Zero-Config - Recommended)</option>
              <option value="auto">Auto Dual Cloud (MQTT Primary + Firebase Backup)</option>
              <option value="firebase">Firebase Realtime Database Only</option>
            </select>
            <span class="field-hint">MQTT works out-of-the-box without Firebase Console database setup!</span>
          </div>

          <div class="form-group">
            <label for="cfgMqttTopic">MQTT Topic Prefix &amp; Multi-Phone Push</label>
            <input type="text" id="cfgMqttTopic" value="cyberrelay/yash_gajjar_8266" required>
            <span class="field-hint">Shared channel between ESP8266 and all phones (alerts on ntfy.sh/cyberrelay_yash_8266_alerts)</span>
          </div>

          <div class="form-group">
            <label for="cfgFirebaseHost">Firebase Realtime Database Host URL</label>
            <input type="text" id="cfgFirebaseHost" placeholder="e.g. cyber-relay-rtos-default-rtdb-default-rtdb.firebaseio.com"
              required>
            <div style="display: flex; gap: 6px; margin-top: 6px; flex-wrap: wrap;">
              <span class="quick-label" style="align-self: center; font-size: 0.65rem;">Presets:</span>
              <button type="button" class="quick-pill" onclick="document.getElementById('cfgFirebaseHost').value='cyber-relay-rtos-default-rtdb-default-rtdb.firebaseio.com'">-default-rtdb.firebaseio.com</button>
              <button type="button" class="quick-pill" onclick="document.getElementById('cfgFirebaseHost').value='cyber-relay-rtos-default-rtdb.firebaseio.com'">.firebaseio.com</button>
              <button type="button" class="quick-pill" onclick="document.getElementById('cfgFirebaseHost').value='cyber-relay-rtos-default-rtdb.asia-southeast1.firebasedatabase.app'">.asia-southeast1</button>
            </div>
            <span class="field-hint">Your Firebase database domain without https://</span>
          </div>

          <!-- Firebase Setup Instructions Box -->
          <div class="console-key-banner" style="background: rgba(245, 158, 11, 0.1); border-color: rgba(245, 158, 11, 0.3); margin-top: 8px; margin-bottom: 12px;">
            <div class="key-banner-icon" style="background: rgba(245, 158, 11, 0.2);">💡</div>
            <div class="key-banner-content">
              <div class="key-banner-title" style="color: #fbbf24;">Firebase RTDB Setup Checklist</div>
              <div class="key-banner-sub" style="color: #e2e8f0; font-size: 0.72rem; line-height: 1.4;">
                1. Visit: <a href="https://console.firebase.google.com/project/cyber-relay-rtos-default-rtdb/database" target="_blank" style="color:var(--accent-cyan); text-decoration: underline;">Firebase Console -> Realtime Database</a><br>
                2. Click <strong>"Create Database"</strong> (choose US or Asia location).<br>
                3. Set Security Rules to <strong>Test Mode</strong> (<code>{ ".read": true, ".write": true }</code>) so the ESP8266 and App can communicate without authorization errors.
              </div>
            </div>
          </div>

          <div class="form-group">
            <label for="cfgFirebaseAuth">Firebase Database Secret / Auth Key (Optional)</label>
            <input type="password" id="cfgFirebaseAuth"
              placeholder="Enter Database Secret or leave blank for open rules">
            <span class="field-hint">Required only if Firebase Database rules require authentication.</span>
          </div>

          <div class="form-group">
            <label for="cfgEspHost">Local ESP8266 Host URL</label>
            <input type="text" id="cfgEspHost" placeholder="http://192.168.4.1" required>
            <span class="field-hint">Default SoftAP IP is http://192.168.4.1</span>
          </div>

          <div class="test-conn-row">
            <button type="button" class="glass-button btn-secondary" onclick="App.testCloudConnection()">Test Firebase
              Ping</button>
            <button type="button" class="glass-button btn-secondary" onclick="App.testLocalConnection()">Test ESP
              Ping</button>
          </div>

          <div class="modal-actions" style="margin-top: 18px;">
            <button type="button" class="glass-button btn-secondary"
              onclick="App.closeCloudConfigModal()">Cancel</button>
            <button type="submit" class="glass-button btn-primary">Save Settings</button>
          </div>
        </form>
      </div>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 4: Local ESP Wi-Fi Disconnected Protection Popup Modal               -->
  <!-- ========================================================================= -->
  <div id="localWifiPromptModal" class="modal-backdrop hidden">
    <div class="modal-card glass-card text-center" style="max-width: 440px;">
      <div class="auth-icon-badge"
        style="background: rgba(245, 158, 11, 0.2); color: #fbbf24; margin: 0 auto 12px; width: 62px; height: 62px;">
        <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" style="width: 32px; height: 32px;">
          <path d="M5 12.55a11 11 0 0 1 14.08 0" />
          <path d="M1.42 9a16 16 0 0 1 21.16 0" />
          <path d="M8.53 16.11a6 6 0 0 1 6.95 0" />
          <line x1="12" y1="20" x2="12.01" y2="20" />
        </svg>
      </div>
      <h3 style="font-size: 1.25rem;">Connect Device Wi-Fi First</h3>
      <p class="modal-subtitle" style="margin: 10px auto 16px; font-size: 0.85rem; line-height: 1.5;">
        Your phone cannot reach the ESP8266 at <strong id="modalEspHostText">http://192.168.4.1</strong>.
        Connect to ESP Wi-Fi (<strong>Xenithra_Tech_Wifi</strong>) — if already connected, turn OFF Mobile Data (4G/5G) so Android routes local Wi-Fi, or switch to <strong>Cloud</strong> mode.
      </p>
      <div
        style="background: rgba(0,0,0,0.3); border: 1px solid var(--border-subtle); border-radius: var(--radius-sm); padding: 10px 14px; margin-bottom: 18px; text-align: left; font-size: 0.76rem; font-family: var(--font-mono);">
        <div>• Wi-Fi SSID: <strong style="color:var(--accent-amber)">Xenithra_Tech_Wifi</strong></div>
        <div>• Password: <strong style="color:var(--accent-amber)">XenOS@123</strong></div>
        <div>• Gateway IP: <strong style="color:var(--accent-cyan)">http://192.168.4.1</strong></div>
      </div>
      <div class="modal-actions" style="justify-content: center; gap: 8px;">
        <button type="button" class="glass-button btn-primary"
          onclick="App.setConnectionMode('cloud'); App.closeLocalWifiModal();">Switch to Cloud</button>
        <button type="button" class="glass-button btn-secondary" onclick="App.retryLocalConnection()">Retry
          Connection</button>
        <button type="button" class="glass-button" onclick="App.closeLocalWifiModal()">Dismiss</button>
      </div>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 5: ESP8266 LittleFS Database Password Reset Modal                   -->
  <!-- ========================================================================= -->
  <div id="forgotPasswordModal" class="modal-backdrop hidden">
    <div class="modal-card glass-card" style="max-width: 480px;">
      <div class="modal-header">
        <div class="auth-icon-badge" style="background: rgba(245, 158, 11, 0.2); color: #fbbf24;">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <rect x="3" y="11" width="18" height="11" rx="2" ry="2" />
            <path d="M7 11V7a5 5 0 0 1 10 0v4" />
          </svg>
        </div>
        <div>
          <h3>Reset Password</h3>
          <p class="modal-subtitle">Directly updates ESP8266 chip database</p>
        </div>
        <button class="close-btn" type="button" onclick="App.closeForgotPasswordModal()">✕</button>
      </div>

      <div class="modal-body">
        <form onsubmit="event.preventDefault(); App.submitForgotPassword();">
          <div class="form-group">
            <label for="resetTargetUser">Select Account to Recover</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <path d="M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2" />
                <circle cx="12" cy="7" r="4" />
              </svg>
              <select id="resetTargetUser" class="custom-select" onchange="App.onResetUserChange()">
                <option value="Yash_Gajjar">Yash_Gajjar (Super Admin)</option>
                <option value="Mahi_Gajjar">Mahi_Gajjar (Guarded Operator)</option>
                <option value="Guest">Guest (Guest Analytics)</option>
              </select>
            </div>
          </div>

          <div class="form-group">
            <label for="resetAuthKey" id="lblResetAuthKey">Admin Password or Master Recovery PIN</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <polygon
                  points="12 2 15.09 8.26 22 9.27 17 14.14 18.18 21.02 12 17.77 5.82 21.02 7 14.14 2 9.27 8.91 8.26 12 2" />
              </svg>
              <input type="password" id="resetAuthKey" placeholder="Admin password or PIN (CYBER-8266-ROOT)" required
                autocomplete="off">
              <button type="button" class="btn-toggle-eye"
                onclick="App.togglePasswordVisibility('resetAuthKey')">👁️</button>
            </div>
            <p class="input-helper-text" id="resetAuthKeyHelp"
              style="font-size:0.75rem; color:var(--text-muted); margin-top:4px;">Master PIN:
              <code>CYBER-8266-ROOT</code> or Admin password</p>
          </div>

          <div class="form-group">
            <label for="resetNewPassword">New Password</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <rect x="3" y="11" width="18" height="11" rx="2" ry="2" />
                <path d="M7 11V7a5 5 0 0 1 10 0v4" />
              </svg>
              <input type="password" id="resetNewPassword" placeholder="Minimum 6 characters" required
                autocomplete="new-password">
              <button type="button" class="btn-toggle-eye"
                onclick="App.togglePasswordVisibility('resetNewPassword')">👁️</button>
            </div>
          </div>

          <div class="form-group">
            <label for="resetConfirmPassword">Confirm New Password</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <polyline points="20 6 9 17 4 12" />
              </svg>
              <input type="password" id="resetConfirmPassword" placeholder="Re-enter new password" required
                autocomplete="new-password">
            </div>
          </div>

          <div class="modal-actions" style="margin-top: 18px;">
            <button type="button" class="glass-button btn-secondary"
              onclick="App.closeForgotPasswordModal()">Cancel</button>
            <button type="submit" class="glass-button btn-primary" id="btnSubmitPasswordReset">Save on ESP Chip</button>
          </div>
        </form>
      </div>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 6: Dynamic Multi-Relay Configuration & Hardware Pin Binding Modal   -->
  <!-- ========================================================================= -->
  <div id="addRelayModal" class="modal-backdrop hidden">
    <div class="modal-card glass-card" style="max-width: 520px;">
      <div class="modal-header">
        <div class="auth-icon-badge" style="background: rgba(16, 185, 129, 0.2); color: #34d399;">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <rect x="3" y="3" width="18" height="18" rx="2" ry="2" />
            <path d="M12 8v8M8 12h8" />
          </svg>
        </div>
        <div>
          <h3 id="relayModalTitle">Configure Relay Channel</h3>
          <p class="modal-subtitle">Bind ESP8266 GPIO pins with independent timer countdowns</p>
        </div>
        <button class="close-btn" type="button" onclick="App.closeAddRelayModal()">✕</button>
      </div>

      <div class="modal-body">
        <form onsubmit="event.preventDefault(); App.handleRelayFormSubmit();">
          <input type="hidden" id="relayFormId" value="0">

          <div class="form-group">
            <label for="relayFormName">Relay Label / Device Name</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <path d="M13 2L3 14h9l-1 8 10-12h-9l1-8z" />
              </svg>
              <input type="text" id="relayFormName" placeholder="e.g. Relay 2 (Water Pump)" required>
            </div>
          </div>

          <div class="form-group">
            <label for="relayFormPin">ESP8266 Hardware GPIO Pin Binding</label>
            <div class="input-icon-wrap">
              <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <circle cx="12" cy="12" r="3" />
                <path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 0 1 0 2.83 2 2 0 0 1-2.83 0" />
              </svg>
              <select id="relayFormPin" class="custom-select" required>
                <option value="14">GPIO14 (NodeMCU D5) [Recommended Safe Output]</option>
                <option value="12">GPIO12 (NodeMCU D6) [Recommended Safe Output]</option>
                <option value="13">GPIO13 (NodeMCU D7) [Recommended Safe Output]</option>
                <option value="16">GPIO16 (NodeMCU D0) [Standard Output]</option>
                <option value="5">GPIO5 (NodeMCU D1) [Primary Relay default]</option>
                <option value="4">GPIO4 (NodeMCU D2) [Touch Sensor / GPIO]</option>
                <option value="0">GPIO0 (NodeMCU D3) [Boot Pull-up]</option>
                <option value="2">GPIO2 (NodeMCU D4) [LED / Pull-up]</option>
              </select>
            </div>
            <p style="font-size: 0.72rem; color: var(--text-muted); margin-top: 3px;">
              * Note: GPIO15 (D8) is reserved for the hardware acoustic buzzer.
            </p>
          </div>

          <div style="display: grid; grid-template-columns: 1fr 1fr; gap: 10px;">
            <div class="form-group">
              <label for="relayFormOnHours">ON Duration (Hours)</label>
              <input type="number" id="relayFormOnHours" min="0.1" max="72" step="0.5" value="8.0" required>
            </div>
            <div class="form-group">
              <label for="relayFormLockoutDays">Lockout/OFF Duration (Days)</label>
              <input type="number" id="relayFormLockoutDays" min="0" max="365" step="0.5" value="8.0" required>
            </div>
          </div>

          <div class="form-group">
            <label for="relayFormActiveLevel">Relay Trigger Logic Level</label>
            <select id="relayFormActiveLevel" class="custom-select">
              <option value="0">Active LOW (Standard Relay Modules - Recommended)</option>
              <option value="1">Active HIGH (High-trigger SSR / Transistor)</option>
            </select>
          </div>

          <div class="modal-actions" style="margin-top: 18px;">
            <button type="button" class="glass-button btn-secondary" onclick="App.closeAddRelayModal()">Cancel</button>
            <button type="submit" class="glass-button btn-primary" id="btnSaveRelayConfig">Save Relay Hardware</button>
          </div>
        </form>
      </div>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 7: App Alerts & Notifications Center Drawer Modal                   -->
  <!-- ========================================================================= -->
  <div id="notificationsModal" class="modal-backdrop hidden">
    <div class="modal-card glass-card" style="max-width: 500px;">
      <div class="modal-header">
        <div class="auth-icon-badge" style="background: rgba(245, 158, 11, 0.2); color: #fbbf24;">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <path d="M18 8A6 6 0 0 0 6 8c0 7-3 9-3 9h18s-3-2-3-9" />
            <path d="M13.73 21a2 2 0 0 1-3.46 0" />
          </svg>
        </div>
        <div>
          <h3>Switch Alerts &amp; Notifications</h3>
          <p class="modal-subtitle">Real-time log of relay ON/OFF transitions &amp; buzzer triggers</p>
        </div>
        <button class="close-btn" type="button" onclick="App.closeNotificationsModal()">✕</button>
      </div>

      <div class="modal-body">
        <div class="console-key-banner" style="margin-top: 0; margin-bottom: 10px;">
          <div class="key-banner-icon">📲</div>
          <div class="key-banner-content">
            <div class="key-banner-title">Phone Background Push Channel Active</div>
            <div class="key-banner-sub">Push Channel: <strong>ntfy.sh/cyberrelay_yash_8266_alerts</strong> — sends alerts to your phone even when app is closed!</div>
          </div>
        </div>
        <div class="notifications-list" id="notificationsList">
          <!-- Populated dynamically -->
        </div>

        <div class="modal-actions" style="margin-top: 14px; justify-content: space-between; gap: 8px; flex-wrap: wrap;">
          <button type="button" class="glass-button btn-green-start" onclick="App.enableBrowserPushPermission()">📲 Push Test to Phone</button>
          <button type="button" class="glass-button btn-secondary" onclick="App.clearAllNotifications()">Clear Log</button>
          <button type="button" class="glass-button btn-primary" onclick="App.closeNotificationsModal()">Done</button>
        </div>
      </div>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 8: 6-DIGIT LOGIN OTP VERIFICATION POPUP MODAL (Req 7)               -->
  <!-- ========================================================================= -->
  <!-- MODAL 7B: 4x4 EXTENSION WIDGET POPUP DOCK (Req 7)                         -->
  <!-- ========================================================================= -->
  <div id="widget4x4Modal" class="modal-backdrop hidden">
    <div class="modal-card glass-card" style="max-width: 420px;">
      <div class="modal-header">
        <div class="auth-icon-badge ev-obsidian-logo" style="width: 44px; height: 44px; padding: 4px;">
          <svg viewBox="0 0 64 64" fill="none">
            <path d="M32 6L54 19v26L32 58L10 45V19z" stroke="#00f5a0" stroke-width="3.6" fill="rgba(0,245,160,0.08)"/>
            <path d="M36 14L27 32h7l-4 17 11-19h-7z" fill="#00f5a0"/>
          </svg>
        </div>
        <div>
          <h3>4x4 / 4x6 Widget Dock</h3>
          <p class="modal-subtitle">Compact Live Telemetry &amp; Quick Switch</p>
        </div>
        <button class="close-btn" type="button" onclick="App.closeWidgetQuickFocus()">✕</button>
      </div>
      <div class="modal-body">
        <div class="form-group" style="margin-bottom: 12px;">
          <label for="modalWidgetMetricSelect">Choose 4x4 Primary Display</label>
          <select id="modalWidgetMetricSelect" class="custom-select theme-mini-select" onchange="App.setWidgetMetric(this.value)">
            <option value="all_4x4">4x4 All Telemetry Grid</option>
            <option value="countdown">Countdown Timer Focus</option>
            <option value="extra_bank">Extra Time Reserve Bank</option>
            <option value="ola_energy">Ola EV 4kWh Battery &amp; Weekly Hrs</option>
            <option value="power_va">Live Voltage, Amps &amp; Watts (W)</option>
            <option value="hardware_d2">D2 Touch &amp; Relay Switch Status</option>
          </select>
        </div>
        <div class="widget-4x4-board modal-square-4x4" id="modalWidget4x4Board">
          <div class="w4-cell">
            <span class="w4-lbl" id="mw4Lbl1">PRIMARY FOCUS</span>
            <strong class="w4-val" id="mw4Val1">00:00:00</strong>
            <span class="w4-sub" id="mw4Sub1">Synced</span>
          </div>
          <div class="w4-cell">
            <span class="w4-lbl" id="mw4Lbl2">EXTRA BANK</span>
            <strong class="w4-val" id="mw4Val2">0.0 hrs</strong>
            <span class="w4-sub" id="mw4Sub2">Reserve</span>
          </div>
          <div class="w4-cell">
            <span class="w4-lbl" id="mw4Lbl3">BATTERY 4kWh</span>
            <strong class="w4-val" id="mw4Val3">7.0h/wk</strong>
            <span class="w4-sub" id="mw4Sub3">0.571 kW</span>
          </div>
          <div class="w4-cell">
            <span class="w4-lbl" id="mw4Lbl4">RELAY / D2</span>
            <strong class="w4-val" id="mw4Val4">READY</strong>
            <span class="w4-sub" id="mw4Sub4">Offline OK</span>
          </div>
        </div>
        <div class="modal-actions" style="margin-top: 14px;">
          <button type="button" class="glass-button btn-green-start" onclick="App.triggerVirtualTouch()">👆 Start / Toggle Relay</button>
          <button type="button" class="glass-button btn-secondary" onclick="App.closeWidgetQuickFocus()">Close</button>
        </div>
      </div>
    </div>
  </div>

  <!-- ========================================================================= -->
  <!-- MODAL 8: 6-DIGIT LOGIN OTP VERIFICATION POPUP MODAL (FIXED HIDDEN WRAP)   -->
  <!-- ========================================================================= -->
  <div id="otpVerificationModal" class="modal-backdrop hidden">
    <div class="modal-card glass-card modal-highlight-gold" style="max-width: 440px;">
      <div class="modal-header">
        <div class="auth-icon-badge" style="background: rgba(16, 185, 129, 0.2); color: #34d399;">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
            <rect x="3" y="11" width="18" height="11" rx="2" ry="2" />
            <path d="M7 11V7a5 5 0 0 1 10 0v4" />
          </svg>
        </div>
        <div>
          <h3>OTP Security Verification</h3>
          <p class="modal-subtitle">Verify 6-digit OTP for <strong id="otpTargetUsername">User</strong></p>
        </div>
        <button class="close-btn" type="button" onclick="App.cancelOtpLogin()">✕</button>
      </div>

      <div class="modal-body">
        <div class="console-key-banner" style="margin-top: 0; margin-bottom: 12px;">
          <div class="key-banner-icon">📲</div>
          <div class="key-banner-content">
            <div class="key-banner-title">OTP Dispatched (Expires in <strong id="otpCountdownText">120s</strong>)</div>
            <div class="key-banner-sub" id="otpDispatchInfo">Sent to Admin Push (ntfy.sh) &amp; ESP8266 Serial/Logs. First Admin login bypassed OTP automatically.</div>
          </div>
        </div>

        <form onsubmit="event.preventDefault(); App.verifyLoginOtp();">
          <div class="form-group">
            <label for="inputLoginOtp">Enter 6-Digit OTP</label>
            <input type="text" id="inputLoginOtp" inputmode="numeric" maxlength="6" placeholder="e.g. 482910"
              style="text-align: center; font-size: 1.35rem; letter-spacing: 0.3em; font-weight: 800;" required>
          </div>

          <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 12px; gap: 8px; flex-wrap: wrap;">
            <button type="button" class="btn-link-forgot" onclick="App.resendLoginOtp()">🔄 Request Admin OTP Again</button>
            <button type="button" id="btnAdminOfflineOtpHint" class="btn-link-forgot" onclick="App.revealOfflineOtpHint()" style="color: var(--accent-cyan);">📡 Admin Recovery OTP</button>
          </div>

          <div class="modal-actions">
            <button type="button" class="glass-button btn-secondary" onclick="App.cancelOtpLogin()">Cancel</button>
            <button type="submit" class="glass-button btn-green-start">Verify OTP &amp; Login</button>
          </div>
        </form>
      </div>
    </div>
  </div>

  <!-- Toast Notification Container -->
  <div id="toastContainer" class="toast-container"></div>

  <script>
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

  const GAUGE_CIRCUMFERENCE = 691.15; // 2 * PI * 110

  // Central Application State
  const state = {
    connected: false,
    connectionMode: 'local', // 'local' or 'cloud'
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
      vinWatts: 0.75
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

    // Live Hardware & RTOS State
    system: {
      mode: 'IDLE', // 'IDLE', 'RELAY_ON', 'LOCKOUT'
      relayActive: false,
      touchActive: true,
      lockoutActive: false,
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
      mqttBroker: 'broker.hivemq.com'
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
        mode: 'IDLE',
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
    loadSavedSettings();
    loadCustomUsers();
    setupEventListeners();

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
          localStorage.setItem('cyberrelay_extra_bank', JSON.stringify(state.extraBank));
        } catch (e) {}
        changed = true;
      }

      if (changed || state.system.mode === 'IDLE') {
        updateRadialGauge();
        if (typeof updateExtraTimeBankUI === 'function') updateExtraTimeBankUI();
        if (typeof update4x4WidgetUI === 'function') update4x4WidgetUI();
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
    state._forceNextSnap = true;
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
      startPolling();
      if (state.connectionMode === 'cloud') {
        connectMqttCloud();
      }
      fetchStatus();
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

    // Load 4x4 / 4x6 Extension Widget preferred display metric & size
    try {
      const savedWidget = localStorage.getItem('cyberrelay_widget_metric') || 'all_4x4';
      setWidgetMetric(savedWidget, true);
      const savedSize = localStorage.getItem('cyberrelay_widget_size') || '4x4';
      setWidgetSize(savedSize, true);
    } catch (e) { }
  }

  function applyTheme(themeName) {
    const allowed = ['default', 'liquid-glass', 'ola-neon', 'midnight-violet', 'hacker'];
    const target = allowed.includes(themeName) ? themeName : 'default';
    state.theme = target;

    document.body.classList.remove('theme-default', 'theme-liquid-glass', 'theme-ola-neon', 'theme-midnight-violet', 'theme-hacker');
    if (target !== 'default') {
      document.body.classList.add(`theme-${target}`);
    }

    const s1 = document.getElementById('loginThemeSelect');
    const s2 = document.getElementById('sidebarThemeSelect');
    if (s1) s1.value = target;
    if (s2) s2.value = target;
  }

  function setTheme(themeName) {
    applyTheme(themeName);
    try {
      localStorage.setItem('cyberrelay_theme', state.theme);
    } catch (e) { }
    const labelMap = {
      'default': 'Obsidian Amber (Classic)',
      'liquid-glass': 'Full Transparent Glass',
      'ola-neon': 'Ola EV Hyper-Mint',
      'midnight-violet': 'Midnight Prism',
      'hacker': 'Hacker Terminal (Matrix)'
    };
    toast(`Theme switched to ${labelMap[state.theme] || state.theme}`, 'info');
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
      'settings': { title: '⚙️ Device & Diagnostics', subtitle: 'Hardware Diagnostics & RF Telemetry' }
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
  }

  function closeSidebar() {
    const s = document.getElementById('appSidebar');
    const o = document.getElementById('sidebarOverlay');
    if (s) s.classList.remove('open');
    if (o) o.classList.remove('active');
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

    // OTP Gate (Req 7): Skip OTP ONLY on first-ever Admin login; require 6-digit OTP for all subsequent logins & users
    completeAuthenticatedLogin(matched, remember, false);
  }

  function handleRegisterSubmit() {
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

    // Save custom users to phone storage
    try {
      const customOnly = state.users.filter(u => !PREDEFINED_USERS.some(p => p.username.toLowerCase() === u.username.toLowerCase()));
      localStorage.setItem('cyberrelay_custom_users', JSON.stringify(customOnly));
      if (window.AndroidNative && typeof window.AndroidNative.saveUsersJson === 'function') {
        window.AndroidNative.saveUsersJson(JSON.stringify(customOnly));
      }
    } catch (ignored) { }

    completeAuthenticatedLogin(newUser, remember, true);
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
  }

  async function dispatchOtpToChannels(user, code) {
    const infoEl = document.getElementById('otpDispatchInfo');
    let channels = [];

    // 1. Try local ESP8266 Hardware (plays OTP chime + prints to Serial & System Logs)
    try {
      const controller = new AbortController();
      const tid = setTimeout(() => controller.abort(), 2500);
      const res = await fetch(`${state.espHost.replace(/\/+$/, '')}/api/auth/otp`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ username: user.username, role: user.role, otp: code }),
        signal: controller.signal
      });
      clearTimeout(tid);
      if (res.ok) channels.push('ESP8266 Serial/Logs');
    } catch (e) { }

    // 2. Try ntfy Push channel so admin phone receives OTP remotely
    if (state.ntfyTopic) {
      try {
        fetch(`https://ntfy.sh/${encodeURIComponent(state.ntfyTopic)}`, {
          method: 'POST',
          headers: {
            'Title': `Cyber-Relay OTP: ${code}`,
            'Priority': 'high',
            'Tags': 'key,lock'
          },
          body: `Login OTP for ${user.username} (${user.role}): ${code} — Valid 2 minutes.`
        }).catch(() => {});
        channels.push(`Push (${state.ntfyTopic})`);
      } catch (e) { }
    }

    logConsole('AUTH', `6-digit OTP ${code} generated for ${user.username} (${user.role})`);
    if (infoEl) {
      infoEl.textContent = channels.length > 0
        ? `Dispatched via ${channels.join(' + ')}. Check Admin phone notification or ESP8266 Logs.`
        : `Offline mode: ESP unreachable. Click "Show Local/Admin OTP" below to view your local OTP.`;
    }
  }

  function initiateOtpChallenge(user, remember, isNewReg) {
    if (state.otpPending.timerId) {
      clearInterval(state.otpPending.timerId);
    }

    // Check if Admin already issued a dedicated User OTP (Req 2 separate Admin->User OTP flow)
    let code = '';
    const adminOtpKey = `cyberrelay_admin_otp_${user.username.toLowerCase()}`;
    try {
      const rawIssued = localStorage.getItem(adminOtpKey);
      if (rawIssued) {
        const parsed = JSON.parse(rawIssued);
        if (parsed && parsed.code && Date.now() < parsed.expiresAt) {
          code = String(parsed.code);
        }
      }
    } catch (e) {}

    if (!code) {
      code = String(Math.floor(100000 + Math.random() * 900000));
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
    // Non-admin users MUST get the 6-digit OTP from Admin (push / Admin OTP Desk) and enter it back!
    if (hintBtn) hintBtn.style.display = (user.role === 'admin') ? 'inline-block' : 'none';
    if (infoEl) {
      infoEl.textContent = user.role === 'admin'
        ? 'Admin verification OTP dispatched to ntfy.sh Push & ESP8266 Serial/Logs.'
        : `OTP sent to Admin (Yash_Gajjar) & Admin OTP Desk. Get the 6-digit OTP from Admin and enter it below.`;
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

    dispatchOtpToChannels(user, code);
    toast(`Enter 6-digit OTP from Admin for ${user.username}`, 'info');
  }

  function verifyLoginOtp() {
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
    // Accept either state.otpPending.code OR any live Admin-issued OTP stored for this user
    let validCode = state.otpPending.code;
    try {
      const rawIssued = localStorage.getItem(`cyberrelay_admin_otp_${state.otpPending.user.username.toLowerCase()}`);
      if (rawIssued) {
        const parsed = JSON.parse(rawIssued);
        if (parsed && parsed.code && Date.now() < parsed.expiresAt && entered === String(parsed.code)) {
          validCode = String(parsed.code);
        }
      }
    } catch (e) {}

    if (entered !== validCode) {
      vibrate(200);
      toast('Invalid 6-digit OTP. Confirm code with Admin Yash_Gajjar.', 'error');
      return;
    }

    const { user, remember, isNewReg } = state.otpPending;
    try { localStorage.removeItem(`cyberrelay_admin_otp_${user.username.toLowerCase()}`); } catch (e) {}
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
      toast('Logged out successfully', 'info');
      showLoginView();
    }
  }

  // ---------------------------------------------------------------------------
  // CONNECTION MODE & DATA POLLING
  // ---------------------------------------------------------------------------
  function setConnectionMode(mode) {
    state.connectionMode = mode;
    try {
      localStorage.setItem('cyberrelay_conn_mode', mode);
    } catch (ignored) { }

    updateConnectionModeButtons();

    if (mode === 'cloud') {
      toast('Switched to Worldwide Cloud (MQTT + Firebase)', 'info');
      const ft = document.getElementById('ftCloudStatus');
      if (ft) ft.textContent = 'Worldwide Cloud Active';
      connectMqttCloud();
    } else {
      disconnectMqttCloud();
      toast(`Switched to Local AP Mode (${state.espHost})`, 'info');
      const ft = document.getElementById('ftCloudStatus');
      if (ft) ft.textContent = 'Local AP Active';
    }

    // Refresh instantly
    fetchStatus();
  }

  function updateConnectionModeButtons() {
    const isLocal = state.connectionMode === 'local';
    const localConnected = isLocal && state.connected;
    const cloudConnected = (!isLocal && state.connected) || mqttState.connected;

    ['btnModeLocal', 'authBtnLocal'].forEach(id => {
      const el = document.getElementById(id);
      if (!el) return;
      if (isLocal) {
        el.className = localConnected ? 'mode-btn active state-connected' : 'mode-btn active state-connecting';
      } else {
        el.className = localConnected ? 'mode-btn state-connected' : 'mode-btn';
      }
    });
    ['btnModeCloud', 'authBtnCloud'].forEach(id => {
      const el = document.getElementById(id);
      if (!el) return;
      if (!isLocal) {
        el.className = cloudConnected ? 'mode-btn active state-connected' : 'mode-btn active state-connecting';
      } else {
        el.className = cloudConnected ? 'mode-btn state-connected' : 'mode-btn';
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
    const t0 = performance.now();
    const controller = new AbortController();
    const tid = setTimeout(() => controller.abort(), 1600);
    try {
      const host = (state.espHost || 'http://192.168.4.1').replace(/\/+$/, '');
      const res = await fetch(`${host}/api/ping`, { method: 'GET', cache: 'no-store', signal: controller.signal });
      clearTimeout(tid);
      if (res.ok) {
        const p = await res.json();
        state.pingMs = Math.round(performance.now() - t0);
        const prevMode = state.system.mode;
        const prevSync = state.system.timeSynced;
        state.connected = true;
        state.espConnected = true;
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
        if (p.onRemainingSec !== undefined && state.system.mode === 'RELAY_ON') state.system.onRemainingSec = parseInt(p.onRemainingSec, 10);
        if (p.lockoutRemainingSec !== undefined && state.system.mode === 'LOCKOUT') state.system.lockoutRemainingSec = parseInt(p.lockoutRemainingSec, 10);
        if (p.extraTimeRemainingSec !== undefined) state.extraBank.remainingSec = parseInt(p.extraTimeRemainingSec, 10);

        const r0 = getSelectedRelay();
        if (r0 && r0.id === 1) {
          r0.mode = state.system.mode;
          r0.relayActive = state.system.relayActive;
          r0.onRemainingSec = state.system.onRemainingSec;
          r0.lockoutRemainingSec = state.system.lockoutRemainingSec;
        }
        updateUI();
        // If phone/ESP sync or mode changed, immediately pull full /api/status (logs, scheduleNote, evEnergy)
        if (!state.system.timeSynced) {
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

    renderLiveConsole();
    renderCloudLogs();
  }

  function logCloudEvent(tag, message, details) {
    logConsole(tag, message, details);
  }

  function renderLiveConsole() {
    const liveTerm = document.getElementById('liveConsoleTerminal');
    if (!liveTerm) return;

    if (state.console.logs.length === 0) {
      liveTerm.innerHTML = '<div style="color:var(--text-muted); padding:10px;">⚡ Live RTOS & Cloud terminal active. System traces will appear here in real time...</div>';
      return;
    }

    const filter = state.console.filter;
    const filtered = state.console.logs.filter(l => {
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

  // 1. Fetch from Local ESP8266 (192.168.4.1 or discovered Router STA IP)
  async function tryFetchEspHost(hostUrl, timeoutMs = 4500) {
    const cleanHost = hostUrl.replace(/\/+$/, '');
    const url = `${cleanHost}/api/status`;
    const controller = new AbortController();
    const timeoutId = setTimeout(() => controller.abort(), timeoutMs);
    try {
      // Simple GET with NO custom headers so WebView skips CORS preflight OPTIONS!
      const response = await fetch(url, {
        method: 'GET',
        cache: 'no-store',
        signal: controller.signal
      });
      clearTimeout(timeoutId);
      if (!response.ok) throw new Error(`HTTP ${response.status}`);
      return await response.json();
    } catch (e) {
      clearTimeout(timeoutId);
      throw e;
    }
  }

  async function fetchLocalEspStatus() {
    if (state._isFetchingLocal) {
      state._pendingRefetchAfterSync = true;
      return;
    }
    state._isFetchingLocal = true;
    state._pendingRefetchAfterSync = false;
    const t0 = performance.now();
    try {
      const configuredHost = (state.espHost || 'http://192.168.4.1').replace(/\/+$/, '');
      const savedStaIp = localStorage.getItem('cyberrelay_last_sta_ip');
      const candidates = [configuredHost];
      if (!candidates.includes('http://192.168.4.1')) {
        candidates.push('http://192.168.4.1');
      }
      if (savedStaIp && savedStaIp !== '0.0.0.0') {
        const staUrl = `http://${savedStaIp}`;
        if (!candidates.includes(staUrl)) candidates.push(staUrl);
      }

      let data = null;
      let usedHost = configuredHost;
      let lastErr = null;

      for (const candidate of candidates) {
        try {
          data = await tryFetchEspHost(candidate, candidates.length > 1 ? 2400 : 3800);
          usedHost = candidate;
          break;
        } catch (err) {
          lastErr = err;
        }
      }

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
      state.consecutiveErrors = 0;
      hideConnNotice();
      updateUI();
      logCloudEvent('POLL', `GET ${usedHost}/api/status HTTP/200 (${rtt}ms) - Mode: ${state.system.mode}, Relay: ${state.system.relayActive ? 'ON' : 'OFF'}`);
    } finally {
      state._isFetchingLocal = false;
      if (state._pendingRefetchAfterSync) {
        state._pendingRefetchAfterSync = false;
        state._forceNextSnap = true;
        setTimeout(() => fetchLocalEspStatus(), 80);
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
    if (mqttState.ws) {
      try { mqttState.ws.close(); } catch (ignored) { }
      mqttState.ws = null;
    }
    mqttState.connected = false;
    mqttState.connecting = false;
  }

  function connectMqttCloud() {
    if (state.connectionMode !== 'cloud') return;
    if (state.cloudProvider === 'firebase') return;
    const now = Date.now();
    if (mqttState.connecting || (now - mqttState.lastConnectAttempt < 3500)) return;
    if (mqttState.ws && (mqttState.ws.readyState === WebSocket.OPEN || mqttState.ws.readyState === WebSocket.CONNECTING)) return;

    mqttState.lastConnectAttempt = now;
    mqttState.connecting = true;
    mqttState.rxBuffer = new Uint8Array(0);

    const url = MQTT_WS_ENDPOINTS[mqttState.brokerIdx % MQTT_WS_ENDPOINTS.length];
    const clientId = 'cyberrelay_app_' + Math.random().toString(36).substring(2, 10);
    logConsole('FIREBASE', `Connecting Worldwide MQTT Cloud: ${url}...`);

    try {
      const ws = new WebSocket(url, 'mqtt');
      ws.binaryType = 'arraybuffer';
      mqttState.ws = ws;

      ws.onopen = () => {
        mqttState.connecting = false;
        ws.send(mqttBuildConnectPkt(clientId));
      };

      ws.onmessage = (evt) => {
        if (!(evt.data instanceof ArrayBuffer)) return;
        const incoming = new Uint8Array(evt.data);
        const merged = new Uint8Array(mqttState.rxBuffer.length + incoming.length);
        merged.set(mqttState.rxBuffer);
        merged.set(incoming, mqttState.rxBuffer.length);
        mqttState.rxBuffer = merged;
        parseMqttBuffer();
      };

      ws.onerror = () => {
        mqttState.connecting = false;
        mqttState.connected = false;
        mqttState.brokerIdx++;
        handleConnectionFailure(new Error('MQTT socket error'), 'Worldwide Cloud');
      };

      ws.onclose = () => {
        mqttState.connecting = false;
        mqttState.connected = false;
        if (mqttState.pingTimer) {
          clearInterval(mqttState.pingTimer);
          mqttState.pingTimer = null;
        }
      };
    } catch (e) {
      mqttState.connecting = false;
      mqttState.brokerIdx++;
      logConsole('ERR', `MQTT WS init error: ${e.message}`);
    }
  }

  function parseMqttBuffer() {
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
      const body = buf.slice(idx, totalLen);
      buf = buf.slice(totalLen);

      if (pktType === 0x20 && body.length >= 2 && body[1] === 0) {
        // CONNACK OK!
        mqttState.connected = true;
        state.connected = true;
        state.cloudConnected = true;
        state.consecutiveErrors = 0;
        hideConnNotice();
        const prefix = state.mqttTopicPrefix || 'cyberrelay/yash_gajjar_8266';
        mqttState.ws.send(mqttBuildSubscribePkt(1, [`${prefix}/telemetry`, `${prefix}/alerts`]));
        if (mqttState.pingTimer) clearInterval(mqttState.pingTimer);
        mqttState.pingTimer = setInterval(() => {
          if (mqttState.ws && mqttState.ws.readyState === WebSocket.OPEN) {
            mqttState.ws.send(new Uint8Array([0xC0, 0x00]));
          }
        }, 20000);
        logConsole('FIREBASE', `MQTT Worldwide Cloud ONLINE (${MQTT_WS_ENDPOINTS[mqttState.brokerIdx % MQTT_WS_ENDPOINTS.length]})`);
        // Auto-sync Phone Date & Time over Cloud upon connect (Req 1)
        syncPhoneTimeToEsp(false);
        while (mqttState.pendingCmdQueue.length > 0) {
          const item = mqttState.pendingCmdQueue.shift();
          mqttPublishCommand(item.actionName, item.extraParams);
        }
        updateUI();
      } else if (pktType === 0x30 && body.length >= 2) {
        const tLen = (body[0] << 8) | body[1];
        let pOffset = 2 + tLen;
        const topic = new TextDecoder().decode(body.slice(2, pOffset));
        const qos = (pktType >> 1) & 0x03;
        if (qos > 0) pOffset += 2;
        const msgStr = new TextDecoder().decode(body.slice(pOffset));
        handleMqttMessage(topic, msgStr);
      }
    }
    mqttState.rxBuffer = buf;
  }

  function handleMqttMessage(topic, msgStr) {
    try {
      const data = JSON.parse(msgStr);
      const t0 = Date.now();
      if (topic.endsWith('/alerts')) {
        handleSuspiciousTouchAlert(data);
        return;
      }
      if (topic.endsWith('/telemetry')) {
        state.pingMs = 35;
        if (data.wifiRssi !== undefined && data.wifiRssi !== 0) state.wifiRssi = data.wifiRssi;
        applyTelemetryData(data);
        state.connected = true;
        state.consecutiveErrors = 0;
        hideConnNotice();
        updateUI();
      }
    } catch (e) {
      logConsole('ERR', `MQTT parse error on ${topic}: ${e.message}`);
    }
  }

  function mqttPublishCommand(actionName, extraParams) {
    if (!mqttState.ws || mqttState.ws.readyState !== WebSocket.OPEN || !mqttState.connected) {
      mqttState.pendingCmdQueue.push({ actionName, extraParams });
      connectMqttCloud();
      return false;
    }
    const prefix = state.mqttTopicPrefix || 'cyberrelay/yash_gajjar_8266';
    const commandPayload = {
      action: actionName,
      requestedBy: state.currentUser ? state.currentUser.username : 'APP_USER',
      userRole: state.currentUser ? state.currentUser.role : '',
      oneTimeToken: state.oneTimeToken || '',
      timestamp: Math.floor(Date.now() / 1000),
      ...(extraParams || {})
    };
    mqttState.ws.send(mqttBuildPublishPkt(`${prefix}/cmd`, JSON.stringify(commandPayload), false));
    logCloudEvent('CMD', `MQTT PUB ${prefix}/cmd -> ${actionName}`);
    return true;
  }

  function handleSuspiciousTouchAlert(alertData) {
    const epoch = alertData.epoch || Date.now();
    if (epoch === mqttState.lastAlertEpoch) return;
    mqttState.lastAlertEpoch = epoch;
    const msg = alertData.message || 'SUSPICIOUS ACTIVITY: Unauthorized D2 Touch during Cooldown! 30s Siren activated!';
    state.system.sirenActive = true;
    state.system.tamperAlert = true;
    state.system.sirenRemainingSec = alertData.sirenRemainingSec || 30;
    pushNotification('🚨', 'SUSPICIOUS TOUCH ALERT (30s Siren)', msg);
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

      const rtt = Math.round(performance.now() - t0);
      state.pingMs = rtt;

      if (!response.ok) throw new Error(`Firebase HTTP ${response.status}`);

      const data = await response.json();
      if (!data) throw new Error('Empty Firebase telemetry document');

      if (data.wifiRssi !== undefined && data.wifiRssi !== 0) {
        state.wifiRssi = data.wifiRssi;
      }

      applyTelemetryData(data);
      state.connected = true;
      state.consecutiveErrors = 0;
      hideConnNotice();
      updateUI();
      logCloudEvent('SYNC', `GET /telemetry.json HTTP/200 (${rtt}ms) - Mode: ${state.system.mode}, Relay: ${state.system.relayActive ? 'ON' : 'OFF'}`);
    } catch (err) {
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
      if (state.connected) {
        state.connected = false;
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
      const ok = mqttPublishCommand('SYNC_TIME', { epoch, tzOffsetSec, requestedBy: source });
      if (ok) {
        lastAutoTimeSyncMs = nowMs;
        state.system.currentEpoch = epoch;
        state.system.timeSynced = true;
        state.system.dayOfWeek = formatEpochDateTime(epoch, '').split(',')[0] || state.system.dayOfWeek;
        updateOperationalState();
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
    const nextOn = parseInt(data.onRemainingSec || 0, 10);
    const nextLock = parseInt(data.lockoutRemainingSec || 0, 10);
    if (forceSnap || prevMode !== nextMode || nextOn === 0 || state.system.onRemainingSec === 0 || Math.abs(nextOn - state.system.onRemainingSec) >= 2) {
      state.system.onRemainingSec = nextOn;
    }
    if (forceSnap || prevMode !== nextMode || nextLock === 0 || state.system.lockoutRemainingSec === 0 || Math.abs(nextLock - state.system.lockoutRemainingSec) >= 2) {
      state.system.lockoutRemainingSec = nextLock;
    }

    state.system.totalOnSec = parseInt(data.totalOnSec || (data.config?.onHours || 7) * 3600, 10);
    state.system.totalLockoutSec = parseInt(data.totalLockoutSec || (data.config?.lockoutDays || 7) * 86400, 10);
    state.system.uptimeSeconds = parseInt(data.uptimeSeconds || 0, 10);
    state.system.freeHeap = data.freeHeap || state.system.freeHeap;

    // Extra Time Bank (Req 2, 3, 4): bank persisted across pause/stop & network outages
    if (data.extraTimeRemainingSec !== undefined || data.extraTimeTotalSec !== undefined) {
      const nextExtraRem = parseInt(data.extraTimeRemainingSec || 0, 10);
      const nextExtraTot = parseInt(data.extraTimeTotalSec || 0, 10);
      if (forceSnap || state.system.mode !== 'RELAY_ON' || nextExtraRem === 0 || state.extraBank.remainingSec === 0 || Math.abs(nextExtraRem - state.extraBank.remainingSec) >= 2) {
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

    // ESP8266 Module Own Board Voltage & Amps (Req 6)
    if (data.espPower) {
      state.espPower = {
        vinVolts: parseFloat(data.espPower.vinVolts || 5.0),
        coreVolts: parseFloat(data.espPower.coreVolts || 3.3),
        espMilliAmps: parseFloat(data.espPower.espMilliAmps || 150),
        espAmps: parseFloat(data.espPower.espAmps || 0.150),
        espWatts: parseFloat(data.espPower.espWatts || 0.50),
        vinWatts: parseFloat(data.espPower.vinWatts || 0.75)
      };
    } else {
      const ma = 80 + (state.system.mqttConnected ? 70 : 0) + (state.system.relayActive ? 45 : 0);
      state.espPower = {
        vinVolts: 5.0,
        coreVolts: 3.3,
        espMilliAmps: ma,
        espAmps: ma / 1000.0,
        espWatts: 3.3 * (ma / 1000.0),
        vinWatts: 5.0 * (ma / 1000.0)
      };
    }

    // Date & Time Sync & Sunday-to-Sunday Schedule fields
    state.system.timeSynced = data.timeSynced === true;
    state.system.waitingForTimeSync = data.waitingForTimeSync !== false && !state.system.timeSynced;
    state.system.currentEpoch = parseInt(data.currentEpoch || 0, 10);
    state.system.currentDateStr = data.currentDateStr || 'Waiting Phone Sync...';
    state.system.dayOfWeek = data.dayOfWeek || 'Waiting Sync';
    state.system.sundayScheduleEnabled = data.sundayScheduleEnabled !== false;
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

    // Automatically push Phone Date/Time in Local AP & Cloud if unsynced or clock drifted >25s!
    const phoneEpoch = Math.floor(Date.now() / 1000);
    if (!state.system.timeSynced || (state.system.currentEpoch > 1700000000 && Math.abs(phoneEpoch - state.system.currentEpoch) > 25)) {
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
    }

    if (data.ack) {
      state.ack = { ...state.ack, ...data.ack };
    }

    if (data.systemLogs && Array.isArray(data.systemLogs)) {
      state.systemLogs = data.systemLogs;
      data.systemLogs.forEach(sl => {
        const fullMsg = `[ESP8266] ${sl.tag}: ${sl.msg}`;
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

    // Req 4: If IDLE (cooldown finished) or Extra Bank > 0, BOTH D2 touch sensor OR App button start relay for any authorized user!
    if (state.currentUser.role === 'guarded_operator') {
      if (r.mode === 'IDLE' || (state.extraBank && state.extraBank.remainingSec > 0)) {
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
    if (!checkLocalWifiBeforeAction('Toggle Relay Power')) return;
    if (state.currentUser.role === 'guest_analytics') {
      vibrate(200);
      toast('Access Denied: Guest accounts are read-only', 'error');
      return;
    }
    const r = getSelectedRelay();
    if (!r.relayActive && r.mode !== 'RELAY_ON' && state.currentUser.role === 'guarded_operator') {
      if (r.mode === 'IDLE' || (state.extraBank && state.extraBank.remainingSec > 0)) {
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
    const url = `${state.espHost.replace(/\/+$/, '')}/api/control`;
    try {
      const res = await fetch(url, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
          action: action,
          userRole: state.currentUser ? state.currentUser.role : '',
          oneTimeToken: state.oneTimeToken || '',
          relayId: state.selectedRelayId || 1,
          ...extraParams
        })
      });
      const data = await res.json();
      if (!res.ok) throw new Error(data.message || 'ESP execution failed');
      toast(data.message || `Command ${action} executed`, 'success');
      logCloudEvent('CMD', `POST /api/control -> ${action} (Relay ${extraParams.relayId || 1}) (HTTP 200)`);
      state.oneTimeToken = '';
      fetchStatus();
    } catch (e) {
      toast(e.message || 'Command failed', 'error');
      logCloudEvent('ERR', `Command ${action} failed: ${e.message}`);
    }
  }

  async function sendFirebaseCommand(actionName, extraParams) {
    let sentViaMqtt = false;
    if (state.cloudProvider === 'mqtt' || state.cloudProvider === 'auto') {
      sentViaMqtt = mqttPublishCommand(actionName, extraParams);
      if (sentViaMqtt && actionName !== 'SYNC_TIME') {
        toast(`Cloud Command '${actionName}' sent via Worldwide MQTT`, 'success');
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
    if (!checkLocalWifiBeforeAction('Emergency Cutoff')) return;
    if (state.currentUser && state.currentUser.role === 'guest_analytics') {
      toast('Access Denied: Guest accounts are read-only', 'error');
      return;
    }
    const r = getSelectedRelay();
    if (confirm(`Emergency Cutoff: Turn off ${r.name} now?`)) {
      await executeControlCommand('cancel', { relayId: r.id });
    }
  }

  async function resetLockout() {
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
    if (!checkLocalWifiBeforeAction('Grant Extra Time')) return;
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Strict Admin Only: Yash_Gajjar must grant temporary extra time', 'error');
      return;
    }
    const clampedMins = Math.max(1, Math.min(720, Math.round(minutes)));
    const reason = (customReason || document.getElementById('inputExtraReason')?.value || 'Out of Battery Emergency').trim();
    const hoursStr = (clampedMins / 60).toFixed(clampedMins % 60 === 0 ? 1 : 2);

    const bankSeconds = clampedMins * 60;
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
    if (pSel) pSel.value = state.cloudProvider || 'mqtt';
    if (mInput) mInput.value = state.mqttTopicPrefix || 'cyberrelay/yash_gajjar_8266';
    if (hInput) hInput.value = state.firebaseHost;
    if (aInput) aInput.value = state.firebaseAuth;
    if (eInput) eInput.value = state.espHost;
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
    if (espHost) {
      state.espHost = espHost;
      localStorage.setItem('cyberrelay_esp_host', espHost);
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
    renderSettingsRelayCards();
    updateRelayChannelHeader();
    renderAcknowledgeView();
    renderLiveConsole();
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
      btnStart.style.display = isRunningExtra ? 'none' : 'inline-flex';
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
    const target = (size === '4x6') ? '4x6' : '4x4';
    state.widgetSize = target;
    try { localStorage.setItem('cyberrelay_widget_size', target); } catch (e) {}
    const sel = document.getElementById('widgetSizeSelect');
    if (sel) sel.value = target;
    update4x4WidgetUI();
    if (!silent) {
      toast(`Widget layout switched to ${target.toUpperCase()} Grid`, 'info');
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
    const espA = Number(esp.espAmps || 0.15).toFixed(3);
    const espMa = Number(esp.espMilliAmps || 150).toFixed(0);
    const espStr = `${espV}V / ${espMa}mA`;
    const espSub = `${espA}A • ${Number(esp.espWatts || 0.50).toFixed(2)}W`;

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
      cells = [{ l: 'ESP8266 V / mA', v: espStr, s: espSub }, cells[0], cells[2], cells[3]];
    } else if (m === 'power_va') {
      cells = [cells[3], cells[0], { l: 'ESP8266 V / mA', v: espStr, s: espSub }, { l: 'RELAY & D2', v: hwStr, s: hwSub }];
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

    if (window.AndroidNative && typeof window.AndroidNative.syncWidgetData === 'function') {
      try {
        window.AndroidNative.syncWidgetData(m, cells[0].l, cells[0].v, cells[0].s, extraStr, olaStr, pwrStr);
      } catch (e) {}
    }

    // Show/update 4x6 Extended Cells (#w4Cell5 & #w4Cell6)
    const is4x6 = (state.widgetSize === '4x6');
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

    // ESP8266 NodeMCU Own Board Volts & Amps (Req 6)
    const esp = state.espPower || {};
    const espVin = parseFloat(esp.vinVolts !== undefined ? esp.vinVolts : 5.0);
    const espCore = parseFloat(esp.coreVolts !== undefined ? esp.coreVolts : 3.3);
    const espMa = parseFloat(esp.espMilliAmps !== undefined ? esp.espMilliAmps : 150);
    const espA = parseFloat(esp.espAmps !== undefined ? esp.espAmps : (espMa / 1000.0));
    const espW = parseFloat(esp.espWatts !== undefined ? esp.espWatts : (espCore * espA));

    const elEspV = document.getElementById('espCoreVoltsVal');
    const elEspVin = document.getElementById('espVinLabel');
    const elEspA = document.getElementById('espAmpsVal');
    const elEspMa = document.getElementById('espMaLabel');
    const elEspW = document.getElementById('espWattsVal');
    const elEspFormula = document.getElementById('espBoardPowerFormula');
    if (elEspV) elEspV.textContent = espCore.toFixed(2);
    if (elEspVin) elEspVin.textContent = `${espVin.toFixed(2)}V USB VIN Rail`;
    if (elEspA) elEspA.textContent = espA.toFixed(3);
    if (elEspMa) elEspMa.textContent = `${espMa.toFixed(0)} mA (MCU + Wi-Fi)`;
    if (elEspW) elEspW.textContent = espW.toFixed(2);
    if (elEspFormula) {
      elEspFormula.textContent = `🧠 ESP8266 Chip Supply: ${espCore.toFixed(2)} V Core (${espVin.toFixed(2)}V VIN) × ${espA.toFixed(3)} A (${espMa.toFixed(0)} mA) = ${espW.toFixed(2)} W`;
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
      if (state.connected) {
        pill.className = 'status-pill online conn-status-pill pill-connected';
        text.textContent = state.connectionMode === 'cloud'
          ? (mqttState.connected ? 'Cloud MQTT OK' : 'Firebase OK')
          : 'ESP AP OK';
      } else {
        pill.className = 'status-pill offline conn-status-pill pill-offline';
        text.textContent = state.connectionMode === 'cloud' ? 'Cloud Wait...' : 'AP Offline';
      }
    }
    updateConnectionModeButtons();
  }

  function updateOperationalState() {
    const badge = document.getElementById('sysStateBadge') || document.getElementById('modeBadge');
    const modeText = document.getElementById('sysStateText') || document.getElementById('modeText');
    if (badge) {
      badge.className = 'state-badge ' + (state.system.mode === 'RELAY_ON' ? 'badge-active' : (state.system.mode === 'LOCKOUT' ? 'badge-blue-cooldown' : 'badge-idle'));
    }
    if (modeText) {
      if (state.system.mode === 'RELAY_ON') {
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
      timeBanner.style.display = (state.connected && !state.system.timeSynced) ? 'flex' : 'none';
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

    // Suspicious Activity 30s Siren Warning Banner (Req 4)
    const sirenBanner = document.getElementById('sirenAlertBanner');
    const sirenText = document.getElementById('sirenAlertText');
    if (sirenBanner) {
      if (state.system.sirenActive || state.system.tamperAlert) {
        sirenBanner.style.display = 'flex';
        if (sirenText && state.system.sirenRemainingSec !== undefined) {
          sirenText.textContent = `Suspicious touch detected on D2 during cooldown! 30-second siren active & alert sent to all phones (${state.system.sirenRemainingSec}s left).`;
        }
      } else {
        sirenBanner.style.display = 'none';
      }
    }
  }

  function updateUserProfile() {
    const nameEl = document.getElementById('profileUsername');
    const roleEl = document.getElementById('profileRole');
    const avatarEl = document.getElementById('profileAvatar');
    if (!state.currentUser) return;
    if (nameEl) nameEl.textContent = state.currentUser.username;
    if (roleEl) roleEl.textContent = state.currentUser.role;
    if (avatarEl) avatarEl.textContent = (state.currentUser.username || 'U')[0].toUpperCase();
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
    if (!state.currentUser || state.currentUser.role !== 'admin') {
      toast('Only Admin (Yash_Gajjar) can issue User OTPs', 'error');
      return;
    }
    const targetUser = document.getElementById('selectAdminOtpUser')?.value || 'Mahi_Gajjar';
    const code = String(Math.floor(100000 + Math.random() * 900000));
    const expiresAt = Date.now() + 300000;
    try {
      localStorage.setItem(`cyberrelay_admin_otp_${targetUser.toLowerCase()}`, JSON.stringify({ code, expiresAt }));
    } catch (e) {}

    const disp = document.getElementById('adminIssuedOtpDisplay');
    const meta = document.getElementById('adminIssuedOtpMeta');
    if (disp) disp.textContent = code;
    if (meta) meta.textContent = `Issued for ${targetUser} (valid 5 min) — User enters this code back in OTP popup.`;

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
    const mode = r.mode || state.system.mode;
    let total = 1, rem = 0, strokeColor = 'url(#blueGlow)';

    if (bulbEl) {
      bulbEl.classList.remove('bulb-charging-active', 'bulb-cooldown', 'bulb-ready', 'bulb-on');
    }

    if (mode === 'RELAY_ON') {
      total = r.totalOnSec || state.system.totalOnSec || (state.config.onHours * 3600) || 1;
      rem = r.onRemainingSec !== undefined ? r.onRemainingSec : state.system.onRemainingSec;
      strokeColor = 'url(#amberGlow)';
      if (countLabel) countLabel.textContent = state.system.isExtraTimeSession ? 'EXTRA TIME ACTIVE (BATTERY GRANT)' : `RELAY ON TIMER (${(r.onHours || 7.0).toFixed(1)}h)`;
      if (countSub) countSub.textContent = 'Relay energized. Turns OFF automatically at 0 & starts cooldown countdown.';
      if (bulbEl) bulbEl.classList.add('bulb-charging-active', 'bulb-on');
      if (clockEl) clockEl.classList.remove('clock-blue');
    } else if (mode === 'LOCKOUT') {
      // User Requirement: Days countdown timer (blue color)
      total = r.totalLockoutSec || state.system.totalLockoutSec || (state.config.lockoutDays * 86400) || 1;
      rem = r.lockoutRemainingSec !== undefined ? r.lockoutRemainingSec : state.system.lockoutRemainingSec;
      strokeColor = 'url(#blueGlow)';
      if (countLabel) countLabel.textContent = `DAYS COOLDOWN TIMER (BLUE)`;
      if (countSub) countSub.textContent = 'Schedule locked until Sunday. (Unauthorized D2 touch triggers 30s alarm & alerts all phones).';
      if (bulbEl) bulbEl.classList.add('bulb-cooldown');
      if (clockEl) clockEl.classList.add('clock-blue');
    } else {
      // Cooldown ended: Start button of relay turns GREEN!
      total = (r.onHours || state.config.onHours || 7.0) * 3600;
      rem = 0;
      strokeColor = 'url(#emeraldGlow)';
      if (countLabel) countLabel.textContent = 'COOLDOWN ENDED - READY';
      if (countSub) countSub.textContent = `Ready! 1 click on D2 touch switch or GREEN button turns Relay ON for ${(r.onHours || 7.0).toFixed(1)} hours.`;
      if (bulbEl) bulbEl.classList.add('bulb-ready');
      if (clockEl) clockEl.classList.remove('clock-blue');
    }

    if (progressCircle) {
      const GAUGE_CIRCUMFERENCE = 2 * Math.PI * 110; // Exactly 691.15 px for r=110
      const ratio = total > 0 ? Math.max(0, Math.min(1, rem / total)) : 0;
      const offset = (mode === 'IDLE') ? 0 : (GAUGE_CIRCUMFERENCE * (1 - ratio));
      progressCircle.style.strokeDashoffset = offset;
      progressCircle.style.stroke = strokeColor;
    }

    if (mode === 'IDLE') {
      const chargeSec = (r.onHours || state.config.onHours || 7.0) * 3600;
      updateClock(chargeSec);
    } else {
      updateClock(rem);
    }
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

  function updateActionButtons() {
    const btnTrigger = document.getElementById('btnManualTrigger');
    const btnVirtual = document.getElementById('btnVirtualTouchStart');
    const virtualText = document.getElementById('virtualTouchBtnText');
    const btnCancel = document.getElementById('btnCancelCycle');
    const btnReset = document.getElementById('btnResetLockout');
    const trgText = document.getElementById('triggerBtnText');
    const btnToggle = document.getElementById('btnDirectToggle');
    const toggleText = document.getElementById('directToggleText');

    const role = state.currentUser ? state.currentUser.role : 'guest_analytics';
    const r = getSelectedRelay();
    const isRelayOn = r.relayActive || r.mode === 'RELAY_ON';
    const isLockout = r.mode === 'LOCKOUT';
    const hasExtraBank = (state.extraBank && (state.extraBank.remainingSec || 0) > 0);

    // Virtual D2 Touch Option 2 Fallback Button (Req 4)
    if (btnVirtual) {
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
        btnVirtual.className = 'glass-button btn-green-start';
        if (virtualText) virtualText.textContent = '👆 App Touch: Start Banked Extra Time';
      } else if (isLockout) {
        btnVirtual.disabled = true;
        btnVirtual.className = 'glass-button btn-locked';
        if (virtualText) virtualText.textContent = '🔒 Locked Until Cooldown Ends';
      } else {
        btnVirtual.disabled = false;
        btnVirtual.className = 'glass-button btn-green-start';
        if (virtualText) virtualText.textContent = `👆 App Start (D2 Touch Fallback)`;
      }
    }

    // Primary Charging Button
    if (btnTrigger) {
      if (role === 'guest_analytics') {
        btnTrigger.disabled = true;
        btnTrigger.className = 'glass-button btn-accent btn-locked';
        if (trgText) trgText.textContent = 'Controls Disabled (Guest Mode)';
      } else if (isRelayOn) {
        // Relay OFF Timer running: button allows emergency / touch cutoff
        btnTrigger.disabled = false;
        btnTrigger.className = 'glass-button btn-danger';
        if (trgText) trgText.textContent = '🛑 TURN OFF RELAY (Touch D2 / Click)';
      } else if (isLockout) {
        // Days cooldown running: button is strictly DISABLED
        btnTrigger.disabled = true;
        btnTrigger.className = 'glass-button btn-accent btn-locked';
        if (trgText) trgText.textContent = '🔒 Locked (Days Cooldown in Progress)';
      } else if (role === 'guarded_operator' && hasExtraBank) {
        btnTrigger.disabled = false;
        btnTrigger.className = 'glass-button btn-green-start';
        if (trgText) trgText.textContent = '⚡ Start Extra Time Bank';
      } else if (role === 'guarded_operator') {
        btnTrigger.disabled = false;
        btnTrigger.className = 'glass-button btn-green-start';
        if (trgText) trgText.textContent = '⚡ Start Relay Cycle Now';
      } else {
        // Cooldown finished: Start button turns VIBRANT GREEN!
        btnTrigger.disabled = false;
        btnTrigger.className = 'glass-button btn-green-start';
        if (trgText) trgText.textContent = `⚡ START RELAY (${(r.onHours || 7.0).toFixed(0)} HOURS)`;
      }
    }

    if (btnCancel) {
      btnCancel.disabled = (role === 'guest_analytics') || !isRelayOn;
    }

    if (btnReset) {
      btnReset.disabled = (role !== 'admin') || !isLockout;
      btnReset.title = isLockout ? "Admin: Skip Days Cooldown" : "Lockout not active";
    }

    if (btnToggle && toggleText) {
      if (isRelayOn) {
        btnToggle.className = 'glass-button btn-power-toggle is-active btn-danger';
        toggleText.textContent = '🛑 Turn Relay OFF';
        btnToggle.disabled = (role === 'guest_analytics');
      } else if (isLockout) {
        btnToggle.className = 'glass-button btn-power-toggle btn-locked';
        toggleText.textContent = '🔒 Locked (Days Cooldown)';
        btnToggle.disabled = (role !== 'admin');
      } else {
        btnToggle.className = 'glass-button btn-power-toggle btn-green-start';
        toggleText.textContent = `⚡ Start Relay (${(r.onHours || 8.0).toFixed(0)}h)`;
        btnToggle.disabled = (role === 'guest_analytics');
      }
    }
  }

  async function silenceSiren() {
    toast('Silencing 30-second suspicious activity siren...', 'info');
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
    fetchStatus,
    dismissAdminApprovalModal,
    submitAdminApproval,
    rejectAdminApproval,
    cancelWaitingRequest,
    onTimerInput,
    saveTimers,
    openCloudConfigModal,
    closeCloudConfigModal,
    saveCloudSettings,
    testCloudConnection,
    testLocalConnection,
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
});

</script>
</body>

</html>)rawliteral";
