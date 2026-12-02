package com.cyberrelay.app;

import android.app.PendingIntent;
import android.appwidget.AppWidgetManager;
import android.appwidget.AppWidgetProvider;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.net.Network;
import android.os.Build;
import android.widget.RemoteViews;
import org.json.JSONObject;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.Locale;

/**
 * Native Android 4x4 Home Screen Extension Widget with Background Options (Req 3)
 * Supports tapping to open app, syncing live ESP telemetry in background, or toggling relay.
 */
public class CyberRelayWidgetProvider extends AppWidgetProvider {
    private static final String PREF_NAME = "cyberrelay_app_prefs";
    public static final String ACTION_WIDGET_SYNC = "com.cyberrelay.app.ACTION_WIDGET_SYNC";
    public static final String ACTION_WIDGET_TOUCH = "com.cyberrelay.app.ACTION_WIDGET_TOUCH";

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
        if (ACTION_WIDGET_SYNC.equals(act) || ACTION_WIDGET_TOUCH.equals(act)) {
            new Thread(() -> {
                try {
                    SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
                    String host = prefs.getString("esp_host", "http://192.168.4.1").replaceAll("/+$", "");
                    Network wifiNet = MainActivity.findWifiNetwork(context);
                    if (ACTION_WIDGET_TOUCH.equals(act)) {
                        URL url = new URL(host + "/api/control");
                        HttpURLConnection conn = (wifiNet != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP)
                                ? (HttpURLConnection) wifiNet.openConnection(url)
                                : (HttpURLConnection) url.openConnection();
                        conn.setRequestMethod("POST");
                        conn.setConnectTimeout(2500);
                        conn.setReadTimeout(2500);
                        conn.setDoOutput(true);
                        conn.setRequestProperty("Content-Type", "application/json");
                        String payload = "{\"action\":\"virtual_touch\",\"userRole\":\"admin\",\"requestedBy\":\"WIDGET_4x4\"}";
                        try (OutputStream os = conn.getOutputStream()) {
                            os.write(payload.getBytes("UTF-8"));
                        }
                        conn.getResponseCode();
                        conn.disconnect();
                        Thread.sleep(160);
                    }
                    fetchStatusAndSave(context, prefs, host, wifiNet);
                } catch (Exception ignored) {
                }
                refreshAllWidgets(context);
            }).start();
        }
    }

    public static void syncFromEspInBackground(final Context context) {
        new Thread(() -> {
            try {
                SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
                String host = prefs.getString("esp_host", "http://192.168.4.1").replaceAll("/+$", "");
                Network wifiNet = MainActivity.findWifiNetwork(context);
                if (fetchStatusAndSave(context, prefs, host, wifiNet)) {
                    refreshAllWidgets(context);
                }
            } catch (Exception ignored) {
            }
        }).start();
    }

    public static boolean fetchStatusAndSave(Context context, SharedPreferences prefs, String host, Network wifiNet) {
        HttpURLConnection conn = null;
        try {
            URL url = new URL(host + "/api/status");
            conn = (wifiNet != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP)
                    ? (HttpURLConnection) wifiNet.openConnection(url)
                    : (HttpURLConnection) url.openConnection();
            conn.setRequestMethod("GET");
            conn.setConnectTimeout(2500);
            conn.setReadTimeout(2500);
            if (conn.getResponseCode() != 200) return false;

            BufferedReader br = new BufferedReader(new InputStreamReader(conn.getInputStream(), "UTF-8"));
            StringBuilder sb = new StringBuilder();
            String line;
            while ((line = br.readLine()) != null) sb.append(line);
            br.close();

            JSONObject data = new JSONObject(sb.toString());
            String mode = data.optString("mode", "LOCKOUT");
            boolean relayActive = data.optBoolean("relayActive", false);
            long remSec = "RELAY_ON".equals(mode)
                    ? data.optLong("onRemainingSec", 0)
                    : data.optLong("lockoutRemainingSec", 0);
            long extraSec = data.optLong("extraTimeRemainingSec", 0);

            JSONObject pwr = data.optJSONObject("powerMetrics");
            double watts = pwr != null ? pwr.optDouble("wattsW", 0.0) : 0.0;
            JSONObject ev = data.optJSONObject("evEnergy");
            double weekHrs = ev != null ? ev.optDouble("totalWeekHours", 7.0) : 7.0;

            String clock = formatHMS(remSec);
            String label = "RELAY_ON".equals(mode) ? "RELAY ON TIMER"
                    : ("LOCKOUT".equals(mode) ? "DAYS COOLDOWN" : "READY (IDLE)");
            String sub = relayActive ? "Relay ON • Tap to toggle"
                    : data.optString("scheduleNote", "ESP AP Live Synced");

            prefs.edit()
                    .putString("widget_primary_label", label)
                    .putString("widget_primary_value", clock)
                    .putString("widget_primary_sub", sub)
                    .putString("widget_extra_bank", String.format(Locale.US, "%.1f hrs", extraSec / 3600.0))
                    .putString("widget_ola_energy", String.format(Locale.US, "%.1f hrs/wk", weekHrs))
                    .putString("widget_hw_status", String.format(Locale.US, "%.1f W", watts))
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
        AppWidgetManager manager = AppWidgetManager.getInstance(context);
        int[] ids = manager.getAppWidgetIds(new ComponentName(context, CyberRelayWidgetProvider.class));
        for (int id : ids) {
            updateWidgetView(context, manager, id);
        }
    }

    static void updateWidgetView(Context context, AppWidgetManager manager, int widgetId) {
        SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
        String primaryLabel = prefs.getString("widget_primary_label", "COUNTDOWN");
        String primaryValue = prefs.getString("widget_primary_value", "00:00:00");
        String primarySub = prefs.getString("widget_primary_sub", "Tap to open EV RTOS");
        String extraBank = prefs.getString("widget_extra_bank", "0.0 hrs");
        String olaEnergy = prefs.getString("widget_ola_energy", "7.0 hrs/wk");
        String hwStatus = prefs.getString("widget_hw_status", "0.0 W");

        RemoteViews views = new RemoteViews(context.getPackageName(), R.layout.widget_cyber_4x4);
        views.setTextViewText(R.id.widgetPrimaryLabel, primaryLabel);
        views.setTextViewText(R.id.widgetPrimaryValue, primaryValue);
        views.setTextViewText(R.id.widgetPrimarySub, primarySub);
        views.setTextViewText(R.id.widgetExtraVal, extraBank);
        views.setTextViewText(R.id.widgetOlaVal, olaEnergy);
        views.setTextViewText(R.id.widgetRelayVal, hwStatus);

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

        manager.updateAppWidget(widgetId, views);
    }
}
