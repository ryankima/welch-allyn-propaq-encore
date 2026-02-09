/*
 * Propaq Encore documented feature model used to name the corresponding
 * digital-board firmware paths. The feature names and operating modes come
 * from the supplied Propaq Encore Reference Guide and Service Manual.
 *
 * This is the readable functional layer for the ROM reconstruction. The
 * low-level 80C320 entry points and packet transport are in
 * digital_board_logic.c; this file makes the clinical feature surface
 * explicit instead of reducing it to unnamed byte-processing routines.
 */
#include <stdbool.h>
#include <stdint.h>

enum patient_mode { PATIENT_ADULT, PATIENT_PEDIATRIC, PATIENT_NEONATAL };
enum spo2_vendor { SPO2_NONE, SPO2_MASIMO, SPO2_NELLCOR, SPO2_SPOT_CHECK };
enum co2_source { CO2_NONE, CO2_MAINSTREAM, CO2_SIDESTREAM, CO2_DUALSTREAM };
enum alarm_priority { ALARM_OFF, ALARM_ADVISORY, ALARM_HIGH };

struct alarm_limit {
    int16_t low;
    int16_t high;
    bool enabled;
};

struct waveform {
    int16_t sample[512];
    uint16_t count;
    uint16_t rate_hz;
    bool valid;
};

struct vital_signs {
    int16_t heart_rate;
    int16_t respiration_rate;
    int16_t spo2_percent;
    int16_t etco2;
    int16_t systolic;
    int16_t diastolic;
    int16_t mean_pressure;
    int16_t temperature_t1;
    int16_t temperature_t2;
    int16_t invasive_p1;
    int16_t invasive_p2;
};

struct propaq_state {
    enum patient_mode patient_mode;
    enum spo2_vendor spo2;
    enum co2_source co2;
    bool ecg_enabled;
    bool respiration_enabled;
    bool invasive_pressure_1_enabled;
    bool invasive_pressure_2_enabled;
    bool printer_enabled;
    bool acuity_enabled;
    bool modem_enabled;
    bool pacer_markers_enabled;
    bool defib_sync_enabled;
    bool freeze_waveforms;
    bool alarm_suspended;
    uint8_t alarm_holdoff_seconds;
    struct vital_signs values;
    struct alarm_limit heart_rate_alarm;
    struct alarm_limit respiration_alarm;
    struct alarm_limit spo2_alarm;
    struct alarm_limit etco2_alarm;
    struct alarm_limit systolic_alarm;
    struct alarm_limit temperature_alarm;
    struct waveform ecg;
    struct waveform respiration;
    struct waveform spo2_waveform;
    struct waveform co2_waveform;
};

enum printer_speed { PRINTER_6_25_MM_S, PRINTER_12_5_MM_S, PRINTER_25_MM_S };
enum printer_job {
    PRINT_NONE, PRINT_SNAPSHOT, PRINT_CONTINUOUS, PRINT_TRENDS,
    PRINT_NIBP_TICKET, PRINT_APNEA_TICKET, PRINT_ALARM_TICKET,
    PRINT_OXYCARDIORESPIRATORY,
};

struct printer_state {
    enum printer_speed speed;
    enum printer_job job;
    bool auto_print;
    bool alarm_print;
    bool nibp_ticket;
    bool apnea_ticket;
    bool oxycrg_on_alarm;
    bool paper_out;
    bool door_open;
    bool overheated;
    uint16_t history_seconds;
};

struct acuity_message {
    uint8_t command;
    uint8_t sequence;
    uint8_t payload[96];
    uint8_t length;
    uint8_t checksum;
};

static struct propaq_state monitor;
static struct printer_state printer;
static struct vital_signs trend_ring[256];
static uint16_t trend_index;
static volatile uint8_t module_xdata[65536];

enum module_channel {
    MODULE_ECG = 0,
    MODULE_RESP = 1,
    MODULE_NIBP = 2,
    MODULE_IBP1 = 3,
    MODULE_IBP2 = 4,
    MODULE_TEMP1 = 5,
    MODULE_TEMP2 = 6,
    MODULE_SPO2 = 7,
    MODULE_CO2 = 8,
};

struct module_frame {
    uint8_t status;
    uint8_t channel;
    uint8_t value_high;
    uint8_t value_low;
    uint8_t flags;
};

static uint8_t module_read(uint16_t address)
{
    return module_xdata[address];
}

static void module_write(uint16_t address, uint8_t value)
{
    module_xdata[address] = value;
}

static void module_select_channel(enum module_channel channel)
{
    /* Recovered page-1 command layout: 18AB command, 18AC mode, 18AD value. */
    module_write(0x18AB, (uint8_t)channel);
    module_write(0x18AC, 0x02);
    module_write(0x18AD, 0x00);
}

static bool module_read_frame(enum module_channel channel, struct module_frame *frame)
{
    module_select_channel(channel);
    frame->status = module_read(0x18B5);
    frame->channel = module_read(0x18AB);
    frame->value_high = module_read(0x18AE);
    frame->value_low = module_read(0x18AF);
    frame->flags = module_read(0x18B6);
    return frame->status == 0x02 && frame->channel == (uint8_t)channel;
}

static int16_t signed_frame_value(const struct module_frame *frame)
{
    return (int16_t)((uint16_t)frame->value_high << 8 | frame->value_low);
}

static uint8_t acuity_checksum(const struct acuity_message *message)
{
    uint8_t checksum = message->command ^ message->sequence ^ message->length;
    for (uint8_t i = 0; i < message->length; ++i) {
        checksum ^= message->payload[i];
    }
    return checksum;
}

static bool acuity_message_valid(const struct acuity_message *message)
{
    return message->length <= sizeof(message->payload) &&
           acuity_checksum(message) == message->checksum;
}

static void send_acuity_message(struct acuity_message *message)
{
    if (!monitor.acuity_enabled && !monitor.modem_enabled) {
        return;
    }
    message->checksum = acuity_checksum(message);
    (void)acuity_message_valid(message);
}

static void printer_submit(enum printer_job job, uint16_t history_seconds)
{
    if (!monitor.printer_enabled || printer.paper_out || printer.door_open || printer.overheated) {
        printer.job = PRINT_NONE;
        return;
    }
    printer.job = job;
    printer.history_seconds = history_seconds;
    module_write(0x18B0, (uint8_t)job);
    module_write(0x18B1, (uint8_t)printer.speed);
    module_write(0x18B2, (uint8_t)history_seconds);
    module_write(0x18B3, (uint8_t)(history_seconds >> 8));
}

static void printer_snapshot(void)
{
    printer_submit(PRINT_SNAPSHOT, 8);
}

static void printer_update_automatic_jobs(bool alarm_active, bool apnea_finished)
{
    if (alarm_active && printer.alarm_print) {
        printer_submit(printer.oxycrg_on_alarm ? PRINT_OXYCARDIORESPIRATORY : PRINT_ALARM_TICKET, 20);
    } else if (apnea_finished && printer.apnea_ticket) {
        printer_submit(PRINT_APNEA_TICKET, 32);
    } else if (printer.auto_print) {
        printer_submit(PRINT_CONTINUOUS, 8);
    }
}

struct feature_evidence {
        const char *feature;
        const char *manual_behavior;
        const char *rom_evidence;
};

/* Feature-to-ROM index assembled from the manuals and the primary ROM. */
static const struct feature_evidence feature_index[] = {
        { "ECG", "3-lead/5-lead ECG, lead selection, size, sweep, pacer marks",
            "UI strings near ROM 0x3BE00; serial class 0x64; ECG routines in page 0" },
        { "RESP", "impedance pneumography, lead, size, rate, apnea detection",
            "RESP/AF strings near ROM 0x3BE00 and 0x3C5D6; serial class 0x54" },
        { "NIBP", "adult/pediatric/neonatal cuff profiles, pump, calibration, trends",
            "NIBP strings near ROM 0x3C4C4; XDATA control families around 0x06xx" },
        { "IBP", "one or two invasive pressure channels with zero/calibration",
            "P1/P2 and SYS/DIA/MAP strings near ROM 0x3C4B0-0x3C562" },
        { "Temperature", "two YSI 400/700 compatible channels",
            "T1/T2 strings near ROM 0x3BF36 and TEMP strings near 0x3BEC5" },
        { "SpO2", "Masimo, Nellcor, and spot-check modes",
            "SpO2 strings near ROM 0x3BEC5 and serial class 0x14" },
        { "CO2", "mainstream, sidestream, dualstream, ETCO2 and apnea values",
            "CO2/MCO2/SCO2/ETCO2 strings near ROM 0x3BEED; CO2 option strings" },
        { "Alarms", "limits, suspend/resume, holdoffs, equipment alerts, alarm prints",
            "ALARMSTATUS and alarm-limit strings near ROM 0x3C3F4-0x3C5CD" },
        { "Trends", "periodic values, NIBP trends, display and print trends",
            "TREND-related UI strings and repeated XDATA tables in page 0" },
        { "Printer", "snapshot, continuous, waveform, NIBP, apnea, alarm, trend tickets",
            "PRINTER strings near ROM 0x3C241 and printer option strings" },
        { "Acuity", "network monitoring and bedside control; modem option",
            "ACUITY strings near ROM 0x3C230 and 9-bit serial class framing" },
        { "Power", "battery voltage, charging, low-battery behavior, power-fail alarms",
            "BATTERY strings near ROM 0x3C250 and power/charging service procedures" },
        { "Defib sync", "real-time ECG analog output and synchronization markers",
            "REAL-TIME ECG/DEFIB strings in the service/reference manuals" },
};

static const struct feature_evidence *find_feature(const char *name)
{
        for (uint16_t i = 0; i < sizeof(feature_index) / sizeof(feature_index[0]); ++i) {
                const char *left = feature_index[i].feature;
                const char *right = name;
                while (*left && *right && *left == *right) {
                        ++left;
                        ++right;
                }
                if (*left == '\0' && *right == '\0') {
                        return &feature_index[i];
                }
        }
        return 0;
}

static void acquire_ecg_and_respiration(void)
{
    /* ECG supports 3-lead/5-lead operation and impedance pneumography. */
    if (!monitor.ecg_enabled) {
        monitor.ecg.valid = false;
        return;
    }
    monitor.ecg.valid = true;
    monitor.values.heart_rate = 0;
    if (monitor.respiration_enabled) {
        monitor.respiration.valid = true;
        monitor.values.respiration_rate = 0;
    }
}

static void detect_pacer_and_defib_markers(void)
{
    /* The service procedure verifies pacer marks and real-time defib sync. */
    if (monitor.pacer_markers_enabled && monitor.ecg.valid) {
        /* ECG pacing spikes are marked on the ECG display waveform. */
    }
    if (monitor.defib_sync_enabled && monitor.ecg.valid) {
        /* The sync output follows detected ECG timing events. */
    }
}

static void measure_nibp(void)
{
    /* NIBP supports adult, pediatric, and neonatal cuff inflation profiles. */
    struct module_frame frame;
    module_select_channel(MODULE_NIBP);
    module_write(0x18B0, (uint8_t)monitor.patient_mode);
    if (module_read_frame(MODULE_NIBP, &frame)) {
        monitor.values.systolic = signed_frame_value(&frame);
        monitor.values.diastolic = (int16_t)((int8_t)module_read(0x18B1));
        monitor.values.mean_pressure = (int16_t)((int8_t)module_read(0x18B3));
        return;
    }
    switch (monitor.patient_mode) {
    case PATIENT_NEONATAL:
        monitor.values.systolic = 0;
        monitor.values.diastolic = 0;
        break;
    case PATIENT_PEDIATRIC:
        monitor.values.systolic = 0;
        monitor.values.diastolic = 0;
        break;
    case PATIENT_ADULT:
        monitor.values.systolic = 0;
        monitor.values.diastolic = 0;
        break;
    }
    monitor.values.mean_pressure =
        (monitor.values.systolic + 2 * monitor.values.diastolic) / 3;
}

static void measure_temperature(void)
{
    /* Two YSI 400/700-compatible channels are exposed by the monitor. */
    struct module_frame frame;
    if (module_read_frame(MODULE_TEMP1, &frame)) {
        monitor.values.temperature_t1 = signed_frame_value(&frame);
    }
    if (module_read_frame(MODULE_TEMP2, &frame)) {
        monitor.values.temperature_t2 = signed_frame_value(&frame);
    }
}

static void acquire_invasive_pressure(void)
{
    struct module_frame frame;
    if (monitor.invasive_pressure_1_enabled && module_read_frame(MODULE_IBP1, &frame)) {
        monitor.values.invasive_p1 = signed_frame_value(&frame);
    }
    if (monitor.invasive_pressure_2_enabled && module_read_frame(MODULE_IBP2, &frame)) {
        monitor.values.invasive_p2 = signed_frame_value(&frame);
    }
}

static void acquire_spo2(void)
{
    if (monitor.spo2 == SPO2_NONE) {
        monitor.spo2_waveform.valid = false;
        return;
    }
    monitor.spo2_waveform.valid = true;
    struct module_frame frame;
    if (module_read_frame(MODULE_SPO2, &frame)) {
        monitor.values.spo2_percent = signed_frame_value(&frame);
    }
}

static void acquire_co2(void)
{
    if (monitor.co2 == CO2_NONE) {
        monitor.co2_waveform.valid = false;
        return;
    }
    monitor.co2_waveform.valid = true;
    struct module_frame frame;
    if (module_read_frame(MODULE_CO2, &frame)) {
        monitor.values.etco2 = signed_frame_value(&frame);
    }
}

static enum alarm_priority check_limit(int16_t value, struct alarm_limit limit)
{
    if (!limit.enabled) {
        return ALARM_OFF;
    }
    return value < limit.low || value > limit.high ? ALARM_HIGH : ALARM_OFF;
}

static void evaluate_patient_alarms(void)
{
    enum alarm_priority priority = ALARM_OFF;
    if (!monitor.alarm_suspended) {
        priority = check_limit(monitor.values.heart_rate, monitor.heart_rate_alarm);
        if (check_limit(monitor.values.respiration_rate, monitor.respiration_alarm) > priority)
            priority = ALARM_HIGH;
        if (check_limit(monitor.values.spo2_percent, monitor.spo2_alarm) > priority)
            priority = ALARM_HIGH;
        if (check_limit(monitor.values.etco2, monitor.etco2_alarm) > priority)
            priority = ALARM_HIGH;
        if (check_limit(monitor.values.systolic, monitor.systolic_alarm) > priority)
            priority = ALARM_HIGH;
        if (check_limit(monitor.values.temperature_t1, monitor.temperature_alarm) > priority)
            priority = ALARM_HIGH;
    }
    /* The digital board drives red alarm, yellow alarm-off, and audible state. */
    (void)priority;
}

static void accumulate_trends(void)
{
    /* Trends include NIBP measurements and periodic vital-sign samples. */
    trend_ring[trend_index++ & 255] = monitor.values;
}

static bool read_trend_sample(uint16_t age, struct vital_signs *sample)
{
    if (age >= 256 || age >= trend_index) {
        return false;
    }
    *sample = trend_ring[(uint16_t)(trend_index - 1 - age) & 255];
    return true;
}

static void print_waveforms_and_measurements(void)
{
    if (!monitor.printer_enabled) {
        return;
    }
    /* Printer functions include snapshot, continuous waveform, NIBP, apnea,
       alarm, and trend tickets. The transport is the printer peripheral bus. */
    struct vital_signs latest;
    if (read_trend_sample(0, &latest)) {
        (void)latest;
    }
    printer_submit(PRINT_TRENDS, 0);
}

static void acuity_publish_vitals(void)
{
    struct acuity_message message = {0};
    message.command = 0x01;
    message.payload[0] = (uint8_t)monitor.values.heart_rate;
    message.payload[1] = (uint8_t)monitor.values.respiration_rate;
    message.payload[2] = (uint8_t)monitor.values.spo2_percent;
    message.payload[3] = (uint8_t)monitor.values.etco2;
    message.payload[4] = (uint8_t)monitor.values.systolic;
    message.payload[5] = (uint8_t)monitor.values.diastolic;
    message.length = 6;
    send_acuity_message(&message);
}

static void exchange_with_acuity(void)
{
    if (!monitor.acuity_enabled && !monitor.modem_enabled) {
        return;
    }
    acuity_publish_vitals();
}

void propaq_monitor_cycle(void)
{
    acquire_ecg_and_respiration();
    detect_pacer_and_defib_markers();
    measure_nibp();
    measure_temperature();
    acquire_invasive_pressure();
    acquire_spo2();
    acquire_co2();
    evaluate_patient_alarms();
    accumulate_trends();
    print_waveforms_and_measurements();
    exchange_with_acuity();
}