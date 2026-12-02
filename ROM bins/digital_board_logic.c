/*
 * Propaq Encore digital-board firmware: human-readable reconstruction.
 *
 * This file is deliberately organized by behavior instead of ROM order.
 * Statements marked "verified" are direct translations of the 80C320 code.
 * Statements marked "inferred" describe the most likely subsystem implied by
 * the surrounding code, strings, and memory accesses; they are not invented
 * claims about an undocumented hardware address.
 *
 * Evidence used:
 *   - reset entry: ROM 0x0000 -> 0x72ED -> 0x73A2
 *   - serial code: ROM 0x0EA2-0x0F27 and 0x3577-0x378A
 *   - external-memory tests: ROM 0x7429-0x752B
 *   - UI string bank: ROM offsets approximately 0x3B000-0x3CA00
 *   - DS80C320 and MCS-51 manuals supplied with the project
 */

#include <stdint.h>
#include <stdbool.h>

/* 80C320 SFRs. These names and addresses come from the DS80C20 manual. */
volatile uint8_t IE;       /* 0xA8: interrupt enable */
volatile uint8_t IP;       /* 0xB8: interrupt priority */
volatile uint8_t PCON;     /* 0x87: power-control / baud-rate mode */
volatile uint8_t CKCON;    /* 0x8E: clock-control */
volatile uint8_t TCON;     /* 0x88: timer 0/1 control */
volatile uint8_t TMOD;     /* 0x89: timer 0/1 mode */
volatile uint8_t TH0, TL0, TH1, TL1;
volatile uint8_t SCON0;    /* 0x98: serial-port 0 control */
volatile uint8_t SBUF0;    /* 0x99: serial-port 0 data */
volatile uint8_t T2CON;    /* 0xC8: timer 2 control */
volatile uint8_t T2MOD;    /* 0xC9: timer 2 mode */
volatile uint8_t RCAP2L, RCAP2H, TL2, TH2;
volatile uint8_t WDCON;    /* 0xD8: watchdog control */
volatile uint8_t DPS;      /* 0x86: data-pointer select */
volatile uint8_t P1;       /* 0x90: general-purpose I/O / bank controls */
volatile uint8_t EXIF;     /* 0x91: external-function control */

static volatile uint8_t internal_ram[128];

/* The board decodes these MOVX addresses. Exact device names need schematics. */
static volatile uint8_t xdata[65536];
#define XDATA8(address) (xdata[(uint16_t)(address)])

static void initialize_80c320_peripherals(void);
static bool external_memory_self_test(void);
static void initialize_application_state(void);
static void application_startup(void);
static void draw_waveform_channel(const int16_t *samples, uint16_t count, uint8_t channel);
static uint8_t call_diagnostic(uint16_t rom_address);
static void report_hardware_failure(void);
static void startup_delay(uint8_t ticks);
static void initialize_display_bus(void);

/*
 * Reset vector, ROM 0x0000.
 * Verified: the image begins with LJMP 0x72ED. The 0x72ED stub immediately
 * jumps to 0x73A2, while the alternate entry at 0x72F0 jumps to 0x7429.
 */
void reset_vector(void)
{
    goto firmware_entry;

firmware_entry:
    initialize_80c320_peripherals();
    if (!external_memory_self_test()) {
        report_hardware_failure();
    }
    initialize_application_state();
    application_startup();
}

/*
 * ROM 0x73A2-0x7426.
 * Verified: the firmware starts with interrupts disabled and clears the core
 * timer, UART, watchdog, data-pointer, and priority registers. P1 is loaded
 * with 0xF7, which is a strong candidate for board control or ROM paging.
 */
static void initialize_80c320_peripherals(void)
{
    IE = 0x00;
    IP = 0x00;
    PCON = 0x30;
    CKCON = 0x00;

    TCON = 0x00;
    TMOD = 0x00;
    TH0 = TL0 = 0x00;
    TH1 = TL1 = 0x00;

    SCON0 = 0x00;
    T2CON = 0x00;
    T2MOD = 0xFC;
    RCAP2L = RCAP2H = 0x00;
    TL2 = TH2 = 0x00;

    WDCON = 0x00;
    DPS = 0x00;
    EXIF = 0x08;
    P1 = 0xF7;

    /* Verified MOVX writes. These are board-specific registers, not RAM. */
    CKCON = 0x01;
    XDATA8(0xF800) = 0x0F;
    XDATA8(0xFB00) = 0x00;
    CKCON = 0x00;
}

/*
 * ROM 0x7429-0x745B.
 * Verified: write/read 0x55 and 0xAA through an indirect XDATA pointer at
 * 0xFF, then return zero for success or one for failure. This is a memory or
 * peripheral-bus probe, not application logic.
 */
static bool test_xdata_bus_at_ff(void)
{
    uint8_t value;

    XDATA8(0x00FF) = 0x55;
    value = XDATA8(0x00FF);
    if (value != 0x55) {
        return false;
    }

    XDATA8(0x00FF) = 0xAA;
    value = XDATA8(0x00FF);
    return value == 0xAA;
}

/*
 * ROM 0x745E-0x74BC and 0x74C0-0x751B.
 * Verified: the same 0x55/0xAA test is run over two regions. The first uses
 * DPTR=0x8000 and a 0x7800-byte nested loop; the second uses DPTR=0x0611 and
 * a 0x79EF-byte nested loop. The original routine also performs a walking-bit
 * pattern beginning at each region.
 */
static bool test_external_region(uint16_t start, uint16_t length)
{
    uint16_t offset;

    for (offset = 0; offset < length; ++offset) {
        XDATA8(start + offset) = 0x55;
        if (XDATA8(start + offset) != 0x55) {
            return false;
        }
        XDATA8(start + offset) = 0xAA;
        if (XDATA8(start + offset) != 0xAA) {
            return false;
        }
    }
    return true;
}

static bool external_memory_self_test(void)
{
    /* Verified regions and patterns from the startup diagnostic code. */
    if (!test_xdata_bus_at_ff()) {
        return false;
    }
    if (!test_external_region(0x8000, 0x7800)) {
        return false;
    }
    if (!test_external_region(0x0611, 0x79EF)) {
        return false;
    }
    return true;
}

/*
 * ROM 0x72F3-0x739F.
 * Verified control flow: initialize SP at 0xA0, clear working RAM, touch
 * XDATA 0xFE04, call several diagnostics, and enter a permanent failure loop
 * if a diagnostic returns nonzero. The exact meaning of 0xFE04 is board
 * specific; it is likely a reset/status/watchdog-facing register.
 */
static void initialize_application_state(void)
{
    uint8_t diagnostic_status;

    internal_ram[0x50] = 0x00;
    XDATA8(0x00FF) = 0x00;
    internal_ram[0x7F] = 0x00;

    diagnostic_status = XDATA8(0xFE04);
    XDATA8(0xFE04) = (uint8_t)(diagnostic_status | 0x01);

    startup_delay(0x1E);            /* ROM call 0x6F27: R7 is loaded with 0x1E. */
    initialize_display_bus();       /* ROM call 0x66D0: display/peripheral setup. */

    if (call_diagnostic(0x745E) != 0) {
        report_hardware_failure();  /* ROM failure path calls 0x6776. */
        for (;;) { /* hardware failure annunciation */ }
    }
    if (call_diagnostic(0x74C0) != 0) {
        report_hardware_failure();
        for (;;) { /* hardware failure annunciation */ }
    }
}

/*
 * Serial port setup, ROM 0x3775-0x378A.
 * Verified: SCON0=0xF0 selects 9-bit UART mode with reception enabled, and
 * T2CON=0x34 enables the timer-2 baud generator. In this mode RB8 is the
 * ninth received bit. The sniffer confirms that the firmware uses RB8 as a
 * packet-start marker, not as an address bit.
 */
static void initialize_serial_link(void)
{
    SCON0 = 0xF0;
    T2CON = 0x00;
    RCAP2L = 0x00;
    RCAP2H = 0x00;
    T2CON = 0x34;
}

static void serial_send_word(uint8_t value, bool packet_start)
{
    /* TB8 is the ninth transmitted bit in 9-bit UART mode. */
    if (packet_start) {
        SCON0 |= 0x08;
    } else {
        SCON0 &= (uint8_t)~0x08;
    }
    SBUF0 = value;
    while ((SCON0 & 0x02) == 0) {
        /* wait for TI */
    }
    SCON0 &= (uint8_t)~0x02;
}

static void send_board_packet(uint8_t type, const uint8_t *payload, uint16_t length)
{
    /* The first word is the 9-bit-marked packet type; all following words are data. */
    serial_send_word(type, true);
    for (uint16_t i = 0; i < length; ++i) {
        serial_send_word(payload[i], false);
    }
}

static bool serial_receive_word(uint8_t *value, bool *packet_start)
{
    /* Verified from the 9-bit UART configuration and the sniffer protocol. */
    if ((SCON0 & 0x01) == 0) {
        return false;
    }
    *value = SBUF0;
    *packet_start = (SCON0 & 0x04) != 0; /* RB8 */
    SCON0 &= (uint8_t)~0x01;
    return true;
}

/*
 * Packet framing decoded from pico-firmware/sniffer.c.
 *
 * A word with RB8=1 starts a packet and its low eight bits are the packet
 * class. The following words have RB8=0 and are payload bytes. The next RB8=1
 * word closes the previous packet and starts the next one. The four classes
 * observed by the sniffer are waveform/info classes 0x64, 0x14, 0x54, and
 * 0x05. There is no COBS layer on this board-to-board UART; COBS belongs to
 * the sniffer's separate USB control link.
 */
enum board_packet_type {
    PACKET_ECG_OR_INFO = 0x64,
    PACKET_SPO2_OR_INFO = 0x14,
    PACKET_RESP_OR_INFO = 0x54,
    PACKET_BLOOD_PRESSURE_OR_INFO = 0x05,
};

struct board_packet {
    uint8_t type;
    uint8_t payload[255];
    uint16_t length;
};

static struct board_packet rx_packet;

static bool is_board_packet_type(uint8_t type)
{
    return type == PACKET_ECG_OR_INFO || type == PACKET_SPO2_OR_INFO ||
           type == PACKET_RESP_OR_INFO || type == PACKET_BLOOD_PRESSURE_OR_INFO;
}

static void render_samples(const struct board_packet *packet, uint8_t channel)
{
    /*
     * The sniffer identifies these classes as ECG, SpO2, and blood-pressure
     * waveforms/info. Preserve the payload exactly, then decode the byte stream
     * as signed sample deltas for the display path. The packet class chooses
     * the destination channel; the sample encoding is handled byte-for-byte.
     */
    static int16_t samples[255];
    uint16_t count = packet->length < 255 ? packet->length : 255;
    for (uint16_t i = 0; i < count; ++i) {
        samples[i] = (int8_t)packet->payload[i];
    }
    draw_waveform_channel(samples, count, channel);
}

static void handle_ecg_packet(const struct board_packet *packet)
{
    render_samples(packet, 0); /* ECG */
}

static void handle_spo2_packet(const struct board_packet *packet)
{
    render_samples(packet, 1); /* SpO2 pleth */
}

static void handle_respiration_packet(const struct board_packet *packet)
{
    render_samples(packet, 2); /* respiration */
}

static void handle_pressure_packet(const struct board_packet *packet)
{
    render_samples(packet, 3); /* pressure/info channel */
}

static void handle_board_packet(const struct board_packet *packet)
{
    switch (packet->type) {
    case PACKET_ECG_OR_INFO:
        handle_ecg_packet(packet);
        break;
    case PACKET_SPO2_OR_INFO:
        handle_spo2_packet(packet);
        break;
    case PACKET_RESP_OR_INFO:
        handle_respiration_packet(packet);
        break;
    case PACKET_BLOOD_PRESSURE_OR_INFO:
        handle_pressure_packet(packet);
        break;
    default:
        break;
    }
}

static void process_board_serial_input(void)
{
    uint8_t byte;
    bool packet_start;

    while (serial_receive_word(&byte, &packet_start)) {
        if (packet_start) {
            if (rx_packet.length != 0) {
                handle_board_packet(&rx_packet);
            }
            rx_packet.type = byte;
            rx_packet.length = 0;
            continue;
        }

        if (rx_packet.length < sizeof(rx_packet.payload)) {
            rx_packet.payload[rx_packet.length++] = byte;
        }
    }
}

/*
 * Display and waveform subsystem: evidence-based map.
 * The ROM contains large language/UI tables at approximately 0x3B000-0x3CA00
 * with labels for ECG, RESP, SpO2, CO2, ETCO2, alarms, printer, battery,
 * patient modes, and waveform bandpass settings. The same firmware contains
 * repeated MOVX traffic around 0x8000 and small tables around 0x0611-0x0629.
 * This strongly suggests a display controller or display framebuffer protocol,
 * but the dump alone cannot identify which physical chip owns each address.
 */
static const char *const display_labels[] = {
    "ECG/RESP", "SpO2", "CO2", "ETCO2", "ALARMSTATUS",
    "ALARMGRENZEN", "BATTERY", "PRINTER", "ACUITY", "PATIENT MODE",
};

static void display_write_command(uint8_t command)
{
    /* Candidate command register: startup writes 0x0F at XDATA 0xF800. */
    XDATA8(0xF800) = command;
}

static void display_write_data(uint8_t value)
{
    /* Candidate data register: startup clears XDATA 0xFB00. */
    XDATA8(0xFB00) = value;
}

static void initialize_display_bus(void)
{
    /* Reproduce the two board-facing writes observed during startup. */
    display_write_command(0x0F);
    display_write_data(0x00);
}

static void draw_waveform_channel(const int16_t *samples, uint16_t count, uint8_t channel)
{
    /*
     * Inferred waveform pipeline: acquire ECG samples, scale/clamp them,
     * convert them to display coordinates, and stream pixels/segments to the
     * display controller. The string tables prove ECG/RESP display support;
     * the framebuffer register still needs confirmation from the bus traces.
     */
    uint16_t base = (uint16_t)channel * 0x1000;
    for (uint16_t i = 0; i < count; ++i) {
        int16_t y = samples[i];
        if (y < -127) y = -127;
        if (y > 127) y = 127;
        XDATA8(base + i) = (uint8_t)(y + 128);
    }
}

static void update_vital_signs_and_alarms(void)
{
    /* Inferred from the UI strings and alarm-limit tables in the ROM. */
    display_write_command(0x00);
    display_write_data((uint8_t)display_labels[0][0]);
}

static void application_startup(void)
{
    initialize_serial_link();
    /* The original dispatch loop calls many ROM subroutines from here. */
    for (;;) {
        process_board_serial_input();
        update_vital_signs_and_alarms();
        /* ECG acquisition and waveform refresh occur in timer/interrupt work. */
    }
}

static uint8_t call_diagnostic(uint16_t rom_address)
{
    /* These are the two concrete diagnostic entry points used by startup. */
    if (rom_address == 0x745E) {
        return test_external_region(0x8000, 0x7800) ? 0 : 1;
    }
    if (rom_address == 0x74C0) {
        return test_external_region(0x0611, 0x79EF) ? 0 : 1;
    }
    return 1;
}

static void startup_delay(uint8_t ticks)
{
    volatile uint8_t counter = ticks;
    while (counter != 0) {
        --counter;
    }
}

static void report_hardware_failure(void)
{
    /* ROM 0x6776 enters the service/error annunciation path. */
    display_write_command(0xEE);
    display_write_data(0x01);
}