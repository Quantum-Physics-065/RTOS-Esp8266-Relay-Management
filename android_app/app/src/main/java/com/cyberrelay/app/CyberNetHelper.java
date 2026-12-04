package com.cyberrelay.app;

import android.content.Context;
import android.net.ConnectivityManager;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.NetworkRequest;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/**
 * Shared Thread Pool, Main-Looper Handler & Dynamic ConnectivityManager NetworkCallback.
 * Prevents WebView JavaBridge / Main Thread freezes and ensures clean Wi-Fi <-> Cellular switching
 * across repeated close/open/resume cycles.
 */
public final class CyberNetHelper {
    private static final ExecutorService BG_EXECUTOR = Executors.newFixedThreadPool(3);
    private static final ExecutorService WIDGET_EXECUTOR = Executors.newSingleThreadExecutor();
    private static final Handler MAIN_HANDLER = new Handler(Looper.getMainLooper());

    private static volatile Network liveWifiNetwork = null;
    private static volatile Network liveInternetNetwork = null;
    private static volatile boolean callbackRegistered = false;
    private static volatile boolean wantLocalWifiBound = false;

    private CyberNetHelper() {}

    public static void runBg(Runnable r) {
        if (r != null) BG_EXECUTOR.execute(r);
    }

    /**
     * Serializes RemoteViews widget IPC sequentially on a dedicated thread
     * so Launcher/AppWidgetManager never suffers lock contention or frame drops.
     */
    public static void runWidget(Runnable r) {
        if (r != null) WIDGET_EXECUTOR.execute(r);
    }

    public static void runMain(Runnable r) {
        if (r == null) return;
        if (Looper.myLooper() == Looper.getMainLooper()) {
            r.run();
        } else {
            MAIN_HANDLER.post(r);
        }
    }

    public static synchronized void registerNetworkCallback(final Context context) {
        if (callbackRegistered || context == null) return;
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.LOLLIPOP) return;
        try {
            final Context appCtx = context.getApplicationContext();
            final ConnectivityManager cm = (ConnectivityManager) appCtx.getSystemService(Context.CONNECTIVITY_SERVICE);
            if (cm == null) return;

            NetworkRequest wifiReq = new NetworkRequest.Builder()
                    .addTransportType(NetworkCapabilities.TRANSPORT_WIFI)
                    .build();
            cm.registerNetworkCallback(wifiReq, new ConnectivityManager.NetworkCallback() {
                @Override
                public void onAvailable(Network network) {
                    liveWifiNetwork = network;
                    if (wantLocalWifiBound) {
                        applyProcessBind(cm, network);
                    }
                }

                @Override
                public void onLost(Network network) {
                    if (network != null && network.equals(liveWifiNetwork)) {
                        liveWifiNetwork = null;
                        if (wantLocalWifiBound) {
                            applyProcessBind(cm, null);
                        }
                    }
                }
            });

            NetworkRequest netReq = new NetworkRequest.Builder()
                    .addCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)
                    .build();
            cm.registerNetworkCallback(netReq, new ConnectivityManager.NetworkCallback() {
                @Override
                public void onAvailable(Network network) {
                    liveInternetNetwork = network;
                }

                @Override
                public void onLost(Network network) {
                    if (network != null && network.equals(liveInternetNetwork)) {
                        liveInternetNetwork = null;
                    }
                }
            });

            callbackRegistered = true;
        } catch (Exception ignored) {
        }
    }

    public static Network findWifiNetwork(Context context) {
        if (liveWifiNetwork != null) return liveWifiNetwork;
        return scanNetworkByTransport(context, NetworkCapabilities.TRANSPORT_WIFI, false);
    }

    public static Network findInternetNetwork(Context context) {
        if (liveInternetNetwork != null) return liveInternetNetwork;
        return scanNetworkByTransport(context, NetworkCapabilities.TRANSPORT_CELLULAR, true);
    }

    private static Network scanNetworkByTransport(Context context, int transport, boolean requireInternet) {
        try {
            if (Build.VERSION.SDK_INT < Build.VERSION_CODES.LOLLIPOP || context == null) return null;
            ConnectivityManager cm = (ConnectivityManager) context.getApplicationContext()
                    .getSystemService(Context.CONNECTIVITY_SERVICE);
            if (cm == null) return null;
            Network[] nets = cm.getAllNetworks();
            if (nets == null) return null;
            for (Network n : nets) {
                NetworkCapabilities caps = cm.getNetworkCapabilities(n);
                if (caps == null) continue;
                if (requireInternet) {
                    if (caps.hasCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)) return n;
                } else if (caps.hasTransport(transport)) {
                    return n;
                }
            }
        } catch (Exception ignored) {
        }
        return null;
    }

    public static boolean bindToLocalWifi(final Context context, final boolean bindLocal) {
        wantLocalWifiBound = bindLocal;
        try {
            if (context == null) return false;
            final ConnectivityManager cm = (ConnectivityManager) context.getApplicationContext()
                    .getSystemService(Context.CONNECTIVITY_SERVICE);
            if (cm == null) return false;
            if (bindLocal) {
                Network wifi = findWifiNetwork(context);
                if (wifi == null) {
                    // Never pin to null/dead socket if Wi-Fi unavailable
                    return applyProcessBind(cm, null);
                }
                return applyProcessBind(cm, wifi);
            } else {
                // Switching to Cloud: release AP process bind immediately so OS uses Mobile Data / Internet Wi-Fi
                return applyProcessBind(cm, null);
            }
        } catch (Exception ignored) {
            return false;
        }
    }

    private static boolean applyProcessBind(ConnectivityManager cm, Network network) {
        try {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
                return cm.bindProcessToNetwork(network);
            }
        } catch (Exception ignored) {
        }
        return false;
    }
}
