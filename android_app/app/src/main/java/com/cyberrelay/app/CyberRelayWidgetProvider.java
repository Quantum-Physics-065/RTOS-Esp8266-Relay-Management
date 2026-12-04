package com.cyberrelay.app;

import android.app.PendingIntent;
import android.appwidget.AppWidgetManager;
import android.appwidget.AppWidgetProvider;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Color;
import android.net.Network;
import android.os.Build;
import android.view.View;
import android.widget.RemoteViews;
import org.json.JSONObject;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.Locale;

/**
 * Native Android 4x4 / 4x6 Home Screen EV Control Widget.
 * Executes all network I/O on background worker threads via goAsync() + CyberNetHelper.
 */
public class CyberRelayWidgetProvider extends AppWidgetProvider {
    private static final String PREF_NAME = "cyberrelay_app_prefs";
    public static final String ACTION_WIDGET_SYNC = "com.cyberrelay.app.ACTION_WIDGET_SYNC";
    public static final String ACTION_WIDGET_TOUCH = "com.cyberrelay.app.ACTION_WIDGET_TOUCH";
    public static final String ACTION_WIDGET_SILENCE = "com.cyberrelay.app.ACTION_WIDGET_SILENCE";

    @Override
    public void onUpdate(Context context, AppWidgetManager appWidgetManager, int[] appWidgetIds) {
        for (int appWidgetId : appWidgetIds) {
            updateWidgetView(context, appWidgetManager, appWidgetId);
        }
        syncFromEspInBackground(context);
    }

    @Override
    public void onReceive(final Context context, Intent intent) {
        super.onReceive(context, intent);
        final String act = intent != null ? intent.getAction() : "";
        if (ACTION_WIDGET_SYNC.equals(act) || ACTION_WIDGET_TOUCH.equals(act) || ACTION_WIDGET_SILENCE.equals(act)) {
            final PendingResult pending = goAsync();
            CyberNetHelper.runBg(() -> {
                try {
                    SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
                    String host = prefs.getString("esp_host", "http://192.168.4.1").replaceAll("/+$", "");
                    Network wifiNet = CyberNetHelper.findWifiNetwork(context);

                    if (ACTION_WIDGET_TOUCH.equals(act) || ACTION_WIDGET_SILENCE.equals(act)) {
                        String payload = ACTION_WIDGET_SILENCE.equals(act)
                                ? "{\"action\":\"silence_siren\",\"userRole\":\"admin\",\"requestedBy\":\"WIDGET_4x4\"}"
                                : "{\"action\":\"virtual_touch\",\"userRole\":\"admin\",\"requestedBy\":\"WIDGET_4x4\"}";
                        postEspOrCloudCommand(context, prefs, host, wifiNet, payload);
                        Thread.sleep(150);
                    }
                    syncAnyChannelAndSave(context, prefs);
                } catch (Exception ignored) {
                } finally {
                    refreshAllWidgetTypes(context);
                    pending.finish();
                }
            });
        }
    }

    /**
     * Post a command to Local AP first; if unreachable, fall back to Vercel Cloud API / Firebase.
     */
    private static boolean postEspOrCloudCommand(Context context, SharedPreferences prefs, String host, Network wifiNet, String payload) {
        if (postEspControl(host, wifiNet, payload)) {
            return true;
        }
        String vercelUrl = prefs.getString("vercel_url", "").trim().replaceAll("/+$", "");
        if (!vercelUrl.isEmpty()) {
            Network inet = CyberNetHelper.findInternetNetwork(context);
            if (postJsonUrl(vercelUrl + "/api/command", inet, payload)) {
                return true;
            }
        }
        return false;
    }

    public static void sendToggleCommandAndSync(Context context, SharedPreferences prefs) {
        String host = prefs.getString("esp_host", "http://192.168.4.1").replaceAll("/+$", "");
        Network wifiNet = CyberNetHelper.findWifiNetwork(context);
        String payload = "{\"action\":\"virtual_touch\",\"userRole\":\"admin\",\"requestedBy\":\"WIDGET\"}";
        postEspOrCloudCommand(context, prefs, host, wifiNet, payload);
        try {
            Thread.sleep(160);
        } catch (InterruptedException ignored) {
        }
        syncAnyChannelAndSave(context, prefs);
    }

    private static boolean postEspControl(String host, Network wifiNet, String payload) {
        return postJsonUrl(host + "/api/control", wifiNet, payload);
    }

    private static boolean postJsonUrl(String fullUrl, Network net, String payload) {
        HttpURLConnection conn = null;
        try {
            URL url = new URL(fullUrl);
            conn = (net != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP)
                    ? (HttpURLConnection) net.openConnection(url)
                    : (HttpURLConnection) url.openConnection();
            conn.setRequestMethod("POST");
            conn.setConnectTimeout(2000);
            conn.setReadTimeout(2200);
            conn.setDoOutput(true);
            conn.setRequestProperty("Content-Type", "application/json");
            try (OutputStream os = conn.getOutputStream()) {
                os.write(payload.getBytes("UTF-8"));
            }
            int code = conn.getResponseCode();
            return code >= 200 && code < 300;
        } catch (Exception ignored) {
            return false;
        } finally {
            if (conn != null) conn.disconnect();
        }
    }

    public static void refreshAllWidgetTypes(final Context context) {
        CyberNetHelper.runWidget(() -> {
            refreshAllWidgets(context);
            CyberRelayCompactWidgetProvider.refreshAllWidgets(context);
            CyberRelayPowerWidgetProvider.refreshAllWidgets(context);
            CyberRelayMeterWidgetProvider.refreshAllWidgets(context);
        });
    }

    public static void syncFromEspInBackground(final Context context) {
        CyberNetHelper.runBg(() -> {
            try {
                SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
                if (syncAnyChannelAndSave(context, prefs)) {
                    refreshAllWidgetTypes(context);
                }
            } catch (Exception ignored) {
            }
        });
    }

    public static boolean syncAnyChannelAndSave(Context context, SharedPreferences prefs) {
        String host = prefs.getString("esp_host", "http://192.168.4.1").replaceAll("/+$", "");
        Network wifiNet = CyberNetHelper.findWifiNetwork(context);
        if (fetchStatusAndSave(prefs, host + "/api/status", wifiNet, "AP LIVE")) {
            return true;
        }
        String fbHost = prefs.getString("firebase_host", "cyber-relay-rtos-default-rtdb.firebaseio.com").trim();
        String fbAuth = prefs.getString("firebase_auth", "").trim();
        if (!fbHost.isEmpty()) {
            String fbUrl = "https://" + fbHost + "/esp8266_relay/telemetry.json" + (fbAuth.isEmpty() ? "" : ("?auth=" + fbAuth));
            Network net = CyberNetHelper.findInternetNetwork(context);
            return fetchStatusAndSave(prefs, fbUrl, net, "CLOUD");
        }
        return false;
    }

    public static boolean fetchStatusAndSave(SharedPreferences prefs, String fullUrl, Network net, String connLabel) {
        HttpURLConnection conn = null;
        try {
            URL url = new URL(fullUrl);
            conn = (net != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP)
                    ? (HttpURLConnection) net.openConnection(url)
                    : (HttpURLConnection) url.openConnection();
            conn.setRequestMethod("GET");
            conn.setConnectTimeout(1800);
            conn.setReadTimeout(1800);
            if (conn.getResponseCode() != 200) return false;

            BufferedReader br = new BufferedReader(new InputStreamReader(conn.getInputStream(), "UTF-8"));
            StringBuilder sb = new StringBuilder();
            String line;
            while ((line = br.readLine()) != null) sb.append(line);
            br.close();

            String raw = sb.toString();
            if (raw.isEmpty() || "null".equals(raw)) return false;

            JSONObject data = new JSONObject(raw);
            String mode = data.optString("mode", "LOCKOUT");
            boolean relayActive = data.optBoolean("relayActive", false);
            boolean siren = data.optBoolean("sirenActive", false);
            long remSec = "RELAY_ON".equals(mode)
                    ? data.optLong("onRemainingSec", 0)
                    : data.optLong("lockoutRemainingSec", 0);
            long extraSec = data.optLong("extraTimeRemainingSec", 0);

            JSONObject pwr = data.optJSONObject("powerMetrics");
            double watts = pwr != null ? pwr.optDouble("wattsW", 0.0) : 0.0;
            JSONObject espPwr = data.optJSONObject("espPower");
            double espTotalWh = espPwr != null ? espPwr.optDouble("espTotalWh", 0.0) : 0.0;
            JSONObject ev = data.optJSONObject("evEnergy");
            double weekHrs = ev != null ? ev.optDouble("totalWeekHours", 7.0) : 7.0;

            String clock = formatHMS(remSec);
            String label = siren ? "TOUCH ALARM"
                    : ("RELAY_ON".equals(mode) ? "CHARGING ON"
                    : ("IDLE".equals(mode) ? "READY TO CHARGE" : "COOLDOWN"));
            String sub = siren ? "10s Siren Active!"
                    : (relayActive ? String.format(Locale.US, "%.0fW Active", watts)
                    : data.optString("scheduleNote", connLabel + " Synced"));

            prefs.edit()
                    .putString("widget_primary_label", label)
                    .putString("widget_primary_value", clock)
                    .putString("widget_primary_sub", sub)
                    .putString("widget_extra_bank", String.format(Locale.US, "%.1f hrs", extraSec / 3600.0))
                    .putString("widget_ola_energy", String.format(Locale.US, "%.1f hrs/wk", weekHrs))
                    .putString("widget_hw_status", String.format(Locale.US, "%.1f W", watts))
                    .putString("widget_esp_total_wh", String.format(Locale.US, "%.3f Wh", espTotalWh))
                    .putString("widget_mode", mode)
                    .putBoolean("widget_siren", siren)
                    .putString("widget_conn_source", connLabel)
                    .apply();
            return true;
        } catch (Exception ignored) {
            return false;
        } finally {
            if (conn != null) conn.disconnect();
        }
    }

    private static String formatHMS(long sec) {
        if (sec < 0) sec = 0;
        long d = sec / 86400;
        long h = (sec % 86400) / 3600;
        long m = (sec % 3600) / 60;
        long s = sec % 60;
        if (d > 0) return String.format(Locale.US, "%dd %02d:%02d:%02d", d, h, m, s);
        return String.format(Locale.US, "%02d:%02d:%02d", h, m, s);
    }

    public static void refreshAllWidgets(Context context) {
        try {
            AppWidgetManager manager = AppWidgetManager.getInstance(context);
            int[] ids = manager.getAppWidgetIds(new ComponentName(context, CyberRelayWidgetProvider.class));
            for (int id : ids) {
                updateWidgetView(context, manager, id);
            }
        } catch (Exception ignored) {
        }
    }

    static void updateWidgetView(Context context, AppWidgetManager manager, int widgetId) {
        SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
        String primaryLabel = prefs.getString("widget_primary_label", "COOLDOWN");
        String primaryValue = prefs.getString("widget_primary_value", "00:00:00");
        String primarySub = prefs.getString("widget_primary_sub", "Tap to open EV RTOS");
        String extraBank = prefs.getString("widget_extra_bank", "0.0 hrs");
        String olaEnergy = prefs.getString("widget_ola_energy", "7.0 hrs/wk");
        String hwStatus = prefs.getString("widget_hw_status", "0.0 W");
        String mode = prefs.getString("widget_mode", "LOCKOUT");
        boolean siren = prefs.getBoolean("widget_siren", false);
        String connSource = prefs.getString("widget_conn_source", "AP / CLOUD");

        int modeColor = Color.parseColor("#38BDF8");
        if (siren) modeColor = Color.parseColor("#F43F5E");
        else if ("RELAY_ON".equals(mode)) modeColor = Color.parseColor("#FBBF24");
        else if ("IDLE".equals(mode)) modeColor = Color.parseColor("#10B981");

        RemoteViews views = new RemoteViews(context.getPackageName(), R.layout.widget_cyber_4x4);
        String customTitle = prefs.getString("wcfg_title", "CYBER-RELAY EV RTOS");
        boolean showStart = prefs.getBoolean("wcfg_show_start", true);
        boolean showSync = prefs.getBoolean("wcfg_show_sync", true);
        boolean showSilence = prefs.getBoolean("wcfg_show_silence", true);

        views.setTextViewText(R.id.widgetTitle, customTitle);
        views.setTextViewText(R.id.widgetConnBadge, connSource);
        views.setTextViewText(R.id.widgetPrimaryLabel, primaryLabel);
        views.setTextColor(R.id.widgetPrimaryLabel, modeColor);
        views.setTextViewText(R.id.widgetPrimaryValue, primaryValue);
        views.setTextViewText(R.id.widgetPrimarySub, primarySub);
        views.setTextViewText(R.id.widgetExtraVal, extraBank);
        views.setTextViewText(R.id.widgetOlaVal, olaEnergy);
        views.setTextViewText(R.id.widgetRelayVal, hwStatus);
        views.setViewVisibility(R.id.widgetBtnTouch, showStart ? View.VISIBLE : View.GONE);
        views.setViewVisibility(R.id.widgetBtnSync, showSync ? View.VISIBLE : View.GONE);
        views.setViewVisibility(R.id.widgetBtnSilence, showSilence ? View.VISIBLE : View.GONE);

        int flags = PendingIntent.FLAG_UPDATE_CURRENT;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            flags |= PendingIntent.FLAG_IMMUTABLE;
        }

        Intent launchIntent = new Intent(context, MainActivity.class);
        launchIntent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TOP);
        views.setOnClickPendingIntent(R.id.widgetRootContainer, PendingIntent.getActivity(context, 0, launchIntent, flags));

        Intent touchIntent = new Intent(context, CyberRelayWidgetProvider.class);
        touchIntent.setAction(ACTION_WIDGET_TOUCH);
        views.setOnClickPendingIntent(R.id.widgetBtnTouch, PendingIntent.getBroadcast(context, 1, touchIntent, flags));

        Intent syncIntent = new Intent(context, CyberRelayWidgetProvider.class);
        syncIntent.setAction(ACTION_WIDGET_SYNC);
        views.setOnClickPendingIntent(R.id.widgetBtnSync, PendingIntent.getBroadcast(context, 2, syncIntent, flags));

        Intent silenceIntent = new Intent(context, CyberRelayWidgetProvider.class);
        silenceIntent.setAction(ACTION_WIDGET_SILENCE);
        views.setOnClickPendingIntent(R.id.widgetBtnSilence, PendingIntent.getBroadcast(context, 3, silenceIntent, flags));

        manager.updateAppWidget(widgetId, views);
    }
}
