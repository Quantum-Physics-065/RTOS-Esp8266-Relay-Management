package com.cyberrelay.app;

import android.app.PendingIntent;
import android.appwidget.AppWidgetManager;
import android.appwidget.AppWidgetProvider;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.os.Build;
import android.widget.RemoteViews;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;

/**
 * Native Android 4x4 Home Screen Extension Widget with Background Options (Req 3)
 * Supports tapping to open app, syncing latest ESP telemetry in background, or toggling relay.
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
                    if (ACTION_WIDGET_TOUCH.equals(act)) {
                        URL url = new URL(host + "/api/control");
                        HttpURLConnection conn = (HttpURLConnection) url.openConnection();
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
                    }
                    refreshAllWidgets(context);
                } catch (Exception ignored) {
                }
            }).start();
        }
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
