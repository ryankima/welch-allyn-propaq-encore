# Recovered digital-board function summary

Each entry is a decoded reachable function window. Constants and calls are evidence extracted from the listing; the purpose is a conservative semantic description.

## Page 0 address `0x001E`
**Name:** `external_memory_diagnostic`
**Likely purpose:** external-memory or peripheral diagnostic
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x0055`
**Name:** `measurement_flag_and_status_update`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x6277, 0x6278, 0x6279, 0x627A, 0x627B, 0x627C, 0x627D, 0x627E, 0x627F, 0x638A, 0x63A0
**Calls:** 0x019C, 0x0212

## Page 0 address `0x019C`
**Name:** `measurement_channel_iteration_helper`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B
**XDATA constants:** none observed
**Calls:** 0x0212

## Page 0 address `0x0212`
**Name:** `measurement_status_code_dispatch`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR, P1
**XDATA constants:** 0x0DE1, 0x0EAC, 0x135F, 0x1360, 0x627D
**Calls:** 0x61BC

## Page 0 address `0x0E0E`
**Name:** `timer0_event_counter_initialization`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** ACC, B, DPTR, P1, TMOD
**XDATA constants:** 0x1354
**Calls:** none observed

## Page 0 address `0x1106`
**Name:** `banked_periodic_service_jump`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xB23C
**Calls:** none observed

## Page 0 address `0x110B`
**Name:** `timer2_baud_and_scheduler_service`
**Likely purpose:** periodic timer or external-event service
**Direct SFRs:** DPTR
**XDATA constants:** 0xC814
**Calls:** none observed

## Page 0 address `0x1174`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x82AD
**Calls:** none observed

## Page 0 address `0x1179`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x837A
**Calls:** none observed

## Page 0 address `0x117E`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xB6C9
**Calls:** none observed

## Page 0 address `0x1183`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xBF01
**Calls:** none observed

## Page 0 address `0x1188`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x8E6B
**Calls:** none observed

## Page 0 address `0x118D`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xBF7C
**Calls:** none observed

## Page 0 address `0x1192`
**Name:** `timer1_periodic_service`
**Likely purpose:** periodic timer or external-event service
**Direct SFRs:** DPTR
**XDATA constants:** 0xC804
**Calls:** none observed

## Page 0 address `0x1197`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x8137
**Calls:** none observed

## Page 0 address `0x119C`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x84AF
**Calls:** none observed

## Page 0 address `0x11A1`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x9A83
**Calls:** none observed

## Page 0 address `0x11A6`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x91D1
**Calls:** none observed

## Page 0 address `0x11AB`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xCE96
**Calls:** none observed

## Page 0 address `0x11B0`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xC573
**Calls:** none observed

## Page 0 address `0x11C9`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x8002
**Calls:** none observed

## Page 0 address `0x11DD`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x8B3D
**Calls:** none observed

## Page 0 address `0x11E2`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xBB1F
**Calls:** none observed

## Page 0 address `0x1200`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xB21D
**Calls:** none observed

## Page 0 address `0x1203`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x1205`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x8165
**Calls:** none observed

## Page 0 address `0x120A`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x8002
**Calls:** none observed

## Page 0 address `0x1214`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xA906
**Calls:** none observed

## Page 0 address `0x1219`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x89B6
**Calls:** none observed

## Page 0 address `0x121E`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x8A93
**Calls:** none observed

## Page 0 address `0x1223`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xCCF7
**Calls:** none observed

## Page 0 address `0x1228`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x843E
**Calls:** none observed

## Page 0 address `0x122D`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xC739
**Calls:** none observed

## Page 0 address `0x1232`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x87D5
**Calls:** none observed

## Page 0 address `0x1237`
**Name:** `external_memory_diagnostic`
**Likely purpose:** external-memory or peripheral diagnostic
**Direct SFRs:** DPTR
**XDATA constants:** 0xAA2A
**Calls:** none observed

## Page 0 address `0x123C`
**Name:** `external_event_service`
**Likely purpose:** periodic timer or external-event service
**Direct SFRs:** DPTR
**XDATA constants:** 0x882B
**Calls:** none observed

## Page 0 address `0x1241`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xA93E
**Calls:** none observed

## Page 0 address `0x1246`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x8E07
**Calls:** none observed

## Page 0 address `0x3109`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x336E`
**Name:** `patient_data_state_machine`
**Likely purpose:** measurement-channel state storage
**Direct SFRs:** DPTR
**XDATA constants:** 0x1909
**Calls:** none observed

## Page 0 address `0x3378`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC
**XDATA constants:** none observed
**Calls:** 0x3381

## Page 0 address `0x3381`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x13C5
**Calls:** 0x0055, 0x110B, 0x3100, 0x336E

## Page 0 address `0x34B1`
**Name:** `recovered_firmware_routine`
**Likely purpose:** power, watchdog, or system-control service
**Direct SFRs:** ACC, CKCON, DPTR, IE, IP, P2, PCON
**XDATA constants:** 0x0202, 0x0213, 0x0215, 0x17EF, 0xF900, 0xFA00, 0xFE04, 0xFFFF
**Calls:** 0x1174, 0x1179, 0x117E, 0x1183, 0x1188, 0x118D, 0x1192, 0x1197, 0x119C, 0x11A1, 0x11A6, 0x11AB, 0x11B0, 0x3751

## Page 0 address `0x3751`
**Name:** `recovered_firmware_routine`
**Likely purpose:** serial port 0 / 9-bit packet transport
**Direct SFRs:** DPTR, PCON, PSW, SCON0, T2CON
**XDATA constants:** 0x0800, 0x0860, 0x190E, 0x190F
**Calls:** none observed

## Page 0 address `0x4D39`
**Name:** `recovered_firmware_routine`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x4D52
**Calls:** 0x6779

## Page 0 address `0x58C3`
**Name:** `recovered_firmware_routine`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x58DC
**Calls:** 0x6779

## Page 0 address `0x60B3`
**Name:** `recovered_firmware_routine`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x60CD
**Calls:** 0x6779

## Page 0 address `0x61BC`
**Name:** `recovered_firmware_routine`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x61D1
**Calls:** 0x6779

## Page 0 address `0x6263`
**Name:** `recovered_firmware_routine`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x6278
**Calls:** 0x6779

## Page 0 address `0x6350`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x0C3D
**Calls:** 0x63C7, 0x641E, 0x6456, 0x6488, 0x657B, 0x6779

## Page 0 address `0x63C7`
**Name:** `recovered_firmware_routine`
**Likely purpose:** power, watchdog, or system-control service
**Direct SFRs:** CKCON, DPTR
**XDATA constants:** 0x0C3D, 0x185E, 0xFE00, 0xFE01, 0xFE02, 0xFE03, 0xFE05
**Calls:** none observed

## Page 0 address `0x641E`
**Name:** `recovered_firmware_routine`
**Likely purpose:** power, watchdog, or system-control service
**Direct SFRs:** CKCON, DPTR
**XDATA constants:** 0x0C3D, 0xFE01, 0xFE02, 0xFE05
**Calls:** none observed

## Page 0 address `0x6456`
**Name:** `recovered_firmware_routine`
**Likely purpose:** power, watchdog, or system-control service
**Direct SFRs:** CKCON, DPTR
**XDATA constants:** 0x0C3D, 0xFE01, 0xFE04
**Calls:** none observed

## Page 0 address `0x6488`
**Name:** `recovered_firmware_routine`
**Likely purpose:** power, watchdog, or system-control service
**Direct SFRs:** ACC, CKCON, DPTR
**XDATA constants:** 0xEE63, 0xEE64, 0xFE00, 0xFE01, 0xFE02, 0xFE03, 0xFE04, 0xFE05, 0xFE07
**Calls:** none observed

## Page 0 address `0x657B`
**Name:** `recovered_firmware_routine`
**Likely purpose:** power, watchdog, or system-control service
**Direct SFRs:** ACC, CKCON, DPTR
**XDATA constants:** 0xEE63, 0xEE65, 0xFE00, 0xFE01, 0xFE02, 0xFE03, 0xFE04, 0xFE05, 0xFE07
**Calls:** none observed

## Page 0 address `0x66D3`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x6764`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x6779`
**Name:** `recovered_firmware_routine`
**Likely purpose:** equipment-alert command writer
**Direct SFRs:** B, CKCON, DPTR, IE, PSW
**XDATA constants:** 0x0C8C, 0x0C8D, 0x0C8E, 0x0C8F, 0x0C90, 0x0C97, 0x0C99, 0x0C9A, 0x0C9B, 0x0C9D, 0x0C9F, 0x0CA1, 0x0CA3, 0x0CA4, 0x61B2, 0x61B4, 0x61B5, 0x61B6, 0x61B8, 0x61B9, 0x61BA, 0x61BB, 0xFC00
**Calls:** 0x001E, 0x1106, 0x11DD, 0x1200, 0x1205, 0x120A, 0x60B3, 0x61BC, 0x6350, 0x6764, 0x79DE

## Page 0 address `0x6B04`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6167, 0x7FFF
**Calls:** 0x3378, 0x6263, 0x6C1D

## Page 0 address `0x6C1D`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x060D, 0x616A, 0x616B, 0x616D, 0x616E, 0x6170, 0x6172, 0x6173, 0x6175, 0x6276, 0xEE2D
**Calls:** 0x001E, 0x0E0E, 0x1106, 0x11C9, 0x11DD, 0x11E2, 0x1214, 0x1219, 0x121E, 0x1223, 0x1228, 0x122D, 0x1232, 0x1237, 0x123C, 0x1241, 0x1246, 0x34B1, 0x4D39, 0x58C3, 0x60B3, 0x6779, 0x6B04, 0x7D60

## Page 0 address `0x6F2A`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x72F0`
**Name:** `recovered_firmware_routine`
**Likely purpose:** serial port 0 / 9-bit packet transport
**Direct SFRs:** ACC, B, CKCON, DPTR, IE, IP, P1, PCON, PSW, SCON0, T2CON, TCON, TMOD, WDCON
**XDATA constants:** 0x0000, 0x0204, 0x0611, 0x73A2, 0x7414, 0x745E, 0xF800, 0xFB00, 0xFE04
**Calls:** 0x61BC, 0x66D3, 0x6779, 0x6F2A, 0x7461, 0x74C3, 0x7522

## Page 0 address `0x7461`
**Name:** `external_memory_diagnostic`
**Likely purpose:** external-memory or peripheral diagnostic
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x74C0, 0x8000
**Calls:** 0x7522, 0x752E, 0x7683

## Page 0 address `0x74C3`
**Name:** `patient_data_state_machine`
**Likely purpose:** external-memory or peripheral diagnostic
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x0611
**Calls:** 0x7522, 0x752E

## Page 0 address `0x7522`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x752E`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, DPTR
**XDATA constants:** 0x51F3
**Calls:** none observed

## Page 0 address `0x7683`
**Name:** `recovered_firmware_routine`
**Likely purpose:** display or peripheral-bus transfer
**Direct SFRs:** DPTR, TMOD
**XDATA constants:** 0xF800
**Calls:** none observed

## Page 0 address `0x78A7`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x79C8`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x79DE`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 0 address `0x7D60`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x19B5, 0xEE2A, 0xEE2B, 0xEE2D, 0xEE2E, 0xEE30
**Calls:** 0x78A7, 0x79C8

## Page 1 address `0x09AA`
**Name:** `banked_service_vector_1236`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x09ED`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x0A5E`
**Name:** `bank1_common_code_entry_vector`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x0DDD`
**Name:** `bank1_interrupt_return_vector`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1106`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x110B`
**Name:** `recovered_firmware_routine`
**Likely purpose:** periodic timer or external-event service
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1174`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1179`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x117E`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1183`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1188`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x118D`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1192`
**Name:** `recovered_firmware_routine`
**Likely purpose:** periodic timer or external-event service
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1197`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x119C`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x11A6`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x11AB`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x11C9`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x11DD`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x11E2`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1200`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1203`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x63FF
**Calls:** none observed

## Page 1 address `0x120A`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1237`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x123C`
**Name:** `recovered_firmware_routine`
**Likely purpose:** periodic timer or external-event service
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x1303`
**Name:** `bank1_indirect_xdata_entry_vector`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x3200
**Calls:** none observed

## Page 1 address `0x1598`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x15BB`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x16D3`
**Name:** `recovered_firmware_routine`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** 0x1200, 0x1300, 0x1A00, 0x1B00, 0x1C00

## Page 1 address `0x1A03`
**Name:** `expansion_module_feature_probe_1`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, DPTR
**XDATA constants:** 0x158B
**Calls:** 0xA1FB

## Page 1 address `0x1A41`
**Name:** `expansion_module_feature_probe_2`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, DPTR
**XDATA constants:** 0x158B, 0x1591
**Calls:** 0xA1FB

## Page 1 address `0x1B03`
**Name:** `expansion_module_presence_check`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x124E
**Calls:** none observed

## Page 1 address `0x1B06`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** 0x4EE0, 0xA1FB

## Page 1 address `0x1B20`
**Name:** `expansion_module_channel_enable_sequence`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, DPTR
**XDATA constants:** 0x0C22, 0x1594
**Calls:** 0xA1FB

## Page 1 address `0x1B43`
**Name:** `expansion_module_mode_command_dispatch`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x14AF
**Calls:** 0x2C5C, 0xA1FB

## Page 1 address `0x1C03`
**Name:** `expansion_module_code_table_selector`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x969E
**Calls:** 0x0A5E, 0x6EFE

## Page 1 address `0x1C66`
**Name:** `expansion_module_status_command_sequence`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, DPTR
**XDATA constants:** 0x0C1E
**Calls:** 0x2C5C, 0xA1FB

## Page 1 address `0x2A77`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x2A82`
**Name:** `recovered_firmware_routine`
**Likely purpose:** external-memory or peripheral diagnostic
**Direct SFRs:** ACC, DPTR
**XDATA constants:** 0xAABE, 0xAAC4
**Calls:** 0xAB0D, 0xAC49, 0xAC91

## Page 1 address `0x2C5C`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x02B9
**Calls:** 0x09AA

## Page 1 address `0x4EE0`
**Name:** `module_channel_value_reader`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** none observed
**Calls:** 0x78A7, 0x79F4

## Page 1 address `0x60E5`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x6779`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x1346
**Calls:** 0x6000, 0xC315

## Page 1 address `0x6EFE`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x78A7`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x0CE8
**Calls:** none observed

## Page 1 address `0x78F5`
**Name:** `recovered_firmware_routine`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x7929`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x0CE8
**Calls:** none observed

## Page 1 address `0x793D`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x0CE8
**Calls:** none observed

## Page 1 address `0x7992`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0xB7FF

## Page 1 address `0x79C8`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x79F4`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0xC2C1

## Page 1 address `0x7AAB`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xBE0C, 0xBE0E
**Calls:** 0xB7FF

## Page 1 address `0x7AD2`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0xFCF7

## Page 1 address `0x7B9F`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0xC2C1

## Page 1 address `0x7BF1`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0xC9A9
**Calls:** 0xB7FF

## Page 1 address `0x7C29`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x7C35`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x0CEC, 0x0CF0
**Calls:** 0xB7FF

## Page 1 address `0x7C66`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x7C72`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0xBF44

## Page 1 address `0x7CA3`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x0CEE, 0x0CEF
**Calls:** 0x7800, 0xB7FF, 0xBF44

## Page 1 address `0x7D01`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x7D4E`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x7D60`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** 0xB7FF

## Page 1 address `0x8087`
**Name:** `module_bank_entry_jump_8000`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** none observed

## Page 1 address `0x811A`
**Name:** `module_bank_entry_jump_8000_alt`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x061C, 0x0629, 0x062C, 0x17F4
**Calls:** 0x6779, 0x7929, 0x7AAB, 0x7AD2, 0x7B9F, 0x7BF1, 0x7C29, 0x7C72

## Page 1 address `0x89B6`
**Name:** `menu_dispatch_table_selector_bank1`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x89CF
**Calls:** 0x6779

## Page 1 address `0x8A93`
**Name:** `alarm_dispatch_table_selector_bank1`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x8AAC
**Calls:** 0x6779

## Page 1 address `0x8B91`
**Name:** `setup_dispatch_table_selector_bank1`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x8BAA
**Calls:** 0x6779

## Page 1 address `0x8E07`
**Name:** `patient_mode_dispatch_table_selector_bank1`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** DPTR
**XDATA constants:** 0x8E20
**Calls:** 0x6779

## Page 1 address `0x9106`
**Name:** `equipment_alert_threshold_writer_ee39`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0xEE39, 0xEE3A, 0xEE3E
**Calls:** 0x6779, 0x7B9F, 0x7BF1, 0x7C72

## Page 1 address `0x916A`
**Name:** `equipment_alert_threshold_writer_ee36`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0xEE36
**Calls:** 0x6779

## Page 1 address `0x932C`
**Name:** `configuration_option_validator`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0x6779

## Page 1 address `0x9358`
**Name:** `module_status_register_writer_ee62`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6AC1, 0x6AC2, 0x6AC4, 0xEE62
**Calls:** 0x6779, 0x9684

## Page 1 address `0x9684`
**Name:** `module_table_entry_scanner`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** none observed
**Calls:** 0x6779

## Page 1 address `0x9B42`
**Name:** `module_feature_enable_sequence`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x134C, 0xEE30, 0xEE31, 0xEE32
**Calls:** 0x1A41, 0x1B06, 0x1B20, 0x1B43, 0x9B91, 0x9EFC

## Page 1 address `0x9B91`
**Name:** `module_fault_threshold_alert`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x1356, 0x1357, 0x1359, 0x1433, 0x6AB1, 0x6ABA, 0x6ABC, 0x6B2A, 0xEE33, 0xEE34, 0xEE35, 0xEE3A, 0xEE3E
**Calls:** 0x16D3, 0x1B20, 0x1B43, 0x1C66, 0x6779, 0x7C35, 0x9106, 0x916A, 0x9358, 0x9CCB, 0xDDC0, 0xDE4B, 0xDE6A, 0xDE89, 0xDECB, 0xDF5B

## Page 1 address `0x9CCB`
**Name:** `expansion_module_enable_flag`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x19E1
**Calls:** none observed

## Page 1 address `0x9EFC`
**Name:** `expansion_module_status_read`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, B, DPTR
**XDATA constants:** 0x1270, 0x6AA6, 0x6AB7, 0x6B2B, 0x6B3A, 0x6B56, 0x6B59, 0x6B9B, 0x6BA7, 0x6BAC, 0x6BAF, 0x6BB7, 0x6BBC, 0x6BC1, 0x6BC3, 0x6BC5, 0x6BE5, 0x6BE6, 0x6BEC, 0x6BEE, 0x6BF2, 0x6BF4, 0x6C1E, 0x6C22, 0x6C23, 0x6C75, 0x6C77, 0x6C7C, 0x6D13, 0x6D14, 0x6D18
**Calls:** 0x7C35, 0x932C

## Page 1 address `0xA1FB`
**Name:** `expansion_module_table_and_channel_setup`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, B, DPTR
**XDATA constants:** 0x6AC6, 0x6B9D, 0x6BB4, 0x6BDF, 0x6BF4, 0x6BF5, 0x6C20, 0x6C77, 0x6D18, 0x7211
**Calls:** 0x7929, 0x793D, 0x7C66, 0xC419, 0xD960

## Page 1 address `0xA999`
**Name:** `clear_module_configuration_state`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6B3C, 0x6BAC, 0xEE24, 0xEE26
**Calls:** 0x8B91, 0x8E07, 0xDDD6, 0xDEEA

## Page 1 address `0xAB0D`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x6AB7, 0x6BBD
**Calls:** 0x7929, 0x79C8, 0x9B42, 0xD960

## Page 1 address `0xAC49`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6B38, 0x6BB5
**Calls:** 0xDE2B, 0xDE4B, 0xDECB

## Page 1 address `0xAC91`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, B, DPTR
**XDATA constants:** 0x1270, 0x6B38, 0x6BAD, 0x6BAE, 0x6BB2, 0x6BB3, 0x6BB5, 0xEE29, 0xEE2A, 0xEE2B, 0xEE2C
**Calls:** 0x7992, 0x7AD2, 0x7C29, 0x7C72, 0x932C, 0x9B42, 0xDE6A

## Page 1 address `0xB7FF`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, B, DPTR
**XDATA constants:** 0x0C10, 0x1270, 0x6AB7, 0x6AB8, 0x6B56, 0x6B5B, 0x6B5C, 0x6B9B, 0x6BA3, 0x6BAF, 0x6BBC, 0x6BBF, 0x6BC1, 0x6BC3, 0x6BEE, 0x6BEF, 0x6BF0, 0x6C23, 0x6C24, 0x6C75, 0x6D16, 0x6D17
**Calls:** 0x7929, 0x793D, 0x7D4E, 0x932C, 0x9B42, 0xA999, 0xD960

## Page 1 address `0xBF44`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, B, DPTR
**XDATA constants:** 0x6BE5, 0x6BE6, 0x6C7F
**Calls:** 0x79C8, 0x7AAB, 0x7BF1, 0x7C72

## Page 1 address `0xC2C1`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, DPTR
**XDATA constants:** 0x6B4D, 0x6B4E, 0x6BA5
**Calls:** 0x7992, 0x7AAB, 0x7C72, 0x7CA3, 0x7D01

## Page 1 address `0xC315`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6AC6, 0x6B4D, 0x6C83, 0xEE2F, 0xEE30, 0xEE31
**Calls:** 0x8E07, 0xD960, 0xDEEA, 0xDEF9

## Page 1 address `0xC3D4`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6BF5
**Calls:** none observed

## Page 1 address `0xC3DA`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6B38
**Calls:** none observed

## Page 1 address `0xC3E0`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6A9F
**Calls:** none observed

## Page 1 address `0xC3E6`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6BEC
**Calls:** none observed

## Page 1 address `0xC3EC`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6B5B
**Calls:** none observed

## Page 1 address `0xC3F5`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6BDA
**Calls:** none observed

## Page 1 address `0xC3FE`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6BB2
**Calls:** none observed

## Page 1 address `0xC407`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6BAD
**Calls:** none observed

## Page 1 address `0xC419`
**Name:** `recovered_firmware_routine`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x1270, 0x6B05, 0x6B06, 0x6B38, 0x6B4F, 0x6B5B, 0x6BDA, 0x6BF4, 0x7213, 0x7215
**Calls:** 0x7C66, 0x932C, 0xC300, 0xD960, 0xF582

## Page 1 address `0xD960`
**Name:** `expansion_module_channel_command_dispatch`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x1270, 0x185F, 0x18AB, 0x18AE, 0x18B0, 0x18B1, 0x18B3, 0x18B5, 0x18B6, 0x18B7, 0x18B8, 0x18B9, 0x18BC, 0x18BD, 0x18BF, 0x18C1, 0x18C2, 0x18C3, 0x6AA2, 0x6AA8, 0x6AAF, 0x6AB0, 0x6AB7, 0x6ABF, 0x6AC0, 0x6ACA, 0x6ACC, 0x6ACD, 0x6ACE, 0x6B05, 0x6DCB
**Calls:** 0x1598, 0x8E07, 0x9EFC, 0xC3D4, 0xC3DA, 0xC3E0, 0xC3E6, 0xC3EC, 0xC3F5, 0xC3FE, 0xC407

## Page 1 address `0xDDC0`
**Name:** `initialize_all_module_dispatch_tables`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0x89B6, 0x8A93, 0x8E07

## Page 1 address `0xDDD6`
**Name:** `enable_all_module_dispatch_tables`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0x89B6, 0x8A93, 0x8E07

## Page 1 address `0xDE2B`
**Name:** `initialize_module_channel_group_b7`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6DB7
**Calls:** 0x8E07, 0xDEEA

## Page 1 address `0xDE4B`
**Name:** `initialize_module_channel_group_b9`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6DBA
**Calls:** 0x8A93, 0xDEEA

## Page 1 address `0xDE6A`
**Name:** `initialize_module_channel_group_bb`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6DBB
**Calls:** 0x8A93, 0xDEEA

## Page 1 address `0xDE89`
**Name:** `initialize_module_channel_group_bd`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6DBD
**Calls:** 0x8E07, 0xDEEA

## Page 1 address `0xDECB`
**Name:** `initialize_module_channel_group_c0`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6DC0
**Calls:** 0x89B6, 0xDEEA

## Page 1 address `0xDEEA`
**Name:** `module_channel_initialization_dispatch`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** none observed
**XDATA constants:** none observed
**Calls:** 0xD960, 0xDEF9

## Page 1 address `0xDEF9`
**Name:** `module_channel_register_setup`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x6B36, 0xEE36, 0xEE37, 0xEE38
**Calls:** 0x1B20, 0x1B43, 0x9358

## Page 1 address `0xDF5B`
**Name:** `module_channel_register_cleanup`
**Likely purpose:** indexed table/menu dispatch
**Direct SFRs:** ACC, B, DPTR, P1
**XDATA constants:** 0x1403, 0x14AF, 0x6DC9, 0x6E05, 0x6E09, 0x6E0A, 0x6E0B, 0x6E0D, 0x6E0E, 0x6EC9, 0x6ECA, 0x6ECC, 0xEE36, 0xEE37, 0xF03F
**Calls:** 0x1106, 0x1B20, 0x1B43

## Page 1 address `0xF582`
**Name:** `paged_measurement_table_scheduler`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** ACC, B, DPTR
**XDATA constants:** 0x1245, 0x1273, 0x1427, 0x1428, 0x1429, 0x190C, 0x190D
**Calls:** 0x15BB, 0x16D3, 0x6EFE, 0xFA6C

## Page 1 address `0xFA6C`
**Name:** `periodic_module_status_counter`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x19AE
**Calls:** 0x16D3, 0x2A82, 0xFA6C, 0xFB32

## Page 1 address `0xFB32`
**Name:** `clear_module_status_flag`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** DPTR
**XDATA constants:** 0x199F
**Calls:** 0x2A77

## Page 1 address `0xFCF7`
**Name:** `module_table_value_lookup_and_store`
**Likely purpose:** firmware utility or measurement routine
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x6EC4, 0x6EC7
**Calls:** 0x1106

## Page 1 address `0xFD90`
**Name:** `recovered_firmware_routine`
**Likely purpose:** external-memory or peripheral diagnostic
**Direct SFRs:** B, DPTR
**XDATA constants:** 0x6EC4, 0x6EC7, 0x6EC8, 0xEE24
**Calls:** 0x09ED, 0x0DDD, 0x1106
