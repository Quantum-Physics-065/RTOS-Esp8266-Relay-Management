package com.cyberrelay.app;

import android.app.PendingIntent;
import android.appwidget.AppWidgetManager;
import android.appwidget.AppWidgetProvider;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Color;
import android.os.Build;
import android.widget.RemoteViews;

/**
 * 1x1 Home Screen Start/Stop Relay Power Button Widget.
 * 1-tap toggles ESP8266 relay via Local AP first, with automatic Cloud fallback.
 */
public class CyberRelayPowerWidgetProvider extends AppWidgetProvider {
    private static final String PREF_NAME = "cyberrelay_app_prefs";
    public static final String ACTION_POWER_TOGGLE = "com.cyberrelay.app.ACTION_POWER_TOGGLE";

    @Override
    public void onUpdate(Context context, AppWidgetManager appWidgetManager, int[] appWidgetIds) {
        for (int id : appWidgetIds) {
            updatePowerWidget(context, appWidgetManager, id);
        }
        CyberRelayWidgetProvider.syncFromEspInBackground(context);
    }

    @Override
    public void onReceive(final Context context, Intent intent) {
        super.onReceive(context, intent);
        if (intent != null && ACTION_POWER_TOGGLE.equals(intent.getAction())) {
            final PendingResult pending = goAsync();
            CyberNetHelper.runBg(() -> {
                try {
                    SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
                    CyberRelayWidgetProvider.sendToggleCommandAndSync(context, prefs);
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
            int[] ids = manager.getAppWidgetIds(new ComponentName(context, CyberRelayPowerWidgetProvider.class));
            for (int id : ids) {
                updatePowerWidget(context, manager, id);
            }
        } catch (Exception ignored) {
        }
    }

    static void updatePowerWidget(Context context, AppWidgetManager manager, int widgetId) {
        SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
        String mode = prefs.getString("widget_mode", "IDLE");
        boolean isOn = "RELAY_ON".equals(mode);

        RemoteViews views = new RemoteViews(context.getPackageName(), R.layout.widget_cyber_1x1_power);
        views.setTextViewText(R.id.widget1x1State, isOn ? "CHARGING ON" : ("LOCKOUT".equals(mode) ? "COOLDOWN" : "READY"));
        views.setTextColor(R.id.widget1x1State, Color.parseColor(isOn ? "#FBBF24" : ("LOCKOUT".equals(mode) ? "#38BDF8" : "#10B981")));
        views.setTextViewText(R.id.widget1x1BtnToggle, isOn ? "🛑 STOP" : "⚡ START");

        int flags = PendingIntent.FLAG_UPDATE_CURRENT;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            flags |= PendingIntent.FLAG_IMMUTABLE;
        }

        Intent launchIntent = new Intent(context, MainActivity.class);
        launchIntent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TOP);
        views.setOnClickPendingIntent(R.id.widget1x1Root, PendingIntent.getActivity(context, 20, launchIntent, flags));

        Intent toggleIntent = new Intent(context, CyberRelayPowerWidgetProvider.class);
        toggleIntent.setAction(ACTION_POWER_TOGGLE);
        views.setOnClickPendingIntent(R.id.widget1x1BtnToggle, PendingIntent.getBroadcast(context, 21, toggleIntent, flags));

        manager.updateAppWidget(widgetId, views);
    }
}
