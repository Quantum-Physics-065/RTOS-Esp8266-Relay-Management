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
 * Native Android 4x4 Home Screen Extension Widget (Req 7)
 * Tapping opens MainActivity; displays the metric chosen via App Dropdown (#widgetMetricSelect).
 */
public class CyberRelayWidgetProvider extends AppWidgetProvider {
    private static final String PREF_NAME = "cyberrelay_app_prefs";

    @Override
    public void onUpdate(Context context, AppWidgetManager appWidgetManager, int[] appWidgetIds) {
        for (int appWidgetId : appWidgetIds) {
            updateWidgetView(context, appWidgetManager, appWidgetId);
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
        String hwStatus = prefs.getString("widget_hw_status", "READY");

        RemoteViews views = new RemoteViews(context.getPackageName(), R.layout.widget_cyber_4x4);
        views.setTextViewText(R.id.widgetPrimaryLabel, primaryLabel);
        views.setTextViewText(R.id.widgetPrimaryValue, primaryValue);
        views.setTextViewText(R.id.widgetPrimarySub, primarySub);
        views.setTextViewText(R.id.widgetExtraVal, extraBank);
        views.setTextViewText(R.id.widgetOlaVal, olaEnergy);
        views.setTextViewText(R.id.widgetRelayVal, hwStatus);

        Intent launchIntent = new Intent(context, MainActivity.class);
        launchIntent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TOP);
        int flags = PendingIntent.FLAG_UPDATE_CURRENT;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            flags |= PendingIntent.FLAG_IMMUTABLE;
        }
        PendingIntent pendingIntent = PendingIntent.getActivity(context, 0, launchIntent, flags);
        views.setOnClickPendingIntent(R.id.widgetRootContainer, pendingIntent);

        manager.updateAppWidget(widgetId, views);
    }
}
