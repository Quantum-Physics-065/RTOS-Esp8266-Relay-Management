import WidgetKit
import SwiftUI

struct RelayWidgetEntry: TimelineEntry {
    let date: Date
    let modeLabel: String
    let timerValue: String
    let subText: String
    let loadWatts: String
    let espTotalWh: String
    let connSource: String
    let isOn: Bool
}

struct RelayTimelineProvider: TimelineProvider {
    private let suiteName = "group.com.cyberrelay.app"

    private func loadEntry() -> RelayWidgetEntry {
        let prefs = UserDefaults(suiteName: suiteName) ?? .standard
        let mode = prefs.string(forKey: "widget_mode") ?? "IDLE"
        return RelayWidgetEntry(
            date: Date(),
            modeLabel: prefs.string(forKey: "widget_primary_label") ?? "READY",
            timerValue: prefs.string(forKey: "widget_primary_value") ?? "00:00:00",
            subText: prefs.string(forKey: "widget_primary_sub") ?? "Tap to control EV",
            loadWatts: prefs.string(forKey: "widget_hw_status") ?? "0.0 W",
            espTotalWh: prefs.string(forKey: "widget_esp_total_wh") ?? "0.000 Wh",
            connSource: prefs.string(forKey: "widget_conn_source") ?? "AP / CLOUD",
            isOn: mode == "RELAY_ON"
        )
    }

    func placeholder(in context: Context) -> RelayWidgetEntry { loadEntry() }

    func getSnapshot(in context: Context, completion: @escaping (RelayWidgetEntry) -> Void) {
        completion(loadEntry())
    }

    func getTimeline(in context: Context, completion: @escaping (Timeline<RelayWidgetEntry>) -> Void) {
        let entry = loadEntry()
        let next = Calendar.current.date(byAdding: .minute, value: 5, to: Date()) ?? Date().addingTimeInterval(300)
        completion(Timeline(entries: [entry], policy: .after(next)))
    }
}

struct CyberRelayWidgetEntryView: View {
    var entry: RelayWidgetEntry
    @Environment(\.widgetFamily) var family

    var accentColor: Color {
        entry.isOn ? Color(red: 0.98, green: 0.75, blue: 0.14) : Color(red: 0.06, green: 0.73, blue: 0.51)
    }

    var body: some View {
        ZStack {
            Color(red: 0.03, green: 0.05, blue: 0.09)
            if family == .systemSmall {
                VStack(alignment: .leading, spacing: 6) {
                    HStack {
                        Text(entry.modeLabel)
                            .font(.caption2.bold())
                            .foregroundColor(accentColor)
                        Spacer()
                        Text(entry.connSource)
                            .font(.system(size: 9, weight: .bold))
                            .foregroundColor(.gray)
                    }
                    Text(entry.timerValue)
                        .font(.title2.monospacedDigit().bold())
                        .foregroundColor(.white)
                    Text("Load: \(entry.loadWatts)")
                        .font(.caption2)
                        .foregroundColor(.cyan)
                    Text("ESP: \(entry.espTotalWh)")
                        .font(.caption2)
                        .foregroundColor(.green)
                    Link(destination: URL(string: "cyberrelay://toggle")!) {
                        Text(entry.isOn ? "STOP" : "START")
                            .font(.caption.bold())
                            .frame(maxWidth: .infinity)
                            .padding(.vertical, 5)
                            .background(entry.isOn ? Color.red : Color.green)
                            .foregroundColor(.white)
                            .cornerRadius(8)
                    }
                }
                .padding(12)
            } else {
                HStack(spacing: 14) {
                    VStack(alignment: .leading, spacing: 4) {
                        Text("CYBER-RELAY EV RTOS • \(entry.connSource)")
                            .font(.caption2.bold())
                            .foregroundColor(.green)
                        Text(entry.timerValue)
                            .font(.title.monospacedDigit().bold())
                            .foregroundColor(.white)
                        Text("\(entry.modeLabel) • \(entry.subText)")
                            .font(.caption2)
                            .foregroundColor(.gray)
                            .lineLimit(1)
                    }
                    Spacer()
                    VStack(alignment: .trailing, spacing: 6) {
                        Text("Load: \(entry.loadWatts)")
                            .font(.caption.bold())
                            .foregroundColor(.cyan)
                        Text("Stored: \(entry.espTotalWh)")
                            .font(.caption.bold())
                            .foregroundColor(.green)
                        Link(destination: URL(string: "cyberrelay://toggle")!) {
                            Text(entry.isOn ? "STOP" : "START")
                                .font(.caption.bold())
                                .padding(.horizontal, 14)
                                .padding(.vertical, 6)
                                .background(entry.isOn ? Color.red : Color.green)
                                .foregroundColor(.white)
                                .cornerRadius(8)
                        }
                    }
                }
                .padding(14)
            }
        }
    }
}

@main
struct CyberRelayWidget: Widget {
    let kind: String = "CyberRelayWidget"

    var body: some WidgetConfiguration {
        StaticConfiguration(kind: kind, provider: RelayTimelineProvider()) { entry in
            if #available(iOS 17.0, *) {
                CyberRelayWidgetEntryView(entry: entry)
                    .containerBackground(Color(red: 0.03, green: 0.05, blue: 0.09), for: .widget)
            } else {
                CyberRelayWidgetEntryView(entry: entry)
            }
        }
        .configurationDisplayName("CyberRelay EV Control")
        .description("Live timer, ESP total Wh, load watts, and 1-tap Start/Stop.")
        .supportedFamilies([.systemSmall, .systemMedium])
    }
}
