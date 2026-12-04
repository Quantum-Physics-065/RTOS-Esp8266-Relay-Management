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

/**
 * 2x2 Home Screen ESP Energy Consumption (Stored Wh) & Power Meter Widget.
 */
public class CyberRelayMeterWidgetProvider extends AppWidgetProvider {
    private static final String PREF_NAME = "cyberrelay_app_prefs";
    public static final String ACTION_METER_TOGGLE = "com.cyberrelay.app.ACTION_METER_TOGGLE";
    public static final String ACTION_METER_SYNC = "com.cyberrelay.app.ACTION_METER_SYNC";

    @Override
    public void onUpdate(Context context, AppWidgetManager appWidgetManager, int[] appWidgetIds) {
        for (int id : appWidgetIds) {
            updateMeterWidget(context, appWidgetManager, id);
        }
        CyberRelayWidgetProvider.syncFromEspInBackground(context);
    }

    @Override
    public void onReceive(final Context context, Intent intent) {
        super.onReceive(context, intent);
        String act = intent != null ? intent.getAction() : "";
        if (ACTION_METER_TOGGLE.equals(act) || ACTION_METER_SYNC.equals(act)) {
            final PendingResult pending = goAsync();
            final boolean isToggle = ACTION_METER_TOGGLE.equals(act);
            CyberNetHelper.runBg(() -> {
                try {
                    SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
                    if (isToggle) {
                        CyberRelayWidgetProvider.sendToggleCommandAndSync(context, prefs);
                    } else {
                        CyberRelayWidgetProvider.syncAnyChannelAndSave(context, prefs);
                    }
                } catch (Exception ignored) {
                } finally {
                    CyberRelayWidgetProvider.refreshAllWidgetTypes(context);
                    pending.finish();
                }
            });
        }
    }

    public static void refreshAllWidgets(Context context) {
        try {
            AppWidgetManager manager = AppWidgetManager.getInstance(context);
            int[] ids = manager.getAppWidgetIds(new ComponentName(context, CyberRelayMeterWidgetProvider.class));
            for (int id : ids) {
                updateMeterWidget(context, manager, id);
            }
        } catch (Exception ignored) {
        }
    }

    static void updateMeterWidget(Context context, AppWidgetManager manager, int widgetId) {
        SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
        String espWh = prefs.getString("widget_esp_total_wh", "0.000 Wh");
        String hwStatus = prefs.getString("widget_hw_status", "0.0 W");
        String timerVal = prefs.getString("widget_primary_value", "00:00:00");
        String mode = prefs.getString("widget_mode", "IDLE");

        RemoteViews views = new RemoteViews(context.getPackageName(), R.layout.widget_cyber_2x2_meter);
        views.setTextViewText(R.id.widget2x2EspWh, espWh + " Total");
        views.setTextViewText(R.id.widget2x2Load, "Load: " + hwStatus + " • " + timerVal);
        views.setTextViewText(R.id.widget2x2BtnPower, "RELAY_ON".equals(mode) ? "🛑 Stop" : "⚡ Start");

        int flags = PendingIntent.FLAG_UPDATE_CURRENT;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            flags |= PendingIntent.FLAG_IMMUTABLE;
        }

        Intent launchIntent = new Intent(context, MainActivity.class);
        launchIntent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TOP);
        views.setOnClickPendingIntent(R.id.widget2x2Root, PendingIntent.getActivity(context, 30, launchIntent, flags));

        Intent pwrIntent = new Intent(context, CyberRelayMeterWidgetProvider.class);
        pwrIntent.setAction(ACTION_METER_TOGGLE);
        views.setOnClickPendingIntent(R.id.widget2x2BtnPower, PendingIntent.getBroadcast(context, 31, pwrIntent, flags));

        Intent syncIntent = new Intent(context, CyberRelayMeterWidgetProvider.class);
        syncIntent.setAction(ACTION_METER_SYNC);
        views.setOnClickPendingIntent(R.id.widget2x2BtnSync, PendingIntent.getBroadcast(context, 32, syncIntent, flags));

        manager.updateAppWidget(widgetId, views);
    }
}
