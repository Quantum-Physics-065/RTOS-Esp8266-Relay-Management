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
 * Compact 1x2 Home Screen Timer Pill Widget.
 * Shows live Cooldown / Charging / Ready countdown at a glance with 1-tap Sync & Open App.
 */
public class CyberRelayCompactWidgetProvider extends AppWidgetProvider {
    private static final String PREF_NAME = "cyberrelay_app_prefs";
    public static final String ACTION_COMPACT_SYNC = "com.cyberrelay.app.ACTION_COMPACT_SYNC";

    @Override
    public void onUpdate(Context context, AppWidgetManager appWidgetManager, int[] appWidgetIds) {
        for (int id : appWidgetIds) {
            updateCompactWidget(context, appWidgetManager, id);
        }
        CyberRelayWidgetProvider.syncFromEspInBackground(context);
    }

    @Override
    public void onReceive(final Context context, Intent intent) {
        super.onReceive(context, intent);
        if (intent != null && ACTION_COMPACT_SYNC.equals(intent.getAction())) {
            final PendingResult pending = goAsync();
            CyberNetHelper.runBg(() -> {
                try {
                    SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
                    CyberRelayWidgetProvider.syncAnyChannelAndSave(context, prefs);
                    refreshAllWidgets(context);
                    CyberRelayWidgetProvider.refreshAllWidgets(context);
                } catch (Exception ignored) {
                } finally {
                    pending.finish();
                }
            });
        }
    }

    public static void refreshAllWidgets(Context context) {
        try {
            AppWidgetManager manager = AppWidgetManager.getInstance(context);
            int[] ids = manager.getAppWidgetIds(new ComponentName(context, CyberRelayCompactWidgetProvider.class));
            for (int id : ids) {
                updateCompactWidget(context, manager, id);
            }
        } catch (Exception ignored) {
        }
    }

    static void updateCompactWidget(Context context, AppWidgetManager manager, int widgetId) {
        SharedPreferences prefs = context.getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
        String mode = prefs.getString("widget_mode", "LOCKOUT");
        boolean siren = prefs.getBoolean("widget_siren", false);
        String label = prefs.getString("widget_primary_label", "COOLDOWN");
        String value = prefs.getString("widget_primary_value", "00:00:00");
        String sub = prefs.getString("widget_primary_sub", "Tap to open");

        int modeColor = Color.parseColor("#38BDF8"); // Cooldown sky-blue
        if (siren) {
            label = "TOUCH ALARM";
            modeColor = Color.parseColor("#F43F5E");
        } else if ("RELAY_ON".equals(mode)) {
            modeColor = Color.parseColor("#FBBF24"); // Charging amber
        } else if ("IDLE".equals(mode)) {
            modeColor = Color.parseColor("#10B981"); // Ready emerald
        }

        RemoteViews views = new RemoteViews(context.getPackageName(), R.layout.widget_cyber_1x2);
        views.setTextViewText(R.id.widget1x2Mode, label);
        views.setTextColor(R.id.widget1x2Mode, modeColor);
        views.setTextViewText(R.id.widget1x2Timer, value);
        views.setTextViewText(R.id.widget1x2Sub, sub);

        int flags = PendingIntent.FLAG_UPDATE_CURRENT;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            flags |= PendingIntent.FLAG_IMMUTABLE;
        }

        Intent launchIntent = new Intent(context, MainActivity.class);
        launchIntent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TOP);
        views.setOnClickPendingIntent(R.id.widget1x2Root, PendingIntent.getActivity(context, 10, launchIntent, flags));

        Intent syncIntent = new Intent(context, CyberRelayCompactWidgetProvider.class);
        syncIntent.setAction(ACTION_COMPACT_SYNC);
        views.setOnClickPendingIntent(R.id.widget1x2BtnSync, PendingIntent.getBroadcast(context, 11, syncIntent, flags));

        manager.updateAppWidget(widgetId, views);
    }
}
