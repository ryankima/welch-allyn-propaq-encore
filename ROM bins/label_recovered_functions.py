"""Add evidence-based subsystem labels to the recovered reachable listing."""
from pathlib import Path
import re
import sys


ENTRY_RE = re.compile(r"- page (\d+), address `0x([0-9A-F]+)`")
LINE_RE = re.compile(r"page_(\d+)_L_([0-9A-F]+):")

ANCHORS = {
    (0, 0x0EA2): "serial_event_counters_and_uart_packet_output",
    (0, 0x0EEC): "serial_marked_word_transmit",
    (0, 0x0F2E): "serial_message_state_dispatch",
    (0, 0x3563): "serial_receive_flag_and_sbuf0_input",
    (0, 0x3775): "serial_port0_9bit_initialization",
        (0, 0x028E): "display_or_peripheral_bus_transfer",
        (0, 0x7414): "display_and_external_bus_startup_writes",
    (0, 0x745E): "external_memory_walking_pattern_test_8000",
    (0, 0x74C0): "external_memory_walking_pattern_test_0611",
    (0, 0x73A2): "80c320_peripheral_reset_initialization",
}

KNOWN_FUNCTIONS = {
    (0, 0x110B): "timer2_baud_and_scheduler_service",
    (0, 0x1192): "timer1_periodic_service",
    (0, 0x123C): "external_event_service",
    (0, 0x336B): "patient_data_channel_state_machine",
    (0, 0x374E): "serial_and_measurement_transport_dispatch",
    (0, 0x6776): "equipment_alert_and_service_annunciation",
    (0, 0x7680): "display_bus_transfer_helper",
    (0, 0x6453): "power_status_monitor",
    (0, 0x63C4): "power_control_register_initialization",
    (0, 0x641B): "power_source_and_clock_mode_selection",
    (0, 0x6485): "battery_and_power_fail_handler",
    (0, 0x6578): "battery_voltage_and_power_limits",
    (0, 0x34EA): "alarm_and_status_message_formatter",
    (0, 0x751F): "external_memory_pattern_writer",
    (0, 0x752B): "external_memory_pattern_verifier",
    (0, 0x6F27): "startup_delay_and_ram_clear",
    (0, 0x66D0): "peripheral_bus_mode_setup",
    (0, 0x4D36): "menu_status_dispatch_table_selector",
    (0, 0x58C0): "alarm_menu_dispatch_table_selector",
    (0, 0x60B0): "setup_menu_dispatch_table_selector",
    (0, 0x61B9): "patient_mode_dispatch_table_selector",
    (0, 0x337E): "serial_event_scheduler_and_state_clear",
    (0, 0x34AE): "interrupt_and_periodic_service_initialization",
    (0, 0x0E0E): "timer0_event_counter_initialization",
    (0, 0x0920): "timebase_table_lookup_and_counter_update",
    (0, 0x6260): "power_or_equipment_status_dispatch_table",
    (0, 0x634D): "power_state_and_alert_dispatch",
    (0, 0x7680): "display_bus_timer1_initialization",
    (0, 0x0A85): "measurement_limit_compare_and_table_address",
    (0, 0x0CEE): "measurement_record_double_byte_copy",
    (0, 0x0D09): "measurement_sample_capture",
    (0, 0x0D2C): "measurement_sample_decode_and_alarm_check",
    (0, 0x2906): "add_offset_to_data_pointer",
    (0, 0x293B): "increment_paged_buffer_pointer",
    (0, 0x325D): "divide_measurement_for_display_scale",
    (1, 0xD960): "expansion_module_channel_command_dispatch",
    (1, 0x9CCB): "expansion_module_enable_flag",
    (1, 0x9EFC): "expansion_module_status_read",
    (1, 0xA1FB): "expansion_module_table_and_channel_setup",
    (1, 0xF582): "paged_measurement_table_scheduler",
    (1, 0x1A03): "expansion_module_feature_probe_1",
    (1, 0x1A41): "expansion_module_feature_probe_2",
    (1, 0x1B03): "expansion_module_presence_check",
    (1, 0x1B20): "expansion_module_channel_enable_sequence",
    (1, 0x1B43): "expansion_module_mode_command_dispatch",
    (1, 0x1C03): "expansion_module_code_table_selector",
    (1, 0x1C66): "expansion_module_status_command_sequence",
    (1, 0x2A74): "configuration_code_table_lookup",
    (1, 0x2A7F): "configuration_option_dispatch",
    (1, 0x2C59): "configuration_register_pair_writer",
    (1, 0x78A4): "module_table_address_resolver",
    (1, 0x7926): "equipment_alert_bit_setter_20",
    (1, 0x793A): "equipment_alert_bit_setter_40",
    (1, 0x798F): "module_buffer_byte_reader",
    (1, 0x79F1): "module_command_nibble_dispatch",
    (1, 0x7AA8): "module_command_flag_clear",
    (1, 0x7ACF): "module_buffer_increment_and_dispatch",
    (1, 0x7B9C): "module_command_value_dispatch",
    (1, 0x7BEE): "module_status_pair_dispatch",
    (1, 0x7C26): "module_scaled_value_writer",
    (1, 0x7C32): "module_paged_buffer_indexer",
    (1, 0x7C63): "module_rate_counter_update",
    (1, 0x7C6F): "module_command_dispatch_by_mode",
    (0, 0x000E): "measurement_event_service_entry",
    (0, 0x0055): "measurement_flag_and_status_update",
    (0, 0x019C): "measurement_channel_iteration_helper",
    (0, 0x0212): "measurement_status_code_dispatch",
    (0, 0x0ABE): "save_measurement_copy_arguments",
    (0, 0x0ACA): "copy_measurement_record_to_paged_buffer",
    (0, 0x0BF9): "measurement_status_nibble_decode",
    (0, 0x0D0D): "measurement_record_copy_loop",
    (0, 0x0DE9): "indexed_measurement_table_lookup",
    (0, 0x1106): "banked_periodic_service_jump",
    (0, 0x3375): "serial_event_service_loop",
    (0, 0x6761): "format_hex_nibble_for_status_text",
    (0, 0x6B01): "status_table_scan_and_dispatch",
    (0, 0x6C1A): "equipment_status_alert_sequence",
    (0, 0x6EFB): "dual_dptr_xdata_block_transfer",
    (0, 0x72ED): "reset_and_startup_dispatch",
    (0, 0x78A4): "conditional_xdata_byte_read",
    (0, 0x79C5): "xdata_neighbor_addition",
    (0, 0x79DB): "xdata_adjacent_accumulation",
    (0, 0x7D5D): "peripheral_three_byte_command_writer",
    (1, 0x6776): "equipment_alert_and_service_annunciation_bank1",
    (1, 0x6EFB): "dual_dptr_xdata_block_transfer_bank1",
    (1, 0x78A4): "conditional_xdata_byte_read_bank1",
    (1, 0x79C5): "xdata_neighbor_addition_bank1",
    (1, 0x79F1): "module_command_nibble_dispatch_bank1",
    (1, 0x7C32): "module_paged_buffer_indexer_bank1",
    (1, 0x8087): "module_bank_entry_jump_8000",
    (1, 0x811A): "module_bank_entry_jump_8000_alt",
    (1, 0x89B6): "menu_dispatch_table_selector_bank1",
    (1, 0x8A93): "alarm_dispatch_table_selector_bank1",
    (1, 0x8B91): "setup_dispatch_table_selector_bank1",
    (1, 0x8E07): "patient_mode_dispatch_table_selector_bank1",
    (1, 0x9106): "equipment_alert_threshold_writer_ee39",
    (1, 0x916A): "equipment_alert_threshold_writer_ee36",
    (1, 0x932C): "configuration_option_validator",
    (1, 0x9358): "module_status_register_writer_ee62",
    (1, 0x9684): "module_table_entry_scanner",
    (1, 0x9B42): "module_feature_enable_sequence",
    (1, 0x9B91): "module_fault_threshold_alert",
    (1, 0xA999): "clear_module_configuration_state",
    (1, 0xAAFF): "module_error_report_and_state_read",
    (1, 0xDDC0): "initialize_all_module_dispatch_tables",
    (1, 0xDDD6): "enable_all_module_dispatch_tables",
    (1, 0xDE2B): "initialize_module_channel_group_b7",
    (1, 0xDE4B): "initialize_module_channel_group_b9",
    (1, 0xDE6A): "initialize_module_channel_group_bb",
    (1, 0xDE89): "initialize_module_channel_group_bd",
    (1, 0xDECB): "initialize_module_channel_group_c0",
    (1, 0xDEEA): "module_channel_initialization_dispatch",
    (1, 0xDEF9): "module_channel_register_setup",
    (1, 0xDF5B): "module_channel_register_cleanup",
    (1, 0xFA6C): "periodic_module_status_counter",
    (1, 0xFB32): "clear_module_status_flag",
    (1, 0xFCF7): "module_table_value_lookup_and_store",
    (1, 0x09AA): "banked_service_vector_1236",
    (1, 0x0DDD): "bank1_interrupt_return_vector",
    (1, 0x0A5E): "bank1_common_code_entry_vector",
    (1, 0x1303): "bank1_indirect_xdata_entry_vector",
    (1, 0x4EE0): "module_channel_value_reader",
    (1, 0x7D4B): "module_measurement_value_reader",
}


def label_for(text):
    scores = {
        "serial_uart0_packet_transport": ("SBUF0", "SCON0", "0x99", "0x98", "0x9B"),
        "timer_and_scheduler": ("TCON", "T2CON", "TH0", "TL0", "RCAP2", "0x88", "0xC8"),
        "display_bus_candidate": ("0xF800", "0xFB00", "0x8000", "0x8001"),
        "external_memory_diagnostic": ("0x55", "0xAA", "0x8000", "0x0611"),
        "patient_data_state_machine": ("0x0611", "0x0612", "0x0613", "0x0614", "0x1909", "0x190F"),
        "watchdog_power_control": ("WDCON", "PCON", "EXIF", "0xFE04"),
    }
    ranked = sorted(
        ((sum(text.count(term) for term in terms), name) for name, terms in scores.items()),
        reverse=True,
    )
    if ranked[0][0] == 0:
        return "recovered_firmware_routine"
    return ranked[0][1]


def main():
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("digital_board_reachable.c")
    output = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("digital_board_labeled.c")
    graph = Path(sys.argv[3]) if len(sys.argv) > 3 else Path("digital_board_call_graph.md")
    entries = []
    for line in graph.read_text(encoding="ascii").splitlines():
        match = ENTRY_RE.match(line)
        if match:
            entries.append((int(match.group(1)), int(match.group(2), 16)))
    entries = set(entries)
    lines = source.read_text(encoding="ascii").splitlines()
    positions = []
    for index, line in enumerate(lines):
        match = LINE_RE.search(line)
        if match:
            positions.append((index, int(match.group(1)), int(match.group(2), 16)))
    output_lines = []
    for position, (index, page, address) in enumerate(positions):
        if (page, address) not in entries:
            continue
        known = KNOWN_FUNCTIONS.get((page, address))
        if known:
            output_lines.append((index, f"\n/* VERIFIED FUNCTION page {page} 0x{address:04X}: {known} */"))
            continue
        end = positions[position + 1][0] if position + 1 < len(positions) else len(lines)
        window = "\n".join(lines[index:end])
        label = label_for(window)
        output_lines.append((index, f"\n/* FUNCTION page {page} 0x{address:04X}: {label} */"))
    for index, page, address in positions:
        anchor = ANCHORS.get((page, address))
        if anchor:
            output_lines.append((index, f"\n/* VERIFIED ROM ANCHOR page {page} 0x{address:04X}: {anchor} */"))
    inserts = dict(output_lines)
    result = []
    for index, line in enumerate(lines):
        if index in inserts:
            result.append(inserts[index])
        result.append(line)
    output.write_text("\n".join(result) + "\n", encoding="ascii")
    counts = {}
    for _, comment in output_lines:
        label = comment.split(": ", 1)[1].rstrip(" */")
        counts[label] = counts.get(label, 0) + 1
    print(f"labeled functions: {len(output_lines)}")
    print("; ".join(f"{name}={count}" for name, count in sorted(counts.items())))


if __name__ == "__main__":
    main()