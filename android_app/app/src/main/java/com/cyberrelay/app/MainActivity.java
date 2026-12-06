package com.cyberrelay.app;

import android.Manifest;
import android.annotation.SuppressLint;
import android.app.Activity;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.app.job.JobInfo;
import android.app.job.JobScheduler;
import android.content.ClipData;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.graphics.Color;
import android.net.Network;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.util.Log;
import android.view.View;
import android.view.Window;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import android.webkit.ConsoleMessage;
import android.webkit.ValueCallback;
import android.webkit.WebChromeClient;
import android.webkit.WebResourceError;
import android.webkit.WebResourceRequest;
import android.webkit.WebResourceResponse;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;
import android.widget.Toast;

public class MainActivity extends Activity {
    private static final String TAG = "CyberRelay-App";
    private static final int FILE_CHOOSER_REQ_CODE = 2048;
    private WebView webView;
    private ValueCallback<Uri[]> filePathCallback;

    @SuppressLint("SetJavaScriptEnabled")
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        // Global crash protection to avoid abrupt app force-close
        Thread.setDefaultUncaughtExceptionHandler(new Thread.UncaughtExceptionHandler() {
            @Override
            public void uncaughtException(Thread thread, Throwable throwable) {
                Log.e(TAG, "Uncaught Exception intercepted: ", throwable);
                try {
                    Toast.makeText(MainActivity.this, "System Alert: " + throwable.getLocalizedMessage(), Toast.LENGTH_LONG).show();
                } catch (Exception ignored) {
                }
            }
        });

        setupWindowAppearance();
        CyberNetHelper.registerNetworkCallback(this);
        ensureNotificationPermission(this);
        scheduleBackgroundAlertJob(this);

        try {
            webView = new WebView(this);
            setContentView(webView);
            configureWebView();
            webView.loadUrl("file:///android_asset/index.html");
        } catch (Exception e) {
            Log.e(TAG, "Fatal error initializing WebView: ", e);
            Toast.makeText(this, "WebView Error: " + e.getMessage(), Toast.LENGTH_LONG).show();
        }
    }

    private void setupWindowAppearance() {
        try {
            Window window = getWindow();
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                window.addFlags(WindowManager.LayoutParams.FLAG_DRAWS_SYSTEM_BAR_BACKGROUNDS);
                window.clearFlags(WindowManager.LayoutParams.FLAG_TRANSLUCENT_STATUS);
                window.setStatusBarColor(Color.parseColor("#08090C"));
            }

            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                WindowInsetsController controller = window.getInsetsController();
                if (controller != null) {
                    controller.setSystemBarsAppearance(0, WindowInsetsController.APPEARANCE_LIGHT_STATUS_BARS);
                }
            } else if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
                View decor = window.getDecorView();
                if (decor != null) {
                    decor.setSystemUiVisibility(0);
                }
            }
        } catch (Exception e) {
            Log.w(TAG, "Could not set custom status bar appearance: " + e.getMessage());
        }
    }

    @SuppressLint("SetJavaScriptEnabled")
    private void configureWebView() {
        if (webView == null) return;

        WebSettings settings = webView.getSettings();
        settings.setJavaScriptEnabled(true);
        settings.setDomStorageEnabled(true);
        settings.setDatabaseEnabled(true);
        settings.setAllowFileAccess(true);
        settings.setAllowContentAccess(true);

        // CRITICAL: Allow CORS requests from file:///android_asset to 192.168.4.1 and Firebase
        try {
            settings.setAllowFileAccessFromFileURLs(true);
            settings.setAllowUniversalAccessFromFileURLs(true);
        } catch (Exception e) {
            Log.w(TAG, "Universal access flag error: " + e.getMessage());
        }

        settings.setLoadWithOverviewMode(true);
        settings.setUseWideViewPort(true);
        settings.setCacheMode(WebSettings.LOAD_DEFAULT);

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
            settings.setMixedContentMode(WebSettings.MIXED_CONTENT_ALWAYS_ALLOW);
        }

        webView.setBackgroundColor(Color.parseColor("#07090E"));
        webView.setOverScrollMode(View.OVER_SCROLL_NEVER);
        // Hardware acceleration for 60-120fps butter-smooth rendering
        webView.setLayerType(View.LAYER_TYPE_HARDWARE, null);

        // Register Native Android Bridge
        WebAppInterface nativeBridge = new WebAppInterface(this);
        webView.addJavascriptInterface(nativeBridge, "AndroidNative");

        webView.setWebViewClient(new WebViewClient() {
            @Override
            public boolean shouldOverrideUrlLoading(WebView view, WebResourceRequest request) {
                return false;
            }

            @Override
            public void onReceivedError(WebView view, WebResourceRequest request, WebResourceError error) {
                super.onReceivedError(view, request, error);
                if (request != null && request.isForMainFrame()) {
                    String url = request.getUrl() != null ? request.getUrl().toString() : "";
                    Log.w(TAG, "Navigation Error on " + url);
                    // Do not infinitely reload if asset has an issue
                    if (!url.startsWith("file:///android_asset/")) {
                        view.loadUrl("file:///android_asset/index.html");
                    }
                }
            }
        });

        webView.setWebChromeClient(new WebChromeClient() {
            @Override
            public boolean onConsoleMessage(ConsoleMessage consoleMessage) {
                Log.d("CyberRelay-JS", "[" + consoleMessage.messageLevel() + "] " +
                        consoleMessage.message() + " -- From line " +
                        consoleMessage.lineNumber() + " of " +
                        consoleMessage.sourceId());
                return true;
            }

            @Override
            public boolean onShowFileChooser(WebView view,
                                             ValueCallback<Uri[]> callback,
                                             FileChooserParams fileChooserParams) {
                if (filePathCallback != null) {
                    try {
                        filePathCallback.onReceiveValue(null);
                    } catch (Exception ignored) {
                    }
                    filePathCallback = null;
                }
                filePathCallback = callback;

                boolean imagesOnly = false;
                if (fileChooserParams != null && fileChooserParams.getAcceptTypes() != null) {
                    String[] accepts = fileChooserParams.getAcceptTypes();
                    if (accepts.length > 0) {
                        boolean hasImage = false;
                        boolean hasNonImage = false;
                        for (String a : accepts) {
                            if (a == null || a.trim().isEmpty()) continue;
                            String lower = a.trim().toLowerCase();
                            if (lower.startsWith("image/")) {
                                hasImage = true;
                            } else {
                                hasNonImage = true;
                            }
                        }
                        imagesOnly = hasImage && !hasNonImage;
                    }
                }

                boolean allowMultiple = (fileChooserParams != null &&
                        fileChooserParams.getMode() == WebChromeClient.FileChooserParams.MODE_OPEN_MULTIPLE);
                Intent pickIntent = new Intent(Intent.ACTION_GET_CONTENT);
                pickIntent.addCategory(Intent.CATEGORY_OPENABLE);
                if (allowMultiple && Build.VERSION.SDK_INT >= Build.VERSION_CODES.JELLY_BEAN_MR2) {
                    pickIntent.putExtra(Intent.EXTRA_ALLOW_MULTIPLE, true);
                }
                // Android OEM file pickers often hide .bin files under strict MIME filters, so use */* for firmware
                pickIntent.setType(imagesOnly ? "image/*" : "*/*");
                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.KITKAT && !imagesOnly) {
                    pickIntent.putExtra(Intent.EXTRA_MIME_TYPES, new String[]{"application/octet-stream", "*/*"});
                }
                Intent chooserIntent = Intent.createChooser(
                        pickIntent,
                        imagesOnly ? "Select QR / Image File"
                                : (allowMultiple ? "Select All 16 Firmware Parts (.bin)" : "Select ESP8266 Firmware (.bin)")
                );
                try {
                    startActivityForResult(chooserIntent, FILE_CHOOSER_REQ_CODE);
                    return true;
                } catch (Exception e) {
                    Log.e(TAG, "Unable to open file chooser: " + e.getMessage());
                    if (filePathCallback != null) {
                        filePathCallback.onReceiveValue(null);
                        filePathCallback = null;
                    }
                    Toast.makeText(MainActivity.this, "No file manager found to pick .bin file", Toast.LENGTH_LONG).show();
                    return false;
                }
            }
        });
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != FILE_CHOOSER_REQ_CODE || filePathCallback == null) {
            return;
        }
        Uri[] results = null;
        try {
            if (resultCode == Activity.RESULT_OK && data != null) {
                Uri dataUri = data.getData();
                if (dataUri != null) {
                    results = new Uri[]{dataUri};
                } else if (data.getClipData() != null && data.getClipData().getItemCount() > 0) {
                    ClipData clip = data.getClipData();
                    results = new Uri[clip.getItemCount()];
                    for (int i = 0; i < clip.getItemCount(); i++) {
                        results[i] = clip.getItemAt(i).getUri();
                    }
                } else {
                    results = WebChromeClient.FileChooserParams.parseResult(resultCode, data);
                }
            }
        } catch (Exception e) {
            Log.e(TAG, "File chooser result error: " + e.getMessage());
            results = null;
        }
        try {
            filePathCallback.onReceiveValue(results);
        } finally {
            filePathCallback = null;
        }
    }

    @Override
    public void onBackPressed() {
        if (webView != null && webView.canGoBack()) {
            webView.goBack();
        } else {
            super.onBackPressed();
        }
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (webView != null) {
            webView.onResume();
            webView.evaluateJavascript("window.App && App.onAppResume && App.onAppResume();", null);
        }
    }

    @Override
    protected void onPause() {
        if (webView != null) {
            webView.onPause();
        }
        // Release Wi-Fi process bind when backgrounded so stale Network handles never persist across restarts
        CyberNetHelper.bindToLocalWifi(this, false);
        super.onPause();
    }

    @Override
    protected void onDestroy() {
        if (webView != null) {
            webView.destroy();
            webView = null;
        }
        bindProcessToWifi(this, false);
        super.onDestroy();
    }

    public static void ensureNotificationPermission(Activity activity) {
        try {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
                NotificationManager nm = (NotificationManager) activity.getSystemService(Context.NOTIFICATION_SERVICE);
                if (nm != null) {
                    NotificationChannel ch = new NotificationChannel(
                            "cyberrelay_alerts", "CyberRelay EV Alerts", NotificationManager.IMPORTANCE_HIGH);
                    ch.enableVibration(true);
                    ch.enableLights(true);
                    nm.createNotificationChannel(ch);
                }
            }
            if (Build.VERSION.SDK_INT >= 33) {
                if (activity.checkSelfPermission(Manifest.permission.POST_NOTIFICATIONS) != PackageManager.PERMISSION_GRANTED) {
                    activity.requestPermissions(new String[]{Manifest.permission.POST_NOTIFICATIONS}, 1001);
                }
            }
        } catch (Exception ignored) {
        }
    }

    public static void scheduleBackgroundAlertJob(Context context) {
        try {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                JobScheduler js = (JobScheduler) context.getSystemService(Context.JOB_SCHEDULER_SERVICE);
                if (js == null) return;
                ComponentName comp = new ComponentName(context, CyberAlertJobService.class);
                JobInfo.Builder b = new JobInfo.Builder(4242, comp)
                        .setRequiredNetworkType(JobInfo.NETWORK_TYPE_ANY)
                        .setPersisted(true);
                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.N) {
                    b.setPeriodic(15 * 60 * 1000L, 5 * 60 * 1000L);
                } else {
                    b.setPeriodic(15 * 60 * 1000L);
                }
                js.schedule(b.build());
            }
        } catch (Exception ignored) {
        }
    }

    public static Network findWifiNetwork(Context context) {
        return CyberNetHelper.findWifiNetwork(context);
    }

    public static boolean bindProcessToWifi(Context context, boolean bindLocal) {
        return CyberNetHelper.bindToLocalWifi(context, bindLocal);
    }
}
