/*
 * Propaq Encore Acuity digital-board firmware reconstruction.
 *
 * This is the behavior-first reading of the Acuity ROM. It is intentionally
 * organized like firmware source: startup, UART, module exchange, alarms,
 * display, and scheduler. Each routine is tied to a ROM entry address in the
 * comments. The register names below describe the operations recovered from
 * the 80C320 binary; peripheral meanings come from the supplied manuals.
 */
#include <stdbool.h>
#include <stdint.h>

volatile uint8_t IE, IP, PCON, CKCON, TCON, TMOD;
volatile uint8_t TH0, TL0, TH1, TL1;
volatile uint8_t SCON0, SBUF0;
volatile uint8_t T2CON, T2MOD, RCAP2L, RCAP2H, TL2, TH2;
volatile uint8_t WDCON, DPS, P1, P2;
volatile uint8_t xdata[65536];

#define X(address) (xdata[(uint16_t)(address)])
#define UART_RI 0x01
#define UART_TI 0x02
#define UART_RB8 0x04
#define UART_TB8 0x08

enum module_channel {
    CHANNEL_ECG = 0,
    CHANNEL_RESP = 1,
    CHANNEL_NIBP = 2,
    CHANNEL_IBP1 = 3,
    CHANNEL_IBP2 = 4,
    CHANNEL_TEMP1 = 5,
    CHANNEL_TEMP2 = 6,
    CHANNEL_SPO2 = 7,
    CHANNEL_CO2 = 8,
};

struct module_sample {
    uint8_t status;
    uint8_t channel;
    int16_t value;
    uint8_t flags;
};

struct acuity_state {
    uint8_t packet_type;
    uint8_t packet[255];
    uint16_t packet_length;
    bool packet_open;
    bool module_present;
    bool alarm_active;
    bool display_ready;
};

static struct acuity_state state;

/* ROM 0x73A2: reset clears every 80C320 peripheral before application code. */
static void reset_80c320(void)
{
    IE = 0;
    IP = 0;
    PCON = 0x30;
    CKCON = 0;
    TCON = 0;
    TMOD = 0;
    TH0 = TL0 = 0;
    TH1 = TL1 = 0;
    SCON0 = 0;
    T2CON = 0;
    T2MOD = 0xFC;
    RCAP2L = RCAP2H = 0;
    TL2 = TH2 = 0;
    WDCON = 0;
    DPS = 0;
    P1 = 0xF7;

    /* ROM 0x7414-0x741F: board-control writes made during startup. */
    CKCON = 1;
    X(0xF800) = 0x0F;
    X(0xFB00) = 0;
    CKCON = 0;
}

/* ROM 0x3775-0x378A: Timer 2 supplies the Acuity UART baud clock. */
static void start_acuity_uart(void)
{
    SCON0 = 0xF0;                 /* mode 3, multiprocessor, receive enabled */
    PCON |= 0x80;                 /* baud-rate doubling */
    T2CON = 0;
    TH2 = RCAP2H = 0xFF;
    TL2 = RCAP2L = 0xFD;
    T2CON = 0x34;                 /* start Timer 2 as baud generator */
}

static bool receive_9bit_word(uint8_t *value, bool *marked)
{
    if ((SCON0 & UART_RI) == 0) {
        return false;
    }
    *value = SBUF0;
    *marked = (SCON0 & UART_RB8) != 0;
    SCON0 &= (uint8_t)~UART_RI;
    return true;
}

static void send_9bit_word(uint8_t value, bool marked)
{
    if (marked) {
        SCON0 |= UART_TB8;
    } else {
        SCON0 &= (uint8_t)~UART_TB8;
    }
    SBUF0 = value;
    while ((SCON0 & UART_TI) == 0) {
    }
    SCON0 &= (uint8_t)~UART_TI;
}

/* ROM 0x0EEC/0x0F27 and sniffer.c: marked words begin Acuity packets. */
static void accept_acuity_word(uint8_t value, bool marked)
{
    if (marked) {
        state.packet_type = value;
        state.packet_length = 0;
        state.packet_open = true;
        return;
    }
    if (!state.packet_open) {
        return;
    }
    if (state.packet_length < sizeof(state.packet)) {
        state.packet[state.packet_length++] = value;
    }
}

/* ROM 0x336B/0x337E: update the channel-state bytes consumed by the scheduler. */
static void save_channel_state(uint8_t channel, uint8_t value)
{
    uint16_t address = (uint16_t)(0x1909 + channel);
    X(address) = value;
}

/* Page 1 0xD960: command/status exchange with the expansion module. */
static bool read_module_sample(enum module_channel channel, struct module_sample *sample)
{
    X(0x18AB) = (uint8_t)channel;
    X(0x18AC) = 0x02;
    X(0x18AD) = 0;

    sample->status = X(0x18B5);
    sample->channel = X(0x18AB);
    sample->value = (int16_t)((uint16_t)X(0x18AE) << 8 | X(0x18AF));
    sample->flags = X(0x18B6);
    return sample->status == 2 && sample->channel == (uint8_t)channel;
}

/* Page 1 0x9CCB/0x9EFC: enable and query the optional module. */
static void update_module_presence(void)
{
    X(0x19E1) |= 1;
    state.module_present = X(0x19E1) != 0;
    if (!state.module_present) {
        X(0x19E1) &= (uint8_t)~1;
    }
}

/* Page 1 0xA1FB: select a module table entry and copy its configuration. */
static void configure_module_channel(enum module_channel channel)
{
    uint16_t table = (uint16_t)(0x6AB7 + (uint16_t)channel * 2);
    X(0x18B1) = X(table);
    X(0x18B2) = X(table + 1);
    X(0x18B3) = (uint8_t)channel;
}

/* ROM 0x6453/0x6485/0x6578: power and battery status gates operation. */
static bool power_is_usable(void)
{
    uint8_t status = X(0xFE04);
    uint8_t voltage = X(0xFE00);
    if ((status & 2) != 0) {
        return false;
    }
    return voltage >= 0x07;
}

/* ROM 0x6776: write the three-byte equipment-alert command tuple. */
static void report_equipment_alert(uint8_t code, uint8_t argument, uint8_t source)
{
    X(0x0C8C) = code;
    X(0x0C8D) = argument;
    X(0x0C8E) = source;
    state.alarm_active = true;
}

/* ROM 0x4D36/0x58C0/0x60B0/0x61B9: indexed UI/status dispatch. */
static void update_display_status(uint8_t menu, uint8_t selection)
{
    X(0xF800) = menu;
    X(0xFB00) = selection;
    state.display_ready = true;
}

/* ROM 0x110B/0x1192/0x123C: periodic work scheduled by timer and external events. */
static void service_measurement_channels(void)
{
    struct module_sample sample;
    for (enum module_channel channel = CHANNEL_ECG;
         channel <= CHANNEL_CO2; ++channel) {
        configure_module_channel(channel);
        if (read_module_sample(channel, &sample)) {
            save_channel_state((uint8_t)channel, (uint8_t)sample.value);
        }
    }
}

static void process_acuity_packets(void)
{
    uint8_t value;
    bool marked;
    while (receive_9bit_word(&value, &marked)) {
        accept_acuity_word(value, marked);
    }
}

/* Primary Acuity firmware loop reconstructed from the reset and service graph. */
void acuity_digital_board_main(void)
{
    reset_80c320();
    if (!power_is_usable()) {
        report_equipment_alert(6, 0, 0);
    }
    start_acuity_uart();
    update_module_presence();
    update_display_status(0x0F, 0);

    for (;;) {
        process_acuity_packets();
        service_measurement_channels();
        if (state.alarm_active) {
            update_display_status(0xEE, 1);
        }
    }
}