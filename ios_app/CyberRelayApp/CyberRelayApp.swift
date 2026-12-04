import SwiftUI
import UIKit
import WebKit
import UserNotifications
import WidgetKit

final class AppDelegate: NSObject, UIApplicationDelegate, UNUserNotificationCenterDelegate {
    func application(_ application: UIApplication,
                     didFinishLaunchingWithOptions launchOptions: [UIApplication.LaunchOptionsKey: Any]? = nil) -> Bool {
        let center = UNUserNotificationCenter.current()
        center.delegate = self
        center.requestAuthorization(options: [.alert, .sound, .badge]) { _, _ in }
        return true
    }

    func userNotificationCenter(_ center: UNUserNotificationCenter,
                                willPresent notification: UNNotification,
                                withCompletionHandler completionHandler: @escaping (UNNotificationPresentationOptions) -> Void) {
        completionHandler([.banner, .sound, .badge])
    }
}

@main
struct CyberRelayApp: App {
    @UIApplicationDelegateAdaptor(AppDelegate.self) var appDelegate
    @StateObject private var bridge = IOSWebBridge()

    var body: some Scene {
        WindowGroup {
            CyberWebView(bridge: bridge)
                .ignoresSafeArea(.container, edges: .bottom)
                .preferredColorScheme(.dark)
                .onOpenURL { url in
                    if url.scheme == "cyberrelay", url.host == "toggle" {
                        bridge.triggerRelayToggleFromWidget()
                    }
                }
        }
    }
}

final class IOSWebBridge: NSObject, ObservableObject, WKScriptMessageHandler {
    static let appGroupId = "group.com.cyberrelay.app"
    weak var webView: WKWebView?

    private var sharedPrefs: UserDefaults {
        UserDefaults(suiteName: Self.appGroupId) ?? .standard
    }

    func triggerRelayToggleFromWidget() {
        DispatchQueue.main.async { [weak self] in
            self?.webView?.evaluateJavaScript("if (window.App && App.triggerVirtualTouch) { App.triggerVirtualTouch(); }")
        }
    }

    func userContentController(_ userContentController: WKUserContentController, didReceive message: WKScriptMessage) {
        guard let body = message.body as? [String: Any],
              let fn = body["fn"] as? String else { return }
        let args = body["args"] as? [Any] ?? []

        switch fn {
        case "showLocalNotification":
            let title = (args.first as? String) ?? "CyberRelay RTOS"
            let text = (args.count > 1 ? args[1] as? String : nil) ?? "Status update"
            scheduleLocalNotification(title: title, body: text)
        case "requestNotificationPermission":
            UNUserNotificationCenter.current().requestAuthorization(options: [.alert, .sound, .badge]) { _, _ in }
        case "saveEspHost":
            if let host = args.first as? String {
                sharedPrefs.set(host, forKey: "esp_host")
            }
        case "saveVercelUrl":
            if let url = args.first as? String {
                sharedPrefs.set(url, forKey: "vercel_url")
            }
        case "syncWidgetDataFull", "syncWidgetDataV2":
            if args.count >= 8 {
                let isV2 = (fn == "syncWidgetDataV2")
                sharedPrefs.set(args[1] as? String ?? "READY", forKey: "widget_primary_label")
                sharedPrefs.set(args[2] as? String ?? "00:00:00", forKey: "widget_primary_value")
                sharedPrefs.set(args[3] as? String ?? "Ready", forKey: "widget_primary_sub")
                sharedPrefs.set(args[4] as? String ?? "0.0 hrs", forKey: "widget_extra_bank")
                sharedPrefs.set(args[5] as? String ?? "7.0 hrs/wk", forKey: "widget_ola_energy")
                sharedPrefs.set(args[6] as? String ?? "0.0 W", forKey: "widget_hw_status")
                if isV2 && args.count >= 11 {
                    sharedPrefs.set(args[7] as? String ?? "0.000 Wh", forKey: "widget_esp_total_wh")
                    sharedPrefs.set(args[8] as? String ?? "IDLE", forKey: "widget_mode")
                    sharedPrefs.set(args[10] as? String ?? "AP / CLOUD", forKey: "widget_conn_source")
                } else {
                    sharedPrefs.set(args[7] as? String ?? "IDLE", forKey: "widget_mode")
                    if args.count >= 10 {
                        sharedPrefs.set(args[9] as? String ?? "AP / CLOUD", forKey: "widget_conn_source")
                    }
                }
                WidgetCenter.shared.reloadAllTimelines()
            }
        case "vibrateAlert":
            let gen = UIImpactFeedbackGenerator(style: .medium)
            gen.impactOccurred()
        default:
            break
        }
    }

    private func scheduleLocalNotification(title: String, body: String) {
        let content = UNMutableNotificationContent()
        content.title = title
        content.body = body
        content.sound = .default
        let trigger = UNTimeIntervalNotificationTrigger(timeInterval: 0.2, repeats: false)
        let req = UNNotificationRequest(identifier: UUID().uuidString, content: content, trigger: trigger)
        UNUserNotificationCenter.current().add(req, withCompletionHandler: nil)
    }
}

struct CyberWebView: UIViewRepresentable {
    @ObservedObject var bridge: IOSWebBridge

    func makeUIView(context: Context) -> WKWebView {
        let config = WKWebViewConfiguration()
        config.allowsInlineMediaPlayback = true

        // Mirror AndroidNative interface onto WKScriptMessageHandler so web_app/app.js works identically on iOS
        let shimJs = """
        (function() {
          if (window.AndroidNative) return;
          var call = function(fn, args) {
            try { window.webkit.messageHandlers.iOSNative.postMessage({ fn: fn, args: args || [] }); } catch(e) {}
          };
          window.AndroidNative = {
            showToast: function(m) { call('showToast', [m]); },
            vibrateAlert: function(ms) { call('vibrateAlert', [ms]); },
            showLocalNotification: function(t, b) { call('showLocalNotification', [t, b]); },
            requestNotificationPermission: function() { call('requestNotificationPermission', []); return true; },
            saveEspHost: function(h) { call('saveEspHost', [h]); return true; },
            saveVercelUrl: function(u) { call('saveVercelUrl', [u]); },
            syncWidgetDataFull: function() { call('syncWidgetDataFull', Array.prototype.slice.call(arguments)); },
            syncWidgetDataV2: function() { call('syncWidgetDataV2', Array.prototype.slice.call(arguments)); }
          };
        })();
        """
        let userScript = WKUserScript(source: shimJs, injectionTime: .atDocumentStart, forMainFrameOnly: true)
        config.userContentController.addUserScript(userScript)
        config.userContentController.add(bridge, name: "iOSNative")

        let webView = WKWebView(frame: .zero, configuration: config)
        webView.scrollView.bounces = false
        webView.isOpaque = false
        webView.backgroundColor = UIColor(red: 0.03, green: 0.04, blue: 0.06, alpha: 1.0)
        bridge.webView = webView

        if let indexUrl = Bundle.main.url(forResource: "index", withExtension: "html", subdirectory: "web") {
            webView.loadFileURL(indexUrl, allowingReadAccessTo: indexUrl.deletingLastPathComponent())
        }
        return webView
    }

    func updateUIView(_ uiView: WKWebView, context: Context) {}
}
