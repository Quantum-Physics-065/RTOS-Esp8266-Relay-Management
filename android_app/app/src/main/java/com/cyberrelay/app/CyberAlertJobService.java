package com.cyberrelay.app;

import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.PendingIntent;
import android.app.job.JobParameters;
import android.app.job.JobService;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.net.Network;
import android.os.Build;
import org.json.JSONObject;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.net.HttpURLConnection;
import java.net.URL;

/**
 * Periodic Background Alert & Widget Sync JobService.
 * Runs outside the main Activity/WebView so push alerts and widget metrics still arrive
 * even when the app is closed or backgrounded.
 */
public class CyberAlertJobService extends JobService {
    private static final String PREF_NAME = "cyberrelay_app_prefs";

    @Override
    public boolean onStartJob(final JobParameters params) {
        new Thread(() -> {
            try {
                SharedPreferences prefs = getSharedPreferences(PREF_NAME, Context.MODE_PRIVATE);
                String host = prefs.getString("esp_host", "http://192.168.4.1").replaceAll("/+$", "");
                Network wifiNet = MainActivity.findWifiNetwork(this);

                // 1. Refresh widget if connected to ESP Local AP
                if (CyberRelayWidgetProvider.fetchStatusAndSave(this, prefs, host, wifiNet)) {
                    CyberRelayWidgetProvider.refreshAllWidgets(this);
                }

                // 2. Poll ntfy.sh channel for remote OTP / Siren / Relay Push Alerts
                String topic = prefs.getString("ntfy_topic", "cyberrelay_yash_8266_alerts");
                if (topic != null && !topic.trim().isEmpty()) {
                    pollNtfyAndNotify(prefs, topic.trim());
                }
            } catch (Exception ignored) {
            } finally {
                jobFinished(params, false);
            }
        }).start();
        return true;
    }

    @Override
    public boolean onStopJob(JobParameters params) {
        return true;
    }

    private void pollNtfyAndNotify(SharedPreferences prefs, String topic) {
        HttpURLConnection conn = null;
        try {
            URL url = new URL("https://ntfy.sh/" + topic + "/json?poll=1&since=20m");
            conn = (HttpURLConnection) url.openConnection();
            conn.setRequestMethod("GET");
            conn.setConnectTimeout(3500);
            conn.setReadTimeout(3500);
            if (conn.getResponseCode() != 200) return;

            String lastId = prefs.getString("last_ntfy_id", "");
            String newestId = lastId;
            BufferedReader br = new BufferedReader(new InputStreamReader(conn.getInputStream(), "UTF-8"));
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty()) continue;
                try {
                    JSONObject obj = new JSONObject(line);
                    if (!"message".equals(obj.optString("event"))) continue;
                    String id = obj.optString("id", "");
                    if (id.isEmpty() || id.equals(lastId)) continue;
                    String title = obj.optString("title", "CyberRelay Alert");
                    String msg = obj.optString("message", "");
                    if (!msg.isEmpty()) {
                        fireSystemNotification(title, msg, id.hashCode());
                        newestId = id;
                    }
                } catch (Exception ignored) {
                }
            }
            br.close();
            if (!newestId.equals(lastId)) {
                prefs.edit().putString("last_ntfy_id", newestId).apply();
            }
        } catch (Exception ignored) {
        } finally {
            if (conn != null) conn.disconnect();
        }
    }

    private void fireSystemNotification(String title, String body, int notifId) {
        try {
            NotificationManager nm = (NotificationManager) getSystemService(Context.NOTIFICATION_SERVICE);
            if (nm == null) return;
            String channelId = "cyberrelay_alerts";
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                NotificationChannel ch = new NotificationChannel(
                        channelId, "CyberRelay EV Alerts", NotificationManager.IMPORTANCE_HIGH);
                ch.enableVibration(true);
                ch.enableLights(true);
                nm.createNotificationChannel(ch);
            }
            Intent intent = new Intent(this, MainActivity.class);
            intent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TOP);
            int flags = PendingIntent.FLAG_UPDATE_CURRENT;
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
                flags |= PendingIntent.FLAG_IMMUTABLE;
            }
            PendingIntent pi = PendingIntent.getActivity(this, 0, intent, flags);
            Notification.Builder builder = (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O)
                    ? new Notification.Builder(this, channelId)
                    : new Notification.Builder(this);
            builder.setContentTitle(title)
                    .setContentText(body)
                    .setStyle(new Notification.BigTextStyle().bigText(body))
                    .setSmallIcon(R.drawable.ic_launcher)
                    .setContentIntent(pi)
                    .setAutoCancel(true);
            nm.notify(notifId & 0x7FFFFFFF, builder.build());
        } catch (Exception ignored) {
        }
    }
}
