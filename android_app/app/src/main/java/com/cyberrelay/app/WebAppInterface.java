package com.cyberrelay.app;

import android.content.Context;
import android.content.SharedPreferences;
import android.os.Build;
import android.os.VibrationEffect;
import android.os.Vibrator;
import android.webkit.JavascriptInterface;
import android.widget.Toast;

public class WebAppInterface {
    private static final String PREF_NAME = "cyberrelay_app_prefs";
    private static final String KEY_LOGGED_IN = "is_logged_in";
    private static final String KEY_USERNAME = "session_username";
    private static final String KEY_ROLE = "session_role";
    private static final String KEY_TOKEN = "session_token";
    private static final String KEY_USERS_JSON = "saved_users_json";
    private static final String KEY_FIREBASE_HOST = "firebase_host";
    private static final String KEY_FIREBASE_AUTH = "firebase_auth";
    private static final String KEY_ESP_HOST = "esp_host";

    private final Context context;
    private final SharedPreferences prefs;

    public WebAppInterface(Context context) {
        this.context = context;
        this.prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
    }

    @JavascriptInterface
    public void showToast(final String message) {
        if (message != null && !message.isEmpty()) {
            CyberNetHelper.runMain(() -> Toast.makeText(context, message, Toast.LENGTH_SHORT).show());
        }
    }

    @JavascriptInterface
    public void vibrateAlert(int milliseconds) {
        int duration = (milliseconds > 0 && milliseconds <= 2000) ? milliseconds : 200;
        try {
            Vibrator vibrator = (Vibrator) context.getSystemService(Context.VIBRATOR_SERVICE);
            if (vibrator != null && vibrator.hasVibrator()) {
                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                    vibrator.vibrate(VibrationEffect.createOneShot(duration, VibrationEffect.DEFAULT_AMPLITUDE));
                } else {
                    vibrator.vibrate(duration);
                }
            }
        } catch (Exception ignored) {
        }
    }

    @JavascriptInterface
    public void vibrateAlert() {
        vibrateAlert(200);
    }

    @JavascriptInterface
    public String getPlatform() {
        return "ANDROID_NATIVE";
    }

    @JavascriptInterface
    public boolean isNativeApp() {
        return true;
    }

    /**
     * Store User Session Permanently onto Phone Storage (Forever until explicit logout)
     */
    @JavascriptInterface
    public boolean saveSession(String username, String role, String token) {
        try {
            SharedPreferences.Editor editor = prefs.edit();
            editor.putBoolean(KEY_LOGGED_IN, true);
            editor.putString(KEY_USERNAME, username != null ? username : "");
            editor.putString(KEY_ROLE, role != null ? role : "");
            editor.putString(KEY_TOKEN, token != null ? token : "");
            editor.putLong("session_saved_timestamp", System.currentTimeMillis());
            return editor.commit();
        } catch (Exception e) {
            return false;
        }
    }

    /**
     * Retrieve the permanently stored session JSON string
     */
    @JavascriptInterface
    public String getSession() {
        try {
            boolean isLoggedIn = prefs.getBoolean(KEY_LOGGED_IN, false);
            if (!isLoggedIn) {
                return "{}";
            }
            String username = prefs.getString(KEY_USERNAME, "");
            String role = prefs.getString(KEY_ROLE, "");
            String token = prefs.getString(KEY_TOKEN, "");
            long timestamp = prefs.getLong("session_saved_timestamp", 0);

            // Return clean JSON
            return "{\"isLoggedIn\":true,\"username\":\"" + escapeJson(username) +
                   "\",\"role\":\"" + escapeJson(role) +
                   "\",\"token\":\"" + escapeJson(token) +
                   "\",\"timestamp\":" + timestamp + "}";
        } catch (Exception e) {
            return "{}";
        }
    }

    /**
     * Clear the stored session on logout
     */
    @JavascriptInterface
    public boolean clearSession() {
        try {
            SharedPreferences.Editor editor = prefs.edit();
            editor.remove(KEY_LOGGED_IN);
            editor.remove(KEY_USERNAME);
            editor.remove(KEY_ROLE);
            editor.remove(KEY_TOKEN);
            editor.remove("session_saved_timestamp");
            return editor.commit();
        } catch (Exception e) {
            return false;
        }
    }

    /**
     * Save user accounts registered on phone
     */
    @JavascriptInterface
    public boolean saveUsersJson(String usersJson) {
        try {
            return prefs.edit().putString(KEY_USERS_JSON, usersJson).commit();
        } catch (Exception e) {
            return false;
        }
    }

    /**
     * Get user accounts registered on phone
     */
    @JavascriptInterface
    public String getUsersJson() {
        return prefs.getString(KEY_USERS_JSON, "[]");
    }

    /**
     * Save custom Firebase Configuration into Phone Preferences
     */
    @JavascriptInterface
    public boolean saveFirebaseConfig(String host, String auth) {
        try {
            SharedPreferences.Editor editor = prefs.edit();
            editor.putString(KEY_FIREBASE_HOST, host != null ? host.trim() : "");
            editor.putString(KEY_FIREBASE_AUTH, auth != null ? auth.trim() : "");
            return editor.commit();
        } catch (Exception e) {
            return false;
        }
    }

    /**
     * Retrieve saved Firebase Configuration
     */
    @JavascriptInterface
    public String getFirebaseConfig() {
        String host = prefs.getString(KEY_FIREBASE_HOST, "");
        String auth = prefs.getString(KEY_FIREBASE_AUTH, "");
        return "{\"host\":\"" + escapeJson(host) + "\",\"auth\":\"" + escapeJson(auth) + "\"}";
    }

    /**
     * Save custom ESP Host IP (e.g., http://192.168.4.1 or custom local IP)
     */
    @JavascriptInterface
    public boolean saveEspHost(String host) {
        try {
            return prefs.edit().putString(KEY_ESP_HOST, host != null ? host.trim() : "").commit();
        } catch (Exception e) {
            return false;
        }
    }

    @JavascriptInterface
    public String getEspHost() {
        return prefs.getString(KEY_ESP_HOST, "http://192.168.4.1");
    }

    /**
     * Sync live telemetry & selected metric to Android 1x2 + 4x4/4x6 Home Screen Widgets (offloads IPC to BG thread!)
     */
    @JavascriptInterface
    public void syncWidgetData(final String metric, final String primaryLabel, final String primaryValue,
                               final String primarySub, final String extraBank, final String olaEnergy, final String hwStatus) {
        syncWidgetDataFull(metric, primaryLabel, primaryValue, primarySub, extraBank, olaEnergy, hwStatus, "", false, "");
    }

    @JavascriptInterface
    public void syncWidgetDataFull(final String metric, final String primaryLabel, final String primaryValue,
                                   final String primarySub, final String extraBank, final String olaEnergy, final String hwStatus,
                                   final String mode, final boolean sirenActive, final String connSource) {
        CyberNetHelper.runBg(() -> {
            try {
                prefs.edit()
                    .putString("widget_metric", metric != null ? metric : "all_4x4")
                    .putString("widget_primary_label", primaryLabel != null ? primaryLabel : "COUNTDOWN")
                    .putString("widget_primary_value", primaryValue != null ? primaryValue : "00:00:00")
                    .putString("widget_primary_sub", primarySub != null ? primarySub : "Ready")
                    .putString("widget_extra_bank", extraBank != null ? extraBank : "0.0 hrs")
                    .putString("widget_ola_energy", olaEnergy != null ? olaEnergy : "7.0 hrs/wk")
                    .putString("widget_hw_status", hwStatus != null ? hwStatus : "0.0 W")
                    .putString("widget_mode", mode != null ? mode : "LOCKOUT")
                    .putBoolean("widget_siren", sirenActive)
                    .putString("widget_conn_source", connSource != null ? connSource : "OFFLINE")
                    .apply();
                CyberRelayWidgetProvider.refreshAllWidgetTypes(context);
            } catch (Exception ignored) {
            }
        });
    }

    @JavascriptInterface
    public void syncWidgetDataV2(final String metric, final String primaryLabel, final String primaryValue,
                                 final String primarySub, final String extraBank, final String olaEnergy,
                                 final String hwStatus, final String espTotalWh, final String mode,
                                 final boolean sirenActive, final String connSource) {
        CyberNetHelper.runBg(() -> {
            try {
                prefs.edit()
                    .putString("widget_metric", metric != null ? metric : "all_4x4")
                    .putString("widget_primary_label", primaryLabel != null ? primaryLabel : "COUNTDOWN")
                    .putString("widget_primary_value", primaryValue != null ? primaryValue : "00:00:00")
                    .putString("widget_primary_sub", primarySub != null ? primarySub : "Ready")
                    .putString("widget_extra_bank", extraBank != null ? extraBank : "0.0 hrs")
                    .putString("widget_ola_energy", olaEnergy != null ? olaEnergy : "7.0 hrs/wk")
                    .putString("widget_hw_status", hwStatus != null ? hwStatus : "0.0 W")
                    .putString("widget_esp_total_wh", espTotalWh != null ? espTotalWh : "0.000 Wh")
                    .putString("widget_mode", mode != null ? mode : "IDLE")
                    .putBoolean("widget_siren", sirenActive)
                    .putString("widget_conn_source", connSource != null ? connSource : "OFFLINE")
                    .apply();
                CyberRelayWidgetProvider.refreshAllWidgetTypes(context);
            } catch (Exception ignored) {
            }
        });
    }

    @JavascriptInterface
    public boolean saveWidgetConfig(final String jsonStr) {
        try {
            org.json.JSONObject obj = new org.json.JSONObject(jsonStr != null ? jsonStr : "{}");
            prefs.edit()
                .putString("wcfg_title", obj.optString("title", "CYBER-RELAY EV RTOS"))
                .putBoolean("wcfg_show_start", obj.optBoolean("showStart", true))
                .putBoolean("wcfg_show_sync", obj.optBoolean("showSync", true))
                .putBoolean("wcfg_show_silence", obj.optBoolean("showSilence", true))
                .putString("wcfg_preferred_type", obj.optString("preferredType", "4x4"))
                .apply();
            CyberRelayWidgetProvider.refreshAllWidgetTypes(context);
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    @JavascriptInterface
    public boolean requestPinWidget(final String widgetType) {
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.O) return false;
        try {
            android.appwidget.AppWidgetManager mgr = android.appwidget.AppWidgetManager.getInstance(context);
            if (mgr == null || !mgr.isRequestPinAppWidgetSupported()) return false;
            Class<?> cls = CyberRelayWidgetProvider.class;
            if ("1x1".equals(widgetType)) cls = CyberRelayPowerWidgetProvider.class;
            else if ("1x2".equals(widgetType)) cls = CyberRelayCompactWidgetProvider.class;
            else if ("2x2".equals(widgetType)) cls = CyberRelayMeterWidgetProvider.class;
            android.content.ComponentName provider = new android.content.ComponentName(context, cls);
            return mgr.requestPinAppWidget(provider, null, null);
        } catch (Exception e) {
            return false;
        }
    }

    @JavascriptInterface
    public void saveVercelUrl(String url) {
        if (url != null) {
            prefs.edit().putString("vercel_url", url.trim().replaceAll("/+$", "")).apply();
        }
    }

    /**
     * Trigger Native Android Phone Push Notification in Status Bar (Req 4)
     */
    @JavascriptInterface
    public void showLocalNotification(String title, String body) {
        try {
            android.app.NotificationManager nm = (android.app.NotificationManager)
                    context.getSystemService(Context.NOTIFICATION_SERVICE);
            if (nm == null) return;
            String channelId = "cyberrelay_alerts";
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                android.app.NotificationChannel ch = new android.app.NotificationChannel(
                        channelId, "CyberRelay EV Alerts", android.app.NotificationManager.IMPORTANCE_HIGH);
                ch.enableVibration(true);
                ch.enableLights(true);
                nm.createNotificationChannel(ch);
            }
            android.content.Intent intent = new android.content.Intent(context, MainActivity.class);
            intent.setFlags(android.content.Intent.FLAG_ACTIVITY_NEW_TASK | android.content.Intent.FLAG_ACTIVITY_CLEAR_TOP);
            int flags = android.app.PendingIntent.FLAG_UPDATE_CURRENT;
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
                flags |= android.app.PendingIntent.FLAG_IMMUTABLE;
            }
            android.app.PendingIntent pi = android.app.PendingIntent.getActivity(context, 0, intent, flags);
            android.app.Notification.Builder builder = (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O)
                    ? new android.app.Notification.Builder(context, channelId)
                    : new android.app.Notification.Builder(context);
            builder.setContentTitle(title != null ? title : "CyberRelay RTOS")
                    .setContentText(body != null ? body : "Telemetry update")
                    .setStyle(new android.app.Notification.BigTextStyle().bigText(body != null ? body : "Telemetry update"))
                    .setSmallIcon(R.drawable.ic_launcher)
                    .setContentIntent(pi)
                    .setAutoCancel(true);
            if (Build.VERSION.SDK_INT < Build.VERSION_CODES.O) {
                builder.setPriority(android.app.Notification.PRIORITY_HIGH);
            }
            nm.notify((int) ((System.currentTimeMillis() / 10) & 0x7FFFFFFF), builder.build());
        } catch (Exception ignored) {
        }
    }

    @JavascriptInterface
    public boolean requestNotificationPermission() {
        try {
            if (context instanceof android.app.Activity) {
                MainActivity.ensureNotificationPermission((android.app.Activity) context);
            }
            if (Build.VERSION.SDK_INT >= 33) {
                return context.checkSelfPermission(android.Manifest.permission.POST_NOTIFICATIONS)
                        == android.content.pm.PackageManager.PERMISSION_GRANTED;
            }
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    @JavascriptInterface
    public boolean bindToLocalWifi(boolean bindLocal) {
        return MainActivity.bindProcessToWifi(context, bindLocal);
    }

    @JavascriptInterface
    public void saveNtfyTopic(String topic) {
        if (topic != null && !topic.trim().isEmpty()) {
            prefs.edit().putString("ntfy_topic", topic.trim()).apply();
        }
    }

    private String escapeJson(String s) {
        if (s == null) return "";
        return s.replace("\\", "\\\\")
                .replace("\"", "\\\"")
                .replace("\n", "\\n")
                .replace("\r", "\\r");
    }
}
