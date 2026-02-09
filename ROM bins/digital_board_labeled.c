/* Reachable 8051 code only; ROM tables and filler are omitted. */

page_0_L_0000: /* 02 72 ED */ goto L_72ED; // long jump

/* VERIFIED FUNCTION page 0 0x000E: measurement_event_service_entry */
page_0_L_000E: /* 12 0D 2C */ call sub_0D2C();
page_0_L_0011: /* 22 */ return;

/* FUNCTION page 0 0x001E: external_memory_diagnostic */
page_0_L_001E: /* D2 AA */ set_bit(0xAA);
page_0_L_0020: /* D2 AF */ set_bit(0xAF);
page_0_L_0022: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0055: measurement_flag_and_status_update */
page_0_L_0055: /* C2 3C */ clear_bit(0x3C);
page_0_L_0057: /* E5 44 */ A = iram_0x44;
page_0_L_0059: /* B4 01 08 */ if (A != 0x01) goto L_0064;
page_0_L_005C: /* 7F 0A */ R7 = 0x0A;
page_0_L_005E: /* 12 01 9C */ call sub_019C();
page_0_L_0061: /* E4 */ A = 0;
page_0_L_0062: /* F5 44 */ iram_0x44 = A;
page_0_L_0064: /* 20 69 */ if_set(bit_0x69, L_0066);
page_0_L_0066: /* 03 */ A = rotate_right(A);
page_0_L_0067: /* 02 01 9B */ goto L_019B; // long jump
page_0_L_0069: /* 9B */ A -= R3 + carry;
page_0_L_006A: /* 90 62 7B */ DPTR = 0x627B;
page_0_L_006D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_006E: /* F4 */ A = ~A;
page_0_L_006F: /* 70 03 */ if (A != 0) goto L_0074;
page_0_L_0071: /* 02 01 89 */ goto L_0189; // long jump
page_0_L_0074: /* 90 62 7A */ DPTR = 0x627A;
page_0_L_0077: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0078: /* 60 03 */ if (A == 0) goto L_007D;
page_0_L_007A: /* 02 01 6B */ goto L_016B; // long jump
page_0_L_007D: /* 90 62 7F */ DPTR = 0x627F;
page_0_L_0080: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0081: /* 60 03 */ if (A == 0) goto L_0086;
page_0_L_0083: /* 02 01 6B */ goto L_016B; // long jump
page_0_L_0086: /* 90 62 7E */ DPTR = 0x627E;
page_0_L_0089: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_008A: /* C3 */ carry = 0;
page_0_L_008B: /* 94 14 */ A = A - 0x14 - carry;
page_0_L_008D: /* 40 4D */ if (carry) goto L_00DC;
page_0_L_008F: /* E4 */ A = 0;
page_0_L_0090: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0091: /* 90 62 7C */ DPTR = 0x627C;
page_0_L_0094: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0095: /* 70 3B */ if (A != 0) goto L_00D2;
page_0_L_0097: /* A3 */ DPTR++;
page_0_L_0098: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0099: /* FF */ R7 = A;
page_0_L_009A: /* B4 0C 0F */ if (A != 0x0C) goto L_00AC;
page_0_L_009D: /* E4 */ A = 0;
page_0_L_009E: /* 90 63 8A */ DPTR = 0x638A;
page_0_L_00A1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00A2: /* A3 */ DPTR++;
page_0_L_00A3: /* 04 */ A++;
page_0_L_00A4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00A5: /* E4 */ A = 0;
page_0_L_00A6: /* A3 */ DPTR++;
page_0_L_00A7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00A8: /* A3 */ DPTR++;
page_0_L_00A9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00AA: /* 80 20 */ goto L_00CC; // short jump
page_0_L_00AC: /* EF */ A = R7;
page_0_L_00AD: /* B4 0D 0F */ if (A != 0x0D) goto L_00BF;
page_0_L_00B0: /* E4 */ A = 0;
page_0_L_00B1: /* 90 63 A0 */ DPTR = 0x63A0;
page_0_L_00B4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00B5: /* A3 */ DPTR++;
page_0_L_00B6: /* 04 */ A++;
page_0_L_00B7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00B8: /* E4 */ A = 0;
page_0_L_00B9: /* A3 */ DPTR++;
page_0_L_00BA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00BB: /* A3 */ DPTR++;
page_0_L_00BC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00BD: /* 80 0D */ goto L_00CC; // short jump
page_0_L_00BF: /* 90 62 7B */ DPTR = 0x627B;
page_0_L_00C2: /* 74 FF */ A = 0xFF;
page_0_L_00C4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00C5: /* E4 */ A = 0;
page_0_L_00C6: /* A3 */ DPTR++;
page_0_L_00C7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00C8: /* A3 */ DPTR++;
page_0_L_00C9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00CA: /* C2 69 */ clear_bit(0x69);
page_0_L_00CC: /* E4 */ A = 0;
page_0_L_00CD: /* FF */ R7 = A;
page_0_L_00CE: /* 12 02 12 */ call sub_0212();
page_0_L_00D1: /* 22 */ return;
page_0_L_00D2: /* 90 62 7C */ DPTR = 0x627C;
page_0_L_00D5: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_00D6: /* F4 */ A = ~A;
page_0_L_00D7: /* 60 03 */ if (A == 0) goto L_00DC;
page_0_L_00D9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_00DA: /* 14 */ A--;
page_0_L_00DB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00DC: /* 90 62 7E */ DPTR = 0x627E;
page_0_L_00DF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_00E0: /* FF */ R7 = A;
page_0_L_00E1: /* 04 */ A++;
page_0_L_00E2: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00E3: /* 90 62 7D */ DPTR = 0x627D;
page_0_L_00E6: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_00E7: /* FE */ R6 = A;
page_0_L_00E8: /* 75 F0 16 */ B = 0x16; // initialize SFR
page_0_L_00EB: /* A4 24 */ A, B = multiply(A, B);
page_0_L_00ED: /* 82 F5 */ carry &= bit_0xF5;
page_0_L_00EF: /* 82 E5 */ carry &= bit_0xE5;
page_0_L_00F1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_00F2: /* 34 62 */ A += 0x62 + carry;
page_0_L_00F4: /* F5 83 */ DPH = A;
page_0_L_00F6: /* E5 82 */ A = DPL;
page_0_L_00F8: /* 2F */ A += R7;
page_0_L_00F9: /* F5 82 */ DPL = A;
page_0_L_00FB: /* E4 */ A = 0;
page_0_L_00FC: /* 35 83 */ A -= DPH + carry;
page_0_L_00FE: /* F5 83 */ DPH = A;
page_0_L_0100: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0101: /* 90 62 78 */ DPTR = 0x6278;
page_0_L_0104: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0105: /* 90 62 7E */ DPTR = 0x627E;
page_0_L_0108: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0109: /* FF */ R7 = A;
page_0_L_010A: /* 04 */ A++;
page_0_L_010B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_010C: /* 75 F0 16 */ B = 0x16; // initialize SFR
page_0_L_010F: /* EE */ A = R6;
page_0_L_0110: /* A4 24 */ A, B = multiply(A, B);
page_0_L_0112: /* 82 F5 */ carry &= bit_0xF5;
page_0_L_0114: /* 82 E5 */ carry &= bit_0xE5;
page_0_L_0116: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0117: /* 34 62 */ A += 0x62 + carry;
page_0_L_0119: /* F5 83 */ DPH = A;
page_0_L_011B: /* E5 82 */ A = DPL;
page_0_L_011D: /* 2F */ A += R7;
page_0_L_011E: /* F5 82 */ DPL = A;
page_0_L_0120: /* E4 */ A = 0;
page_0_L_0121: /* 35 83 */ A -= DPH + carry;
page_0_L_0123: /* F5 83 */ DPH = A;
page_0_L_0125: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0126: /* 90 62 79 */ DPTR = 0x6279;
page_0_L_0129: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_012A: /* 90 62 78 */ DPTR = 0x6278;
page_0_L_012D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_012E: /* FF */ R7 = A;
page_0_L_012F: /* 70 06 */ if (A != 0) goto L_0137;
page_0_L_0131: /* 90 62 7E */ DPTR = 0x627E;
page_0_L_0134: /* 74 14 */ A = 0x14;
page_0_L_0136: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0137: /* EF */ A = R7;
page_0_L_0138: /* 70 03 */ if (A != 0) goto L_013D;
page_0_L_013A: /* 02 00 86 */ goto L_0086; // long jump
page_0_L_013D: /* 90 62 77 */ DPTR = 0x6277;
page_0_L_0140: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0141: /* 30 E7 */ if_clear(bit_0xE7, L_0143);
page_0_L_0143: /* 0F */ R7 += 1;
page_0_L_0144: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0145: /* 54 7F */ A &= 0x7F;
page_0_L_0147: /* 90 62 7A */ DPTR = 0x627A;
page_0_L_014A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_014B: /* 90 62 7F */ DPTR = 0x627F;
page_0_L_014E: /* 74 B5 */ A = 0xB5;
page_0_L_0150: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0151: /* 80 0F */ goto L_0162; // short jump
page_0_L_0152: /* 0F */ R7 += 1;
page_0_L_0153: /* E4 */ A = 0;
page_0_L_0154: /* 90 62 7A */ DPTR = 0x627A;
page_0_L_0157: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0158: /* 90 62 77 */ DPTR = 0x6277;
page_0_L_015B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_015C: /* 54 7F */ A &= 0x7F;
page_0_L_015E: /* 90 62 7F */ DPTR = 0x627F;
page_0_L_0161: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0162: /* 90 62 79 */ DPTR = 0x6279;
page_0_L_0165: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0166: /* FF */ R7 = A;
page_0_L_0167: /* 12 02 12 */ call sub_0212();
page_0_L_016A: /* 22 */ return;
page_0_L_016B: /* 90 62 7F */ DPTR = 0x627F;
page_0_L_016E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_016F: /* 70 11 */ if (A != 0) goto L_0182;
page_0_L_0171: /* 90 62 7A */ DPTR = 0x627A;
page_0_L_0174: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0175: /* 60 24 */ if (A == 0) goto L_019B;
page_0_L_0177: /* 14 */ A--;
page_0_L_0178: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0179: /* 60 20 */ if (A == 0) goto L_019B;
page_0_L_017B: /* 90 62 7F */ DPTR = 0x627F;
page_0_L_017E: /* 74 B5 */ A = 0xB5;
page_0_L_0180: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0181: /* 22 */ return;
page_0_L_0182: /* 90 62 7F */ DPTR = 0x627F;
page_0_L_0185: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0186: /* 14 */ A--;
page_0_L_0187: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0188: /* 22 */ return;
page_0_L_0189: /* E4 */ A = 0;
page_0_L_018A: /* FF */ R7 = A;
page_0_L_018B: /* 12 02 12 */ call sub_0212();
page_0_L_018E: /* C2 69 */ clear_bit(0x69);
page_0_L_0190: /* 90 62 7B */ DPTR = 0x627B;
page_0_L_0193: /* 74 FF */ A = 0xFF;
page_0_L_0195: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0196: /* E4 */ A = 0;
page_0_L_0197: /* 90 62 7D */ DPTR = 0x627D;
page_0_L_019A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_019B: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x019C: measurement_channel_iteration_helper */
page_0_L_019C: /* 8F 62 */ iram_0x62 = R7;
page_0_L_019E: /* E5 62 */ A = iram_0x62;
page_0_L_01A0: /* D3 */ carry = 1;
page_0_L_01A1: /* 94 0D */ A = A - 0x0D - carry;
page_0_L_01A3: /* 50 6C */ if (!carry) goto L_0211;
page_0_L_01A5: /* 30 69 */ if_clear(bit_0x69, L_01A7);
page_0_L_01A7: /* 1B */ R3 -= 1;
page_0_L_01A8: /* 75 F0 16 */ B = 0x16; // initialize SFR
page_0_L_01AB: /* EF */ A = R7;
page_0_L_01AC: /* A4 24 */ A, B = multiply(A, B);
page_0_L_01AE: /* 80 F5 */ goto L_01A5; // short jump
page_0_L_01C2: /* 4E */ A |= R6;
page_0_L_01C3: /* E4 */ A = 0;
page_0_L_01C4: /* FF */ R7 = A;
page_0_L_01C5: /* 12 02 12 */ call sub_0212();
page_0_L_01C8: /* A2 AF */ carry = bit_0xAF;
page_0_L_01CA: /* E4 */ A = 0;
page_0_L_01CB: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_01CC: /* FF */ R7 = A;
page_0_L_01CD: /* C2 AF */ clear_bit(0xAF);
page_0_L_01CF: /* 75 F0 16 */ B = 0x16; // initialize SFR
page_0_L_01D2: /* E5 62 */ A = iram_0x62;
page_0_L_01D4: /* A4 24 */ A, B = multiply(A, B);
page_0_L_01D6: /* 80 F5 */ goto L_01CD; // short jump
page_0_L_0211: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0212: measurement_status_code_dispatch */
page_0_L_0212: /* EF */ A = R7;
page_0_L_0213: /* FD */ R5 = A;
page_0_L_0214: /* 7C 00 */ R4 = 0x00;
page_0_L_0216: /* 90 62 7D */ DPTR = 0x627D;
page_0_L_0219: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_021A: /* FE */ R6 = A;
page_0_L_021B: /* 24 F8 */ A += 0xF8;
page_0_L_021D: /* 60 44 */ if (A == 0) goto L_0263;
page_0_L_021F: /* 24 FD */ A += 0xFD;
page_0_L_0221: /* 60 40 */ if (A == 0) goto L_0263;
page_0_L_0223: /* 24 FE */ A += 0xFE;
page_0_L_0225: /* 60 03 */ if (A == 0) goto L_022A;
page_0_L_0227: /* 04 */ A++;
page_0_L_0228: /* 70 10 */ if (A != 0) goto L_023A;
page_0_L_022A: /* 90 0D E1 */ DPTR = 0x0DE1;
page_0_L_022D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_022E: /* 64 08 */ A ^= 0x08;
page_0_L_0230: /* 60 31 */ if (A == 0) goto L_0263;
page_0_L_0232: /* 90 0E AC */ DPTR = 0x0EAC;
page_0_L_0235: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0236: /* 64 08 */ A ^= 0x08;
page_0_L_0238: /* 60 29 */ if (A == 0) goto L_0263;
page_0_L_023A: /* 30 4E */ if_clear(bit_0x4E, L_023C);
page_0_L_023C: /* 26 */ A += @R0;
page_0_L_023D: /* EF */ A = R7;
page_0_L_023E: /* 70 0A */ if (A != 0) goto L_024A;
page_0_L_0240: /* D2 6B */ set_bit(0x6B);
page_0_L_0242: /* 90 13 60 */ DPTR = 0x1360;
page_0_L_0245: /* 74 02 */ A = 0x02;
page_0_L_0247: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0248: /* 80 06 */ goto L_0250; // short jump
page_0_L_024A: /* 90 13 60 */ DPTR = 0x1360;
page_0_L_024D: /* 74 01 */ A = 0x01;
page_0_L_024F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0250: /* 90 13 5F */ DPTR = 0x135F;
page_0_L_0253: /* EF */ A = R7;
page_0_L_0254: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0255: /* D2 47 */ set_bit(0x47);
page_0_L_0257: /* D2 32 */ set_bit(0x32);
page_0_L_0259: /* 30 4F */ if_clear(bit_0x4F, L_025B);
page_0_L_025B: /* 04 */ A++;
page_0_L_025C: /* EE */ A = R6;
page_0_L_025D: /* B4 0A 03 */ if (A != 0x0A) goto L_0263;
page_0_L_025F: /* 03 */ A = rotate_right(A);
page_0_L_0260: /* E4 */ A = 0;
page_0_L_0261: /* FC */ R4 = A;
page_0_L_0262: /* FD */ R5 = A;
page_0_L_0263: /* 7F 03 */ R7 = 0x03;
page_0_L_0265: /* 12 61 B9 */ call sub_61B9();
page_0_L_0268: /* 22 */ return;

/* VERIFIED ROM ANCHOR page 0 0x028E: display_or_peripheral_bus_transfer */
page_0_L_028E: /* 90 EF E7 */ DPTR = 0xEFE7;
page_0_L_0291: /* EC */ A = R4;
page_0_L_0292: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0293: /* A3 */ DPTR++;
page_0_L_0294: /* ED */ A = R5;
page_0_L_0295: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0296: /* 90 ED 8D */ DPTR = 0xED8D;
page_0_L_0299: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_029A: /* C3 */ carry = 0;
page_0_L_029B: /* 94 80 */ A = A - 0x80 - carry;
page_0_L_029D: /* 40 03 */ if (carry) goto L_02A2;
page_0_L_029F: /* 02 03 32 */ goto L_0332; // long jump
page_0_L_02A2: /* A3 */ DPTR++;
page_0_L_02A3: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_02A4: /* FE */ R6 = A;
page_0_L_02A5: /* 75 F0 03 */ B = 0x03; // initialize SFR
page_0_L_02A8: /* A4 24 */ A, B = multiply(A, B);
page_0_L_02AA: /* 0D */ R5 += 1;
page_0_L_02AB: /* F5 82 */ DPL = A;
page_0_L_02AD: /* E5 F0 */ A = B;
page_0_L_02AF: /* 34 EC */ A += 0xEC + carry;
page_0_L_02B1: /* F5 83 */ DPH = A;
page_0_L_02B3: /* EF */ A = R7;
page_0_L_02B4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_02B5: /* 90 EF E7 */ DPTR = 0xEFE7;
page_0_L_02B8: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_02B9: /* FC */ R4 = A;
page_0_L_02BA: /* A3 */ DPTR++;
page_0_L_02BB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_02BC: /* FD */ R5 = A;
page_0_L_02BD: /* 75 F0 03 */ B = 0x03; // initialize SFR
page_0_L_02C0: /* EE */ A = R6;
page_0_L_02C1: /* A4 24 */ A, B = multiply(A, B);
page_0_L_02C3: /* 0E */ R6 += 1;
page_0_L_02C4: /* F5 82 */ DPL = A;
page_0_L_02C6: /* E5 F0 */ A = B;
page_0_L_02C8: /* 34 EC */ A += 0xEC + carry;
page_0_L_02CA: /* F5 83 */ DPH = A;
page_0_L_02CC: /* EC */ A = R4;
page_0_L_02CD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_02CE: /* A3 */ DPTR++;
page_0_L_02CF: /* ED */ A = R5;
page_0_L_02D0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_02D1: /* 90 ED 8E */ DPTR = 0xED8E;
page_0_L_02D4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_02D5: /* 04 */ A++;
page_0_L_02D6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_02D7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_02D8: /* 54 7F */ A &= 0x7F;
page_0_L_02DA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_02DB: /* 90 ED 8D */ DPTR = 0xED8D;
page_0_L_02DE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_02DF: /* 04 */ A++;
page_0_L_02E0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_02E1: /* EF */ A = R7;
page_0_L_02E2: /* 64 02 */ A ^= 0x02;
page_0_L_02E4: /* 70 49 */ if (A != 0) goto L_032F;
page_0_L_02E6: /* 90 EF E7 */ DPTR = 0xEFE7;
page_0_L_02E9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_02EA: /* FE */ R6 = A;
page_0_L_02EB: /* A3 */ DPTR++;
page_0_L_02EC: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_02ED: /* FF */ R7 = A;
page_0_L_02EE: /* 64 CA */ A ^= 0xCA;
page_0_L_02F0: /* 70 03 */ if (A != 0) goto L_02F5;
page_0_L_02F2: /* EE */ A = R6;
page_0_L_02F3: /* 64 02 */ A ^= 0x02;
page_0_L_02F5: /* 60 26 */ if (A == 0) goto L_031D;
page_0_L_02F7: /* EF */ A = R7;
page_0_L_02F8: /* 64 CB */ A ^= 0xCB;
page_0_L_02FA: /* 70 03 */ if (A != 0) goto L_02FF;
page_0_L_02FC: /* EE */ A = R6;
page_0_L_02FD: /* 64 02 */ A ^= 0x02;
page_0_L_02FF: /* 60 1C */ if (A == 0) goto L_031D;
page_0_L_0301: /* EF */ A = R7;
page_0_L_0302: /* 64 C9 */ A ^= 0xC9;
page_0_L_0304: /* 70 03 */ if (A != 0) goto L_0309;
page_0_L_0306: /* EE */ A = R6;
page_0_L_0307: /* 64 02 */ A ^= 0x02;
page_0_L_0309: /* 60 12 */ if (A == 0) goto L_031D;
page_0_L_030B: /* EF */ A = R7;
page_0_L_030C: /* 64 C5 */ A ^= 0xC5;
page_0_L_030E: /* 70 03 */ if (A != 0) goto L_0313;
page_0_L_0310: /* EE */ A = R6;
page_0_L_0311: /* 64 02 */ A ^= 0x02;
page_0_L_0313: /* 60 08 */ if (A == 0) goto L_031D;
page_0_L_0315: /* EF */ A = R7;
page_0_L_0316: /* B4 C6 16 */ if (A != 0xC6) goto L_032F;
page_0_L_0319: /* EE */ A = R6;
page_0_L_031A: /* B4 02 12 */ if (A != 0x02) goto L_032F;
page_0_L_031D: /* 12 0A BE */ call sub_0ABE();
page_0_L_0320: /* AD 07 */ R5 = iram_0x07;
page_0_L_0322: /* AC 06 */ R4 = iram_0x06;
page_0_L_0324: /* 7E EB */ R6 = 0xEB;
page_0_L_0326: /* 7F F4 */ R7 = 0xF4;
page_0_L_0328: /* 7B 19 */ R3 = 0x19;
page_0_L_032A: /* 7A 00 */ R2 = 0x00;
page_0_L_032C: /* 12 6E FB */ call sub_6EFB();
page_0_L_032F: /* D2 36 */ set_bit(0x36);
page_0_L_0331: /* 22 */ return;
page_0_L_0332: /* 7F 63 */ R7 = 0x63;
page_0_L_0334: /* E4 */ A = 0;
page_0_L_0335: /* FD */ R5 = A;
page_0_L_0336: /* 90 EF E7 */ DPTR = 0xEFE7;
page_0_L_0339: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_033A: /* FA */ R2 = A;
page_0_L_033B: /* A3 */ DPTR++;
page_0_L_033C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_033D: /* FB */ R3 = A;
page_0_L_033E: /* 12 67 76 */ call sub_6776();
page_0_L_0341: /* 22 */ return;
page_0_L_0583: /* AF AF */ R7 = sfr_0xAF;
page_0_L_0585: /* 8E 53 */ iram_0x53 = R6;
page_0_L_0587: /* 8E F8 */ EIP = R6;
page_0_L_0589: /* 43 8E 01 */ CKCON |= 0x01;
page_0_L_058C: /* 43 25 01 */ iram_0x25 |= 0x01;
page_0_L_058F: /* 90 F8 00 */ DPTR = 0xF800;
page_0_L_0592: /* E5 25 */ A = iram_0x25;
page_0_L_0594: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0595: /* 53 25 FE */ iram_0x25 &= 0xFE;
page_0_L_0598: /* E5 25 */ A = iram_0x25;
page_0_L_059A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_059B: /* EE */ A = R6;
page_0_L_059C: /* 24 FF */ A += 0xFF;
page_0_L_059E: /* 92 AF */ bit_0xAF = carry;
page_0_L_05A0: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_05A3: /* EF */ A = R7;
page_0_L_05A4: /* 54 07 */ A &= 0x07;
page_0_L_05A6: /* 42 8E */ CKCON |= A;
page_0_L_05A8: /* 22 */ return;
page_0_L_08D0: /* 5A */ A &= R2;
page_0_L_08D1: /* 60 5E */ if (A == 0) goto L_0931;
page_0_L_08D3: /* EF */ A = R7;
page_0_L_08D4: /* 30 E0 */ if_clear(bit_0xE0, L_08D6);
page_0_L_08D6: /* 5A */ A &= R2;
page_0_L_08D7: /* 75 5D 12 */ iram_0x5D = 0x12; // initialize SFR
page_0_L_08DA: /* 75 5E 98 */ iram_0x5E = 0x98; // initialize SFR
page_0_L_08DD: /* E4 */ A = 0;
page_0_L_08DE: /* F5 5C */ iram_0x5C = A;
page_0_L_08E0: /* E5 5C */ A = iram_0x5C;
page_0_L_08E2: /* C3 */ carry = 0;
page_0_L_08E3: /* 94 04 */ A = A - 0x04 - carry;
page_0_L_08E5: /* 50 4A */ if (!carry) goto L_0931;
page_0_L_08E7: /* 85 5E 82 */ DPL = iram_0x5E;
page_0_L_08EA: /* 85 5D 83 */ DPH = iram_0x5D;
page_0_L_08ED: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_08EE: /* 60 32 */ if (A == 0) goto L_0922;
page_0_L_08F0: /* E5 59 */ A = iram_0x59;
page_0_L_08F2: /* 24 02 */ A += 0x02;
page_0_L_08F4: /* FF */ R7 = A;
page_0_L_08F5: /* E4 */ A = 0;
page_0_L_08F6: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_08F7: /* FE */ R6 = A;
page_0_L_08F8: /* E5 82 */ A = DPL;
page_0_L_08FA: /* 2F */ A += R7;
page_0_L_08FB: /* F5 82 */ DPL = A;
page_0_L_08FD: /* EE */ A = R6;
page_0_L_08FE: /* 35 83 */ A -= DPH + carry;
page_0_L_0900: /* F5 83 */ DPH = A;
page_0_L_0902: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0903: /* 55 5A */ A &= iram_0x5A;
page_0_L_0905: /* 60 1B */ if (A == 0) goto L_0922;
page_0_L_0907: /* AF 59 */ R7 = iram_0x59;
page_0_L_0909: /* AD 5B */ R5 = iram_0x5B;
page_0_L_090B: /* 85 5E 82 */ DPL = iram_0x5E;
page_0_L_090E: /* 85 5D 83 */ DPH = iram_0x5D;
page_0_L_0911: /* A3 */ DPTR++;
page_0_L_0912: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0913: /* FA */ R2 = A;
page_0_L_0914: /* A3 */ DPTR++;
page_0_L_0915: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0916: /* FB */ R3 = A;
page_0_L_0917: /* F5 82 */ DPL = A;
page_0_L_0919: /* 8A 83 */ DPH = R2;
page_0_L_091B: /* 12 09 20 */ call sub_0920();
page_0_L_091E: /* 80 02 */ goto L_0922; // short jump

/* VERIFIED FUNCTION page 0 0x0920: timebase_table_lookup_and_counter_update */
page_0_L_0920: /* E4 */ A = 0;
page_0_L_0921: /* 73 */ goto code_read(A + DPTR);
page_0_L_0922: /* 05 5C */ iram_0x5C++;
page_0_L_0924: /* 74 0C */ A = 0x0C;
page_0_L_0926: /* 25 5E */ A += iram_0x5E;
page_0_L_0928: /* F5 5E */ iram_0x5E = A;
page_0_L_092A: /* E4 */ A = 0;
page_0_L_092B: /* 35 5D */ A -= iram_0x5D + carry;
page_0_L_092D: /* F5 5D */ iram_0x5D = A;
page_0_L_092F: /* 80 AF */ goto L_08E0; // short jump
page_0_L_0930: /* AF 22 */ R7 = iram_0x22;
page_0_L_0931: /* 22 */ return;
page_0_L_0932: /* 12 0D E9 */ call sub_0DE9();
page_0_L_0935: /* 74 04 */ A = 0x04;
page_0_L_0937: /* 12 29 06 */ call sub_2906();
page_0_L_093A: /* 22 */ return;
page_0_L_0A08: /* 43 90 07 */ P1 |= 0x07;
page_0_L_0A0B: /* 53 90 F9 */ P1 &= 0xF9;
page_0_L_0A0E: /* 22 */ return;
page_0_L_0A10: /* 43 90 07 */ P1 |= 0x07;
page_0_L_0A13: /* 53 90 FA */ P1 &= 0xFA;
page_0_L_0A16: /* 22 */ return;
page_0_L_0A18: /* 43 90 07 */ P1 |= 0x07;
page_0_L_0A1B: /* 53 90 FB */ P1 &= 0xFB;
page_0_L_0A1E: /* 22 */ return;
page_0_L_0A20: /* 43 90 07 */ P1 |= 0x07;
page_0_L_0A23: /* 53 90 FC */ P1 &= 0xFC;
page_0_L_0A26: /* 22 */ return;
page_0_L_0A28: /* 43 90 07 */ P1 |= 0x07;
page_0_L_0A2B: /* 53 90 FD */ P1 &= 0xFD;
page_0_L_0A2E: /* 22 */ return;
page_0_L_0A30: /* 43 90 07 */ P1 |= 0x07;
page_0_L_0A33: /* 53 90 FE */ P1 &= 0xFE;
page_0_L_0A36: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0A85: measurement_limit_compare_and_table_address */
page_0_L_0A85: /* 90 1F 69 */ DPTR = 0x1F69;
page_0_L_0A88: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0A89: /* C3 */ carry = 0;
page_0_L_0A8A: /* 9D */ A -= R5 + carry;
page_0_L_0A8B: /* A3 */ DPTR++;
page_0_L_0A8C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0A8D: /* 9C */ A -= R4 + carry;
page_0_L_0A8E: /* 50 07 */ if (!carry) goto L_0A97;
page_0_L_0A90: /* C0 E0 */ push(ACC);
page_0_L_0A92: /* 74 22 */ A = 0x22;
page_0_L_0A94: /* 12 34 EA */ call sub_34EA();
page_0_L_0A97: /* ED */ A = R5;
page_0_L_0A98: /* C3 */ carry = 0;
page_0_L_0A99: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_0A9A: /* F5 82 */ DPL = A;
page_0_L_0A9C: /* EC */ A = R4;
page_0_L_0A9D: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_0A9E: /* F5 83 */ DPH = A;
page_0_L_0AA0: /* E5 82 */ A = DPL;
page_0_L_0AA2: /* 24 65 */ A += 0x65;
page_0_L_0AA4: /* 50 02 */ if (!carry) goto L_0AA8;
page_0_L_0AA6: /* 05 83 */ DPH++;
page_0_L_0AA8: /* 24 06 */ A += 0x06;
page_0_L_0AAA: /* F5 82 */ DPL = A;
page_0_L_0AAC: /* E5 83 */ A = DPH;
page_0_L_0AAE: /* 34 1F */ A += 0x1F + carry;
page_0_L_0AB0: /* F5 83 */ DPH = A;
page_0_L_0AB2: /* E4 */ A = 0;
page_0_L_0AB3: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0AB4: /* FC */ R4 = A;
page_0_L_0AB5: /* A3 */ DPTR++;
page_0_L_0AB6: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0AB7: /* FD */ R5 = A;
page_0_L_0AB8: /* A3 */ DPTR++;
page_0_L_0AB9: /* A3 */ DPTR++;
page_0_L_0ABA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0ABB: /* C3 */ carry = 0;
page_0_L_0ABC: /* 9D */ A -= R5 + carry;
page_0_L_0ABD: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0ABE: save_measurement_copy_arguments */
page_0_L_0ABE: /* 8F 05 */ iram_0x05 = R7;
page_0_L_0AC0: /* 8E 04 */ iram_0x04 = R6;
page_0_L_0AC2: /* 12 0A CA */ call sub_0ACA();
page_0_L_0AC5: /* 8D 07 */ iram_0x07 = R5;
page_0_L_0AC7: /* 8C 06 */ iram_0x06 = R4;
page_0_L_0AC9: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0ACA: copy_measurement_record_to_paged_buffer */
page_0_L_0ACA: /* EC */ A = R4;
page_0_L_0ACB: /* 12 0A 85 */ call sub_0A85();
page_0_L_0ACE: /* F5 3B */ iram_0x3B = A;
page_0_L_0AD0: /* D2 22 */ set_bit(0x22);
page_0_L_0AD2: /* 75 34 0D */ iram_0x34 = 0x0D; // initialize SFR
page_0_L_0AD5: /* 85 34 A0 */ P2 = iram_0x34;
page_0_L_0AD8: /* 78 00 */ R0 = 0x00;
page_0_L_0ADA: /* 8C 83 */ DPH = R4;
page_0_L_0ADC: /* 8D 82 */ DPL = R5;
page_0_L_0ADE: /* C2 20 */ clear_bit(0x20);
page_0_L_0AE0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0AE1: /* F2 */ write_xdata(R0, A);
page_0_L_0AE2: /* A3 */ DPTR++;
page_0_L_0AE3: /* 12 29 3B */ call sub_293B();
page_0_L_0AE6: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0AE7: /* F2 */ write_xdata(R0, A);
page_0_L_0AE8: /* F5 41 */ iram_0x41 = A;
page_0_L_0AEA: /* A3 */ DPTR++;
page_0_L_0AEB: /* 12 29 3B */ call sub_293B();
page_0_L_0AEE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0AEF: /* F2 */ write_xdata(R0, A);
page_0_L_0AF0: /* A3 */ DPTR++;
page_0_L_0AF1: /* 12 29 3B */ call sub_293B();
page_0_L_0AF4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0AF5: /* F2 */ write_xdata(R0, A);
page_0_L_0AF6: /* A3 */ DPTR++;
page_0_L_0AF7: /* 12 29 3B */ call sub_293B();
page_0_L_0AFA: /* 75 3D 04 */ iram_0x3D = 0x04; // initialize SFR
page_0_L_0AFD: /* 75 3E 00 */ iram_0x3E = 0x00; // initialize SFR
page_0_L_0B00: /* E5 41 */ A = iram_0x41;
page_0_L_0B02: /* B4 33 00 */ if (A != 0x33) goto L_0B05;
page_0_L_0B05: /* 40 07 */ if (carry) goto L_0B0E;
page_0_L_0B07: /* C0 E0 */ push(ACC);
page_0_L_0B09: /* 74 20 */ A = 0x20;
page_0_L_0B0B: /* 12 34 EA */ call sub_34EA();
page_0_L_0B0E: /* E5 3D */ A = iram_0x3D;
page_0_L_0B10: /* B5 3B 00 */ if (A != iram_0x3B) goto L_0B13;
page_0_L_0B13: /* 50 02 */ if (!carry) goto L_0B17;
page_0_L_0B15: /* 80 03 */ goto L_0B1A; // short jump
page_0_L_0B17: /* 02 0B 9D */ goto L_0B9D; // long jump
page_0_L_0B1A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0B1B: /* A3 */ DPTR++;
page_0_L_0B1C: /* 05 3D */ iram_0x3D++;
page_0_L_0B1E: /* B4 09 00 */ if (A != 0x09) goto L_0B21;
page_0_L_0B21: /* 50 63 */ if (!carry) goto L_0B86;
page_0_L_0B23: /* 60 61 */ if (A == 0) goto L_0B86;
page_0_L_0B25: /* B4 05 05 */ if (A != 0x05) goto L_0B2D;
page_0_L_0B28: /* D2 25 */ set_bit(0x25);
page_0_L_0B2A: /* 02 0B 32 */ goto L_0B32; // long jump
page_0_L_0B2D: /* B4 01 0C */ if (A != 0x01) goto L_0B3C;
page_0_L_0B30: /* C2 25 */ clear_bit(0x25);
page_0_L_0B32: /* 12 0B F9 */ call sub_0BF9();
page_0_L_0B35: /* 05 3D */ iram_0x3D++;
page_0_L_0B37: /* 05 3D */ iram_0x3D++;
page_0_L_0B39: /* 02 0B 84 */ goto L_0B84; // long jump
page_0_L_0B3C: /* B4 06 05 */ if (A != 0x06) goto L_0B44;
page_0_L_0B3F: /* D2 25 */ set_bit(0x25);
page_0_L_0B41: /* 02 0B 49 */ goto L_0B49; // long jump
page_0_L_0B44: /* B4 02 0C */ if (A != 0x02) goto L_0B53;
page_0_L_0B47: /* C2 25 */ clear_bit(0x25);
page_0_L_0B49: /* 12 00 0E */ call sub_000E();
page_0_L_0B4C: /* 05 3D */ iram_0x3D++;
page_0_L_0B4E: /* 05 3D */ iram_0x3D++;
page_0_L_0B50: /* 02 0B 84 */ goto L_0B84; // long jump
page_0_L_0B53: /* B4 07 05 */ if (A != 0x07) goto L_0B5B;
page_0_L_0B56: /* D2 25 */ set_bit(0x25);
page_0_L_0B58: /* 02 0B 60 */ goto L_0B60; // long jump
page_0_L_0B5B: /* B4 03 0A */ if (A != 0x03) goto L_0B68;
page_0_L_0B5E: /* C2 25 */ clear_bit(0x25);
page_0_L_0B60: /* 12 0C EE */ call sub_0CEE();
page_0_L_0B63: /* 05 3D */ iram_0x3D++;
page_0_L_0B65: /* 02 0B 84 */ goto L_0B84; // long jump
page_0_L_0B68: /* B4 08 05 */ if (A != 0x08) goto L_0B70;
page_0_L_0B6B: /* D2 25 */ set_bit(0x25);
page_0_L_0B6D: /* 02 0B 75 */ goto L_0B75; // long jump
page_0_L_0B70: /* B4 04 0A */ if (A != 0x04) goto L_0B7D;
page_0_L_0B73: /* C2 25 */ clear_bit(0x25);
page_0_L_0B75: /* 12 0D 09 */ call sub_0D09();
page_0_L_0B78: /* 05 3D */ iram_0x3D++;
page_0_L_0B7A: /* 02 0B 84 */ goto L_0B84; // long jump
page_0_L_0B7D: /* C0 E0 */ push(ACC);
page_0_L_0B7F: /* 74 21 */ A = 0x21;
page_0_L_0B81: /* 12 34 EA */ call sub_34EA();
page_0_L_0B84: /* 80 88 */ goto L_0B0E; // short jump
page_0_L_0B86: /* F2 */ write_xdata(R0, A);
page_0_L_0B87: /* 12 29 3B */ call sub_293B();
page_0_L_0B8A: /* 05 3E */ iram_0x3E++;
page_0_L_0B8C: /* E5 3E */ A = iram_0x3E;
page_0_L_0B8E: /* B4 33 00 */ if (A != 0x33) goto L_0B91;
page_0_L_0B91: /* 40 07 */ if (carry) goto L_0B9A;
page_0_L_0B93: /* C0 E0 */ push(ACC);
page_0_L_0B95: /* 74 20 */ A = 0x20;
page_0_L_0B97: /* 12 34 EA */ call sub_34EA();
page_0_L_0B9A: /* 02 0B 0E */ goto L_0B0E; // long jump
page_0_L_0B9D: /* 30 20 */ if_clear(bit_0x20, L_0B9F);
page_0_L_0B9F: /* 2B */ A += R3;
page_0_L_0BA0: /* C2 20 */ clear_bit(0x20);
page_0_L_0BA2: /* E5 3E */ A = iram_0x3E;
page_0_L_0BA4: /* 24 04 */ A += 0x04;
page_0_L_0BA6: /* F5 3B */ iram_0x3B = A;
page_0_L_0BA8: /* 20 22 */ if_set(bit_0x22, L_0BAA);
page_0_L_0BAA: /* 10 D2 */ if_set_and_clear(bit_0xD2, L_0BAC);
page_0_L_0BAC: /* 22 */ return;
page_0_L_0BBA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0BBB: /* C2 22 */ clear_bit(0x22);
page_0_L_0BBD: /* 90 0D 00 */ DPTR = 0x0D00;
page_0_L_0BC0: /* 75 34 0D */ iram_0x34 = 0x0D; // initialize SFR
page_0_L_0BC3: /* 85 34 A0 */ P2 = iram_0x34;
page_0_L_0BC6: /* 78 70 */ R0 = 0x70;
page_0_L_0BC8: /* 02 0A E0 */ goto L_0AE0; // long jump
page_0_L_0BCA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0BCB: /* E5 3E */ A = iram_0x3E;
page_0_L_0BCD: /* 24 04 */ A += 0x04;
page_0_L_0BCE: /* 04 */ A++;
page_0_L_0BCF: /* F5 3B */ iram_0x3B = A;
page_0_L_0BD1: /* E5 3E */ A = iram_0x3E;
page_0_L_0BD3: /* B5 41 00 */ if (A != iram_0x41) goto L_0BD6;
page_0_L_0BD6: /* 50 0C */ if (!carry) goto L_0BE4;
page_0_L_0BD8: /* C3 */ carry = 0;
page_0_L_0BD9: /* E5 41 */ A = iram_0x41;
page_0_L_0BDB: /* 95 3E */ A = A - iram_0x3E - carry;
page_0_L_0BDD: /* F5 42 */ iram_0x42 = A;
page_0_L_0BDF: /* C2 25 */ clear_bit(0x25);
page_0_L_0BE1: /* 12 0D 0D */ call sub_0D0D();
page_0_L_0BE4: /* 20 22 */ if_set(bit_0x22, L_0BE6);
page_0_L_0BE6: /* 0A */ R2 += 1;
page_0_L_0BE7: /* 90 0D 70 */ DPTR = 0x0D70;
page_0_L_0BEA: /* 7C 0D */ R4 = 0x0D;
page_0_L_0BEC: /* 7D 70 */ R5 = 0x70;
page_0_L_0BEE: /* 02 0B F8 */ goto L_0BF8; // long jump
page_0_L_0BF0: /* F8 */ R0 = A;
page_0_L_0BF1: /* 90 0D 00 */ DPTR = 0x0D00;
page_0_L_0BF4: /* 7C 0D */ R4 = 0x0D;
page_0_L_0BF6: /* 7D 00 */ R5 = 0x00;
page_0_L_0BF8: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0BF9: measurement_status_nibble_decode */
page_0_L_0BF9: /* C0 34 */ push(iram_0x34);
page_0_L_0BFB: /* C0 00 */ push(iram_0x00);
page_0_L_0BFD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0BFE: /* 54 F0 */ A &= 0xF0;
page_0_L_0C00: /* C4 */ A = swap_nibbles(A);
page_0_L_0C01: /* A2 E3 */ carry = bit_0xE3;
page_0_L_0C03: /* 92 24 */ bit_0x24 = carry;
page_0_L_0C05: /* C2 E3 */ clear_bit(0xE3);
page_0_L_0C07: /* F8 */ R0 = A;
page_0_L_0C08: /* F5 F0 */ B = A;
page_0_L_0C0A: /* 25 3E */ A += iram_0x3E;
page_0_L_0C0C: /* B4 33 00 */ if (A != 0x33) goto L_0C0F;
page_0_L_0C0F: /* 40 07 */ if (carry) goto L_0C18;
page_0_L_0C11: /* C0 E0 */ push(ACC);
page_0_L_0C13: /* 74 20 */ A = 0x20;
page_0_L_0C15: /* 12 34 EA */ call sub_34EA();
page_0_L_0C18: /* F5 3E */ iram_0x3E = A;
page_0_L_0C1A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0C1B: /* 54 0F */ A &= 0x0F;
page_0_L_0C1D: /* B4 08 00 */ if (A != 0x08) goto L_0C20;
page_0_L_0C20: /* 50 0A */ if (!carry) goto L_0C2C;
page_0_L_0C22: /* FF */ R7 = A;
page_0_L_0C23: /* 74 09 */ A = 0x09;
page_0_L_0C25: /* C3 */ carry = 0;
page_0_L_0C26: /* 9F */ A -= R7 + carry;
page_0_L_0C27: /* F9 */ R1 = A;
page_0_L_0C28: /* 18 */ R0 -= 1;
page_0_L_0C29: /* 02 0C 2E */ goto L_0C2E; // long jump
page_0_L_0C2C: /* 79 FF */ R1 = 0xFF;
page_0_L_0C2E: /* A3 */ DPTR++;
page_0_L_0C2F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0C30: /* A3 */ DPTR++;
page_0_L_0C31: /* AD 82 */ R5 = DPL;
page_0_L_0C33: /* AC 83 */ R4 = DPH;
page_0_L_0C35: /* 90 1C 99 */ DPTR = 0x1C99;
page_0_L_0C38: /* C0 E0 */ push(ACC);
page_0_L_0C3A: /* 25 82 */ A += DPL;
page_0_L_0C3C: /* F5 82 */ DPL = A;
page_0_L_0C3E: /* 50 02 */ if (!carry) goto L_0C42;
page_0_L_0C40: /* 05 83 */ DPH++;
page_0_L_0C42: /* D0 E0 */ ACC = pop();
page_0_L_0C44: /* 25 82 */ A += DPL;
page_0_L_0C46: /* F5 82 */ DPL = A;
page_0_L_0C48: /* 50 02 */ if (!carry) goto L_0C4C;
page_0_L_0C4A: /* 05 83 */ DPH++;
page_0_L_0C4C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0C4D: /* FB */ R3 = A;
page_0_L_0C4E: /* A3 */ DPTR++;
page_0_L_0C4F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0C50: /* FA */ R2 = A;
page_0_L_0C51: /* D0 82 */ DPL = pop();
page_0_L_0C53: /* C0 82 */ push(DPL);
page_0_L_0C55: /* 85 34 83 */ DPH = iram_0x34;
page_0_L_0C58: /* C0 F0 */ push(B);
page_0_L_0C5A: /* EB */ A = R3;
page_0_L_0C5B: /* 30 E7 */ if_clear(bit_0xE7, L_0C5D);
page_0_L_0C5D: /* 0E */ R6 += 1;
page_0_L_0C5E: /* F4 */ A = ~A;
page_0_L_0C5F: /* CA */ exchange(A, R2);
page_0_L_0C60: /* F4 */ A = ~A;
page_0_L_0C61: /* 24 01 */ A += 0x01;
page_0_L_0C63: /* CA */ exchange(A, R2);
page_0_L_0C64: /* 34 00 */ A += 0x00 + carry;
page_0_L_0C66: /* FB */ R3 = A;
page_0_L_0C67: /* 18 */ R0 -= 1;
page_0_L_0C68: /* 74 2D */ A = 0x2D;
page_0_L_0C6A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0C6B: /* A3 */ DPTR++;
page_0_L_0C6C: /* E8 */ A = R0;
page_0_L_0C6D: /* B4 03 00 */ if (A != 0x03) goto L_0C70;
page_0_L_0C70: /* 50 06 */ if (!carry) goto L_0C78;
page_0_L_0C72: /* 12 27 D1 */ call sub_27D1();
page_0_L_0C75: /* 02 0C 90 */ goto L_0C90; // long jump
page_0_L_0C78: /* B4 03 06 */ if (A != 0x03) goto L_0C81;
page_0_L_0C7B: /* 12 27 B8 */ call sub_27B8();
page_0_L_0C7E: /* 02 0C 90 */ goto L_0C90; // long jump
page_0_L_0C81: /* B4 04 06 */ if (A != 0x04) goto L_0C8A;
page_0_L_0C84: /* 12 27 98 */ call sub_2798();
page_0_L_0C87: /* 02 0C 90 */ goto L_0C90; // long jump
page_0_L_0C8A: /* B4 05 5A */ if (A != 0x05) goto L_0CE7;
page_0_L_0C8D: /* 12 27 68 */ call sub_2768();
page_0_L_0C90: /* 85 83 34 */ iram_0x34 = DPH;
page_0_L_0C93: /* 85 34 A0 */ P2 = iram_0x34;
page_0_L_0C96: /* A8 82 */ R0 = DPL;
page_0_L_0C98: /* 30 24 */ if_clear(bit_0x24, L_0C9A);
page_0_L_0C9A: /* 2E */ A += R6;
page_0_L_0C9B: /* D0 E0 */ ACC = pop();
page_0_L_0C9D: /* D0 82 */ DPL = pop();
page_0_L_0C9F: /* D0 83 */ DPH = pop();
page_0_L_0CA1: /* C0 83 */ push(DPH);
page_0_L_0CA3: /* C0 82 */ push(DPL);
page_0_L_0CA5: /* C0 E0 */ push(ACC);
page_0_L_0CA7: /* FA */ R2 = A;
page_0_L_0CA8: /* B9 FF 03 */ if (R1 != 0xFF) goto L_0CAE;
page_0_L_0CAB: /* 02 0C BF */ goto L_0CBF; // long jump
page_0_L_0CBF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0CC0: /* B4 20 06 */ if (A != 0x20) goto L_0CC9;
page_0_L_0CC3: /* 74 30 */ A = 0x30;
page_0_L_0CC5: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0CC6: /* A3 */ DPTR++;
page_0_L_0CC7: /* DA */ if (--R2 != 0) goto L_0CC8;
page_0_L_0CC8: /* F6 */ write_xdata(R0, A);
page_0_L_0CC9: /* 30 25 */ if_clear(bit_0x25, L_0CCB);
page_0_L_0CCB: /* 10 D0 */ if_set_and_clear(bit_0xD0, L_0CCD);
page_0_L_0CCD: /* 01 */ goto L_0800; // AJMP
page_0_L_0CCE: /* D0 82 */ DPL = pop();
page_0_L_0CD0: /* D0 83 */ DPH = pop();
page_0_L_0CD2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0CD3: /* D2 E7 */ set_bit(0xE7);
page_0_L_0CD5: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0CD6: /* A3 */ DPTR++;
page_0_L_0CD7: /* D9 F9 */ if (--R1 != 0) goto L_0CD2;
page_0_L_0CD9: /* 02 0C E2 */ goto L_0CE2; // long jump
page_0_L_0CDB: /* E2 */ A = read_xdata(R0);
page_0_L_0CDC: /* D0 E0 */ ACC = pop();
page_0_L_0CDE: /* D0 E0 */ ACC = pop();
page_0_L_0CE0: /* D0 E0 */ ACC = pop();
page_0_L_0CE2: /* 8D 82 */ DPL = R5;
page_0_L_0CE4: /* 8C 83 */ DPH = R4;
page_0_L_0CE6: /* 22 */ return;
page_0_L_0CE7: /* C0 E0 */ push(ACC);
page_0_L_0CE9: /* 74 23 */ A = 0x23;
page_0_L_0CEB: /* 12 34 EA */ call sub_34EA();

/* VERIFIED FUNCTION page 0 0x0CEE: measurement_record_double_byte_copy */
page_0_L_0CEE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0CEF: /* A3 */ DPTR++;
page_0_L_0CF0: /* C0 82 */ push(DPL);
page_0_L_0CF2: /* C0 83 */ push(DPH);
page_0_L_0CF4: /* C0 E0 */ push(ACC);
page_0_L_0CF6: /* 90 1D 8B */ DPTR = 0x1D8B;
page_0_L_0CF9: /* 12 29 06 */ call sub_2906();
page_0_L_0CFC: /* D0 E0 */ ACC = pop();
page_0_L_0CFE: /* 12 29 06 */ call sub_2906();
page_0_L_0D01: /* 12 0D 2C */ call sub_0D2C();
page_0_L_0D04: /* D0 83 */ DPH = pop();
page_0_L_0D06: /* D0 82 */ DPL = pop();
page_0_L_0D08: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0D09: measurement_sample_capture */
page_0_L_0D09: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0D0A: /* F5 42 */ iram_0x42 = A;
page_0_L_0D0C: /* A3 */ DPTR++;

/* VERIFIED FUNCTION page 0 0x0D0D: measurement_record_copy_loop */
page_0_L_0D0D: /* 74 20 */ A = 0x20;
page_0_L_0D0F: /* 30 25 */ if_clear(bit_0x25, L_0D11);
page_0_L_0D11: /* 02 D2 E7 */ goto L_D2E7; // long jump
page_0_L_0D13: /* E7 */ A = read_xdata(R1);
page_0_L_0D14: /* F2 */ write_xdata(R0, A);
page_0_L_0D15: /* 12 29 3B */ call sub_293B();
page_0_L_0D18: /* 05 3E */ iram_0x3E++;
page_0_L_0D1A: /* AE 3E */ R6 = iram_0x3E;
page_0_L_0D1C: /* BE 33 00 */ if (R6 != 0x33) goto L_0D1F;
page_0_L_0D1F: /* 50 04 */ if (!carry) goto L_0D25;
page_0_L_0D21: /* D5 42 F0 */ if (--iram_0x42 != 0) goto L_0D14;
page_0_L_0D24: /* 22 */ return;
page_0_L_0D25: /* C0 06 */ push(iram_0x06);
page_0_L_0D27: /* 74 20 */ A = 0x20;
page_0_L_0D29: /* 12 34 EA */ call sub_34EA();

/* VERIFIED FUNCTION page 0 0x0D2C: measurement_sample_decode_and_alarm_check */
page_0_L_0D2C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0D2D: /* 30 E7 */ if_clear(bit_0xE7, L_0D2F);
page_0_L_0D2F: /* 04 */ A++;
page_0_L_0D30: /* D2 25 */ set_bit(0x25);
page_0_L_0D32: /* C2 E7 */ clear_bit(0xE7);
page_0_L_0D33: /* E7 */ A = read_xdata(R1);
page_0_L_0D34: /* FC */ R4 = A;
page_0_L_0D35: /* A3 */ DPTR++;
page_0_L_0D36: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0D37: /* FD */ R5 = A;
page_0_L_0D38: /* A3 */ DPTR++;
page_0_L_0D39: /* C0 82 */ push(DPL);
page_0_L_0D3B: /* C0 83 */ push(DPH);
page_0_L_0D3D: /* 12 0A 85 */ call sub_0A85();
page_0_L_0D40: /* FA */ R2 = A;
page_0_L_0D41: /* 70 03 */ if (A != 0) goto L_0D46;
page_0_L_0D43: /* 02 0D 9D */ goto L_0D9D; // long jump
page_0_L_0D46: /* 8D 82 */ DPL = R5;
page_0_L_0D48: /* 8C 83 */ DPH = R4;
page_0_L_0D4A: /* 25 3E */ A += iram_0x3E;
page_0_L_0D4C: /* B4 33 00 */ if (A != 0x33) goto L_0D4F;
page_0_L_0D4F: /* 40 07 */ if (carry) goto L_0D58;
page_0_L_0D51: /* C0 E0 */ push(ACC);
page_0_L_0D53: /* 74 20 */ A = 0x20;
page_0_L_0D55: /* 12 34 EA */ call sub_34EA();
page_0_L_0D58: /* F5 3E */ iram_0x3E = A;
page_0_L_0D5A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0D5B: /* B4 09 00 */ if (A != 0x09) goto L_0D5E;
page_0_L_0D5E: /* 50 2B */ if (!carry) goto L_0D8B;
page_0_L_0D60: /* D2 20 */ set_bit(0x20);
page_0_L_0D62: /* 30 25 */ if_clear(bit_0x25, L_0D64);
page_0_L_0D64: /* 07 */ @R1 += 1;
page_0_L_0D65: /* B4 05 00 */ if (A != 0x05) goto L_0D68;
page_0_L_0D68: /* 50 02 */ if (!carry) goto L_0D6C;
page_0_L_0D6A: /* 24 04 */ A += 0x04;
page_0_L_0D6B: /* 04 */ A++;
page_0_L_0D6C: /* F2 */ write_xdata(R0, A);
page_0_L_0D6D: /* A3 */ DPTR++;
page_0_L_0D6E: /* C0 82 */ push(DPL);
page_0_L_0D70: /* C0 83 */ push(DPH);
page_0_L_0D72: /* 14 */ A--;
page_0_L_0D73: /* 90 0D A2 */ DPTR = 0x0DA2;
page_0_L_0D76: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_0D77: /* D0 83 */ DPH = pop();
page_0_L_0D79: /* D0 82 */ DPL = pop();
page_0_L_0D7B: /* F9 */ R1 = A;
page_0_L_0D7C: /* 12 29 3B */ call sub_293B();
page_0_L_0D7F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0D80: /* F2 */ write_xdata(R0, A);
page_0_L_0D81: /* A3 */ DPTR++;
page_0_L_0D82: /* 1A */ R2 -= 1;
page_0_L_0D83: /* D9 F7 */ if (--R1 != 0) goto L_0D7C;
page_0_L_0D85: /* 12 29 3B */ call sub_293B();
page_0_L_0D88: /* 02 0D 9B */ goto L_0D9B; // long jump
page_0_L_0D8B: /* A3 */ DPTR++;
page_0_L_0D8C: /* 30 25 */ if_clear(bit_0x25, L_0D8E);
page_0_L_0D8E: /* 02 D2 E7 */ goto L_D2E7; // long jump
page_0_L_0D90: /* E7 */ A = read_xdata(R1);
page_0_L_0D91: /* F2 */ write_xdata(R0, A);
page_0_L_0D92: /* 08 */ R0 += 1;
page_0_L_0D93: /* B8 00 05 */ if (R0 != 0x00) goto L_0D9B;
page_0_L_0D96: /* 05 34 */ iram_0x34++;
page_0_L_0D98: /* 85 34 A0 */ P2 = iram_0x34;
page_0_L_0D9B: /* DA */ if (--R2 != 0) goto L_0D9C;
page_0_L_0D9C: /* BD D0 83 */ if (R5 != 0xD0) goto L_0D22;
page_0_L_0D9D: /* D0 83 */ DPH = pop();
page_0_L_0D9F: /* D0 82 */ DPL = pop();
page_0_L_0DA1: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0DE9: indexed_measurement_table_lookup */
page_0_L_0DE9: /* C0 E0 */ push(ACC);
page_0_L_0DEB: /* E5 82 */ A = DPL;
page_0_L_0DED: /* C3 */ carry = 0;
page_0_L_0DEE: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_0DEF: /* F5 82 */ DPL = A;
page_0_L_0DF1: /* E5 83 */ A = DPH;
page_0_L_0DF3: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_0DF4: /* F5 83 */ DPH = A;
page_0_L_0DF6: /* E5 82 */ A = DPL;
page_0_L_0DF8: /* 24 6B */ A += 0x6B;
page_0_L_0DFA: /* F5 82 */ DPL = A;
page_0_L_0DFC: /* E5 83 */ A = DPH;
page_0_L_0DFE: /* 34 1F */ A += 0x1F + carry;
page_0_L_0E00: /* F5 83 */ DPH = A;
page_0_L_0E02: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0E03: /* C0 E0 */ push(ACC);
page_0_L_0E05: /* A3 */ DPTR++;
page_0_L_0E06: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_0E07: /* F5 82 */ DPL = A;
page_0_L_0E09: /* D0 83 */ DPH = pop();
page_0_L_0E0B: /* D0 E0 */ ACC = pop();
page_0_L_0E0D: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x0E0E: timer0_event_counter_initialization */
page_0_L_0E0E: /* 75 36 FF */ iram_0x36 = 0xFF; // initialize SFR
page_0_L_0E11: /* 43 89 06 */ TMOD |= 0x06;
page_0_L_0E14: /* 75 8A 3A */ TL0 = 0x3A; // initialize SFR
page_0_L_0E17: /* 75 8C 3A */ TH0 = 0x3A; // initialize SFR
page_0_L_0E1A: /* D2 8C */ set_bit(0x8C);
page_0_L_0E1C: /* D2 A9 */ set_bit(0xA9);
page_0_L_0E1E: /* 90 13 54 */ DPTR = 0x1354;
page_0_L_0E21: /* E4 */ A = 0;
page_0_L_0E22: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0E23: /* A3 */ DPTR++;
page_0_L_0E24: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_0E25: /* 22 */ return;
page_0_L_1019: /* E5 90 */ A = P1;
page_0_L_101B: /* 54 07 */ A &= 0x07;
page_0_L_101D: /* B4 01 02 */ if (A != 0x01) goto L_1022;
page_0_L_1020: /* E4 */ A = 0;
page_0_L_1021: /* 73 */ goto code_read(A + DPTR);
page_0_L_1022: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_1025: /* C4 */ A = swap_nibbles(A);
page_0_L_1026: /* 03 */ A = rotate_right(A);
page_0_L_1027: /* C0 E0 */ push(ACC);
page_0_L_1029: /* C0 F0 */ push(B);
page_0_L_102B: /* C0 82 */ push(DPL);
page_0_L_102D: /* C0 83 */ push(DPH);
page_0_L_102F: /* 02 0A 08 */ goto L_0A08; // long jump
page_0_L_1032: /* E5 90 */ A = P1;
page_0_L_1034: /* 54 07 */ A &= 0x07;
page_0_L_1036: /* B4 02 02 */ if (A != 0x02) goto L_103B;
page_0_L_1039: /* E4 */ A = 0;
page_0_L_103A: /* 73 */ goto code_read(A + DPTR);
page_0_L_103B: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_103E: /* C4 */ A = swap_nibbles(A);
page_0_L_103F: /* 03 */ A = rotate_right(A);
page_0_L_1040: /* C0 E0 */ push(ACC);
page_0_L_1042: /* C0 F0 */ push(B);
page_0_L_1044: /* C0 82 */ push(DPL);
page_0_L_1046: /* C0 83 */ push(DPH);
page_0_L_1048: /* 02 0A 10 */ goto L_0A10; // long jump
page_0_L_104B: /* E5 90 */ A = P1;
page_0_L_104D: /* 54 07 */ A &= 0x07;
page_0_L_104F: /* B4 03 02 */ if (A != 0x03) goto L_1054;
page_0_L_1052: /* E4 */ A = 0;
page_0_L_1053: /* 73 */ goto code_read(A + DPTR);
page_0_L_1054: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_1057: /* C4 */ A = swap_nibbles(A);
page_0_L_1058: /* 03 */ A = rotate_right(A);
page_0_L_1059: /* C0 E0 */ push(ACC);
page_0_L_105B: /* C0 F0 */ push(B);
page_0_L_105D: /* C0 82 */ push(DPL);
page_0_L_105F: /* C0 83 */ push(DPH);
page_0_L_1061: /* 02 0A 18 */ goto L_0A18; // long jump
page_0_L_1064: /* E5 90 */ A = P1;
page_0_L_1066: /* 54 07 */ A &= 0x07;
page_0_L_1068: /* B4 04 02 */ if (A != 0x04) goto L_106D;
page_0_L_106B: /* E4 */ A = 0;
page_0_L_106C: /* 73 */ goto code_read(A + DPTR);
page_0_L_106D: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_1070: /* C4 */ A = swap_nibbles(A);
page_0_L_1071: /* 03 */ A = rotate_right(A);
page_0_L_1072: /* C0 E0 */ push(ACC);
page_0_L_1074: /* C0 F0 */ push(B);
page_0_L_1076: /* C0 82 */ push(DPL);
page_0_L_1078: /* C0 83 */ push(DPH);
page_0_L_107A: /* 02 0A 20 */ goto L_0A20; // long jump
page_0_L_107D: /* E5 90 */ A = P1;
page_0_L_107F: /* 54 07 */ A &= 0x07;
page_0_L_1081: /* B4 05 02 */ if (A != 0x05) goto L_1086;
page_0_L_1084: /* E4 */ A = 0;
page_0_L_1085: /* 73 */ goto code_read(A + DPTR);
page_0_L_1086: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_1089: /* C4 */ A = swap_nibbles(A);
page_0_L_108A: /* 03 */ A = rotate_right(A);
page_0_L_108B: /* C0 E0 */ push(ACC);
page_0_L_108D: /* C0 F0 */ push(B);
page_0_L_108F: /* C0 82 */ push(DPL);
page_0_L_1091: /* C0 83 */ push(DPH);
page_0_L_1093: /* 02 0A 28 */ goto L_0A28; // long jump
page_0_L_1096: /* E5 90 */ A = P1;
page_0_L_1098: /* 54 07 */ A &= 0x07;
page_0_L_109A: /* B4 06 02 */ if (A != 0x06) goto L_109F;
page_0_L_109D: /* E4 */ A = 0;
page_0_L_109E: /* 73 */ goto code_read(A + DPTR);
page_0_L_109F: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_10A2: /* C4 */ A = swap_nibbles(A);
page_0_L_10A3: /* 03 */ A = rotate_right(A);
page_0_L_10A4: /* C0 E0 */ push(ACC);
page_0_L_10A6: /* C0 F0 */ push(B);
page_0_L_10A8: /* C0 82 */ push(DPL);
page_0_L_10AA: /* C0 83 */ push(DPH);
page_0_L_10AC: /* 02 0A 30 */ goto L_0A30; // long jump

/* VERIFIED FUNCTION page 0 0x1106: banked_periodic_service_jump */
page_0_L_1106: /* 90 B2 3C */ DPTR = 0xB23C;
page_0_L_1109: /* 01 */ goto L_1000; // AJMP

/* VERIFIED FUNCTION page 0 0x110B: timer2_baud_and_scheduler_service */
page_0_L_110B: /* 90 C8 14 */ DPTR = 0xC814;
page_0_L_110E: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1174: recovered_firmware_routine */
page_0_L_1174: /* 90 82 AD */ DPTR = 0x82AD;
page_0_L_1177: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1179: recovered_firmware_routine */
page_0_L_1179: /* 90 83 7A */ DPTR = 0x837A;
page_0_L_117C: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x117E: recovered_firmware_routine */
page_0_L_117E: /* 90 B6 C9 */ DPTR = 0xB6C9;
page_0_L_1181: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1183: recovered_firmware_routine */
page_0_L_1183: /* 90 BF 01 */ DPTR = 0xBF01;
page_0_L_1186: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1188: recovered_firmware_routine */
page_0_L_1188: /* 90 8E 6B */ DPTR = 0x8E6B;
page_0_L_118B: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x118D: recovered_firmware_routine */
page_0_L_118D: /* 90 BF 7C */ DPTR = 0xBF7C;
page_0_L_1190: /* 01 */ goto L_1000; // AJMP

/* VERIFIED FUNCTION page 0 0x1192: timer1_periodic_service */
page_0_L_1192: /* 90 C8 04 */ DPTR = 0xC804;
page_0_L_1195: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1197: recovered_firmware_routine */
page_0_L_1197: /* 90 81 37 */ DPTR = 0x8137;
page_0_L_119A: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x119C: recovered_firmware_routine */
page_0_L_119C: /* 90 84 AF */ DPTR = 0x84AF;
page_0_L_119F: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x11A1: recovered_firmware_routine */
page_0_L_11A1: /* 90 9A 83 */ DPTR = 0x9A83;
page_0_L_11A4: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x11A6: recovered_firmware_routine */
page_0_L_11A6: /* 90 91 D1 */ DPTR = 0x91D1;
page_0_L_11A9: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x11AB: recovered_firmware_routine */
page_0_L_11AB: /* 90 CE 96 */ DPTR = 0xCE96;
page_0_L_11AE: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x11B0: recovered_firmware_routine */
page_0_L_11B0: /* 90 C5 73 */ DPTR = 0xC573;
page_0_L_11B3: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x11C9: recovered_firmware_routine */
page_0_L_11C9: /* 90 80 02 */ DPTR = 0x8002;
page_0_L_11CC: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x11DD: recovered_firmware_routine */
page_0_L_11DD: /* 90 8B 3D */ DPTR = 0x8B3D;
page_0_L_11E0: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x11E2: recovered_firmware_routine */
page_0_L_11E2: /* 90 BB 1F */ DPTR = 0xBB1F;
page_0_L_11E5: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1200: recovered_firmware_routine */
page_0_L_1200: /* 90 B2 1D */ DPTR = 0xB21D;

/* FUNCTION page 0 0x1203: recovered_firmware_routine */
page_0_L_1203: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1205: recovered_firmware_routine */
page_0_L_1205: /* 90 81 65 */ DPTR = 0x8165;
page_0_L_1208: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x120A: recovered_firmware_routine */
page_0_L_120A: /* 90 80 02 */ DPTR = 0x8002;
page_0_L_120D: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1214: recovered_firmware_routine */
page_0_L_1214: /* 90 A9 06 */ DPTR = 0xA906;
page_0_L_1217: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1219: recovered_firmware_routine */
page_0_L_1219: /* 90 89 B6 */ DPTR = 0x89B6;
page_0_L_121C: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x121E: recovered_firmware_routine */
page_0_L_121E: /* 90 8A 93 */ DPTR = 0x8A93;
page_0_L_1221: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1223: recovered_firmware_routine */
page_0_L_1223: /* 90 CC F7 */ DPTR = 0xCCF7;
page_0_L_1226: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1228: recovered_firmware_routine */
page_0_L_1228: /* 90 84 3E */ DPTR = 0x843E;
page_0_L_122B: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x122D: recovered_firmware_routine */
page_0_L_122D: /* 90 C7 39 */ DPTR = 0xC739;
page_0_L_1230: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1232: recovered_firmware_routine */
page_0_L_1232: /* 90 87 D5 */ DPTR = 0x87D5;
page_0_L_1235: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1237: external_memory_diagnostic */
page_0_L_1237: /* 90 AA 2A */ DPTR = 0xAA2A;
page_0_L_123A: /* 01 */ goto L_1000; // AJMP

/* VERIFIED FUNCTION page 0 0x123C: external_event_service */
page_0_L_123C: /* 90 88 2B */ DPTR = 0x882B;
page_0_L_123F: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1241: recovered_firmware_routine */
page_0_L_1241: /* 90 A9 3E */ DPTR = 0xA93E;
page_0_L_1244: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x1246: recovered_firmware_routine */
page_0_L_1246: /* 90 8E 07 */ DPTR = 0x8E07;
page_0_L_1249: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 0 0x16D3: recovered_firmware_routine */
page_0_L_16D3: /* E5 07 */ A = iram_0x07;
page_0_L_16D5: /* 12 32 5D */ call sub_325D();
page_0_L_16D8: /* 22 */ return;
page_0_L_2702: /* 07 */ @R1 += 1;
page_0_L_2703: /* AD 82 */ R5 = DPL;
page_0_L_2705: /* AC 83 */ R4 = DPH;
page_0_L_2707: /* 7F 02 */ R7 = 0x02;
page_0_L_2709: /* 12 02 8E */ call sub_028E();
page_0_L_270C: /* D2 36 */ set_bit(0x36);
page_0_L_270E: /* D0 07 */ iram_0x07 = pop();
page_0_L_2710: /* D0 06 */ iram_0x06 = pop();
page_0_L_2712: /* D0 05 */ iram_0x05 = pop();
page_0_L_2714: /* D0 04 */ iram_0x04 = pop();
page_0_L_2716: /* D0 03 */ iram_0x03 = pop();
page_0_L_2718: /* D0 02 */ iram_0x02 = pop();
page_0_L_271A: /* D0 01 */ iram_0x01 = pop();
page_0_L_271C: /* D0 00 */ iram_0x00 = pop();
page_0_L_271E: /* 22 */ return;

/* FUNCTION page 0 0x2724: recovered_firmware_routine */
page_0_L_2724: /* 26 */ A += @R0;
page_0_L_2725: /* BF 22 EC */ if (R7 != 0x22) goto L_2714;
page_0_L_2728: /* 2E */ A += R6;
page_0_L_2729: /* FA */ R2 = A;
page_0_L_272A: /* ED */ A = R5;
page_0_L_272B: /* 3F */ A += R7 + carry;
page_0_L_272C: /* FB */ R3 = A;
page_0_L_272D: /* 22 */ return;

/* FUNCTION page 0 0x2768: recovered_firmware_routine */
page_0_L_2768: /* EB */ A = R3;
page_0_L_2769: /* 54 F0 */ A &= 0xF0;
page_0_L_276B: /* C4 */ A = swap_nibbles(A);
page_0_L_276C: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_276F: /* 84 C4 */ A, B = divide(A, B);
page_0_L_2771: /* CB */ exchange(A, R3);
page_0_L_2772: /* 54 0F */ A &= 0x0F;
page_0_L_2774: /* C4 */ A = swap_nibbles(A);
page_0_L_2775: /* 45 F0 */ A |= B;
page_0_L_2777: /* C4 */ A = swap_nibbles(A);
page_0_L_2778: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_277B: /* 84 42 */ A, B = divide(A, B);
page_0_L_277D: /* 03 */ A = rotate_right(A);
page_0_L_277E: /* EA */ A = R2;
page_0_L_277F: /* 54 F0 */ A &= 0xF0;
page_0_L_2781: /* 45 F0 */ A |= B;
page_0_L_2783: /* C4 */ A = swap_nibbles(A);
page_0_L_2784: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_2787: /* 84 C4 */ A, B = divide(A, B);
page_0_L_2789: /* CA */ exchange(A, R2);
page_0_L_278A: /* 54 0F */ A &= 0x0F;
page_0_L_278C: /* C4 */ A = swap_nibbles(A);
page_0_L_278D: /* 45 F0 */ A |= B;
page_0_L_278F: /* C4 */ A = swap_nibbles(A);
page_0_L_2790: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_2793: /* 84 C0 */ A, B = divide(A, B);
page_0_L_2795: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_2796: /* 42 02 */ iram_0x02 |= A;

/* FUNCTION page 0 0x2798: recovered_firmware_routine */
page_0_L_2798: /* EB */ A = R3;
page_0_L_2799: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_279C: /* 84 FB */ A, B = divide(A, B);
page_0_L_279E: /* EA */ A = R2;
page_0_L_279F: /* 54 F0 */ A &= 0xF0;
page_0_L_27A1: /* 45 F0 */ A |= B;
page_0_L_27A3: /* C4 */ A = swap_nibbles(A);
page_0_L_27A4: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_27A7: /* 84 C4 */ A, B = divide(A, B);
page_0_L_27A9: /* CA */ exchange(A, R2);
page_0_L_27AA: /* 54 0F */ A &= 0x0F;
page_0_L_27AC: /* C4 */ A = swap_nibbles(A);
page_0_L_27AD: /* 45 F0 */ A |= B;
page_0_L_27AF: /* C4 */ A = swap_nibbles(A);
page_0_L_27B0: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_27B3: /* 84 C0 */ A, B = divide(A, B);
page_0_L_27B5: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_27B6: /* 42 02 */ iram_0x02 |= A;

/* FUNCTION page 0 0x27B8: recovered_firmware_routine */
page_0_L_27B8: /* EA */ A = R2;
page_0_L_27B9: /* 54 F0 */ A &= 0xF0;
page_0_L_27BB: /* 4B */ A |= R3;
page_0_L_27BC: /* C4 */ A = swap_nibbles(A);
page_0_L_27BD: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_27C0: /* 84 C4 */ A, B = divide(A, B);
page_0_L_27C2: /* CA */ exchange(A, R2);
page_0_L_27C3: /* 54 0F */ A &= 0x0F;
page_0_L_27C5: /* C4 */ A = swap_nibbles(A);
page_0_L_27C6: /* 45 F0 */ A |= B;
page_0_L_27C8: /* C4 */ A = swap_nibbles(A);
page_0_L_27C9: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_27CC: /* 84 C0 */ A, B = divide(A, B);
page_0_L_27CE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_27CF: /* 42 02 */ iram_0x02 |= A;

/* FUNCTION page 0 0x27D1: recovered_firmware_routine */
page_0_L_27D1: /* EA */ A = R2;
page_0_L_27D2: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_27D5: /* 84 C0 */ A, B = divide(A, B);
page_0_L_27D7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_27D8: /* C0 E0 */ push(ACC);
page_0_L_27DA: /* D2 D5 */ set_bit(0xD5);
page_0_L_27DC: /* D0 E0 */ ACC = pop();
page_0_L_27DE: /* 70 0D */ if (A != 0) goto L_27ED;
page_0_L_27E0: /* 30 D5 */ if_clear(bit_0xD5, L_27E2);
page_0_L_27E2: /* 0A */ R2 += 1;
page_0_L_27E3: /* B8 01 02 */ if (R0 != 0x01) goto L_27E8;
page_0_L_27E6: /* 80 05 */ goto L_27ED; // short jump
page_0_L_27EC: /* F1 */ call sub_2700(); // ACALL
page_0_L_27ED: /* 24 30 */ A += 0x30;
page_0_L_27EF: /* C2 D5 */ clear_bit(0xD5);
page_0_L_27F1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_27F2: /* A3 */ DPTR++;
page_0_L_27F3: /* E9 */ A = R1;
page_0_L_27F4: /* B5 00 19 */ if (A != iram_0x00) goto L_2810;
page_0_L_27F7: /* C0 83 */ push(DPH);
page_0_L_27F9: /* C0 82 */ push(DPL);
page_0_L_27FB: /* 90 0C 13 */ DPTR = 0x0C13;
page_0_L_27FE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_27FF: /* 30 E1 */ if_clear(bit_0xE1, L_2801);
page_0_L_2801: /* 04 */ A++;
page_0_L_2802: /* 74 2C */ A = 0x2C;
page_0_L_2804: /* 80 02 */ goto L_2808; // short jump
page_0_L_2805: /* 02 74 2E */ goto L_742E; // long jump
page_0_L_2808: /* D0 82 */ DPL = pop();
page_0_L_280A: /* D0 83 */ DPH = pop();
page_0_L_280C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_280D: /* A3 */ DPTR++;
page_0_L_280E: /* C2 D5 */ clear_bit(0xD5);
page_0_L_2810: /* D8 */ if (--R0 != 0) goto L_2811;
page_0_L_2811: /* CA */ exchange(A, R2);
page_0_L_2812: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x2906: add_offset_to_data_pointer */
page_0_L_2906: /* 25 82 */ A += DPL;
page_0_L_2908: /* F5 82 */ DPL = A;
page_0_L_290A: /* 50 02 */ if (!carry) goto L_290E;
page_0_L_290C: /* 05 83 */ DPH++;
page_0_L_290E: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x293B: increment_paged_buffer_pointer */
page_0_L_293B: /* 08 */ R0 += 1;
page_0_L_293C: /* B8 00 05 */ if (R0 != 0x00) goto L_2944;
page_0_L_293F: /* 05 34 */ iram_0x34++;
page_0_L_2941: /* 85 34 A0 */ P2 = iram_0x34;
page_0_L_2944: /* 22 */ return;

/* FUNCTION page 0 0x3109: recovered_firmware_routine */
page_0_L_3109: /* 02 27 02 */ goto L_2702; // long jump

/* VERIFIED FUNCTION page 0 0x325D: divide_measurement_for_display_scale */
page_0_L_325D: /* 90 18 47 */ DPTR = 0x1847;
page_0_L_3260: /* 75 F0 08 */ B = 0x08; // initialize SFR
page_0_L_3263: /* 84 25 */ A, B = divide(A, B);
page_0_L_3265: /* 82 F5 */ carry &= bit_0xF5;
page_0_L_3267: /* 82 50 */ carry &= bit_0x50;
page_0_L_3269: /* 02 05 83 */ goto L_0583; // long jump

/* VERIFIED FUNCTION page 0 0x336B: patient_data_channel_state_machine */
page_0_L_336B: /* 90 19 09 */ DPTR = 0x1909;
page_0_L_336E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_336F: /* CF */ exchange(A, R7);
page_0_L_3370: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3371: /* A3 */ DPTR++;
page_0_L_3372: /* CF */ exchange(A, R7);
page_0_L_3373: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3374: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x3375: serial_event_service_loop */
page_0_L_3375: /* D0 E0 */ ACC = pop();
page_0_L_3377: /* D0 E0 */ ACC = pop();
page_0_L_3379: /* 12 33 7E */ call sub_337E();
page_0_L_337C: /* 80 FB */ goto L_3379; // short jump

/* VERIFIED FUNCTION page 0 0x337E: serial_event_scheduler_and_state_clear */
page_0_L_337E: /* 90 13 C5 */ DPTR = 0x13C5;
page_0_L_3381: /* E4 */ A = 0;
page_0_L_3382: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3383: /* 30 3C */ if_clear(bit_0x3C, L_3385);
page_0_L_3385: /* 03 */ A = rotate_right(A);
page_0_L_3386: /* 12 00 55 */ call sub_0055();
page_0_L_3388: /* 55 30 */ A &= iram_0x30;
page_0_L_3389: /* 30 31 */ if_clear(bit_0x31, L_338B);
page_0_L_338A: /* 31 */ call sub_3100(); // ACALL
page_0_L_338B: /* 09 */ R1 += 1;
page_0_L_338C: /* 7F 00 */ R7 = 0x00;
page_0_L_338E: /* 12 33 6B */ call sub_336B();
page_0_L_3391: /* 12 11 0B */ call sub_110B();
page_0_L_3394: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x34AE: interrupt_and_periodic_service_initialization */
page_0_L_34AE: /* C2 57 */ clear_bit(0x57);
page_0_L_34B0: /* 12 11 74 */ call sub_1174();
page_0_L_34B3: /* 12 11 79 */ call sub_1179();
page_0_L_34B6: /* 43 B8 10 */ IP |= 0x10;
page_0_L_34B9: /* 12 11 7E */ call sub_117E();
page_0_L_34BC: /* 12 11 83 */ call sub_1183();
page_0_L_34BF: /* 12 11 88 */ call sub_1188();
page_0_L_34C2: /* 12 11 8D */ call sub_118D();
page_0_L_34C5: /* 12 11 92 */ call sub_1192();
page_0_L_34C8: /* 12 11 97 */ call sub_1197();
page_0_L_34CB: /* 12 11 9C */ call sub_119C();
page_0_L_34CE: /* 12 11 A1 */ call sub_11A1();
page_0_L_34D1: /* 12 11 A6 */ call sub_11A6();
page_0_L_34D4: /* 12 11 AB */ call sub_11AB();
page_0_L_34D7: /* 12 11 B0 */ call sub_11B0();
page_0_L_34DA: /* C2 37 */ clear_bit(0x37);
page_0_L_34DC: /* C2 36 */ clear_bit(0x36);
page_0_L_34DE: /* C2 01 */ clear_bit(0x01);
page_0_L_34E0: /* 12 37 4E */ call sub_374E();
page_0_L_34E3: /* 43 B8 10 */ IP |= 0x10;
page_0_L_34E6: /* 43 A8 10 */ IE |= 0x10;
page_0_L_34E9: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x34EA: alarm_and_status_message_formatter */
page_0_L_34EA: /* FF */ R7 = A;
page_0_L_34EB: /* 7D 00 */ R5 = 0x00;
page_0_L_34ED: /* 12 67 76 */ call sub_6776();
page_0_L_34F0: /* C2 AF */ clear_bit(0xAF);
page_0_L_34F2: /* 53 D0 E7 */ PSW &= 0xE7;
page_0_L_34F5: /* 02 00 00 */ goto L_0000; // long jump
page_0_L_34F8: /* C2 AF */ clear_bit(0xAF);
page_0_L_34FA: /* 78 07 */ R0 = 0x07;
page_0_L_34FC: /* 79 02 */ R1 = 0x02;
page_0_L_34FE: /* 90 17 EF */ DPTR = 0x17EF;
page_0_L_3501: /* 7A 0C */ R2 = 0x0C;
page_0_L_3503: /* 89 34 */ iram_0x34 = R1;
page_0_L_3505: /* 85 34 A0 */ P2 = iram_0x34;
page_0_L_3508: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_3509: /* A3 */ DPTR++;
page_0_L_350A: /* F2 */ write_xdata(R0, A);
page_0_L_350B: /* 08 */ R0 += 1;
page_0_L_350C: /* B8 00 05 */ if (R0 != 0x00) goto L_3514;
page_0_L_350F: /* 05 34 */ iram_0x34++;
page_0_L_3511: /* 85 34 A0 */ P2 = iram_0x34;
page_0_L_3514: /* DA */ if (--R2 != 0) goto L_3515;
page_0_L_3515: /* F2 */ write_xdata(R0, A);
page_0_L_3516: /* 90 02 02 */ DPTR = 0x0202;
page_0_L_3519: /* D0 E0 */ ACC = pop();
page_0_L_351B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_351C: /* A3 */ DPTR++;
page_0_L_351D: /* D0 E0 */ ACC = pop();
page_0_L_351F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3520: /* 90 FE 04 */ DPTR = 0xFE04;
page_0_L_3523: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_3524: /* 90 02 15 */ DPTR = 0x0215;
page_0_L_3527: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3528: /* C2 93 */ clear_bit(0x93);
page_0_L_352A: /* 75 A0 FF */ P2 = 0xFF; // initialize SFR
page_0_L_352D: /* 90 FF FF */ DPTR = 0xFFFF;
page_0_L_3530: /* 90 FE 04 */ DPTR = 0xFE04;
page_0_L_3533: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_3534: /* 44 04 */ A |= 0x04;
page_0_L_3536: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3537: /* 75 8E 02 */ CKCON = 0x02; // initialize SFR
page_0_L_353A: /* 90 F9 00 */ DPTR = 0xF900;
page_0_L_353D: /* 74 0F */ A = 0x0F;
page_0_L_353F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3540: /* 90 FA 00 */ DPTR = 0xFA00;
page_0_L_3543: /* 74 FF */ A = 0xFF;
page_0_L_3545: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3546: /* 90 02 13 */ DPTR = 0x0213;
page_0_L_3549: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_354A: /* 04 */ A++;
page_0_L_354B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_354C: /* 92 F7 */ bit_0xF7 = carry;
page_0_L_354E: /* 75 87 02 */ PCON = 0x02; // initialize SFR
page_0_L_3551: /* 80 A5 */ goto L_34F8; // short jump

/* VERIFIED FUNCTION page 0 0x374E: serial_and_measurement_transport_dispatch */
page_0_L_374E: /* C0 D0 */ push(PSW);
page_0_L_3750: /* 75 D0 10 */ PSW = 0x10; // initialize SFR
page_0_L_3753: /* 7F 01 */ R7 = 0x01;
page_0_L_3755: /* C2 45 */ clear_bit(0x45);
page_0_L_3757: /* C2 43 */ clear_bit(0x43);
page_0_L_3759: /* D2 44 */ set_bit(0x44);
page_0_L_375B: /* 75 21 00 */ iram_0x21 = 0x00; // initialize SFR
page_0_L_375E: /* 75 33 00 */ iram_0x33 = 0x00; // initialize SFR
page_0_L_3761: /* 75 37 FF */ iram_0x37 = 0xFF; // initialize SFR
page_0_L_3764: /* E4 */ A = 0;
page_0_L_3765: /* 90 19 0E */ DPTR = 0x190E;
page_0_L_3768: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3769: /* 90 19 0F */ DPTR = 0x190F;
page_0_L_376C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_376D: /* 90 08 00 */ DPTR = 0x0800;
page_0_L_3770: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_3771: /* 90 08 60 */ DPTR = 0x0860;
page_0_L_3774: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM

/* VERIFIED ROM ANCHOR page 0 0x3775: serial_port0_9bit_initialization */
page_0_L_3775: /* 75 98 F0 */ SCON0 = 0xF0; // initialize SFR
page_0_L_3778: /* 43 87 80 */ PCON |= 0x80;
page_0_L_377B: /* 75 C8 00 */ T2CON = 0x00; // initialize SFR
page_0_L_377E: /* 75 CD FF */ TH2 = 0xFF; // initialize SFR
page_0_L_3781: /* 75 CC FD */ TL2 = 0xFD; // initialize SFR
page_0_L_3784: /* 75 CB FF */ RCAP2H = 0xFF; // initialize SFR
page_0_L_3787: /* 75 CA FD */ RCAP2L = 0xFD; // initialize SFR
page_0_L_378A: /* 75 C8 34 */ T2CON = 0x34; // initialize SFR
page_0_L_378D: /* D2 AC */ set_bit(0xAC);
page_0_L_378F: /* D0 D0 */ PSW = pop();
page_0_L_3791: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x4D36: menu_status_dispatch_table_selector */
page_0_L_4D36: /* 8F 67 */ iram_0x67 = R7;
page_0_L_4D38: /* 8C 68 */ iram_0x68 = R4;
page_0_L_4D3A: /* 8D 69 */ iram_0x69 = R5;
page_0_L_4D3C: /* E4 */ A = 0;
page_0_L_4D3D: /* F5 6A */ iram_0x6A = A;
page_0_L_4D3F: /* EF */ A = R7;
page_0_L_4D40: /* B4 0A 00 */ if (A != 0x0A) goto L_4D43;
page_0_L_4D43: /* 40 03 */ if (carry) goto L_4D48;
page_0_L_4D45: /* 02 4E 0A */ goto L_4E0A; // long jump
page_0_L_4D48: /* 90 4D 4F */ DPTR = 0x4D4F;
page_0_L_4D4B: /* F8 */ R0 = A;
page_0_L_4D4C: /* 28 */ A += R0;
page_0_L_4D4D: /* 28 */ A += R0;
page_0_L_4D4E: /* 73 */ goto code_read(A + DPTR);
page_0_L_4E0A: /* 7F 16 */ R7 = 0x16;
page_0_L_4E0C: /* E4 */ A = 0;
page_0_L_4E0D: /* FD */ R5 = A;
page_0_L_4E0E: /* E5 67 */ A = iram_0x67;
page_0_L_4E10: /* FB */ R3 = A;
page_0_L_4E11: /* 7A 00 */ R2 = 0x00;
page_0_L_4E13: /* 12 67 76 */ call sub_6776();
page_0_L_4E16: /* AF 6A */ R7 = iram_0x6A;
page_0_L_4E18: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x58C0: alarm_menu_dispatch_table_selector */
page_0_L_58C0: /* 8F 6E */ iram_0x6E = R7;
page_0_L_58C2: /* 8C 6F */ iram_0x6F = R4;
page_0_L_58C4: /* 8D 70 */ iram_0x70 = R5;
page_0_L_58C6: /* E4 */ A = 0;
page_0_L_58C7: /* F5 71 */ iram_0x71 = A;
page_0_L_58C9: /* EF */ A = R7;
page_0_L_58CA: /* B4 0A 00 */ if (A != 0x0A) goto L_58CD;
page_0_L_58CD: /* 40 03 */ if (carry) goto L_58D2;
page_0_L_58CF: /* 02 59 9E */ goto L_599E; // long jump
page_0_L_58D2: /* 90 58 D9 */ DPTR = 0x58D9;
page_0_L_58D5: /* F8 */ R0 = A;
page_0_L_58D6: /* 28 */ A += R0;
page_0_L_58D7: /* 28 */ A += R0;
page_0_L_58D8: /* 73 */ goto code_read(A + DPTR);
page_0_L_599E: /* 7F 16 */ R7 = 0x16;
page_0_L_59A0: /* E4 */ A = 0;
page_0_L_59A1: /* FD */ R5 = A;
page_0_L_59A2: /* E5 6E */ A = iram_0x6E;
page_0_L_59A4: /* FB */ R3 = A;
page_0_L_59A5: /* 7A 00 */ R2 = 0x00;
page_0_L_59A7: /* 12 67 76 */ call sub_6776();
page_0_L_59AA: /* AF 71 */ R7 = iram_0x71;
page_0_L_59AC: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x60B0: setup_menu_dispatch_table_selector */
page_0_L_60B0: /* 8F 60 */ iram_0x60 = R7;
page_0_L_60B2: /* AF 05 */ R7 = iram_0x05;
page_0_L_60B4: /* AE 04 */ R6 = iram_0x04;
page_0_L_60B6: /* E4 */ A = 0;
page_0_L_60B7: /* F5 61 */ iram_0x61 = A;
page_0_L_60B9: /* E5 60 */ A = iram_0x60;
page_0_L_60BB: /* B4 09 00 */ if (A != 0x09) goto L_60BE;
page_0_L_60BE: /* 40 03 */ if (carry) goto L_60C3;
page_0_L_60C0: /* 02 61 56 */ goto L_6156; // long jump
page_0_L_60C3: /* 90 60 CA */ DPTR = 0x60CA;
page_0_L_60C6: /* F8 */ R0 = A;
page_0_L_60C7: /* 28 */ A += R0;
page_0_L_60C8: /* 28 */ A += R0;
page_0_L_60C9: /* 73 */ goto code_read(A + DPTR);
page_0_L_6156: /* 7F 16 */ R7 = 0x16;
page_0_L_6158: /* E4 */ A = 0;
page_0_L_6159: /* FD */ R5 = A;
page_0_L_615A: /* E5 60 */ A = iram_0x60;
page_0_L_615C: /* FB */ R3 = A;
page_0_L_615D: /* 7A 00 */ R2 = 0x00;
page_0_L_615F: /* 12 67 76 */ call sub_6776();
page_0_L_6162: /* AF 61 */ R7 = iram_0x61;
page_0_L_6164: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x61B9: patient_mode_dispatch_table_selector */
page_0_L_61B9: /* 8F 63 */ iram_0x63 = R7;
page_0_L_61BB: /* E4 */ A = 0;
page_0_L_61BC: /* F5 64 */ iram_0x64 = A;
page_0_L_61BE: /* EF */ A = R7;
page_0_L_61BF: /* B4 09 00 */ if (A != 0x09) goto L_61C2;
page_0_L_61C2: /* 40 03 */ if (carry) goto L_61C7;
page_0_L_61C4: /* 02 62 51 */ goto L_6251; // long jump
page_0_L_61C7: /* 90 61 CE */ DPTR = 0x61CE;
page_0_L_61CA: /* F8 */ R0 = A;
page_0_L_61CB: /* 28 */ A += R0;
page_0_L_61CC: /* 28 */ A += R0;
page_0_L_61CD: /* 73 */ goto code_read(A + DPTR);
page_0_L_6251: /* 7F 16 */ R7 = 0x16;
page_0_L_6253: /* E4 */ A = 0;
page_0_L_6254: /* FD */ R5 = A;
page_0_L_6255: /* E5 63 */ A = iram_0x63;
page_0_L_6257: /* FB */ R3 = A;
page_0_L_6258: /* 7A 00 */ R2 = 0x00;
page_0_L_625A: /* 12 67 76 */ call sub_6776();
page_0_L_625D: /* AF 64 */ R7 = iram_0x64;
page_0_L_625F: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6260: power_or_equipment_status_dispatch_table */
page_0_L_6260: /* 8F 65 */ iram_0x65 = R7;
page_0_L_6262: /* E4 */ A = 0;
page_0_L_6263: /* F5 67 */ iram_0x67 = A;
page_0_L_6265: /* EF */ A = R7;
page_0_L_6266: /* B4 09 00 */ if (A != 0x09) goto L_6269;
page_0_L_6269: /* 40 03 */ if (carry) goto L_626E;
page_0_L_626B: /* 02 63 3E */ goto L_633E; // long jump
page_0_L_626E: /* 90 62 75 */ DPTR = 0x6275;
page_0_L_6271: /* F8 */ R0 = A;
page_0_L_6272: /* 28 */ A += R0;
page_0_L_6273: /* 28 */ A += R0;
page_0_L_6274: /* 73 */ goto code_read(A + DPTR);
page_0_L_633E: /* 7F 16 */ R7 = 0x16;
page_0_L_6340: /* E4 */ A = 0;
page_0_L_6341: /* FD */ R5 = A;
page_0_L_6342: /* E5 65 */ A = iram_0x65;
page_0_L_6344: /* FB */ R3 = A;
page_0_L_6345: /* 7A 00 */ R2 = 0x00;
page_0_L_6347: /* 12 67 76 */ call sub_6776();
page_0_L_634A: /* AF 67 */ R7 = iram_0x67;
page_0_L_634C: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x634D: power_state_and_alert_dispatch */
page_0_L_634D: /* 8F 64 */ iram_0x64 = R7;
page_0_L_634F: /* 8C 65 */ iram_0x65 = R4;
page_0_L_6351: /* 8D 66 */ iram_0x66 = R5;
page_0_L_6353: /* E4 */ A = 0;
page_0_L_6354: /* F5 67 */ iram_0x67 = A;
page_0_L_6356: /* E5 64 */ A = iram_0x64;
page_0_L_6358: /* B4 04 07 */ if (A != 0x04) goto L_6362;
page_0_L_635B: /* 12 63 C4 */ call sub_63C4();
page_0_L_635E: /* 8F 67 */ iram_0x67 = R7;
page_0_L_6360: /* 80 5F */ goto L_63C1; // short jump
page_0_L_6362: /* 90 0C 3D */ DPTR = 0x0C3D;
page_0_L_6365: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6366: /* FF */ R7 = A;
page_0_L_6367: /* B4 05 05 */ if (A != 0x05) goto L_636F;
page_0_L_636A: /* 75 67 05 */ iram_0x67 = 0x05; // initialize SFR
page_0_L_636D: /* 80 52 */ goto L_63C1; // short jump
page_0_L_636F: /* E5 64 */ A = iram_0x64;
page_0_L_6371: /* 60 1E */ if (A == 0) goto L_6391;
page_0_L_6373: /* 14 */ A--;
page_0_L_6374: /* 60 22 */ if (A == 0) goto L_6398;
page_0_L_6376: /* 24 FD */ A += 0xFD;
page_0_L_6378: /* 60 3B */ if (A == 0) goto L_63B5;
page_0_L_637A: /* 24 FD */ A += 0xFD;
page_0_L_637C: /* 60 0F */ if (A == 0) goto L_638D;
page_0_L_637E: /* 24 05 */ A += 0x05;
page_0_L_6380: /* 24 F9 */ A += 0xF9;
page_0_L_6382: /* 50 3D */ if (!carry) goto L_63C1;
page_0_L_6384: /* 24 D7 */ A += 0xD7;
page_0_L_6386: /* 60 17 */ if (A == 0) goto L_639F;
page_0_L_6388: /* 14 */ A--;
page_0_L_6389: /* 60 1F */ if (A == 0) goto L_63AA;
page_0_L_638B: /* 80 28 */ goto L_63B5; // short jump
page_0_L_638D: /* 8F 67 */ iram_0x67 = R7;
page_0_L_638F: /* 80 30 */ goto L_63C1; // short jump
page_0_L_6391: /* 12 64 1B */ call sub_641B();
page_0_L_6394: /* 8F 67 */ iram_0x67 = R7;
page_0_L_6396: /* 80 29 */ goto L_63C1; // short jump
page_0_L_6398: /* 12 64 53 */ call sub_6453();
page_0_L_639B: /* 8F 67 */ iram_0x67 = R7;
page_0_L_639D: /* 80 22 */ goto L_63C1; // short jump
page_0_L_639F: /* AE 65 */ R6 = iram_0x65;
page_0_L_63A1: /* AF 66 */ R7 = iram_0x66;
page_0_L_63A3: /* 12 65 78 */ call sub_6578();
page_0_L_63A6: /* 8F 67 */ iram_0x67 = R7;
page_0_L_63A8: /* 80 17 */ goto L_63C1; // short jump
page_0_L_63AA: /* AE 65 */ R6 = iram_0x65;
page_0_L_63AC: /* AF 66 */ R7 = iram_0x66;
page_0_L_63AE: /* 12 64 85 */ call sub_6485();
page_0_L_63B1: /* 8F 67 */ iram_0x67 = R7;
page_0_L_63B3: /* 80 0C */ goto L_63C1; // short jump
page_0_L_63B5: /* 7F 16 */ R7 = 0x16;
page_0_L_63B7: /* E4 */ A = 0;
page_0_L_63B8: /* FD */ R5 = A;
page_0_L_63B9: /* E5 64 */ A = iram_0x64;
page_0_L_63BB: /* FB */ R3 = A;
page_0_L_63BC: /* 7A 00 */ R2 = 0x00;
page_0_L_63BE: /* 12 67 76 */ call sub_6776();
page_0_L_63C1: /* AF 67 */ R7 = iram_0x67;
page_0_L_63C3: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x63C4: power_control_register_initialization */
page_0_L_63C4: /* AF 8E */ R7 = CKCON;
page_0_L_63C6: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_63C9: /* 43 8E 01 */ CKCON |= 0x01;
page_0_L_63CC: /* 90 FE 01 */ DPTR = 0xFE01;
page_0_L_63CF: /* E4 */ A = 0;
page_0_L_63D0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_63D1: /* 90 18 5E */ DPTR = 0x185E;
page_0_L_63D4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_63D5: /* 54 FE */ A &= 0xFE;
page_0_L_63D7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_63D8: /* 90 FE 03 */ DPTR = 0xFE03;
page_0_L_63DB: /* 74 03 */ A = 0x03;
page_0_L_63DD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_63DE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_63DF: /* 44 80 */ A |= 0x80;
page_0_L_63E1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_63E2: /* 90 FE 00 */ DPTR = 0xFE00;
page_0_L_63E5: /* 74 03 */ A = 0x03;
page_0_L_63E7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_63E8: /* A3 */ DPTR++;
page_0_L_63E9: /* E4 */ A = 0;
page_0_L_63EA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_63EB: /* 90 FE 03 */ DPTR = 0xFE03;
page_0_L_63EE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_63EF: /* 54 7F */ A &= 0x7F;
page_0_L_63F1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_63F2: /* 90 FE 02 */ DPTR = 0xFE02;
page_0_L_63F5: /* 74 C7 */ A = 0xC7;
page_0_L_63F7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_63F8: /* 90 FE 00 */ DPTR = 0xFE00;
page_0_L_63FB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_63FC: /* FE */ R6 = A;
page_0_L_63FD: /* 90 FE 05 */ DPTR = 0xFE05;
page_0_L_6400: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6401: /* A3 */ DPTR++;
page_0_L_6402: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6403: /* FE */ R6 = A;
page_0_L_6404: /* 90 FE 01 */ DPTR = 0xFE01;
page_0_L_6407: /* 74 05 */ A = 0x05;
page_0_L_6409: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_640A: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_640D: /* EF */ A = R7;
page_0_L_640E: /* 54 07 */ A &= 0x07;
page_0_L_6410: /* 42 8E */ CKCON |= A;
page_0_L_6412: /* 90 0C 3D */ DPTR = 0x0C3D;
page_0_L_6415: /* 74 03 */ A = 0x03;
page_0_L_6417: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6418: /* 7F 00 */ R7 = 0x00;
page_0_L_641A: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x641B: power_source_and_clock_mode_selection */
page_0_L_641B: /* E4 */ A = 0;
page_0_L_641C: /* FF */ R7 = A;
page_0_L_641D: /* 90 0C 3D */ DPTR = 0x0C3D;
page_0_L_6420: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6421: /* B4 02 04 */ if (A != 0x02) goto L_6428;
page_0_L_6424: /* 7F 02 */ R7 = 0x02;
page_0_L_6426: /* 80 2A */ goto L_6452; // short jump
page_0_L_6428: /* AE 8E */ R6 = CKCON;
page_0_L_642A: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_642D: /* 43 8E 01 */ CKCON |= 0x01;
page_0_L_6430: /* 90 FE 05 */ DPTR = 0xFE05;
page_0_L_6433: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6434: /* FD */ R5 = A;
page_0_L_6435: /* A3 */ DPTR++;
page_0_L_6436: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6437: /* 90 FE 02 */ DPTR = 0xFE02;
page_0_L_643A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_643B: /* FD */ R5 = A;
page_0_L_643C: /* 90 FE 01 */ DPTR = 0xFE01;
page_0_L_643F: /* 74 05 */ A = 0x05;
page_0_L_6441: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6442: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_6445: /* EE */ A = R6;
page_0_L_6446: /* 54 07 */ A &= 0x07;
page_0_L_6448: /* 42 8E */ CKCON |= A;
page_0_L_644A: /* 90 0C 3D */ DPTR = 0x0C3D;
page_0_L_644D: /* 74 02 */ A = 0x02;
page_0_L_644F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6450: /* D2 A8 */ set_bit(0xA8);
page_0_L_6452: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6453: power_status_monitor */
page_0_L_6453: /* E4 */ A = 0;
page_0_L_6454: /* FF */ R7 = A;
page_0_L_6455: /* 90 0C 3D */ DPTR = 0x0C3D;
page_0_L_6458: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6459: /* B4 03 04 */ if (A != 0x03) goto L_6460;
page_0_L_645C: /* 7F 03 */ R7 = 0x03;
page_0_L_645E: /* 80 24 */ goto L_6484; // short jump
page_0_L_6460: /* C2 A8 */ clear_bit(0xA8);
page_0_L_6462: /* AE 8E */ R6 = CKCON;
page_0_L_6464: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_6467: /* 43 8E 01 */ CKCON |= 0x01;
page_0_L_646A: /* 90 FE 01 */ DPTR = 0xFE01;
page_0_L_646D: /* E4 */ A = 0;
page_0_L_646E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_646F: /* 90 FE 04 */ DPTR = 0xFE04;
page_0_L_6472: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6473: /* 54 FD */ A &= 0xFD;
page_0_L_6475: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6476: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_6479: /* EE */ A = R6;
page_0_L_647A: /* 54 07 */ A &= 0x07;
page_0_L_647C: /* 42 8E */ CKCON |= A;
page_0_L_647E: /* 90 0C 3D */ DPTR = 0x0C3D;
page_0_L_6481: /* 74 03 */ A = 0x03;
page_0_L_6483: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6484: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6485: battery_and_power_fail_handler */
page_0_L_6485: /* AD 07 */ R5 = iram_0x07;
page_0_L_6487: /* AC 06 */ R4 = iram_0x06;
page_0_L_6489: /* E4 */ A = 0;
page_0_L_648A: /* FB */ R3 = A;
page_0_L_648B: /* AA 8E */ R2 = CKCON;
page_0_L_648D: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_6490: /* 43 8E 01 */ CKCON |= 0x01;
page_0_L_6493: /* 8D 82 */ DPL = R5;
page_0_L_6495: /* 8C 83 */ DPH = R4;
page_0_L_6497: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6498: /* 24 FE */ A += 0xFE;
page_0_L_649A: /* 60 39 */ if (A == 0) goto L_64D5;
page_0_L_649C: /* 14 */ A--;
page_0_L_649D: /* 70 03 */ if (A != 0) goto L_64A2;
page_0_L_649F: /* 02 65 1D */ goto L_651D; // long jump
page_0_L_64A2: /* 24 FE */ A += 0xFE;
page_0_L_64A4: /* 70 03 */ if (A != 0) goto L_64A9;
page_0_L_64A6: /* 02 65 29 */ goto L_6529; // long jump
page_0_L_64A9: /* 14 */ A--;
page_0_L_64AA: /* 70 03 */ if (A != 0) goto L_64AF;
page_0_L_64AC: /* 02 65 35 */ goto L_6535; // long jump
page_0_L_64AF: /* 14 */ A--;
page_0_L_64B0: /* 70 03 */ if (A != 0) goto L_64B5;
page_0_L_64B2: /* 02 65 41 */ goto L_6541; // long jump
page_0_L_64B5: /* 14 */ A--;
page_0_L_64B6: /* 70 03 */ if (A != 0) goto L_64BB;
page_0_L_64B8: /* 02 65 4D */ goto L_654D; // long jump
page_0_L_64BB: /* 14 */ A--;
page_0_L_64BC: /* 70 03 */ if (A != 0) goto L_64C1;
page_0_L_64BE: /* 02 65 59 */ goto L_6559; // long jump
page_0_L_64C1: /* 24 08 */ A += 0x08;
page_0_L_64C3: /* 60 03 */ if (A == 0) goto L_64C8;
page_0_L_64C5: /* 02 65 69 */ goto L_6569; // long jump
page_0_L_64C8: /* 8D 82 */ DPL = R5;
page_0_L_64CA: /* 8C 83 */ DPH = R4;
page_0_L_64CC: /* A3 */ DPTR++;
page_0_L_64CD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_64CE: /* 90 FE 00 */ DPTR = 0xFE00;
page_0_L_64D1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_64D2: /* 02 65 6B */ goto L_656B; // long jump
page_0_L_64D5: /* 8D 82 */ DPL = R5;
page_0_L_64D7: /* 8C 83 */ DPH = R4;
page_0_L_64D9: /* A3 */ DPTR++;
page_0_L_64DA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_64DB: /* FF */ R7 = A;
page_0_L_64DC: /* C3 */ carry = 0;
page_0_L_64DD: /* 94 07 */ A = A - 0x07 - carry;
page_0_L_64DF: /* 50 38 */ if (!carry) goto L_6519;
page_0_L_64E1: /* EF */ A = R7;
page_0_L_64E2: /* 25 E0 */ A += ACC;
page_0_L_64E4: /* 24 3E */ A += 0x3E;
page_0_L_64E6: /* F5 82 */ DPL = A;
page_0_L_64E8: /* E4 */ A = 0;
page_0_L_64E9: /* 34 0C */ A += 0x0C + carry;
page_0_L_64EB: /* F5 83 */ DPH = A;
page_0_L_64ED: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_64EE: /* FF */ R7 = A;
page_0_L_64EF: /* A3 */ DPTR++;
page_0_L_64F0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_64F1: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_64F4: /* CF */ exchange(A, R7);
page_0_L_64F5: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_64F6: /* A3 */ DPTR++;
page_0_L_64F7: /* EF */ A = R7;
page_0_L_64F8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_64F9: /* 90 FE 03 */ DPTR = 0xFE03;
page_0_L_64FC: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_64FD: /* 44 80 */ A |= 0x80;
page_0_L_64FF: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6500: /* 90 EE 64 */ DPTR = 0xEE64;
page_0_L_6503: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6504: /* 90 FE 00 */ DPTR = 0xFE00;
page_0_L_6507: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6508: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_650B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_650C: /* 90 FE 01 */ DPTR = 0xFE01;
page_0_L_650F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6510: /* 90 FE 03 */ DPTR = 0xFE03;
page_0_L_6513: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6514: /* 54 7F */ A &= 0x7F;
page_0_L_6516: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6517: /* 80 52 */ goto L_656B; // short jump
page_0_L_6519: /* 7B 04 */ R3 = 0x04;
page_0_L_651B: /* 80 4E */ goto L_656B; // short jump
page_0_L_651D: /* 8D 82 */ DPL = R5;
page_0_L_651F: /* 8C 83 */ DPH = R4;
page_0_L_6521: /* A3 */ DPTR++;
page_0_L_6522: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6523: /* 90 FE 01 */ DPTR = 0xFE01;
page_0_L_6526: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6527: /* 80 42 */ goto L_656B; // short jump
page_0_L_6529: /* 8D 82 */ DPL = R5;
page_0_L_652B: /* 8C 83 */ DPH = R4;
page_0_L_652D: /* A3 */ DPTR++;
page_0_L_652E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_652F: /* 90 FE 02 */ DPTR = 0xFE02;
page_0_L_6532: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6533: /* 80 36 */ goto L_656B; // short jump
page_0_L_6535: /* 8D 82 */ DPL = R5;
page_0_L_6537: /* 8C 83 */ DPH = R4;
page_0_L_6539: /* A3 */ DPTR++;
page_0_L_653A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_653B: /* 90 FE 03 */ DPTR = 0xFE03;
page_0_L_653E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_653F: /* 80 2A */ goto L_656B; // short jump
page_0_L_6541: /* 8D 82 */ DPL = R5;
page_0_L_6543: /* 8C 83 */ DPH = R4;
page_0_L_6545: /* A3 */ DPTR++;
page_0_L_6546: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6547: /* 90 FE 05 */ DPTR = 0xFE05;
page_0_L_654A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_654B: /* 80 1E */ goto L_656B; // short jump
page_0_L_654D: /* 8D 82 */ DPL = R5;
page_0_L_654F: /* 8C 83 */ DPH = R4;
page_0_L_6551: /* A3 */ DPTR++;
page_0_L_6552: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6553: /* 90 FE 04 */ DPTR = 0xFE04;
page_0_L_6556: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6557: /* 80 12 */ goto L_656B; // short jump
page_0_L_6559: /* AE 04 */ R6 = iram_0x04;
page_0_L_655B: /* AF 05 */ R7 = iram_0x05;
page_0_L_655D: /* 8F 82 */ DPL = R7;
page_0_L_655F: /* 8E 83 */ DPH = R6;
page_0_L_6561: /* A3 */ DPTR++;
page_0_L_6562: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6563: /* 90 FE 07 */ DPTR = 0xFE07;
page_0_L_6566: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6567: /* 80 02 */ goto L_656B; // short jump
page_0_L_6569: /* 7B 04 */ R3 = 0x04;
page_0_L_656B: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_656E: /* AF 02 */ R7 = iram_0x02;
page_0_L_6570: /* EA */ A = R2;
page_0_L_6571: /* 54 07 */ A &= 0x07;
page_0_L_6573: /* 42 8E */ CKCON |= A;
page_0_L_6575: /* AF 03 */ R7 = iram_0x03;
page_0_L_6577: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6578: battery_voltage_and_power_limits */
page_0_L_6578: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_657B: /* EE */ A = R6;
page_0_L_657C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_657D: /* A3 */ DPTR++;
page_0_L_657E: /* EF */ A = R7;
page_0_L_657F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6580: /* E4 */ A = 0;
page_0_L_6581: /* FD */ R5 = A;
page_0_L_6582: /* A9 8E */ R1 = CKCON;
page_0_L_6584: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_6587: /* 43 8E 01 */ CKCON |= 0x01;
page_0_L_658A: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_658D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_658E: /* FE */ R6 = A;
page_0_L_658F: /* A3 */ DPTR++;
page_0_L_6590: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6591: /* FF */ R7 = A;
page_0_L_6592: /* F5 82 */ DPL = A;
page_0_L_6594: /* 8E 83 */ DPH = R6;
page_0_L_6596: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6597: /* 24 FE */ A += 0xFE;
page_0_L_6599: /* 60 39 */ if (A == 0) goto L_65D4;
page_0_L_659B: /* 14 */ A--;
page_0_L_659C: /* 70 03 */ if (A != 0) goto L_65A1;
page_0_L_659E: /* 02 66 43 */ goto L_6643; // long jump
page_0_L_65A1: /* 14 */ A--;
page_0_L_65A2: /* 70 03 */ if (A != 0) goto L_65A7;
page_0_L_65A4: /* 02 66 58 */ goto L_6658; // long jump
page_0_L_65A7: /* 24 FE */ A += 0xFE;
page_0_L_65A9: /* 70 03 */ if (A != 0) goto L_65AE;
page_0_L_65AB: /* 02 66 6D */ goto L_666D; // long jump
page_0_L_65AE: /* 14 */ A--;
page_0_L_65AF: /* 70 03 */ if (A != 0) goto L_65B4;
page_0_L_65B1: /* 02 66 82 */ goto L_6682; // long jump
page_0_L_65B4: /* 14 */ A--;
page_0_L_65B5: /* 70 03 */ if (A != 0) goto L_65BA;
page_0_L_65B7: /* 02 66 97 */ goto L_6697; // long jump
page_0_L_65BA: /* 14 */ A--;
page_0_L_65BB: /* 70 03 */ if (A != 0) goto L_65C0;
page_0_L_65BD: /* 02 66 AC */ goto L_66AC; // long jump
page_0_L_65C0: /* 24 09 */ A += 0x09;
page_0_L_65C2: /* 60 03 */ if (A == 0) goto L_65C7;
page_0_L_65C4: /* 02 66 C1 */ goto L_66C1; // long jump
page_0_L_65C7: /* 90 FE 00 */ DPTR = 0xFE00;
page_0_L_65CA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_65CB: /* 8F 82 */ DPL = R7;
page_0_L_65CD: /* 8E 83 */ DPH = R6;
page_0_L_65CF: /* A3 */ DPTR++;
page_0_L_65D0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_65D1: /* 02 66 C3 */ goto L_66C3; // long jump
page_0_L_65D4: /* 90 FE 03 */ DPTR = 0xFE03;
page_0_L_65D7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_65D8: /* 44 80 */ A |= 0x80;
page_0_L_65DA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_65DB: /* 90 FE 00 */ DPTR = 0xFE00;
page_0_L_65DE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_65DF: /* FF */ R7 = A;
page_0_L_65E0: /* 90 EE 65 */ DPTR = 0xEE65;
page_0_L_65E3: /* E4 */ A = 0;
page_0_L_65E4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_65E5: /* A3 */ DPTR++;
page_0_L_65E6: /* EF */ A = R7;
page_0_L_65E7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_65E8: /* 90 FE 01 */ DPTR = 0xFE01;
page_0_L_65EB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_65EC: /* FE */ R6 = A;
page_0_L_65ED: /* 90 EE 65 */ DPTR = 0xEE65;
page_0_L_65F0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_65F1: /* 4E */ A |= R6;
page_0_L_65F2: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_65F3: /* A3 */ DPTR++;
page_0_L_65F4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_65F5: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_65F6: /* 90 FE 03 */ DPTR = 0xFE03;
page_0_L_65F9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_65FA: /* 54 7F */ A &= 0x7F;
page_0_L_65FC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_65FD: /* E4 */ A = 0;
page_0_L_65FE: /* FF */ R7 = A;
page_0_L_65FF: /* EF */ A = R7;
page_0_L_6600: /* C3 */ carry = 0;
page_0_L_6601: /* 94 07 */ A = A - 0x07 - carry;
page_0_L_6603: /* 50 30 */ if (!carry) goto L_6635;
page_0_L_6605: /* EF */ A = R7;
page_0_L_6606: /* 25 E0 */ A += ACC;
page_0_L_6608: /* 24 3E */ A += 0x3E;
page_0_L_660A: /* F5 82 */ DPL = A;
page_0_L_660C: /* E4 */ A = 0;
page_0_L_660D: /* 34 0C */ A += 0x0C + carry;
page_0_L_660F: /* F5 83 */ DPH = A;
page_0_L_6611: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6612: /* FA */ R2 = A;
page_0_L_6613: /* A3 */ DPTR++;
page_0_L_6614: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6615: /* FB */ R3 = A;
page_0_L_6616: /* 90 EE 65 */ DPTR = 0xEE65;
page_0_L_6619: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_661A: /* B5 02 15 */ if (A != iram_0x02) goto L_6632;
page_0_L_661D: /* A3 */ DPTR++;
page_0_L_661E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_661F: /* B5 03 10 */ if (A != iram_0x03) goto L_6632;
page_0_L_6622: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_6625: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6626: /* FA */ R2 = A;
page_0_L_6627: /* A3 */ DPTR++;
page_0_L_6628: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6629: /* F5 82 */ DPL = A;
page_0_L_662B: /* 8A 83 */ DPH = R2;
page_0_L_662D: /* A3 */ DPTR++;
page_0_L_662E: /* EF */ A = R7;
page_0_L_662F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6630: /* 80 03 */ goto L_6635; // short jump
page_0_L_6632: /* 0F */ R7 += 1;
page_0_L_6633: /* 80 CA */ goto L_65FF; // short jump
page_0_L_6635: /* EF */ A = R7;
page_0_L_6636: /* C3 */ carry = 0;
page_0_L_6637: /* 94 07 */ A = A - 0x07 - carry;
page_0_L_6639: /* 50 03 */ if (!carry) goto L_663E;
page_0_L_663B: /* 02 66 C3 */ goto L_66C3; // long jump
page_0_L_663E: /* 7D 04 */ R5 = 0x04;
page_0_L_6640: /* 02 66 C3 */ goto L_66C3; // long jump
page_0_L_6643: /* 90 FE 01 */ DPTR = 0xFE01;
page_0_L_6646: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6647: /* FF */ R7 = A;
page_0_L_6648: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_664B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_664C: /* FA */ R2 = A;
page_0_L_664D: /* A3 */ DPTR++;
page_0_L_664E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_664F: /* F5 82 */ DPL = A;
page_0_L_6651: /* 8A 83 */ DPH = R2;
page_0_L_6653: /* A3 */ DPTR++;
page_0_L_6654: /* EF */ A = R7;
page_0_L_6655: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6656: /* 80 6B */ goto L_66C3; // short jump
page_0_L_6658: /* 90 FE 02 */ DPTR = 0xFE02;
page_0_L_665B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_665C: /* FF */ R7 = A;
page_0_L_665D: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_6660: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6661: /* FA */ R2 = A;
page_0_L_6662: /* A3 */ DPTR++;
page_0_L_6663: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6664: /* F5 82 */ DPL = A;
page_0_L_6666: /* 8A 83 */ DPH = R2;
page_0_L_6668: /* A3 */ DPTR++;
page_0_L_6669: /* EF */ A = R7;
page_0_L_666A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_666B: /* 80 56 */ goto L_66C3; // short jump
page_0_L_666D: /* 90 FE 03 */ DPTR = 0xFE03;
page_0_L_6670: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6671: /* FF */ R7 = A;
page_0_L_6672: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_6675: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6676: /* FA */ R2 = A;
page_0_L_6677: /* A3 */ DPTR++;
page_0_L_6678: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6679: /* F5 82 */ DPL = A;
page_0_L_667B: /* 8A 83 */ DPH = R2;
page_0_L_667D: /* A3 */ DPTR++;
page_0_L_667E: /* EF */ A = R7;
page_0_L_667F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6680: /* 80 41 */ goto L_66C3; // short jump
page_0_L_6682: /* 90 FE 05 */ DPTR = 0xFE05;
page_0_L_6685: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6686: /* FF */ R7 = A;
page_0_L_6687: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_668A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_668B: /* FA */ R2 = A;
page_0_L_668C: /* A3 */ DPTR++;
page_0_L_668D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_668E: /* F5 82 */ DPL = A;
page_0_L_6690: /* 8A 83 */ DPH = R2;
page_0_L_6692: /* A3 */ DPTR++;
page_0_L_6693: /* EF */ A = R7;
page_0_L_6694: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6695: /* 80 2C */ goto L_66C3; // short jump
page_0_L_6697: /* 90 FE 04 */ DPTR = 0xFE04;
page_0_L_669A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_669B: /* FF */ R7 = A;
page_0_L_669C: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_669F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_66A0: /* FA */ R2 = A;
page_0_L_66A1: /* A3 */ DPTR++;
page_0_L_66A2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_66A3: /* F5 82 */ DPL = A;
page_0_L_66A5: /* 8A 83 */ DPH = R2;
page_0_L_66A7: /* A3 */ DPTR++;
page_0_L_66A8: /* EF */ A = R7;
page_0_L_66A9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_66AA: /* 80 17 */ goto L_66C3; // short jump
page_0_L_66AC: /* 90 FE 07 */ DPTR = 0xFE07;
page_0_L_66AF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_66B0: /* FF */ R7 = A;
page_0_L_66B1: /* 90 EE 63 */ DPTR = 0xEE63;
page_0_L_66B4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_66B5: /* FA */ R2 = A;
page_0_L_66B6: /* A3 */ DPTR++;
page_0_L_66B7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_66B8: /* F5 82 */ DPL = A;
page_0_L_66BA: /* 8A 83 */ DPH = R2;
page_0_L_66BC: /* A3 */ DPTR++;
page_0_L_66BD: /* EF */ A = R7;
page_0_L_66BE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_66BF: /* 80 02 */ goto L_66C3; // short jump
page_0_L_66C1: /* 7D 04 */ R5 = 0x04;
page_0_L_66C3: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_66C6: /* AF 01 */ R7 = iram_0x01;
page_0_L_66C8: /* E9 */ A = R1;
page_0_L_66C9: /* 54 07 */ A &= 0x07;
page_0_L_66CB: /* 42 8E */ CKCON |= A;
page_0_L_66CD: /* AF 05 */ R7 = iram_0x05;
page_0_L_66CF: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x66D0: peripheral_bus_mode_setup */
page_0_L_66D0: /* C2 AF */ clear_bit(0xAF);
page_0_L_66D2: /* A2 94 */ carry = bit_0x94;
page_0_L_66D4: /* 92 E0 */ bit_0xE0 = carry;
page_0_L_66D6: /* A2 95 */ carry = bit_0x95;
page_0_L_66D8: /* 92 E1 */ bit_0xE1 = carry;
page_0_L_66DA: /* C0 E0 */ push(ACC);
page_0_L_66DC: /* C2 94 */ clear_bit(0x94);
page_0_L_66DE: /* C2 97 */ clear_bit(0x97);
page_0_L_66E0: /* 7E 0A */ R6 = 0x0A;
page_0_L_66E2: /* EF */ A = R7;
page_0_L_66E3: /* 00 */ /* idle padding / synchronization */
page_0_L_66E4: /* 00 */ /* idle padding / synchronization */
page_0_L_66E5: /* 00 */ /* idle padding / synchronization */
page_0_L_66E6: /* 00 */ /* idle padding / synchronization */
page_0_L_66E7: /* 00 */ /* idle padding / synchronization */
page_0_L_66E8: /* A2 E3 */ carry = bit_0xE3;
page_0_L_66EA: /* 92 95 */ bit_0x95 = carry;
page_0_L_66EC: /* 00 */ /* idle padding / synchronization */
page_0_L_66ED: /* D2 94 */ set_bit(0x94);
page_0_L_66EF: /* 00 */ /* idle padding / synchronization */
page_0_L_66F0: /* C2 94 */ clear_bit(0x94);
page_0_L_66F2: /* 23 */ A = rotate_left(A);
page_0_L_66F3: /* DE */ if (--R6 != 0) goto L_66F4;
page_0_L_66F4: /* F3 */ write_xdata(R1, A);
page_0_L_66F5: /* D2 97 */ set_bit(0x97);
page_0_L_66F7: /* 7F 38 */ R7 = 0x38;
page_0_L_66F9: /* DF */ if (--R7 != 0) goto L_66FA;
page_0_L_66FA: /* FE */ R6 = A;
page_0_L_66FB: /* C2 97 */ clear_bit(0x97);
page_0_L_66FD: /* E4 */ A = 0;
page_0_L_66FE: /* FF */ R7 = A;
page_0_L_66FF: /* FE */ R6 = A;
page_0_L_6700: /* 7D 0A */ R5 = 0x0A;
page_0_L_6702: /* 00 */ /* idle padding / synchronization */
page_0_L_6703: /* 00 */ /* idle padding / synchronization */
page_0_L_6704: /* 00 */ /* idle padding / synchronization */
page_0_L_6705: /* 00 */ /* idle padding / synchronization */
page_0_L_6706: /* 00 */ /* idle padding / synchronization */
page_0_L_6707: /* 00 */ /* idle padding / synchronization */
page_0_L_6708: /* D2 94 */ set_bit(0x94);
page_0_L_670A: /* A2 96 */ carry = bit_0x96;
page_0_L_670C: /* EF */ A = R7;
page_0_L_670D: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_670E: /* FF */ R7 = A;
page_0_L_670F: /* EE */ A = R6;
page_0_L_6710: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_6711: /* FE */ R6 = A;
page_0_L_6712: /* C2 94 */ clear_bit(0x94);
page_0_L_6714: /* DD */ if (--R5 != 0) goto L_6715;
page_0_L_6715: /* F2 */ write_xdata(R0, A);
page_0_L_6716: /* D2 97 */ set_bit(0x97);
page_0_L_6718: /* D0 E0 */ ACC = pop();
page_0_L_671A: /* A2 E0 */ carry = bit_0xE0;
page_0_L_671C: /* 92 94 */ bit_0x94 = carry;
page_0_L_671E: /* A2 E1 */ carry = bit_0xE1;
page_0_L_6720: /* 92 95 */ bit_0x95 = carry;
page_0_L_6722: /* D2 AF */ set_bit(0xAF);
page_0_L_6724: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6761: format_hex_nibble_for_status_text */
page_0_L_6761: /* AE 07 */ R6 = iram_0x07;
page_0_L_6763: /* EE */ A = R6;
page_0_L_6764: /* 54 0F */ A &= 0x0F;
page_0_L_6766: /* FE */ R6 = A;
page_0_L_6767: /* D3 */ carry = 1;
page_0_L_6768: /* 94 09 */ A = A - 0x09 - carry;
page_0_L_676A: /* 40 05 */ if (carry) goto L_6771;
page_0_L_676C: /* EE */ A = R6;
page_0_L_676D: /* 24 37 */ A += 0x37;
page_0_L_676F: /* FF */ R7 = A;
page_0_L_6770: /* 22 */ return;
page_0_L_6771: /* EE */ A = R6;
page_0_L_6772: /* 24 30 */ A += 0x30;
page_0_L_6774: /* FF */ R7 = A;
page_0_L_6775: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6776: equipment_alert_and_service_annunciation */
page_0_L_6776: /* 90 0C 8C */ DPTR = 0x0C8C;
page_0_L_6779: /* EF */ A = R7;
page_0_L_677A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_677B: /* A3 */ DPTR++;
page_0_L_677C: /* ED */ A = R5;
page_0_L_677D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_677E: /* A3 */ DPTR++;
page_0_L_677F: /* EA */ A = R2;
page_0_L_6780: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6781: /* A3 */ DPTR++;
page_0_L_6782: /* EB */ A = R3;
page_0_L_6783: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6784: /* E4 */ A = 0;
page_0_L_6785: /* 90 0C 9A */ DPTR = 0x0C9A;
page_0_L_6788: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6789: /* F5 A8 */ IE = A;
page_0_L_678B: /* 53 D0 E7 */ PSW &= 0xE7;
page_0_L_678E: /* 78 93 */ R0 = 0x93;
page_0_L_6790: /* 76 01 */ @R0 = 0x01;
page_0_L_6792: /* C2 B1 */ clear_bit(0xB1);
page_0_L_6794: /* FF */ R7 = A;
page_0_L_6795: /* FD */ R5 = A;
page_0_L_6796: /* FC */ R4 = A;
page_0_L_6797: /* 12 11 DD */ call sub_11DD();
page_0_L_679A: /* 90 0C 99 */ DPTR = 0x0C99;
page_0_L_679D: /* 74 01 */ A = 0x01;
page_0_L_679F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67A0: /* 7F 03 */ R7 = 0x03;
page_0_L_67A2: /* 7C 0C */ R4 = 0x0C;
page_0_L_67A4: /* 7D 99 */ R5 = 0x99;
page_0_L_67A6: /* 12 11 DD */ call sub_11DD();
page_0_L_67A9: /* 90 0C A3 */ DPTR = 0x0CA3;
page_0_L_67AC: /* 74 08 */ A = 0x08;
page_0_L_67AE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67AF: /* 7F 32 */ R7 = 0x32;
page_0_L_67B1: /* 7C 0C */ R4 = 0x0C;
page_0_L_67B3: /* 7D A3 */ R5 = 0xA3;
page_0_L_67B5: /* 12 63 4D */ call sub_634D();
page_0_L_67B8: /* 90 0C A4 */ DPTR = 0x0CA4;
page_0_L_67BB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_67BC: /* 54 FD */ A &= 0xFD;
page_0_L_67BE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67BF: /* 7F 33 */ R7 = 0x33;
page_0_L_67C1: /* 7C 0C */ R4 = 0x0C;
page_0_L_67C3: /* 7D A3 */ R5 = 0xA3;
page_0_L_67C5: /* 12 63 4D */ call sub_634D();
page_0_L_67C8: /* 7F 04 */ R7 = 0x04;
page_0_L_67CA: /* E4 */ A = 0;
page_0_L_67CB: /* FD */ R5 = A;
page_0_L_67CC: /* FC */ R4 = A;
page_0_L_67CD: /* 12 11 06 */ call sub_1106();
page_0_L_67D0: /* E4 */ A = 0;
page_0_L_67D1: /* FF */ R7 = A;
page_0_L_67D2: /* FD */ R5 = A;
page_0_L_67D3: /* FC */ R4 = A;
page_0_L_67D4: /* 12 11 06 */ call sub_1106();
page_0_L_67D7: /* E4 */ A = 0;
page_0_L_67D8: /* FF */ R7 = A;
page_0_L_67D9: /* FD */ R5 = A;
page_0_L_67DA: /* FC */ R4 = A;
page_0_L_67DB: /* 12 60 B0 */ call sub_60B0();
page_0_L_67DE: /* E4 */ A = 0;
page_0_L_67DF: /* FF */ R7 = A;
page_0_L_67E0: /* FD */ R5 = A;
page_0_L_67E1: /* FC */ R4 = A;
page_0_L_67E2: /* 12 61 B9 */ call sub_61B9();
page_0_L_67E5: /* 90 0C 90 */ DPTR = 0x0C90;
page_0_L_67E8: /* 74 0E */ A = 0x0E;
page_0_L_67EA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67EB: /* E4 */ A = 0;
page_0_L_67EC: /* A3 */ DPTR++;
page_0_L_67ED: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67EE: /* A3 */ DPTR++;
page_0_L_67EF: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67F0: /* A3 */ DPTR++;
page_0_L_67F1: /* 74 05 */ A = 0x05;
page_0_L_67F3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67F4: /* A3 */ DPTR++;
page_0_L_67F5: /* 74 2D */ A = 0x2D;
page_0_L_67F7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67F8: /* E4 */ A = 0;
page_0_L_67F9: /* A3 */ DPTR++;
page_0_L_67FA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67FB: /* A3 */ DPTR++;
page_0_L_67FC: /* 74 7F */ A = 0x7F;
page_0_L_67FE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_67FF: /* 7F 03 */ R7 = 0x03;
page_0_L_6801: /* 7C 0C */ R4 = 0x0C;
page_0_L_6803: /* 7D 90 */ R5 = 0x90;
page_0_L_6805: /* 12 11 06 */ call sub_1106();
page_0_L_6808: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_680B: /* 74 02 */ A = 0x02;
page_0_L_680D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_680E: /* A3 */ DPTR++;
page_0_L_680F: /* 74 88 */ A = 0x88;
page_0_L_6811: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6812: /* A3 */ DPTR++;
page_0_L_6813: /* 74 02 */ A = 0x02;
page_0_L_6815: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6816: /* A3 */ DPTR++;
page_0_L_6817: /* 74 A0 */ A = 0xA0;
page_0_L_6819: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_681A: /* A3 */ DPTR++;
page_0_L_681B: /* 74 02 */ A = 0x02;
page_0_L_681D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_681E: /* A3 */ DPTR++;
page_0_L_681F: /* 74 B8 */ A = 0xB8;
page_0_L_6821: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6822: /* A3 */ DPTR++;
page_0_L_6823: /* 74 02 */ A = 0x02;
page_0_L_6825: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6826: /* A3 */ DPTR++;
page_0_L_6827: /* 74 D0 */ A = 0xD0;
page_0_L_6829: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_682A: /* 7E 02 */ R6 = 0x02;
page_0_L_682C: /* 7F E8 */ R7 = 0xE8;
page_0_L_682E: /* E4 */ A = 0;
page_0_L_682F: /* 78 8F */ R0 = 0x8F;
page_0_L_6831: /* F6 */ write_xdata(R0, A);
page_0_L_6832: /* 78 8F */ R0 = 0x8F;
page_0_L_6834: /* E6 */ A = read_xdata(R0);
page_0_L_6835: /* C3 */ carry = 0;
page_0_L_6836: /* 94 18 */ A = A - 0x18 - carry;
page_0_L_6838: /* 40 03 */ if (carry) goto L_683D;
page_0_L_683A: /* 02 68 BD */ goto L_68BD; // long jump
page_0_L_683D: /* 90 0C A1 */ DPTR = 0x0CA1;
page_0_L_6840: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6841: /* FC */ R4 = A;
page_0_L_6842: /* A3 */ DPTR++;
page_0_L_6843: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6844: /* F5 82 */ DPL = A;
page_0_L_6846: /* 8C 83 */ DPH = R4;
page_0_L_6848: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6849: /* FD */ R5 = A;
page_0_L_684A: /* 0F */ R7 += 1;
page_0_L_684B: /* EF */ A = R7;
page_0_L_684C: /* CA */ exchange(A, R2);
page_0_L_684D: /* EE */ A = R6;
page_0_L_684E: /* CA */ exchange(A, R2);
page_0_L_684F: /* 70 01 */ if (A != 0) goto L_6852;
page_0_L_6851: /* 0E */ R6 += 1;
page_0_L_6852: /* 14 */ A--;
page_0_L_6853: /* F5 82 */ DPL = A;
page_0_L_6855: /* 8A 83 */ DPH = R2;
page_0_L_6857: /* ED */ A = R5;
page_0_L_6858: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6859: /* 90 0C 9F */ DPTR = 0x0C9F;
page_0_L_685C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_685D: /* FC */ R4 = A;
page_0_L_685E: /* A3 */ DPTR++;
page_0_L_685F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6860: /* F5 82 */ DPL = A;
page_0_L_6862: /* 8C 83 */ DPH = R4;
page_0_L_6864: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6865: /* FD */ R5 = A;
page_0_L_6866: /* 90 0C A1 */ DPTR = 0x0CA1;
page_0_L_6869: /* E4 */ A = 0;
page_0_L_686A: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_686D: /* 12 79 DB */ call sub_79DB();
page_0_L_6870: /* 85 F0 82 */ DPL = B;
page_0_L_6873: /* F5 83 */ DPH = A;
page_0_L_6875: /* ED */ A = R5;
page_0_L_6876: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6877: /* 90 0C 9D */ DPTR = 0x0C9D;
page_0_L_687A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_687B: /* FC */ R4 = A;
page_0_L_687C: /* A3 */ DPTR++;
page_0_L_687D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_687E: /* F5 82 */ DPL = A;
page_0_L_6880: /* 8C 83 */ DPH = R4;
page_0_L_6882: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6883: /* FD */ R5 = A;
page_0_L_6884: /* 90 0C 9F */ DPTR = 0x0C9F;
page_0_L_6887: /* E4 */ A = 0;
page_0_L_6888: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_688B: /* 12 79 DB */ call sub_79DB();
page_0_L_688E: /* 85 F0 82 */ DPL = B;
page_0_L_6891: /* F5 83 */ DPH = A;
page_0_L_6893: /* ED */ A = R5;
page_0_L_6894: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6895: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_6898: /* E4 */ A = 0;
page_0_L_6899: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_689C: /* 12 79 DB */ call sub_79DB();
page_0_L_689F: /* 85 F0 82 */ DPL = B;
page_0_L_68A2: /* F5 83 */ DPH = A;
page_0_L_68A4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_68A5: /* FD */ R5 = A;
page_0_L_68A6: /* 90 0C 9D */ DPTR = 0x0C9D;
page_0_L_68A9: /* E4 */ A = 0;
page_0_L_68AA: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_68AD: /* 12 79 DB */ call sub_79DB();
page_0_L_68B0: /* 85 F0 82 */ DPL = B;
page_0_L_68B3: /* F5 83 */ DPH = A;
page_0_L_68B5: /* ED */ A = R5;
page_0_L_68B6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_68B7: /* 78 8F */ R0 = 0x8F;
page_0_L_68B9: /* 06 */ @R0 += 1;
page_0_L_68BA: /* 02 68 32 */ goto L_6832; // long jump
page_0_L_68BD: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_68C0: /* 74 02 */ A = 0x02;
page_0_L_68C2: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_68C3: /* A3 */ DPTR++;
page_0_L_68C4: /* 74 88 */ A = 0x88;
page_0_L_68C6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_68C7: /* 12 12 00 */ call sub_1200();
page_0_L_68CA: /* 90 0C 8D */ DPTR = 0x0C8D;
page_0_L_68CD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_68CE: /* FF */ R7 = A;
page_0_L_68CF: /* 24 30 */ A += 0x30;
page_0_L_68D1: /* 90 61 B2 */ DPTR = 0x61B2;
page_0_L_68D4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_68D5: /* EF */ A = R7;
page_0_L_68D6: /* C4 */ A = swap_nibbles(A);
page_0_L_68D7: /* 54 F0 */ A &= 0xF0;
page_0_L_68D9: /* FF */ R7 = A;
page_0_L_68DA: /* 90 0C 8C */ DPTR = 0x0C8C;
page_0_L_68DD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_68DE: /* FE */ R6 = A;
page_0_L_68DF: /* 75 F0 64 */ B = 0x64; // initialize SFR
page_0_L_68E2: /* 84 78 */ A, B = divide(A, B);
page_0_L_68E4: /* 92 F6 */ bit_0xF6 = carry;
page_0_L_68E6: /* FD */ R5 = A;
page_0_L_68E7: /* 24 30 */ A += 0x30;
page_0_L_68E9: /* 90 61 B4 */ DPTR = 0x61B4;
page_0_L_68EC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_68ED: /* ED */ A = R5;
page_0_L_68EE: /* 2F */ A += R7;
page_0_L_68EF: /* FF */ R7 = A;
page_0_L_68F0: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_68F3: /* E4 */ A = 0;
page_0_L_68F4: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_68F7: /* 12 79 DB */ call sub_79DB();
page_0_L_68FA: /* 85 F0 82 */ DPL = B;
page_0_L_68FD: /* F5 83 */ DPH = A;
page_0_L_68FF: /* EF */ A = R7;
page_0_L_6900: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6901: /* ED */ A = R5;
page_0_L_6902: /* 75 F0 64 */ B = 0x64; // initialize SFR
page_0_L_6905: /* A4 FD */ A, B = multiply(A, B);
page_0_L_6907: /* C3 */ carry = 0;
page_0_L_6908: /* EE */ A = R6;
page_0_L_6909: /* 9D */ A -= R5 + carry;
page_0_L_690A: /* 90 0C 8C */ DPTR = 0x0C8C;
page_0_L_690D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_690E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_690F: /* FE */ R6 = A;
page_0_L_6910: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_6913: /* 84 78 */ A, B = divide(A, B);
page_0_L_6915: /* 92 F6 */ bit_0xF6 = carry;
page_0_L_6917: /* FD */ R5 = A;
page_0_L_6918: /* 24 30 */ A += 0x30;
page_0_L_691A: /* 90 61 B5 */ DPTR = 0x61B5;
page_0_L_691D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_691E: /* ED */ A = R5;
page_0_L_691F: /* C4 */ A = swap_nibbles(A);
page_0_L_6920: /* 54 F0 */ A &= 0xF0;
page_0_L_6922: /* FF */ R7 = A;
page_0_L_6923: /* ED */ A = R5;
page_0_L_6924: /* 75 F0 0A */ B = 0x0A; // initialize SFR
page_0_L_6927: /* A4 FD */ A, B = multiply(A, B);
page_0_L_6929: /* C3 */ carry = 0;
page_0_L_692A: /* EE */ A = R6;
page_0_L_692B: /* 9D */ A -= R5 + carry;
page_0_L_692C: /* 90 0C 8C */ DPTR = 0x0C8C;
page_0_L_692F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6930: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6931: /* FE */ R6 = A;
page_0_L_6932: /* 24 30 */ A += 0x30;
page_0_L_6934: /* 90 61 B6 */ DPTR = 0x61B6;
page_0_L_6937: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6938: /* EE */ A = R6;
page_0_L_6939: /* 2F */ A += R7;
page_0_L_693A: /* FF */ R7 = A;
page_0_L_693B: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_693E: /* E4 */ A = 0;
page_0_L_693F: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_6942: /* 12 79 DB */ call sub_79DB();
page_0_L_6945: /* 85 F0 82 */ DPL = B;
page_0_L_6948: /* F5 83 */ DPH = A;
page_0_L_694A: /* EF */ A = R7;
page_0_L_694B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_694C: /* 90 0C 8E */ DPTR = 0x0C8E;
page_0_L_694F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6950: /* C4 */ A = swap_nibbles(A);
page_0_L_6951: /* 54 0F */ A &= 0x0F;
page_0_L_6953: /* FF */ R7 = A;
page_0_L_6954: /* 12 67 61 */ call sub_6761();
page_0_L_6957: /* 90 61 B8 */ DPTR = 0x61B8;
page_0_L_695A: /* EF */ A = R7;
page_0_L_695B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_695C: /* 90 0C 8E */ DPTR = 0x0C8E;
page_0_L_695F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6960: /* FF */ R7 = A;
page_0_L_6961: /* 12 67 61 */ call sub_6761();
page_0_L_6964: /* 90 61 B9 */ DPTR = 0x61B9;
page_0_L_6967: /* EF */ A = R7;
page_0_L_6968: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6969: /* 90 0C 8E */ DPTR = 0x0C8E;
page_0_L_696C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_696D: /* C4 */ A = swap_nibbles(A);
page_0_L_696E: /* F8 */ R0 = A;
page_0_L_696F: /* 54 F0 */ A &= 0xF0;
page_0_L_6971: /* C8 */ exchange(A, R0);
page_0_L_6972: /* 68 */ A ^= R0;
page_0_L_6973: /* A3 */ DPTR++;
page_0_L_6974: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6975: /* C4 */ A = swap_nibbles(A);
page_0_L_6976: /* 54 0F */ A &= 0x0F;
page_0_L_6978: /* 48 */ A |= R0;
page_0_L_6979: /* FF */ R7 = A;
page_0_L_697A: /* 12 67 61 */ call sub_6761();
page_0_L_697D: /* 90 61 BA */ DPTR = 0x61BA;
page_0_L_6980: /* EF */ A = R7;
page_0_L_6981: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6982: /* 90 0C 8F */ DPTR = 0x0C8F;
page_0_L_6985: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6986: /* FF */ R7 = A;
page_0_L_6987: /* 12 67 61 */ call sub_6761();
page_0_L_698A: /* 90 61 BB */ DPTR = 0x61BB;
page_0_L_698D: /* EF */ A = R7;
page_0_L_698E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_698F: /* 90 0C 8E */ DPTR = 0x0C8E;
page_0_L_6992: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6993: /* FF */ R7 = A;
page_0_L_6994: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_6997: /* E4 */ A = 0;
page_0_L_6998: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_699B: /* 12 79 DB */ call sub_79DB();
page_0_L_699E: /* 85 F0 82 */ DPL = B;
page_0_L_69A1: /* F5 83 */ DPH = A;
page_0_L_69A3: /* EF */ A = R7;
page_0_L_69A4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_69A5: /* 90 0C 8F */ DPTR = 0x0C8F;
page_0_L_69A8: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_69A9: /* FF */ R7 = A;
page_0_L_69AA: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_69AD: /* E4 */ A = 0;
page_0_L_69AE: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_69B1: /* 12 79 DB */ call sub_79DB();
page_0_L_69B4: /* 85 F0 82 */ DPL = B;
page_0_L_69B7: /* F5 83 */ DPH = A;
page_0_L_69B9: /* EF */ A = R7;
page_0_L_69BA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_69BB: /* E4 */ A = 0;
page_0_L_69BC: /* 78 8F */ R0 = 0x8F;
page_0_L_69BE: /* F6 */ write_xdata(R0, A);
page_0_L_69BF: /* 78 8F */ R0 = 0x8F;
page_0_L_69C1: /* E6 */ A = read_xdata(R0);
page_0_L_69C2: /* C3 */ carry = 0;
page_0_L_69C3: /* 94 0C */ A = A - 0x0C - carry;
page_0_L_69C5: /* 50 16 */ if (!carry) goto L_69DD;
page_0_L_69C7: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_69CA: /* E4 */ A = 0;
page_0_L_69CB: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_69CE: /* 12 79 DB */ call sub_79DB();
page_0_L_69D1: /* 85 F0 82 */ DPL = B;
page_0_L_69D4: /* F5 83 */ DPH = A;
page_0_L_69D6: /* E4 */ A = 0;
page_0_L_69D7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_69D8: /* 78 8F */ R0 = 0x8F;
page_0_L_69DA: /* 06 */ @R0 += 1;
page_0_L_69DB: /* 80 E2 */ goto L_69BF; // short jump
page_0_L_69DD: /* 7E 17 */ R6 = 0x17;
page_0_L_69DF: /* 7F EF */ R7 = 0xEF;
page_0_L_69E1: /* E4 */ A = 0;
page_0_L_69E2: /* 78 8F */ R0 = 0x8F;
page_0_L_69E4: /* F6 */ write_xdata(R0, A);
page_0_L_69E5: /* 78 8F */ R0 = 0x8F;
page_0_L_69E7: /* E6 */ A = read_xdata(R0);
page_0_L_69E8: /* C3 */ carry = 0;
page_0_L_69E9: /* 94 06 */ A = A - 0x06 - carry;
page_0_L_69EB: /* 50 2F */ if (!carry) goto L_6A1C;
page_0_L_69ED: /* 8F 82 */ DPL = R7;
page_0_L_69EF: /* 8E 83 */ DPH = R6;
page_0_L_69F1: /* A3 */ DPTR++;
page_0_L_69F2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_69F3: /* FD */ R5 = A;
page_0_L_69F4: /* C4 */ A = swap_nibbles(A);
page_0_L_69F5: /* 54 F0 */ A &= 0xF0;
page_0_L_69F7: /* FD */ R5 = A;
page_0_L_69F8: /* 8F 82 */ DPL = R7;
page_0_L_69FA: /* 8E 83 */ DPH = R6;
page_0_L_69FC: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_69FD: /* 4D */ A |= R5;
page_0_L_69FE: /* FD */ R5 = A;
page_0_L_69FF: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_6A02: /* E4 */ A = 0;
page_0_L_6A03: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_6A06: /* 12 79 DB */ call sub_79DB();
page_0_L_6A09: /* 85 F0 82 */ DPL = B;
page_0_L_6A0C: /* F5 83 */ DPH = A;
page_0_L_6A0E: /* ED */ A = R5;
page_0_L_6A0F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6A10: /* 74 02 */ A = 0x02;
page_0_L_6A12: /* 2F */ A += R7;
page_0_L_6A13: /* FF */ R7 = A;
page_0_L_6A14: /* E4 */ A = 0;
page_0_L_6A15: /* 3E */ A += R6 + carry;
page_0_L_6A16: /* FE */ R6 = A;
page_0_L_6A17: /* 78 8F */ R0 = 0x8F;
page_0_L_6A19: /* 06 */ @R0 += 1;
page_0_L_6A1A: /* 80 C9 */ goto L_69E5; // short jump
page_0_L_6A1C: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_6A1F: /* E4 */ A = 0;
page_0_L_6A20: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_6A23: /* 12 79 DB */ call sub_79DB();
page_0_L_6A26: /* 85 F0 82 */ DPL = B;
page_0_L_6A29: /* F5 83 */ DPH = A;
page_0_L_6A2B: /* E4 */ A = 0;
page_0_L_6A2C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6A2D: /* 90 0C 9B */ DPTR = 0x0C9B;
page_0_L_6A30: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_6A33: /* 12 79 DB */ call sub_79DB();
page_0_L_6A36: /* 85 F0 82 */ DPL = B;
page_0_L_6A39: /* F5 83 */ DPH = A;
page_0_L_6A3B: /* E4 */ A = 0;
page_0_L_6A3C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6A3D: /* 12 12 05 */ call sub_1205();
page_0_L_6A40: /* E4 */ A = 0;
page_0_L_6A41: /* 78 8F */ R0 = 0x8F;
page_0_L_6A43: /* F6 */ write_xdata(R0, A);
page_0_L_6A44: /* 78 8F */ R0 = 0x8F;
page_0_L_6A46: /* E6 */ A = read_xdata(R0);
page_0_L_6A47: /* FE */ R6 = A;
page_0_L_6A48: /* C3 */ carry = 0;
page_0_L_6A49: /* 94 05 */ A = A - 0x05 - carry;
page_0_L_6A4B: /* 50 19 */ if (!carry) goto L_6A66;
page_0_L_6A4D: /* 7F 03 */ R7 = 0x03;
page_0_L_6A4F: /* EE */ A = R6;
page_0_L_6A50: /* 75 F0 32 */ B = 0x32; // initialize SFR
page_0_L_6A53: /* A4 24 */ A, B = multiply(A, B);
page_0_L_6A55: /* 7C F5 */ R4 = 0xF5;
page_0_L_6A57: /* 82 E4 */ carry &= bit_0xE4;
page_0_L_6A59: /* 34 61 */ A += 0x61 + carry;
page_0_L_6A5B: /* AD 82 */ R5 = DPL;
page_0_L_6A5D: /* FC */ R4 = A;
page_0_L_6A5E: /* 12 11 06 */ call sub_1106();
page_0_L_6A61: /* 78 8F */ R0 = 0x8F;
page_0_L_6A63: /* 06 */ @R0 += 1;
page_0_L_6A64: /* 80 DE */ goto L_6A44; // short jump
page_0_L_6A66: /* 12 00 1E */ call sub_001E();
page_0_L_6A69: /* 74 FF */ A = 0xFF;
page_0_L_6A6B: /* 78 90 */ R0 = 0x90;
page_0_L_6A6D: /* F6 */ write_xdata(R0, A);
page_0_L_6A6E: /* 08 */ R0 += 1;
page_0_L_6A6F: /* F6 */ write_xdata(R0, A);
page_0_L_6A70: /* 78 91 */ R0 = 0x91;
page_0_L_6A72: /* E6 */ A = read_xdata(R0);
page_0_L_6A73: /* 18 */ R0 -= 1;
page_0_L_6A74: /* 46 */ A |= @R0;
page_0_L_6A75: /* 60 15 */ if (A == 0) goto L_6A8C;
page_0_L_6A77: /* 18 */ R0 -= 1;
page_0_L_6A78: /* 76 10 */ @R0 = 0x10;
page_0_L_6A7A: /* 78 8F */ R0 = 0x8F;
page_0_L_6A7C: /* E6 */ A = read_xdata(R0);
page_0_L_6A7D: /* 60 03 */ if (A == 0) goto L_6A82;
page_0_L_6A7F: /* 16 */ @R0 -= 1;
page_0_L_6A80: /* 80 F8 */ goto L_6A7A; // short jump
page_0_L_6A82: /* 78 91 */ R0 = 0x91;
page_0_L_6A84: /* E6 */ A = read_xdata(R0);
page_0_L_6A85: /* 16 */ @R0 -= 1;
page_0_L_6A86: /* 70 02 */ if (A != 0) goto L_6A8A;
page_0_L_6A88: /* 18 */ R0 -= 1;
page_0_L_6A89: /* 16 */ @R0 -= 1;
page_0_L_6A8A: /* 80 E4 */ goto L_6A70; // short jump
page_0_L_6A8C: /* 7F 03 */ R7 = 0x03;
page_0_L_6A8E: /* 7D 03 */ R5 = 0x03;
page_0_L_6A90: /* 7C 00 */ R4 = 0x00;
page_0_L_6A92: /* 12 61 B9 */ call sub_61B9();
page_0_L_6A95: /* 90 0C 97 */ DPTR = 0x0C97;
page_0_L_6A98: /* 74 01 */ A = 0x01;
page_0_L_6A9A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6A9B: /* A3 */ DPTR++;
page_0_L_6A9C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6A9D: /* 7F 03 */ R7 = 0x03;
page_0_L_6A9F: /* 7C 0C */ R4 = 0x0C;
page_0_L_6AA1: /* 7D 97 */ R5 = 0x97;
page_0_L_6AA3: /* 12 60 B0 */ call sub_60B0();
page_0_L_6AA6: /* 74 FF */ A = 0xFF;
page_0_L_6AA8: /* 78 90 */ R0 = 0x90;
page_0_L_6AAA: /* F6 */ write_xdata(R0, A);
page_0_L_6AAB: /* 08 */ R0 += 1;
page_0_L_6AAC: /* F6 */ write_xdata(R0, A);
page_0_L_6AAD: /* 78 91 */ R0 = 0x91;
page_0_L_6AAF: /* E6 */ A = read_xdata(R0);
page_0_L_6AB0: /* 18 */ R0 -= 1;
page_0_L_6AB1: /* 46 */ A |= @R0;
page_0_L_6AB2: /* 60 09 */ if (A == 0) goto L_6ABD;
page_0_L_6AB4: /* 08 */ R0 += 1;
page_0_L_6AB5: /* E6 */ A = read_xdata(R0);
page_0_L_6AB6: /* 16 */ @R0 -= 1;
page_0_L_6AB7: /* 70 02 */ if (A != 0) goto L_6ABB;
page_0_L_6AB9: /* 18 */ R0 -= 1;
page_0_L_6ABA: /* 16 */ @R0 -= 1;
page_0_L_6ABB: /* 80 F0 */ goto L_6AAD; // short jump
page_0_L_6ABD: /* 7F 03 */ R7 = 0x03;
page_0_L_6ABF: /* E4 */ A = 0;
page_0_L_6AC0: /* FD */ R5 = A;
page_0_L_6AC1: /* FC */ R4 = A;
page_0_L_6AC2: /* 12 61 B9 */ call sub_61B9();
page_0_L_6AC5: /* AF 8E */ R7 = CKCON;
page_0_L_6AC7: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_6ACA: /* 43 8E 01 */ CKCON |= 0x01;
page_0_L_6ACD: /* 90 FC 00 */ DPTR = 0xFC00;
page_0_L_6AD0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6AD1: /* FE */ R6 = A;
page_0_L_6AD2: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_6AD5: /* EF */ A = R7;
page_0_L_6AD6: /* 54 07 */ A &= 0x07;
page_0_L_6AD8: /* 42 8E */ CKCON |= A;
page_0_L_6ADA: /* CF */ exchange(A, R7);
page_0_L_6ADB: /* EE */ A = R6;
page_0_L_6ADC: /* CF */ exchange(A, R7);
page_0_L_6ADD: /* EE */ A = R6;
page_0_L_6ADE: /* B4 15 0C */ if (A != 0x15) goto L_6AED;
page_0_L_6AE1: /* 90 0C 9A */ DPTR = 0x0C9A;
page_0_L_6AE4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6AE5: /* 04 */ A++;
page_0_L_6AE6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6AE7: /* B4 03 03 */ if (A != 0x03) goto L_6AED;
page_0_L_6AEA: /* 12 12 0A */ call sub_120A();
page_0_L_6AED: /* E4 */ A = 0;
page_0_L_6AEE: /* 90 0C 97 */ DPTR = 0x0C97;
page_0_L_6AF1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6AF2: /* A3 */ DPTR++;
page_0_L_6AF3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6AF4: /* 7F 03 */ R7 = 0x03;
page_0_L_6AF6: /* 7C 0C */ R4 = 0x0C;
page_0_L_6AF8: /* 7D 97 */ R5 = 0x97;
page_0_L_6AFA: /* 12 60 B0 */ call sub_60B0();
page_0_L_6AFD: /* 02 6A 69 */ goto L_6A69; // long jump

/* VERIFIED FUNCTION page 0 0x6B01: status_table_scan_and_dispatch */
page_0_L_6B01: /* E4 */ A = 0;
page_0_L_6B02: /* F5 64 */ iram_0x64 = A;
page_0_L_6B04: /* FF */ R7 = A;
page_0_L_6B05: /* FD */ R5 = A;
page_0_L_6B06: /* FC */ R4 = A;
page_0_L_6B07: /* 12 62 60 */ call sub_6260();
page_0_L_6B0A: /* E4 */ A = 0;
page_0_L_6B0B: /* F5 60 */ iram_0x60 = A;
page_0_L_6B0D: /* F5 61 */ iram_0x61 = A;
page_0_L_6B0F: /* F5 5F */ iram_0x5F = A;
page_0_L_6B11: /* F5 62 */ iram_0x62 = A;
page_0_L_6B13: /* F5 63 */ iram_0x63 = A;
page_0_L_6B15: /* C3 */ carry = 0;
page_0_L_6B16: /* E5 62 */ A = iram_0x62;
page_0_L_6B18: /* 94 80 */ A = A - 0x80 - carry;
page_0_L_6B1A: /* 50 1E */ if (!carry) goto L_6B3A;
page_0_L_6B1C: /* 85 61 82 */ DPL = iram_0x61;
page_0_L_6B1F: /* 85 60 83 */ DPH = iram_0x60;
page_0_L_6B22: /* E4 */ A = 0;
page_0_L_6B23: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_6B24: /* 25 5F */ A += iram_0x5F;
page_0_L_6B26: /* F5 5F */ iram_0x5F = A;
page_0_L_6B28: /* 05 61 */ iram_0x61++;
page_0_L_6B2A: /* E5 61 */ A = iram_0x61;
page_0_L_6B2C: /* 70 02 */ if (A != 0) goto L_6B30;
page_0_L_6B2E: /* 05 60 */ iram_0x60++;
page_0_L_6B30: /* 05 63 */ iram_0x63++;
page_0_L_6B32: /* E5 63 */ A = iram_0x63;
page_0_L_6B34: /* 70 02 */ if (A != 0) goto L_6B38;
page_0_L_6B36: /* 05 62 */ iram_0x62++;
page_0_L_6B38: /* 80 DB */ goto L_6B15; // short jump
page_0_L_6B3A: /* 90 61 67 */ DPTR = 0x6167;
page_0_L_6B3D: /* 74 01 */ A = 0x01;
page_0_L_6B3F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6B40: /* 90 61 67 */ DPTR = 0x6167;
page_0_L_6B43: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6B44: /* C3 */ carry = 0;
page_0_L_6B45: /* 94 08 */ A = A - 0x08 - carry;
page_0_L_6B47: /* 50 41 */ if (!carry) goto L_6B8A;
page_0_L_6B49: /* 7F 03 */ R7 = 0x03;
page_0_L_6B4B: /* 7C 61 */ R4 = 0x61;
page_0_L_6B4D: /* 7D 67 */ R5 = 0x67;
page_0_L_6B4F: /* 12 62 60 */ call sub_6260();
page_0_L_6B52: /* 75 60 80 */ iram_0x60 = 0x80; // initialize SFR
page_0_L_6B55: /* 75 61 00 */ iram_0x61 = 0x00; // initialize SFR
page_0_L_6B58: /* E4 */ A = 0;
page_0_L_6B59: /* F5 62 */ iram_0x62 = A;
page_0_L_6B5B: /* F5 63 */ iram_0x63 = A;
page_0_L_6B5D: /* C3 */ carry = 0;
page_0_L_6B5E: /* E5 62 */ A = iram_0x62;
page_0_L_6B60: /* 94 80 */ A = A - 0x80 - carry;
page_0_L_6B62: /* 50 1E */ if (!carry) goto L_6B82;
page_0_L_6B64: /* 85 61 82 */ DPL = iram_0x61;
page_0_L_6B67: /* 85 60 83 */ DPH = iram_0x60;
page_0_L_6B6A: /* E4 */ A = 0;
page_0_L_6B6B: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_6B6C: /* 25 5F */ A += iram_0x5F;
page_0_L_6B6E: /* F5 5F */ iram_0x5F = A;
page_0_L_6B70: /* 05 61 */ iram_0x61++;
page_0_L_6B72: /* E5 61 */ A = iram_0x61;
page_0_L_6B74: /* 70 02 */ if (A != 0) goto L_6B78;
page_0_L_6B76: /* 05 60 */ iram_0x60++;
page_0_L_6B78: /* 05 63 */ iram_0x63++;
page_0_L_6B7A: /* E5 63 */ A = iram_0x63;
page_0_L_6B7C: /* 70 02 */ if (A != 0) goto L_6B80;
page_0_L_6B7E: /* 05 62 */ iram_0x62++;
page_0_L_6B80: /* 80 DB */ goto L_6B5D; // short jump
page_0_L_6B82: /* 90 61 67 */ DPTR = 0x6167;
page_0_L_6B85: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6B86: /* 04 */ A++;
page_0_L_6B87: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6B88: /* 80 B6 */ goto L_6B40; // short jump
page_0_L_6B8A: /* 90 7F FF */ DPTR = 0x7FFF;
page_0_L_6B8D: /* E4 */ A = 0;
page_0_L_6B8E: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_6B8F: /* 70 04 */ if (A != 0) goto L_6B95;
page_0_L_6B91: /* F5 64 */ iram_0x64 = A;
page_0_L_6B93: /* 80 03 */ goto L_6B98; // short jump
page_0_L_6B95: /* 85 5F 64 */ iram_0x64 = iram_0x5F;
page_0_L_6B98: /* AF 64 */ R7 = iram_0x64;
page_0_L_6B9A: /* 22 */ return;
page_0_L_6C13: /* 12 6C 1A */ call sub_6C1A();
page_0_L_6C16: /* 12 33 75 */ call sub_3375();
page_0_L_6C19: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6C1A: equipment_status_alert_sequence */
page_0_L_6C1A: /* E4 */ A = 0;
page_0_L_6C1B: /* FF */ R7 = A;
page_0_L_6C1C: /* FD */ R5 = A;
page_0_L_6C1D: /* FC */ R4 = A;
page_0_L_6C1E: /* 12 11 DD */ call sub_11DD();
page_0_L_6C21: /* 90 61 6A */ DPTR = 0x616A;
page_0_L_6C24: /* 74 01 */ A = 0x01;
page_0_L_6C26: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6C27: /* 7F 03 */ R7 = 0x03;
page_0_L_6C29: /* 7C 61 */ R4 = 0x61;
page_0_L_6C2B: /* 7D 6A */ R5 = 0x6A;
page_0_L_6C2D: /* 12 11 DD */ call sub_11DD();
page_0_L_6C30: /* EF */ A = R7;
page_0_L_6C31: /* 60 09 */ if (A == 0) goto L_6C3C;
page_0_L_6C33: /* 7F 24 */ R7 = 0x24;
page_0_L_6C35: /* E4 */ A = 0;
page_0_L_6C36: /* FD */ R5 = A;
page_0_L_6C37: /* FB */ R3 = A;
page_0_L_6C38: /* FA */ R2 = A;
page_0_L_6C39: /* 12 67 76 */ call sub_6776();
page_0_L_6C3C: /* 90 61 6D */ DPTR = 0x616D;
page_0_L_6C3F: /* 74 0A */ A = 0x0A;
page_0_L_6C41: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6C42: /* 7F 09 */ R7 = 0x09;
page_0_L_6C44: /* 7C 61 */ R4 = 0x61;
page_0_L_6C46: /* 7D 6D */ R5 = 0x6D;
page_0_L_6C48: /* 12 58 C0 */ call sub_58C0();
page_0_L_6C4B: /* 90 61 6E */ DPTR = 0x616E;
page_0_L_6C4E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6C4F: /* FA */ R2 = A;
page_0_L_6C50: /* A3 */ DPTR++;
page_0_L_6C51: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6C52: /* FB */ R3 = A;
page_0_L_6C53: /* C3 */ carry = 0;
page_0_L_6C54: /* EA */ A = R2;
page_0_L_6C55: /* 94 00 */ A = A - 0x00 - carry;
page_0_L_6C57: /* 40 09 */ if (carry) goto L_6C62;
page_0_L_6C59: /* D3 */ carry = 1;
page_0_L_6C5A: /* EB */ A = R3;
page_0_L_6C5B: /* 94 09 */ A = A - 0x09 - carry;
page_0_L_6C5D: /* EA */ A = R2;
page_0_L_6C5E: /* 94 00 */ A = A - 0x00 - carry;
page_0_L_6C60: /* 40 07 */ if (carry) goto L_6C69;
page_0_L_6C62: /* 7F 3F */ R7 = 0x3F;
page_0_L_6C64: /* E4 */ A = 0;
page_0_L_6C65: /* FD */ R5 = A;
page_0_L_6C66: /* 12 67 76 */ call sub_6776();
page_0_L_6C69: /* 7F 04 */ R7 = 0x04;
page_0_L_6C6B: /* E4 */ A = 0;
page_0_L_6C6C: /* FD */ R5 = A;
page_0_L_6C6D: /* FC */ R4 = A;
page_0_L_6C6E: /* 12 11 06 */ call sub_1106();
page_0_L_6C71: /* 12 00 1E */ call sub_001E();
page_0_L_6C74: /* 7F 05 */ R7 = 0x05;
page_0_L_6C76: /* E4 */ A = 0;
page_0_L_6C77: /* FD */ R5 = A;
page_0_L_6C78: /* FC */ R4 = A;
page_0_L_6C79: /* 12 11 06 */ call sub_1106();
page_0_L_6C7C: /* EF */ A = R7;
page_0_L_6C7D: /* 60 09 */ if (A == 0) goto L_6C88;
page_0_L_6C7F: /* 7F 12 */ R7 = 0x12;
page_0_L_6C81: /* E4 */ A = 0;
page_0_L_6C82: /* FD */ R5 = A;
page_0_L_6C83: /* FB */ R3 = A;
page_0_L_6C84: /* FA */ R2 = A;
page_0_L_6C85: /* 12 67 76 */ call sub_6776();
page_0_L_6C88: /* 7F 01 */ R7 = 0x01;
page_0_L_6C8A: /* E4 */ A = 0;
page_0_L_6C8B: /* FD */ R5 = A;
page_0_L_6C8C: /* FC */ R4 = A;
page_0_L_6C8D: /* 12 12 19 */ call sub_1219();
page_0_L_6C90: /* 7F 01 */ R7 = 0x01;
page_0_L_6C92: /* E4 */ A = 0;
page_0_L_6C93: /* FD */ R5 = A;
page_0_L_6C94: /* FC */ R4 = A;
page_0_L_6C95: /* 12 12 1E */ call sub_121E();
page_0_L_6C98: /* E4 */ A = 0;
page_0_L_6C99: /* FF */ R7 = A;
page_0_L_6C9A: /* FD */ R5 = A;
page_0_L_6C9B: /* FC */ R4 = A;
page_0_L_6C9C: /* 12 60 B0 */ call sub_60B0();
page_0_L_6C9F: /* 90 61 6B */ DPTR = 0x616B;
page_0_L_6CA2: /* 74 01 */ A = 0x01;
page_0_L_6CA4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6CA5: /* A3 */ DPTR++;
page_0_L_6CA6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6CA7: /* 7F 03 */ R7 = 0x03;
page_0_L_6CA9: /* 7C 61 */ R4 = 0x61;
page_0_L_6CAB: /* 7D 6B */ R5 = 0x6B;
page_0_L_6CAD: /* 12 60 B0 */ call sub_60B0();
page_0_L_6CB0: /* EF */ A = R7;
page_0_L_6CB1: /* 60 09 */ if (A == 0) goto L_6CBC;
page_0_L_6CB3: /* 7F 1F */ R7 = 0x1F;
page_0_L_6CB5: /* E4 */ A = 0;
page_0_L_6CB6: /* FD */ R5 = A;
page_0_L_6CB7: /* FB */ R3 = A;
page_0_L_6CB8: /* FA */ R2 = A;
page_0_L_6CB9: /* 12 67 76 */ call sub_6776();
page_0_L_6CBC: /* 7F 04 */ R7 = 0x04;
page_0_L_6CBE: /* E4 */ A = 0;
page_0_L_6CBF: /* FD */ R5 = A;
page_0_L_6CC0: /* FC */ R4 = A;
page_0_L_6CC1: /* 12 11 E2 */ call sub_11E2();
page_0_L_6CC4: /* 7F 05 */ R7 = 0x05;
page_0_L_6CC6: /* E4 */ A = 0;
page_0_L_6CC7: /* FD */ R5 = A;
page_0_L_6CC8: /* FC */ R4 = A;
page_0_L_6CC9: /* 12 58 C0 */ call sub_58C0();
page_0_L_6CCC: /* EF */ A = R7;
page_0_L_6CCD: /* 60 09 */ if (A == 0) goto L_6CD8;
page_0_L_6CCF: /* 7F 0F */ R7 = 0x0F;
page_0_L_6CD1: /* E4 */ A = 0;
page_0_L_6CD2: /* FD */ R5 = A;
page_0_L_6CD3: /* FB */ R3 = A;
page_0_L_6CD4: /* FA */ R2 = A;
page_0_L_6CD5: /* 12 67 76 */ call sub_6776();
page_0_L_6CD8: /* E4 */ A = 0;
page_0_L_6CD9: /* FF */ R7 = A;
page_0_L_6CDA: /* FD */ R5 = A;
page_0_L_6CDB: /* FC */ R4 = A;
page_0_L_6CDC: /* 12 11 06 */ call sub_1106();
page_0_L_6CDF: /* EF */ A = R7;
page_0_L_6CE0: /* 60 09 */ if (A == 0) goto L_6CEB;
page_0_L_6CE2: /* 7F 12 */ R7 = 0x12;
page_0_L_6CE4: /* E4 */ A = 0;
page_0_L_6CE5: /* FD */ R5 = A;
page_0_L_6CE6: /* FB */ R3 = A;
page_0_L_6CE7: /* FA */ R2 = A;
page_0_L_6CE8: /* 12 67 76 */ call sub_6776();
page_0_L_6CEB: /* 12 12 23 */ call sub_1223();
page_0_L_6CEE: /* 12 12 28 */ call sub_1228();
page_0_L_6CF1: /* 90 61 72 */ DPTR = 0x6172;
page_0_L_6CF4: /* EF */ A = R7;
page_0_L_6CF5: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6CF6: /* 70 40 */ if (A != 0) goto L_6D38;
page_0_L_6CF8: /* 90 EE 2D */ DPTR = 0xEE2D;
page_0_L_6CFB: /* 74 05 */ A = 0x05;
page_0_L_6CFD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6CFE: /* A3 */ DPTR++;
page_0_L_6CFF: /* 74 7F */ A = 0x7F;
page_0_L_6D01: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D02: /* A3 */ DPTR++;
page_0_L_6D03: /* 74 C7 */ A = 0xC7;
page_0_L_6D05: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D06: /* A3 */ DPTR++;
page_0_L_6D07: /* E4 */ A = 0;
page_0_L_6D08: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D09: /* A3 */ DPTR++;
page_0_L_6D0A: /* 04 */ A++;
page_0_L_6D0B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D0C: /* 7B 02 */ R3 = 0x02;
page_0_L_6D0E: /* 7A 0C */ R2 = 0x0C;
page_0_L_6D10: /* 79 17 */ R1 = 0x17;
page_0_L_6D12: /* 12 7D 5D */ call sub_7D5D();
page_0_L_6D15: /* EF */ A = R7;
page_0_L_6D16: /* 60 15 */ if (A == 0) goto L_6D2D;
page_0_L_6D18: /* 12 12 2D */ call sub_122D();
page_0_L_6D1B: /* 12 11 C9 */ call sub_11C9();
page_0_L_6D1E: /* 7E A1 */ R6 = 0xA1;
page_0_L_6D20: /* 7F CC */ R7 = 0xCC;
page_0_L_6D22: /* 12 12 14 */ call sub_1214();
page_0_L_6D25: /* 90 62 76 */ DPTR = 0x6276;
page_0_L_6D28: /* 74 01 */ A = 0x01;
page_0_L_6D2A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D2B: /* 80 2D */ goto L_6D5A; // short jump
page_0_L_6D2D: /* 12 12 32 */ call sub_1232();
page_0_L_6D30: /* 12 12 2D */ call sub_122D();
page_0_L_6D33: /* 12 12 37 */ call sub_1237();
page_0_L_6D36: /* 80 22 */ goto L_6D5A; // short jump
page_0_L_6D38: /* 90 61 72 */ DPTR = 0x6172;
page_0_L_6D3B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6D3C: /* B4 01 0E */ if (A != 0x01) goto L_6D4D;
page_0_L_6D3F: /* 12 12 2D */ call sub_122D();
page_0_L_6D42: /* 12 12 3C */ call sub_123C();
page_0_L_6D45: /* 90 62 76 */ DPTR = 0x6276;
page_0_L_6D48: /* 74 01 */ A = 0x01;
page_0_L_6D4A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D4B: /* 80 0D */ goto L_6D5A; // short jump
page_0_L_6D4D: /* E4 */ A = 0;
page_0_L_6D4E: /* 90 06 0D */ DPTR = 0x060D;
page_0_L_6D51: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D52: /* A3 */ DPTR++;
page_0_L_6D53: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D54: /* 12 12 2D */ call sub_122D();
page_0_L_6D57: /* 12 12 37 */ call sub_1237();
page_0_L_6D5A: /* E4 */ A = 0;
page_0_L_6D5B: /* 90 61 6A */ DPTR = 0x616A;
page_0_L_6D5E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D5F: /* 7F 03 */ R7 = 0x03;
page_0_L_6D61: /* 7C 61 */ R4 = 0x61;
page_0_L_6D63: /* 7D 6A */ R5 = 0x6A;
page_0_L_6D65: /* 12 11 DD */ call sub_11DD();
page_0_L_6D68: /* EF */ A = R7;
page_0_L_6D69: /* 60 09 */ if (A == 0) goto L_6D74;
page_0_L_6D6B: /* 7F 24 */ R7 = 0x24;
page_0_L_6D6D: /* E4 */ A = 0;
page_0_L_6D6E: /* FD */ R5 = A;
page_0_L_6D6F: /* FB */ R3 = A;
page_0_L_6D70: /* FA */ R2 = A;
page_0_L_6D71: /* 12 67 76 */ call sub_6776();
page_0_L_6D74: /* 12 6B 01 */ call sub_6B01();
page_0_L_6D77: /* EF */ A = R7;
page_0_L_6D78: /* 60 09 */ if (A == 0) goto L_6D83;
page_0_L_6D7A: /* 7F 14 */ R7 = 0x14;
page_0_L_6D7C: /* E4 */ A = 0;
page_0_L_6D7D: /* FD */ R5 = A;
page_0_L_6D7E: /* FB */ R3 = A;
page_0_L_6D7F: /* FA */ R2 = A;
page_0_L_6D80: /* 12 67 76 */ call sub_6776();
page_0_L_6D83: /* E4 */ A = 0;
page_0_L_6D84: /* 90 61 6B */ DPTR = 0x616B;
page_0_L_6D87: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D88: /* A3 */ DPTR++;
page_0_L_6D89: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6D8A: /* 7F 03 */ R7 = 0x03;
page_0_L_6D8C: /* 7C 61 */ R4 = 0x61;
page_0_L_6D8E: /* 7D 6B */ R5 = 0x6B;
page_0_L_6D90: /* 12 60 B0 */ call sub_60B0();
page_0_L_6D93: /* EF */ A = R7;
page_0_L_6D94: /* 60 09 */ if (A == 0) goto L_6D9F;
page_0_L_6D96: /* 7F 1F */ R7 = 0x1F;
page_0_L_6D98: /* E4 */ A = 0;
page_0_L_6D99: /* FD */ R5 = A;
page_0_L_6D9A: /* FB */ R3 = A;
page_0_L_6D9B: /* FA */ R2 = A;
page_0_L_6D9C: /* 12 67 76 */ call sub_6776();
page_0_L_6D9F: /* D2 6E */ set_bit(0x6E);
page_0_L_6DA1: /* 12 0E 0E */ call sub_0E0E();
page_0_L_6DA4: /* 7F 05 */ R7 = 0x05;
page_0_L_6DA6: /* E4 */ A = 0;
page_0_L_6DA7: /* FD */ R5 = A;
page_0_L_6DA8: /* FC */ R4 = A;
page_0_L_6DA9: /* 12 4D 36 */ call sub_4D36();
page_0_L_6DAC: /* 90 61 6D */ DPTR = 0x616D;
page_0_L_6DAF: /* 74 08 */ A = 0x08;
page_0_L_6DB1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6DB2: /* 7F 09 */ R7 = 0x09;
page_0_L_6DB4: /* 7C 61 */ R4 = 0x61;
page_0_L_6DB6: /* 7D 6D */ R5 = 0x6D;
page_0_L_6DB8: /* 12 58 C0 */ call sub_58C0();
page_0_L_6DBB: /* EF */ A = R7;
page_0_L_6DBC: /* 60 09 */ if (A == 0) goto L_6DC7;
page_0_L_6DBE: /* 7F 2D */ R7 = 0x2D;
page_0_L_6DC0: /* E4 */ A = 0;
page_0_L_6DC1: /* FD */ R5 = A;
page_0_L_6DC2: /* FB */ R3 = A;
page_0_L_6DC3: /* FA */ R2 = A;
page_0_L_6DC4: /* 12 67 76 */ call sub_6776();
page_0_L_6DC7: /* 90 61 6E */ DPTR = 0x616E;
page_0_L_6DCA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6DCB: /* FE */ R6 = A;
page_0_L_6DCC: /* A3 */ DPTR++;
page_0_L_6DCD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6DCE: /* FF */ R7 = A;
page_0_L_6DCF: /* C3 */ carry = 0;
page_0_L_6DD0: /* 94 23 */ A = A - 0x23 - carry;
page_0_L_6DD2: /* EE */ A = R6;
page_0_L_6DD3: /* 94 02 */ A = A - 0x02 - carry;
page_0_L_6DD5: /* 40 09 */ if (carry) goto L_6DE0;
page_0_L_6DD7: /* D3 */ carry = 1;
page_0_L_6DD8: /* EF */ A = R7;
page_0_L_6DD9: /* 94 4F */ A = A - 0x4F - carry;
page_0_L_6DDB: /* EE */ A = R6;
page_0_L_6DDC: /* 94 02 */ A = A - 0x02 - carry;
page_0_L_6DDE: /* 40 09 */ if (carry) goto L_6DE9;
page_0_L_6DE0: /* 7F 26 */ R7 = 0x26;
page_0_L_6DE2: /* E4 */ A = 0;
page_0_L_6DE3: /* FD */ R5 = A;
page_0_L_6DE4: /* FB */ R3 = A;
page_0_L_6DE5: /* FA */ R2 = A;
page_0_L_6DE6: /* 12 67 76 */ call sub_6776();
page_0_L_6DE9: /* 90 62 76 */ DPTR = 0x6276;
page_0_L_6DEC: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6DED: /* 70 03 */ if (A != 0) goto L_6DF2;
page_0_L_6DEF: /* 12 12 41 */ call sub_1241();
page_0_L_6DF2: /* 7F 05 */ R7 = 0x05;
page_0_L_6DF4: /* E4 */ A = 0;
page_0_L_6DF5: /* FD */ R5 = A;
page_0_L_6DF6: /* FC */ R4 = A;
page_0_L_6DF7: /* 12 12 46 */ call sub_1246();
page_0_L_6DFA: /* EF */ A = R7;
page_0_L_6DFB: /* 60 0A */ if (A == 0) goto L_6E07;
page_0_L_6DFD: /* 7F 2C */ R7 = 0x2C;
page_0_L_6DFF: /* E4 */ A = 0;
page_0_L_6E00: /* FD */ R5 = A;
page_0_L_6E01: /* 7B 01 */ R3 = 0x01;
page_0_L_6E03: /* FA */ R2 = A;
page_0_L_6E04: /* 12 67 76 */ call sub_6776();
page_0_L_6E07: /* E4 */ A = 0;
page_0_L_6E08: /* FF */ R7 = A;
page_0_L_6E09: /* FD */ R5 = A;
page_0_L_6E0A: /* FC */ R4 = A;
page_0_L_6E0B: /* 12 12 46 */ call sub_1246();
page_0_L_6E0E: /* 90 61 70 */ DPTR = 0x6170;
page_0_L_6E11: /* 74 0F */ A = 0x0F;
page_0_L_6E13: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6E14: /* A3 */ DPTR++;
page_0_L_6E15: /* 74 FF */ A = 0xFF;
page_0_L_6E17: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6E18: /* 7F 03 */ R7 = 0x03;
page_0_L_6E1A: /* 7C 61 */ R4 = 0x61;
page_0_L_6E1C: /* 7D 70 */ R5 = 0x70;
page_0_L_6E1E: /* 12 12 46 */ call sub_1246();
page_0_L_6E21: /* EF */ A = R7;
page_0_L_6E22: /* 60 09 */ if (A == 0) goto L_6E2D;
page_0_L_6E24: /* 7F 2C */ R7 = 0x2C;
page_0_L_6E26: /* E4 */ A = 0;
page_0_L_6E27: /* FD */ R5 = A;
page_0_L_6E28: /* FB */ R3 = A;
page_0_L_6E29: /* FA */ R2 = A;
page_0_L_6E2A: /* 12 67 76 */ call sub_6776();
page_0_L_6E2D: /* 7F 07 */ R7 = 0x07;
page_0_L_6E2F: /* E4 */ A = 0;
page_0_L_6E30: /* FD */ R5 = A;
page_0_L_6E31: /* FC */ R4 = A;
page_0_L_6E32: /* 12 4D 36 */ call sub_4D36();
page_0_L_6E35: /* 90 61 73 */ DPTR = 0x6173;
page_0_L_6E38: /* EF */ A = R7;
page_0_L_6E39: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6E3A: /* 64 01 */ A ^= 0x01;
page_0_L_6E3C: /* 60 EF */ if (A == 0) goto L_6E2D;
page_0_L_6E3E: /* 90 61 73 */ DPTR = 0x6173;
page_0_L_6E41: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6E42: /* B4 05 11 */ if (A != 0x05) goto L_6E56;
page_0_L_6E45: /* 7F 04 */ R7 = 0x04;
page_0_L_6E47: /* E4 */ A = 0;
page_0_L_6E48: /* FD */ R5 = A;
page_0_L_6E49: /* FC */ R4 = A;
page_0_L_6E4A: /* 12 4D 36 */ call sub_4D36();
page_0_L_6E4D: /* E4 */ A = 0;
page_0_L_6E4E: /* FF */ R7 = A;
page_0_L_6E4F: /* FD */ R5 = A;
page_0_L_6E50: /* FC */ R4 = A;
page_0_L_6E51: /* 12 4D 36 */ call sub_4D36();
page_0_L_6E54: /* 80 45 */ goto L_6E9B; // short jump
page_0_L_6E56: /* 90 61 73 */ DPTR = 0x6173;
page_0_L_6E59: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6E5A: /* B4 1E 17 */ if (A != 0x1E) goto L_6E74;
page_0_L_6E5D: /* E4 */ A = 0;
page_0_L_6E5E: /* 90 06 0D */ DPTR = 0x060D;
page_0_L_6E61: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6E62: /* A3 */ DPTR++;
page_0_L_6E63: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6E64: /* 7F 04 */ R7 = 0x04;
page_0_L_6E66: /* FD */ R5 = A;
page_0_L_6E67: /* FC */ R4 = A;
page_0_L_6E68: /* 12 4D 36 */ call sub_4D36();
page_0_L_6E6B: /* E4 */ A = 0;
page_0_L_6E6C: /* FF */ R7 = A;
page_0_L_6E6D: /* FD */ R5 = A;
page_0_L_6E6E: /* FC */ R4 = A;
page_0_L_6E6F: /* 12 4D 36 */ call sub_4D36();
page_0_L_6E72: /* 80 27 */ goto L_6E9B; // short jump
page_0_L_6E74: /* 90 61 73 */ DPTR = 0x6173;
page_0_L_6E77: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6E78: /* B4 1F 17 */ if (A != 0x1F) goto L_6E92;
page_0_L_6E7B: /* E4 */ A = 0;
page_0_L_6E7C: /* 90 06 0D */ DPTR = 0x060D;
page_0_L_6E7F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6E80: /* A3 */ DPTR++;
page_0_L_6E81: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6E82: /* 7F 04 */ R7 = 0x04;
page_0_L_6E84: /* FD */ R5 = A;
page_0_L_6E85: /* FC */ R4 = A;
page_0_L_6E86: /* 12 4D 36 */ call sub_4D36();
page_0_L_6E89: /* E4 */ A = 0;
page_0_L_6E8A: /* FF */ R7 = A;
page_0_L_6E8B: /* FD */ R5 = A;
page_0_L_6E8C: /* FC */ R4 = A;
page_0_L_6E8D: /* 12 4D 36 */ call sub_4D36();
page_0_L_6E90: /* 80 09 */ goto L_6E9B; // short jump
page_0_L_6E92: /* 7F 1A */ R7 = 0x1A;
page_0_L_6E94: /* E4 */ A = 0;
page_0_L_6E95: /* FD */ R5 = A;
page_0_L_6E96: /* FB */ R3 = A;
page_0_L_6E97: /* FA */ R2 = A;
page_0_L_6E98: /* 12 67 76 */ call sub_6776();
page_0_L_6E9B: /* 7F 04 */ R7 = 0x04;
page_0_L_6E9D: /* E4 */ A = 0;
page_0_L_6E9E: /* FD */ R5 = A;
page_0_L_6E9F: /* FC */ R4 = A;
page_0_L_6EA0: /* 12 58 C0 */ call sub_58C0();
page_0_L_6EA3: /* E4 */ A = 0;
page_0_L_6EA4: /* FF */ R7 = A;
page_0_L_6EA5: /* FD */ R5 = A;
page_0_L_6EA6: /* FC */ R4 = A;
page_0_L_6EA7: /* 12 58 C0 */ call sub_58C0();
page_0_L_6EAA: /* 90 61 75 */ DPTR = 0x6175;
page_0_L_6EAD: /* 74 12 */ A = 0x12;
page_0_L_6EAF: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6EB0: /* E4 */ A = 0;
page_0_L_6EB1: /* A3 */ DPTR++;
page_0_L_6EB2: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6EB3: /* A3 */ DPTR++;
page_0_L_6EB4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6EB5: /* A3 */ DPTR++;
page_0_L_6EB6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6EB7: /* A3 */ DPTR++;
page_0_L_6EB8: /* 74 B7 */ A = 0xB7;
page_0_L_6EBA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6EBB: /* A3 */ DPTR++;
page_0_L_6EBC: /* 74 08 */ A = 0x08;
page_0_L_6EBE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6EBF: /* 7F 03 */ R7 = 0x03;
page_0_L_6EC1: /* 7C 61 */ R4 = 0x61;
page_0_L_6EC3: /* 7D 75 */ R5 = 0x75;
page_0_L_6EC5: /* 12 58 C0 */ call sub_58C0();
page_0_L_6EC8: /* 12 34 AE */ call sub_34AE();
page_0_L_6ECB: /* C2 6E */ clear_bit(0x6E);
page_0_L_6ECD: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6EFB: dual_dptr_xdata_block_transfer */
page_0_L_6EFB: /* C0 84 */ push(DPL1);
page_0_L_6EFD: /* C0 85 */ push(DPH1);
page_0_L_6EFF: /* C0 86 */ push(DPS);
page_0_L_6F01: /* 75 86 00 */ DPS = 0x00; // initialize SFR
page_0_L_6F04: /* 8D 82 */ DPL = R5;
page_0_L_6F06: /* 8C 83 */ DPH = R4;
page_0_L_6F08: /* 8F 84 */ DPL1 = R7;
page_0_L_6F0A: /* 8E 85 */ DPH1 = R6;
page_0_L_6F0C: /* EB */ A = R3;
page_0_L_6F0D: /* 70 04 */ if (A != 0) goto L_6F13;
page_0_L_6F0F: /* EA */ A = R2;
page_0_L_6F10: /* 1A */ R2 -= 1;
page_0_L_6F11: /* 60 0D */ if (A == 0) goto L_6F20;
page_0_L_6F13: /* 0A */ R2 += 1;
page_0_L_6F14: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_6F15: /* A3 */ DPTR++;
page_0_L_6F16: /* 05 86 */ DPS++;
page_0_L_6F18: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_6F19: /* A3 */ DPTR++;
page_0_L_6F1A: /* 15 86 */ DPS--;
page_0_L_6F1C: /* DB */ if (--R3 != 0) goto L_6F1D;
page_0_L_6F1D: /* F6 */ write_xdata(R0, A);
page_0_L_6F1E: /* DA */ if (--R2 != 0) goto L_6F1F;
page_0_L_6F1F: /* F4 */ A = ~A;
page_0_L_6F20: /* D0 86 */ DPS = pop();
page_0_L_6F22: /* D0 85 */ DPH1 = pop();
page_0_L_6F24: /* D0 84 */ DPL1 = pop();
page_0_L_6F26: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x6F27: startup_delay_and_ram_clear */
page_0_L_6F27: /* EF */ A = R7;
page_0_L_6F28: /* 60 13 */ if (A == 0) goto L_6F3D;
page_0_L_6F2A: /* 7E D2 */ R6 = 0xD2;
page_0_L_6F2C: /* 02 6F 2F */ goto L_6F2F; // long jump
page_0_L_6F2F: /* 02 6F 32 */ goto L_6F32; // long jump
page_0_L_6F32: /* 02 6F 35 */ goto L_6F35; // long jump
page_0_L_6F35: /* 02 6F 38 */ goto L_6F38; // long jump
page_0_L_6F38: /* DE */ if (--R6 != 0) goto L_6F39;
page_0_L_6F39: /* F2 */ write_xdata(R0, A);
page_0_L_6F3A: /* 1F */ R7 -= 1;
page_0_L_6F3B: /* 80 EA */ goto L_6F27; // short jump
page_0_L_6F3D: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x72ED: reset_and_startup_dispatch */
page_0_L_72ED: /* 02 73 A2 */ goto L_73A2; // long jump
page_0_L_72F0: /* 02 74 29 */ goto L_7429; // long jump
page_0_L_72F3: /* 70 03 */ if (A != 0) goto L_72F8;
page_0_L_72F5: /* 02 73 05 */ goto L_7305; // long jump
page_0_L_72F8: /* 75 81 A0 */ SP = 0xA0; // initialize SFR
page_0_L_72FB: /* 75 50 00 */ iram_0x50 = 0x00; // initialize SFR
page_0_L_72FE: /* 7F 06 */ R7 = 0x06;
page_0_L_7300: /* 7D 00 */ R5 = 0x00;
page_0_L_7302: /* 12 67 76 */ call sub_6776();
page_0_L_7305: /* 78 FF */ R0 = 0xFF;
page_0_L_7307: /* E4 */ A = 0;
page_0_L_7308: /* F6 */ write_xdata(R0, A);
page_0_L_7309: /* D8 */ if (--R0 != 0) goto L_730A;
page_0_L_730A: /* FD */ R5 = A;
page_0_L_730B: /* 75 81 A0 */ SP = 0xA0; // initialize SFR
page_0_L_730E: /* 75 50 00 */ iram_0x50 = 0x00; // initialize SFR
page_0_L_7311: /* 78 7F */ R0 = 0x7F;
page_0_L_7313: /* 76 00 */ @R0 = 0x00;
page_0_L_7315: /* 75 25 0F */ iram_0x25 = 0x0F; // initialize SFR
page_0_L_7318: /* C2 B1 */ clear_bit(0xB1);
page_0_L_731A: /* C0 8E */ push(CKCON);
page_0_L_731C: /* 53 8E F8 */ CKCON &= 0xF8;
page_0_L_731F: /* 43 8E 01 */ CKCON |= 0x01;
page_0_L_7322: /* 90 FE 04 */ DPTR = 0xFE04;
page_0_L_7325: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_7326: /* 44 01 */ A |= 0x01;
page_0_L_7328: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_7329: /* D0 8E */ CKCON = pop();
page_0_L_732B: /* E4 */ A = 0;
page_0_L_732C: /* FE */ R6 = A;
page_0_L_732D: /* 7F 1E */ R7 = 0x1E;
page_0_L_732F: /* 12 6F 27 */ call sub_6F27();
page_0_L_7332: /* D2 B1 */ set_bit(0xB1);
page_0_L_7334: /* 7F 04 */ R7 = 0x04;
page_0_L_7336: /* 12 66 D0 */ call sub_66D0();
page_0_L_7339: /* 8F 05 */ iram_0x05 = R7;
page_0_L_733B: /* 8E 04 */ iram_0x04 = R6;
page_0_L_733D: /* C3 */ carry = 0;
page_0_L_733E: /* EF */ A = R7;
page_0_L_733F: /* 94 1E */ A = A - 0x1E - carry;
page_0_L_7341: /* FF */ R7 = A;
page_0_L_7342: /* EE */ A = R6;
page_0_L_7343: /* 94 01 */ A = A - 0x01 - carry;
page_0_L_7345: /* FE */ R6 = A;
page_0_L_7346: /* 40 09 */ if (carry) goto L_7351;
page_0_L_7348: /* 74 04 */ A = 0x04;
page_0_L_734A: /* 90 02 04 */ DPTR = 0x0204;
page_0_L_734D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_734E: /* 02 34 F8 */ goto L_34F8; // long jump
page_0_L_7351: /* C3 */ carry = 0;
page_0_L_7352: /* ED */ A = R5;
page_0_L_7353: /* 94 EE */ A = A - 0xEE - carry;
page_0_L_7355: /* FD */ R5 = A;
page_0_L_7356: /* EC */ A = R4;
page_0_L_7357: /* 94 00 */ A = A - 0x00 - carry;
page_0_L_7359: /* FC */ R4 = A;
page_0_L_735A: /* 50 09 */ if (!carry) goto L_7365;
page_0_L_735C: /* 74 04 */ A = 0x04;
page_0_L_735E: /* 90 02 04 */ DPTR = 0x0204;
page_0_L_7361: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_7362: /* 02 34 F8 */ goto L_34F8; // long jump
page_0_L_7365: /* 7F 00 */ R7 = 0x00;
page_0_L_7367: /* 12 61 B9 */ call sub_61B9();
page_0_L_736A: /* 7D 02 */ R5 = 0x02;
page_0_L_736C: /* 7F 03 */ R7 = 0x03;
page_0_L_736E: /* 12 61 B9 */ call sub_61B9();
page_0_L_7371: /* 12 74 5E */ call sub_745E();
page_0_L_7374: /* 60 09 */ if (A == 0) goto L_737F;
page_0_L_7376: /* 7F 2F */ R7 = 0x2F;
page_0_L_7378: /* 7D 00 */ R5 = 0x00;
page_0_L_737A: /* 12 67 76 */ call sub_6776();
page_0_L_737D: /* 80 FE */ goto L_737D; // short jump
page_0_L_737F: /* 7D 00 */ R5 = 0x00;
page_0_L_7381: /* 7F 03 */ R7 = 0x03;
page_0_L_7383: /* 12 61 B9 */ call sub_61B9();
page_0_L_7386: /* 12 74 C0 */ call sub_74C0();
page_0_L_7389: /* 60 09 */ if (A == 0) goto L_7394;
page_0_L_738B: /* 7F 2E */ R7 = 0x2E;
page_0_L_738D: /* 7D 00 */ R5 = 0x00;
page_0_L_738F: /* 12 67 76 */ call sub_6776();
page_0_L_7392: /* 80 FE */ goto L_7392; // short jump
page_0_L_7394: /* 90 06 11 */ DPTR = 0x0611;
page_0_L_7397: /* 7F DE */ R7 = 0xDE;
page_0_L_7399: /* 7E EB */ R6 = 0xEB;
page_0_L_739B: /* E4 */ A = 0;
page_0_L_739C: /* 12 75 1F */ call sub_751F();
page_0_L_739F: /* 02 75 79 */ goto L_7579; // long jump

/* VERIFIED ROM ANCHOR page 0 0x73A2: 80c320_peripheral_reset_initialization */
page_0_L_73A2: /* 75 A8 00 */ IE = 0x00; // initialize SFR
page_0_L_73A5: /* 75 E0 00 */ ACC = 0x00; // initialize SFR
page_0_L_73A8: /* 75 F0 00 */ B = 0x00; // initialize SFR
page_0_L_73AB: /* 75 D0 00 */ PSW = 0x00; // initialize SFR
page_0_L_73AE: /* 75 83 00 */ DPH = 0x00; // initialize SFR
page_0_L_73B1: /* 75 82 00 */ DPL = 0x00; // initialize SFR
page_0_L_73B4: /* 75 B8 00 */ IP = 0x00; // initialize SFR
page_0_L_73B7: /* 75 89 00 */ TMOD = 0x00; // initialize SFR
page_0_L_73BA: /* 75 88 00 */ TCON = 0x00; // initialize SFR
page_0_L_73BD: /* 75 8C 00 */ TH0 = 0x00; // initialize SFR
page_0_L_73C0: /* 75 8A 00 */ TL0 = 0x00; // initialize SFR
page_0_L_73C3: /* 75 8D 00 */ TH1 = 0x00; // initialize SFR
page_0_L_73C6: /* 75 8B 00 */ TL1 = 0x00; // initialize SFR
page_0_L_73C9: /* 75 98 00 */ SCON0 = 0x00; // initialize SFR
page_0_L_73CC: /* 75 87 30 */ PCON = 0x30; // initialize SFR
page_0_L_73CF: /* 75 8E 00 */ CKCON = 0x00; // initialize SFR
page_0_L_73D2: /* 75 84 00 */ DPL1 = 0x00; // initialize SFR
page_0_L_73D5: /* 75 85 00 */ DPH1 = 0x00; // initialize SFR
page_0_L_73D8: /* 75 D8 00 */ WDCON = 0x00; // initialize SFR
page_0_L_73DB: /* 75 86 00 */ DPS = 0x00; // initialize SFR
page_0_L_73DE: /* 75 F8 00 */ EIP = 0x00; // initialize SFR
page_0_L_73E1: /* 75 E8 00 */ EIE = 0x00; // initialize SFR
page_0_L_73E4: /* 75 D8 00 */ WDCON = 0x00; // initialize SFR
page_0_L_73E7: /* 75 C8 00 */ T2CON = 0x00; // initialize SFR
page_0_L_73EA: /* 75 C9 FC */ T2MOD = 0xFC; // initialize SFR
page_0_L_73ED: /* 75 CA 00 */ RCAP2L = 0x00; // initialize SFR
page_0_L_73F0: /* 75 CB 00 */ RCAP2H = 0x00; // initialize SFR
page_0_L_73F3: /* 75 CC 00 */ TL2 = 0x00; // initialize SFR
page_0_L_73F6: /* 75 CD 00 */ TH2 = 0x00; // initialize SFR
page_0_L_73F9: /* 75 C7 FF */ sfr_0xC7 = 0xFF; // initialize SFR
page_0_L_73FC: /* 75 B8 00 */ IP = 0x00; // initialize SFR
page_0_L_73FF: /* 75 B9 00 */ SADEN0 = 0x00; // initialize SFR
page_0_L_7402: /* 75 BA 00 */ sfr_0xBA = 0x00; // initialize SFR
page_0_L_7405: /* 75 A9 00 */ SADDR0 = 0x00; // initialize SFR
page_0_L_7408: /* 75 AA 00 */ sfr_0xAA = 0x00; // initialize SFR
page_0_L_740B: /* 75 91 08 */ EXIF = 0x08; // initialize SFR
page_0_L_740E: /* 75 90 F7 */ P1 = 0xF7; // initialize SFR
page_0_L_7411: /* 75 8E 01 */ CKCON = 0x01; // initialize SFR

/* VERIFIED ROM ANCHOR page 0 0x7414: display_and_external_bus_startup_writes */
page_0_L_7414: /* 90 F8 00 */ DPTR = 0xF800;
page_0_L_7417: /* 74 0F */ A = 0x0F;
page_0_L_7419: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_741A: /* 90 FB 00 */ DPTR = 0xFB00;
page_0_L_741D: /* 74 00 */ A = 0x00;
page_0_L_741F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_7420: /* 75 8E 00 */ CKCON = 0x00; // initialize SFR
page_0_L_7423: /* 90 00 00 */ DPTR = 0x0000;
page_0_L_7426: /* 02 72 F0 */ goto L_72F0; // long jump
page_0_L_7429: /* 78 FF */ R0 = 0xFF;
page_0_L_742B: /* 74 55 */ A = 0x55;
page_0_L_742D: /* F6 */ write_xdata(R0, A);
page_0_L_742E: /* D8 */ if (--R0 != 0) goto L_742F;
page_0_L_742F: /* FD */ R5 = A;
page_0_L_7430: /* 78 FF */ R0 = 0xFF;
page_0_L_7432: /* E6 */ A = read_xdata(R0);
page_0_L_7433: /* B4 55 23 */ if (A != 0x55) goto L_7459;
page_0_L_7436: /* D8 */ if (--R0 != 0) goto L_7437;
page_0_L_7437: /* FA */ R2 = A;
page_0_L_7438: /* 78 FF */ R0 = 0xFF;
page_0_L_743A: /* 74 AA */ A = 0xAA;
page_0_L_743C: /* F6 */ write_xdata(R0, A);
page_0_L_743D: /* D8 */ if (--R0 != 0) goto L_743E;
page_0_L_743E: /* FD */ R5 = A;
page_0_L_743F: /* 78 FF */ R0 = 0xFF;
page_0_L_7441: /* E6 */ A = read_xdata(R0);
page_0_L_7442: /* B4 AA 14 */ if (A != 0xAA) goto L_7459;
page_0_L_7445: /* D8 */ if (--R0 != 0) goto L_7446;
page_0_L_7446: /* FA */ R2 = A;
page_0_L_7447: /* 78 FF */ R0 = 0xFF;
page_0_L_7449: /* E8 */ A = R0;
page_0_L_744A: /* F6 */ write_xdata(R0, A);
page_0_L_744B: /* D8 */ if (--R0 != 0) goto L_744C;
page_0_L_744C: /* FC */ R4 = A;
page_0_L_744D: /* 78 FF */ R0 = 0xFF;
page_0_L_744F: /* E6 */ A = read_xdata(R0);
page_0_L_7450: /* B5 00 06 */ if (A != iram_0x00) goto L_7459;
page_0_L_7453: /* D8 */ if (--R0 != 0) goto L_7454;
page_0_L_7454: /* FA */ R2 = A;
page_0_L_7455: /* E4 */ A = 0;
page_0_L_7456: /* 02 72 F3 */ goto L_72F3; // long jump
page_0_L_7459: /* 74 01 */ A = 0x01;
page_0_L_745B: /* 02 72 F3 */ goto L_72F3; // long jump

/* VERIFIED ROM ANCHOR page 0 0x745E: external_memory_walking_pattern_test_8000 */
page_0_L_745E: /* 90 80 00 */ DPTR = 0x8000;
page_0_L_7461: /* 7F 00 */ R7 = 0x00;
page_0_L_7463: /* 7E 78 */ R6 = 0x78;
page_0_L_7465: /* 74 55 */ A = 0x55;
page_0_L_7467: /* 12 75 1F */ call sub_751F();
page_0_L_746A: /* 90 80 00 */ DPTR = 0x8000;
page_0_L_746D: /* 7F 00 */ R7 = 0x00;
page_0_L_746F: /* 7E 78 */ R6 = 0x78;
page_0_L_7471: /* 7D 55 */ R5 = 0x55;
page_0_L_7473: /* 12 75 2B */ call sub_752B();
page_0_L_7476: /* 70 45 */ if (A != 0) goto L_74BD;
page_0_L_7478: /* 90 80 00 */ DPTR = 0x8000;
page_0_L_747B: /* 7F 00 */ R7 = 0x00;
page_0_L_747D: /* 7E 78 */ R6 = 0x78;
page_0_L_747F: /* 74 AA */ A = 0xAA;
page_0_L_7481: /* 12 75 1F */ call sub_751F();
page_0_L_7484: /* 90 80 00 */ DPTR = 0x8000;
page_0_L_7487: /* 7F 00 */ R7 = 0x00;
page_0_L_7489: /* 7E 78 */ R6 = 0x78;
page_0_L_748B: /* 7D AA */ R5 = 0xAA;
page_0_L_748D: /* 12 75 2B */ call sub_752B();
page_0_L_7490: /* 70 2B */ if (A != 0) goto L_74BD;
page_0_L_7492: /* 12 76 80 */ call sub_7680();
page_0_L_7495: /* 90 80 00 */ DPTR = 0x8000;
page_0_L_7498: /* 7F 00 */ R7 = 0x00;
page_0_L_749A: /* 7E 78 */ R6 = 0x78;
page_0_L_749C: /* 74 01 */ A = 0x01;
page_0_L_749E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_749F: /* A3 */ DPTR++;
page_0_L_74A0: /* 23 */ A = rotate_left(A);
page_0_L_74A1: /* DF */ if (--R7 != 0) goto L_74A2;
page_0_L_74A2: /* FB */ R3 = A;
page_0_L_74A3: /* DE */ if (--R6 != 0) goto L_74A4;
page_0_L_74A4: /* F9 */ R1 = A;
page_0_L_74A5: /* 90 80 00 */ DPTR = 0x8000;
page_0_L_74A8: /* 7F 00 */ R7 = 0x00;
page_0_L_74AA: /* 7E 78 */ R6 = 0x78;
page_0_L_74AC: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_74AF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_74B0: /* B5 F0 0A */ if (A != B) goto L_74BD;
page_0_L_74B3: /* 23 */ A = rotate_left(A);
page_0_L_74B4: /* F5 F0 */ B = A;
page_0_L_74B6: /* A3 */ DPTR++;
page_0_L_74B7: /* DF */ if (--R7 != 0) goto L_74B8;
page_0_L_74B8: /* F6 */ write_xdata(R0, A);
page_0_L_74B9: /* DE */ if (--R6 != 0) goto L_74BA;
page_0_L_74BA: /* F4 */ A = ~A;
page_0_L_74BB: /* E4 */ A = 0;
page_0_L_74BC: /* 22 */ return;
page_0_L_74BD: /* 74 FF */ A = 0xFF;
page_0_L_74BF: /* 22 */ return;

/* VERIFIED ROM ANCHOR page 0 0x74C0: external_memory_walking_pattern_test_0611 */
page_0_L_74C0: /* 90 06 11 */ DPTR = 0x0611;
page_0_L_74C3: /* 7F EF */ R7 = 0xEF;
page_0_L_74C5: /* 7E 79 */ R6 = 0x79;
page_0_L_74C7: /* 74 55 */ A = 0x55;
page_0_L_74C9: /* 12 75 1F */ call sub_751F();
page_0_L_74CC: /* 90 06 11 */ DPTR = 0x0611;
page_0_L_74CF: /* 7F EF */ R7 = 0xEF;
page_0_L_74D1: /* 7E 79 */ R6 = 0x79;
page_0_L_74D3: /* 7D 55 */ R5 = 0x55;
page_0_L_74D5: /* 12 75 2B */ call sub_752B();
page_0_L_74D8: /* 70 42 */ if (A != 0) goto L_751C;
page_0_L_74DA: /* 90 06 11 */ DPTR = 0x0611;
page_0_L_74DD: /* 7F EF */ R7 = 0xEF;
page_0_L_74DF: /* 7E 79 */ R6 = 0x79;
page_0_L_74E1: /* 74 AA */ A = 0xAA;
page_0_L_74E3: /* 12 75 1F */ call sub_751F();
page_0_L_74E6: /* 90 06 11 */ DPTR = 0x0611;
page_0_L_74E9: /* 7F EF */ R7 = 0xEF;
page_0_L_74EB: /* 7E 79 */ R6 = 0x79;
page_0_L_74ED: /* 7D AA */ R5 = 0xAA;
page_0_L_74EF: /* 12 75 2B */ call sub_752B();
page_0_L_74F2: /* 70 28 */ if (A != 0) goto L_751C;
page_0_L_74F4: /* 90 06 11 */ DPTR = 0x0611;
page_0_L_74F7: /* 7F EF */ R7 = 0xEF;
page_0_L_74F9: /* 7E 79 */ R6 = 0x79;
page_0_L_74FB: /* 74 01 */ A = 0x01;
page_0_L_74FD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_74FE: /* A3 */ DPTR++;
page_0_L_74FF: /* 23 */ A = rotate_left(A);
page_0_L_7500: /* DF */ if (--R7 != 0) goto L_7501;
page_0_L_7501: /* FB */ R3 = A;
page_0_L_7502: /* DE */ if (--R6 != 0) goto L_7503;
page_0_L_7503: /* F9 */ R1 = A;
page_0_L_7504: /* 90 06 11 */ DPTR = 0x0611;
page_0_L_7507: /* 7F EF */ R7 = 0xEF;
page_0_L_7509: /* 7E 79 */ R6 = 0x79;
page_0_L_750B: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_750E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_750F: /* B5 F0 0A */ if (A != B) goto L_751C;
page_0_L_7512: /* 23 */ A = rotate_left(A);
page_0_L_7513: /* F5 F0 */ B = A;
page_0_L_7515: /* A3 */ DPTR++;
page_0_L_7516: /* DF */ if (--R7 != 0) goto L_7517;
page_0_L_7517: /* F6 */ write_xdata(R0, A);
page_0_L_7518: /* DE */ if (--R6 != 0) goto L_7519;
page_0_L_7519: /* F4 */ A = ~A;
page_0_L_751A: /* E4 */ A = 0;
page_0_L_751B: /* 22 */ return;
page_0_L_751C: /* 74 FF */ A = 0xFF;
page_0_L_751E: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x751F: external_memory_pattern_writer */
page_0_L_751F: /* CF */ exchange(A, R7);
page_0_L_7520: /* 60 01 */ if (A == 0) goto L_7523;
page_0_L_7522: /* 0E */ R6 += 1;
page_0_L_7523: /* CF */ exchange(A, R7);
page_0_L_7524: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_7525: /* A3 */ DPTR++;
page_0_L_7526: /* DF */ if (--R7 != 0) goto L_7527;
page_0_L_7527: /* FC */ R4 = A;
page_0_L_7528: /* DE */ if (--R6 != 0) goto L_7529;
page_0_L_7529: /* FA */ R2 = A;
page_0_L_752A: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x752B: external_memory_pattern_verifier */
page_0_L_752B: /* CF */ exchange(A, R7);
page_0_L_752C: /* 60 01 */ if (A == 0) goto L_752F;
page_0_L_752E: /* 0E */ R6 += 1;
page_0_L_752F: /* CF */ exchange(A, R7);
page_0_L_7530: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_7531: /* B5 05 07 */ if (A != iram_0x05) goto L_753B;
page_0_L_7534: /* A3 */ DPTR++;
page_0_L_7535: /* DF */ if (--R7 != 0) goto L_7536;
page_0_L_7536: /* F9 */ R1 = A;
page_0_L_7537: /* DE */ if (--R6 != 0) goto L_7538;
page_0_L_7538: /* F7 */ write_xdata(R1, A);
page_0_L_7539: /* E4 */ A = 0;
page_0_L_753A: /* 22 */ return;
page_0_L_753B: /* 74 FF */ A = 0xFF;
page_0_L_753D: /* 22 */ return;
page_0_L_753E: /* 02 6C 13 */ goto L_6C13; // long jump
page_0_L_7541: /* E4 */ A = 0;
page_0_L_7542: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_7543: /* A3 */ DPTR++;
page_0_L_7544: /* F8 */ R0 = A;
page_0_L_7545: /* E4 */ A = 0;
page_0_L_7546: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_7547: /* A3 */ DPTR++;
page_0_L_7548: /* 40 03 */ if (carry) goto L_754D;
page_0_L_754A: /* F6 */ write_xdata(R0, A);
page_0_L_754B: /* 80 01 */ goto L_754E; // short jump
page_0_L_754D: /* F2 */ write_xdata(R0, A);
page_0_L_754E: /* 08 */ R0 += 1;
page_0_L_754F: /* DF */ if (--R7 != 0) goto L_7550;
page_0_L_7550: /* F4 */ A = ~A;
page_0_L_7551: /* 80 29 */ goto L_757C; // short jump
page_0_L_7553: /* E4 */ A = 0;
page_0_L_7554: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_7555: /* A3 */ DPTR++;
page_0_L_7556: /* F8 */ R0 = A;
page_0_L_7557: /* 54 07 */ A &= 0x07;
page_0_L_7559: /* 24 0C */ A += 0x0C;
page_0_L_755B: /* C8 */ exchange(A, R0);
page_0_L_755C: /* C3 */ carry = 0;
page_0_L_755D: /* 33 */ A = rotate_left_through_carry(A);
page_0_L_755E: /* C4 */ A = swap_nibbles(A);
page_0_L_755F: /* 54 0F */ A &= 0x0F;
page_0_L_7561: /* 44 20 */ A |= 0x20;
page_0_L_7563: /* C8 */ exchange(A, R0);
page_0_L_7564: /* 83 */ A = read_code_byte(A + DPTR); // table lookup
page_0_L_7565: /* 40 04 */ if (carry) goto L_756B;
page_0_L_7567: /* F4 */ A = ~A;
page_0_L_7568: /* 56 */ A &= @R0;
page_0_L_7569: /* 80 01 */ goto L_756C; // short jump
page_0_L_756B: /* 46 */ A |= @R0;
page_0_L_756C: /* F6 */ write_xdata(R0, A);
page_0_L_756D: /* DF */ if (--R7 != 0) goto L_756E;
page_0_L_756E: /* E4 */ A = 0;
page_0_L_756F: /* 80 0B */ goto L_757C; // short jump
page_0_L_7579: /* 90 51 F0 */ DPTR = 0x51F0;
page_0_L_757C: /* E4 */ A = 0;
page_0_L_757D: /* 7E 01 */ R6 = 0x01;
page_0_L_757F: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_7580: /* 60 BC */ if (A == 0) goto L_753E;
page_0_L_7582: /* A3 */ DPTR++;
page_0_L_7583: /* FF */ R7 = A;
page_0_L_7584: /* 54 3F */ A &= 0x3F;
page_0_L_7586: /* 30 E5 */ if_clear(bit_0xE5, L_7588);
page_0_L_7588: /* 09 */ R1 += 1;
page_0_L_7589: /* 54 1F */ A &= 0x1F;
page_0_L_758B: /* FE */ R6 = A;
page_0_L_758C: /* E4 */ A = 0;
page_0_L_758D: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_758E: /* A3 */ DPTR++;
page_0_L_758F: /* 60 01 */ if (A == 0) goto L_7592;
page_0_L_7591: /* 0E */ R6 += 1;
page_0_L_7592: /* CF */ exchange(A, R7);
page_0_L_7593: /* 54 C0 */ A &= 0xC0;
page_0_L_7595: /* 25 E0 */ A += ACC;
page_0_L_7597: /* 60 A8 */ if (A == 0) goto L_7541;
page_0_L_7599: /* 40 B8 */ if (carry) goto L_7553;
page_0_L_759B: /* E4 */ A = 0;
page_0_L_759C: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_759D: /* A3 */ DPTR++;
page_0_L_759E: /* FA */ R2 = A;
page_0_L_759F: /* E4 */ A = 0;
page_0_L_75A0: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_75A1: /* A3 */ DPTR++;
page_0_L_75A2: /* F8 */ R0 = A;
page_0_L_75A3: /* E4 */ A = 0;
page_0_L_75A4: /* 93 */ A = read_code_byte(A + DPTR);
page_0_L_75A5: /* A3 */ DPTR++;
page_0_L_75A6: /* C8 */ exchange(A, R0);
page_0_L_75A7: /* C5 82 */ exchange(A, DPL);
page_0_L_75A9: /* C8 */ exchange(A, R0);
page_0_L_75AA: /* CA */ exchange(A, R2);
page_0_L_75AB: /* C5 83 */ exchange(A, DPH);
page_0_L_75AD: /* CA */ exchange(A, R2);
page_0_L_75AE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_75AF: /* A3 */ DPTR++;
page_0_L_75B0: /* C8 */ exchange(A, R0);
page_0_L_75B1: /* C5 82 */ exchange(A, DPL);
page_0_L_75B3: /* C8 */ exchange(A, R0);
page_0_L_75B4: /* CA */ exchange(A, R2);
page_0_L_75B5: /* C5 83 */ exchange(A, DPH);
page_0_L_75B7: /* CA */ exchange(A, R2);
page_0_L_75B8: /* DF */ if (--R7 != 0) goto L_75B9;
page_0_L_75B9: /* E9 */ A = R1;
page_0_L_75BA: /* DE */ if (--R6 != 0) goto L_75BB;
page_0_L_75BB: /* E7 */ A = read_xdata(R1);
page_0_L_75BC: /* 80 BE */ goto L_757C; // short jump

/* VERIFIED FUNCTION page 0 0x7680: display_bus_timer1_initialization */
page_0_L_7680: /* E4 */ A = 0;
page_0_L_7681: /* F5 4F */ iram_0x4F = A;
page_0_L_7683: /* F5 4E */ iram_0x4E = A;
page_0_L_7685: /* 90 F8 00 */ DPTR = 0xF800;
page_0_L_7688: /* 74 0F */ A = 0x0F;
page_0_L_768A: /* F5 25 */ iram_0x25 = A;
page_0_L_768C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_768D: /* 75 8B C0 */ TL1 = 0xC0; // initialize SFR
page_0_L_7690: /* 75 8D FA */ TH1 = 0xFA; // initialize SFR
page_0_L_7693: /* 43 89 10 */ TMOD |= 0x10;
page_0_L_7696: /* D2 8E */ set_bit(0x8E);
page_0_L_7698: /* D2 AB */ set_bit(0xAB);
page_0_L_769A: /* D2 AF */ set_bit(0xAF);
page_0_L_769C: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x78A4: conditional_xdata_byte_read */
page_0_L_78A4: /* BB 02 06 */ if (R3 != 0x02) goto L_78AD;
page_0_L_78A7: /* 89 82 */ DPL = R1;
page_0_L_78A9: /* 8A 83 */ DPH = R2;
page_0_L_78AB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_78AC: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x79C5: xdata_neighbor_addition */
page_0_L_79C5: /* C5 F0 */ exchange(A, B);
page_0_L_79C7: /* F8 */ R0 = A;
page_0_L_79C8: /* A3 */ DPTR++;
page_0_L_79C9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_79CA: /* 28 */ A += R0;
page_0_L_79CB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_79CC: /* C5 F0 */ exchange(A, B);
page_0_L_79CE: /* F8 */ R0 = A;
page_0_L_79CF: /* E5 82 */ A = DPL;
page_0_L_79D1: /* 15 82 */ DPL--;
page_0_L_79D3: /* 70 02 */ if (A != 0) goto L_79D7;
page_0_L_79D5: /* 15 83 */ DPH--;
page_0_L_79D7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_79D8: /* 38 */ A += R0 + carry;
page_0_L_79D9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_79DA: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x79DB: xdata_adjacent_accumulation */
page_0_L_79DB: /* A3 */ DPTR++;
page_0_L_79DC: /* F8 */ R0 = A;
page_0_L_79DD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_79DE: /* C5 F0 */ exchange(A, B);
page_0_L_79E0: /* 25 F0 */ A += B;
page_0_L_79E2: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_79E3: /* E5 82 */ A = DPL;
page_0_L_79E5: /* 15 82 */ DPL--;
page_0_L_79E7: /* 70 02 */ if (A != 0) goto L_79EB;
page_0_L_79E9: /* 15 83 */ DPH--;
page_0_L_79EB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_79EC: /* C8 */ exchange(A, R0);
page_0_L_79ED: /* 38 */ A += R0 + carry;
page_0_L_79EE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_79EF: /* E8 */ A = R0;
page_0_L_79F0: /* 22 */ return;

/* VERIFIED FUNCTION page 0 0x7D5D: peripheral_three_byte_command_writer */
page_0_L_7D5D: /* 90 EE 2A */ DPTR = 0xEE2A;
page_0_L_7D60: /* EB */ A = R3;
page_0_L_7D61: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_7D62: /* A3 */ DPTR++;
page_0_L_7D63: /* EA */ A = R2;
page_0_L_7D64: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_7D65: /* A3 */ DPTR++;
page_0_L_7D66: /* E9 */ A = R1;
page_0_L_7D67: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_7D68: /* 90 EE 2D */ DPTR = 0xEE2D;
page_0_L_7D6B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_7D6C: /* FB */ R3 = A;
page_0_L_7D6D: /* A3 */ DPTR++;
page_0_L_7D6E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_7D6F: /* FA */ R2 = A;
page_0_L_7D70: /* A3 */ DPTR++;
page_0_L_7D71: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_7D72: /* F9 */ R1 = A;
page_0_L_7D73: /* 12 78 A4 */ call sub_78A4();
page_0_L_7D76: /* FE */ R6 = A;
page_0_L_7D77: /* 90 EE 2A */ DPTR = 0xEE2A;
page_0_L_7D7A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_7D7B: /* FB */ R3 = A;
page_0_L_7D7C: /* A3 */ DPTR++;
page_0_L_7D7D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_7D7E: /* FA */ R2 = A;
page_0_L_7D7F: /* A3 */ DPTR++;
page_0_L_7D80: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_7D81: /* F9 */ R1 = A;
page_0_L_7D82: /* 12 78 A4 */ call sub_78A4();
page_0_L_7D85: /* FD */ R5 = A;
page_0_L_7D86: /* 6E */ A ^= R6;
page_0_L_7D87: /* 70 2A */ if (A != 0) goto L_7DB3;
page_0_L_7D89: /* ED */ A = R5;
page_0_L_7D8A: /* 60 0E */ if (A == 0) goto L_7D9A;
page_0_L_7D8C: /* 90 EE 30 */ DPTR = 0xEE30;
page_0_L_7D8F: /* 74 FF */ A = 0xFF;
page_0_L_7D91: /* F5 F0 */ B = A;
page_0_L_7D93: /* 12 79 C5 */ call sub_79C5();
page_0_L_7D96: /* 45 F0 */ A |= B;
page_0_L_7D98: /* 70 03 */ if (A != 0) goto L_7D9D;
page_0_L_7D9A: /* 7F 00 */ R7 = 0x00;
page_0_L_7D9C: /* 22 */ return;
page_0_L_7D9D: /* 90 EE 2B */ DPTR = 0xEE2B;
page_0_L_7DA0: /* E4 */ A = 0;
page_0_L_7DA1: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_7DA4: /* 12 79 C5 */ call sub_79C5();
page_0_L_7DA7: /* 90 EE 2E */ DPTR = 0xEE2E;
page_0_L_7DAA: /* E4 */ A = 0;
page_0_L_7DAB: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_0_L_7DAE: /* 12 79 C5 */ call sub_79C5();
page_0_L_7DB1: /* 80 B5 */ goto L_7D68; // short jump
page_0_L_7DB3: /* D3 */ carry = 1;
page_0_L_7DB4: /* EE */ A = R6;
page_0_L_7DB5: /* 64 80 */ A ^= 0x80;
page_0_L_7DB7: /* F8 */ R0 = A;
page_0_L_7DB8: /* ED */ A = R5;
page_0_L_7DB9: /* 64 80 */ A ^= 0x80;
page_0_L_7DBB: /* 98 */ A -= R0 + carry;
page_0_L_7DBC: /* 40 03 */ if (carry) goto L_7DC1;
page_0_L_7DBE: /* 7F 01 */ R7 = 0x01;
page_0_L_7DC0: /* 22 */ return;
page_0_L_7DC1: /* 7F FF */ R7 = 0xFF;
page_0_L_7DC3: /* 22 */ return;
page_0_L_D2E7: /* 0A */ R2 += 1;
page_0_L_D2E8: /* 12 16 D3 */ call sub_16D3();
page_0_L_D2EB: /* E4 */ A = 0;
page_0_L_D2EC: /* FF */ R7 = A;
page_0_L_D2ED: /* FD */ R5 = A;
page_0_L_D2EE: /* FC */ R4 = A;
page_0_L_D2EF: /* 12 F5 2F */ call sub_F52F();
page_0_L_D2F2: /* 90 EE 24 */ DPTR = 0xEE24;
page_0_L_D2F5: /* 74 01 */ A = 0x01;
page_0_L_D2F7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_D2F8: /* 90 EE 5B */ DPTR = 0xEE5B;
page_0_L_D2FB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_D2FC: /* 90 EE 5B */ DPTR = 0xEE5B;
page_0_L_D2FF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_D300: /* FF */ R7 = A;
page_0_L_D301: /* D3 */ carry = 1;
page_0_L_D302: /* 94 09 */ A = A - 0x09 - carry;
page_0_L_D304: /* 50 26 */ if (!carry) goto L_D32C;
page_0_L_D306: /* 90 EE 25 */ DPTR = 0xEE25;
page_0_L_D309: /* EF */ A = R7;
page_0_L_D30A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_D30B: /* 7F 02 */ R7 = 0x02;
page_0_L_D30D: /* 7C EE */ R4 = 0xEE;
page_0_L_D30F: /* 7D 24 */ R5 = 0x24;
page_0_L_D311: /* 12 F5 2F */ call sub_F52F();
page_0_L_D314: /* 90 EE 27 */ DPTR = 0xEE27;
page_0_L_D317: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_D318: /* 44 08 */ A |= 0x08;
page_0_L_D31A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_D31B: /* 7F 03 */ R7 = 0x03;
page_0_L_D31D: /* 7C EE */ R4 = 0xEE;
page_0_L_D31F: /* 7D 24 */ R5 = 0x24;
page_0_L_D321: /* 12 F5 2F */ call sub_F52F();
page_0_L_D324: /* 90 EE 5B */ DPTR = 0xEE5B;
page_0_L_D327: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_0_L_D328: /* 04 */ A++;
page_0_L_D329: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_0_L_D32A: /* 80 D0 */ goto L_D2FC; // short jump
page_0_L_D32C: /* 7F 00 */ R7 = 0x00;
page_0_L_D32E: /* 22 */ return;

/* FUNCTION page 0 0xF52F: recovered_firmware_routine */
page_0_L_F52F: /* 8F 60 */ iram_0x60 = R7;
page_0_L_F531: /* 8C 61 */ iram_0x61 = R4;
page_0_L_F533: /* 8D 62 */ iram_0x62 = R5;
page_0_L_F535: /* E4 */ A = 0;
page_0_L_F536: /* F5 63 */ iram_0x63 = A;
page_0_L_F538: /* EF */ A = R7;
page_0_L_F539: /* B4 09 00 */ if (A != 0x09) goto L_F53C;
page_0_L_F53C: /* 40 03 */ if (carry) goto L_F541;
page_0_L_F53E: /* 02 F5 D2 */ goto L_F5D2; // long jump
page_0_L_F541: /* 90 F5 48 */ DPTR = 0xF548;
page_0_L_F544: /* F8 */ R0 = A;
page_0_L_F545: /* 28 */ A += R0;
page_0_L_F546: /* 28 */ A += R0;
page_0_L_F547: /* 73 */ goto code_read(A + DPTR);
page_0_L_F5D2: /* 7F 16 */ R7 = 0x16;
page_0_L_F5D4: /* E4 */ A = 0;
page_0_L_F5D5: /* FD */ R5 = A;
page_0_L_F5D6: /* E5 60 */ A = iram_0x60;
page_0_L_F5D8: /* FB */ R3 = A;
page_0_L_F5D9: /* 7A 00 */ R2 = 0x00;
page_0_L_F5DB: /* 12 67 76 */ call sub_6776();
page_0_L_F5DE: /* AF 63 */ R7 = iram_0x63;
page_0_L_F5E0: /* 22 */ return;
page_1_L_011C: /* E4 */ A = 0;
page_1_L_011D: /* 90 19 B5 */ DPTR = 0x19B5;
page_1_L_0120: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_0121: /* C2 E7 */ clear_bit(0xE7);
page_1_L_0123: /* B4 31 03 */ if (A != 0x31) goto L_0129;
page_1_L_0126: /* 02 81 2C */ goto L_812C; // long jump
page_1_L_0129: /* 02 81 F0 */ goto L_81F0; // long jump
page_1_L_0563: /* 73 */ goto code_read(A + DPTR);
page_1_L_0802: /* 95 2A */ A = A - iram_0x2A - carry;
page_1_L_0804: /* 05 00 */ iram_0x00++;
page_1_L_0806: /* 05 81 */ SP++;
page_1_L_0808: /* 96 */ A -= @R0 + carry;
page_1_L_0809: /* 2E */ A += R6;
page_1_L_080A: /* 01 */ goto L_0800; // AJMP
page_1_L_0812: /* 00 */ /* idle padding / synchronization */
page_1_L_0813: /* 05 01 */ iram_0x01++;
page_1_L_0814: /* 01 */ goto L_0800; // AJMP
page_1_L_0815: /* 06 */ @R0 += 1;
page_1_L_0816: /* 05 02 */ iram_0x02++;
page_1_L_0818: /* 0D */ R5 += 1;
page_1_L_0819: /* 06 */ @R0 += 1;
page_1_L_081A: /* 06 */ @R0 += 1;
page_1_L_081B: /* 19 */ R1 -= 1;
page_1_L_081C: /* 02 01 1C */ goto L_011C; // long jump

/* VERIFIED FUNCTION page 1 0x09AA: banked_service_vector_1236 */
page_1_L_09AA: /* 02 12 36 */ goto L_1236; // long jump

/* FUNCTION page 1 0x09ED: recovered_firmware_routine */
page_1_L_09ED: /* 40 00 */ if (carry) goto L_09EF;
page_1_L_09EF: /* 04 */ A++;
page_1_L_09F0: /* 00 */ /* idle padding / synchronization */
page_1_L_09F1: /* 96 */ A -= @R0 + carry;
page_1_L_09F2: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_09F3: /* 81 F3 */ goto L_0CF3; // AJMP

/* VERIFIED FUNCTION page 1 0x0A5E: bank1_common_code_entry_vector */
page_1_L_0A5E: /* 00 */ /* idle padding / synchronization */
page_1_L_0A5F: /* 00 */ /* idle padding / synchronization */
page_1_L_0A60: /* 01 */ goto L_0800; // AJMP
page_1_L_0CF3: /* 60 40 */ if (A == 0) goto L_0D35;
page_1_L_0CF5: /* 00 */ /* idle padding / synchronization */
page_1_L_0CF6: /* 00 */ /* idle padding / synchronization */
page_1_L_0CF7: /* 01 */ goto L_0800; // AJMP
page_1_L_0D35: /* FF */ R7 = A;
page_1_L_0D36: /* FF */ R7 = A;
page_1_L_0D37: /* FF */ R7 = A;
page_1_L_0D38: /* 01 */ goto L_0800; // AJMP

/* VERIFIED FUNCTION page 1 0x0DDD: bank1_interrupt_return_vector */
page_1_L_0DDD: /* 32 */ return_from_interrupt();
page_1_L_1000: /* 00 */ /* idle padding / synchronization */
page_1_L_1001: /* 00 */ /* idle padding / synchronization */
page_1_L_1002: /* 00 */ /* idle padding / synchronization */
page_1_L_1003: /* 00 */ /* idle padding / synchronization */
page_1_L_1004: /* FF */ R7 = A;
page_1_L_1005: /* FF */ R7 = A;
page_1_L_1006: /* 00 */ /* idle padding / synchronization */
page_1_L_1007: /* 00 */ /* idle padding / synchronization */
page_1_L_1008: /* 00 */ /* idle padding / synchronization */
page_1_L_1009: /* 00 */ /* idle padding / synchronization */
page_1_L_100A: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_100B: /* 7C 32 */ R4 = 0x32;
page_1_L_100D: /* 00 */ /* idle padding / synchronization */
page_1_L_100E: /* 00 */ /* idle padding / synchronization */
page_1_L_100F: /* 00 */ /* idle padding / synchronization */
page_1_L_1010: /* 00 */ /* idle padding / synchronization */
page_1_L_1011: /* FF */ R7 = A;
page_1_L_1012: /* FF */ R7 = A;
page_1_L_1013: /* 00 */ /* idle padding / synchronization */
page_1_L_1014: /* 00 */ /* idle padding / synchronization */
page_1_L_1015: /* 00 */ /* idle padding / synchronization */
page_1_L_1016: /* 00 */ /* idle padding / synchronization */
page_1_L_1017: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_1018: /* 7C 32 */ R4 = 0x32;
page_1_L_1019: /* 32 */ return_from_interrupt();
page_1_L_101A: /* 00 */ /* idle padding / synchronization */
page_1_L_101B: /* 00 */ /* idle padding / synchronization */
page_1_L_101C: /* 00 */ /* idle padding / synchronization */
page_1_L_101D: /* 00 */ /* idle padding / synchronization */
page_1_L_101E: /* FF */ R7 = A;
page_1_L_101F: /* FF */ R7 = A;
page_1_L_1020: /* 00 */ /* idle padding / synchronization */
page_1_L_1021: /* 00 */ /* idle padding / synchronization */
page_1_L_1022: /* 00 */ /* idle padding / synchronization */
page_1_L_1023: /* 00 */ /* idle padding / synchronization */
page_1_L_1024: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_1025: /* 7C 32 */ R4 = 0x32;
page_1_L_1027: /* 00 */ /* idle padding / synchronization */
page_1_L_1028: /* 00 */ /* idle padding / synchronization */
page_1_L_1029: /* 00 */ /* idle padding / synchronization */
page_1_L_102A: /* 00 */ /* idle padding / synchronization */
page_1_L_102B: /* FF */ R7 = A;
page_1_L_102C: /* FF */ R7 = A;
page_1_L_102D: /* 00 */ /* idle padding / synchronization */
page_1_L_102E: /* 00 */ /* idle padding / synchronization */
page_1_L_102F: /* 00 */ /* idle padding / synchronization */
page_1_L_1030: /* 00 */ /* idle padding / synchronization */
page_1_L_1031: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_1032: /* 7C 63 */ R4 = 0x63;
page_1_L_1034: /* FF */ R7 = A;
page_1_L_1035: /* FF */ R7 = A;
page_1_L_1036: /* FF */ R7 = A;
page_1_L_1037: /* 09 */ R1 += 1;
page_1_L_1038: /* FF */ R7 = A;
page_1_L_1039: /* FF */ R7 = A;
page_1_L_103A: /* 00 */ /* idle padding / synchronization */
page_1_L_103B: /* 00 */ /* idle padding / synchronization */
page_1_L_103C: /* 00 */ /* idle padding / synchronization */
page_1_L_103D: /* 00 */ /* idle padding / synchronization */
page_1_L_103E: /* 14 */ A--;
page_1_L_103F: /* EE */ A = R6;
page_1_L_1040: /* 63 FF FF */ A = swap_nibbles(A);
page_1_L_1043: /* FF */ R7 = A;
page_1_L_1044: /* 03 */ A = rotate_right(A);
page_1_L_1045: /* FF */ R7 = A;
page_1_L_1046: /* FF */ R7 = A;
page_1_L_1047: /* 00 */ /* idle padding / synchronization */
page_1_L_1048: /* 00 */ /* idle padding / synchronization */
page_1_L_1049: /* 00 */ /* idle padding / synchronization */
page_1_L_104A: /* 00 */ /* idle padding / synchronization */
page_1_L_104B: /* 14 */ A--;
page_1_L_104C: /* F3 */ write_xdata(R1, A);
page_1_L_104D: /* 32 */ return_from_interrupt();
page_1_L_10A2: /* 00 */ /* idle padding / synchronization */
page_1_L_10A3: /* 00 */ /* idle padding / synchronization */
page_1_L_10A4: /* 00 */ /* idle padding / synchronization */
page_1_L_10A5: /* 00 */ /* idle padding / synchronization */
page_1_L_10A6: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_10A7: /* 7C 32 */ R4 = 0x32;
page_1_L_10A9: /* 00 */ /* idle padding / synchronization */
page_1_L_10AA: /* 00 */ /* idle padding / synchronization */
page_1_L_10AB: /* 00 */ /* idle padding / synchronization */
page_1_L_10AC: /* 00 */ /* idle padding / synchronization */
page_1_L_10AD: /* FF */ R7 = A;
page_1_L_10AE: /* FF */ R7 = A;
page_1_L_10AF: /* 00 */ /* idle padding / synchronization */
page_1_L_10B0: /* 00 */ /* idle padding / synchronization */
page_1_L_10B1: /* 00 */ /* idle padding / synchronization */
page_1_L_10B2: /* 00 */ /* idle padding / synchronization */
page_1_L_10B3: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_10B4: /* 7C 32 */ R4 = 0x32;
page_1_L_10B6: /* 00 */ /* idle padding / synchronization */
page_1_L_10B7: /* 00 */ /* idle padding / synchronization */
page_1_L_10B8: /* 00 */ /* idle padding / synchronization */
page_1_L_10B9: /* 00 */ /* idle padding / synchronization */
page_1_L_10BA: /* FF */ R7 = A;
page_1_L_10BB: /* FF */ R7 = A;
page_1_L_10BC: /* 00 */ /* idle padding / synchronization */
page_1_L_10BD: /* 00 */ /* idle padding / synchronization */
page_1_L_10BE: /* 00 */ /* idle padding / synchronization */
page_1_L_10BF: /* 00 */ /* idle padding / synchronization */
page_1_L_10C0: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_10C1: /* 7C 32 */ R4 = 0x32;
page_1_L_10C3: /* 00 */ /* idle padding / synchronization */
page_1_L_10C4: /* 00 */ /* idle padding / synchronization */
page_1_L_10C5: /* 00 */ /* idle padding / synchronization */
page_1_L_10C6: /* 00 */ /* idle padding / synchronization */
page_1_L_10C7: /* FF */ R7 = A;
page_1_L_10C8: /* FF */ R7 = A;
page_1_L_10C9: /* 00 */ /* idle padding / synchronization */
page_1_L_10CA: /* 00 */ /* idle padding / synchronization */
page_1_L_10CB: /* 00 */ /* idle padding / synchronization */
page_1_L_10CC: /* 00 */ /* idle padding / synchronization */
page_1_L_10CD: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_10CE: /* 7C 32 */ R4 = 0x32;
page_1_L_10D0: /* 00 */ /* idle padding / synchronization */
page_1_L_10D1: /* 00 */ /* idle padding / synchronization */
page_1_L_10D2: /* 00 */ /* idle padding / synchronization */
page_1_L_10D3: /* 00 */ /* idle padding / synchronization */
page_1_L_10D4: /* FF */ R7 = A;
page_1_L_10D5: /* FF */ R7 = A;
page_1_L_10D6: /* 00 */ /* idle padding / synchronization */
page_1_L_10D7: /* 00 */ /* idle padding / synchronization */
page_1_L_10D8: /* 00 */ /* idle padding / synchronization */
page_1_L_10D9: /* 00 */ /* idle padding / synchronization */
page_1_L_10DA: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_10DB: /* 7C 32 */ R4 = 0x32;
page_1_L_10DD: /* 00 */ /* idle padding / synchronization */
page_1_L_10DE: /* 00 */ /* idle padding / synchronization */
page_1_L_10DF: /* 00 */ /* idle padding / synchronization */
page_1_L_10E0: /* 00 */ /* idle padding / synchronization */
page_1_L_10E1: /* FF */ R7 = A;
page_1_L_10E2: /* FF */ R7 = A;
page_1_L_10E3: /* 00 */ /* idle padding / synchronization */
page_1_L_10E4: /* 00 */ /* idle padding / synchronization */
page_1_L_10E5: /* 00 */ /* idle padding / synchronization */
page_1_L_10E6: /* 00 */ /* idle padding / synchronization */
page_1_L_10E7: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_10E8: /* 7C 32 */ R4 = 0x32;
page_1_L_10EA: /* 00 */ /* idle padding / synchronization */
page_1_L_10EB: /* 00 */ /* idle padding / synchronization */
page_1_L_10EC: /* 00 */ /* idle padding / synchronization */
page_1_L_10ED: /* 00 */ /* idle padding / synchronization */
page_1_L_10EE: /* FF */ R7 = A;
page_1_L_10EF: /* FF */ R7 = A;
page_1_L_10F0: /* 00 */ /* idle padding / synchronization */
page_1_L_10F1: /* 00 */ /* idle padding / synchronization */
page_1_L_10F2: /* 00 */ /* idle padding / synchronization */
page_1_L_10F3: /* 00 */ /* idle padding / synchronization */
page_1_L_10F4: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_10F5: /* 7C 32 */ R4 = 0x32;
page_1_L_10F7: /* 00 */ /* idle padding / synchronization */
page_1_L_10F8: /* 00 */ /* idle padding / synchronization */
page_1_L_10F9: /* 00 */ /* idle padding / synchronization */
page_1_L_10FA: /* 00 */ /* idle padding / synchronization */
page_1_L_10FB: /* FF */ R7 = A;
page_1_L_10FC: /* FF */ R7 = A;
page_1_L_10FD: /* 00 */ /* idle padding / synchronization */
page_1_L_10FE: /* 00 */ /* idle padding / synchronization */
page_1_L_10FF: /* 00 */ /* idle padding / synchronization */
page_1_L_1100: /* 00 */ /* idle padding / synchronization */
page_1_L_1101: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_1102: /* 7C E1 */ R4 = 0xE1;
page_1_L_1104: /* FF */ R7 = A;
page_1_L_1105: /* FF */ R7 = A;

/* FUNCTION page 1 0x1106: recovered_firmware_routine */
page_1_L_1106: /* FF */ R7 = A;
page_1_L_1107: /* 05 6A */ iram_0x6A++;
page_1_L_1109: /* 59 */ A &= R1;
page_1_L_110A: /* 00 */ /* idle padding / synchronization */

/* FUNCTION page 1 0x110B: recovered_firmware_routine */
page_1_L_110B: /* 00 */ /* idle padding / synchronization */
page_1_L_110C: /* 00 */ /* idle padding / synchronization */
page_1_L_110D: /* 00 */ /* idle padding / synchronization */
page_1_L_110E: /* 14 */ A--;
page_1_L_110F: /* F8 */ R0 = A;
page_1_L_1110: /* 03 */ A = rotate_right(A);
page_1_L_1111: /* 04 */ A++;
page_1_L_1112: /* 08 */ R0 += 1;
page_1_L_1113: /* 0F */ R7 += 1;
page_1_L_1114: /* 10 1D */ if_set_and_clear(bit_0x1D, L_1116);
page_1_L_1116: /* 20 28 */ if_set(bit_0x28, L_1118);
page_1_L_1118: /* 8A AE */ sfr_0xAE = R2;
page_1_L_111A: /* 70 FF */ if (A != 0) goto L_111B;
page_1_L_111B: /* FF */ R7 = A;
page_1_L_111C: /* FF */ R7 = A;
page_1_L_111D: /* FF */ R7 = A;
page_1_L_111E: /* 20 00 */ if_set(bit_0x00, L_1120);
page_1_L_1120: /* 00 */ /* idle padding / synchronization */
page_1_L_1121: /* 00 */ /* idle padding / synchronization */
page_1_L_1122: /* 00 */ /* idle padding / synchronization */
page_1_L_1123: /* FF */ R7 = A;
page_1_L_1124: /* FF */ R7 = A;
page_1_L_1125: /* 00 */ /* idle padding / synchronization */
page_1_L_1126: /* 00 */ /* idle padding / synchronization */
page_1_L_1127: /* 70 FF */ if (A != 0) goto L_1128;
page_1_L_1128: /* FF */ R7 = A;
page_1_L_1129: /* FF */ R7 = A;
page_1_L_112A: /* FF */ R7 = A;
page_1_L_112B: /* 20 00 */ if_set(bit_0x00, L_112D);
page_1_L_112D: /* 20 00 */ if_set(bit_0x00, L_112F);
page_1_L_112E: /* 00 */ /* idle padding / synchronization */
page_1_L_112F: /* 00 */ /* idle padding / synchronization */
page_1_L_1130: /* FF */ R7 = A;
page_1_L_1131: /* FF */ R7 = A;
page_1_L_1132: /* 00 */ /* idle padding / synchronization */
page_1_L_1133: /* 00 */ /* idle padding / synchronization */
page_1_L_1134: /* 70 FF */ if (A != 0) goto L_1135;
page_1_L_1135: /* FF */ R7 = A;
page_1_L_1136: /* FF */ R7 = A;
page_1_L_1137: /* FF */ R7 = A;
page_1_L_1138: /* 20 00 */ if_set(bit_0x00, L_113A);
page_1_L_113A: /* 40 00 */ if (carry) goto L_113C;
page_1_L_113C: /* 00 */ /* idle padding / synchronization */
page_1_L_113D: /* FF */ R7 = A;
page_1_L_113E: /* FF */ R7 = A;
page_1_L_113F: /* 00 */ /* idle padding / synchronization */
page_1_L_1140: /* 00 */ /* idle padding / synchronization */
page_1_L_1141: /* 70 FF */ if (A != 0) goto L_1142;
page_1_L_1142: /* FF */ R7 = A;
page_1_L_1143: /* FF */ R7 = A;
page_1_L_1144: /* FF */ R7 = A;
page_1_L_1145: /* 20 00 */ if_set(bit_0x00, L_1147);
page_1_L_1147: /* 60 00 */ if (A == 0) goto L_1149;
page_1_L_1149: /* 00 */ /* idle padding / synchronization */
page_1_L_114A: /* FF */ R7 = A;
page_1_L_114B: /* FF */ R7 = A;
page_1_L_114C: /* 00 */ /* idle padding / synchronization */
page_1_L_114D: /* 00 */ /* idle padding / synchronization */
page_1_L_114E: /* 70 FF */ if (A != 0) goto L_114F;
page_1_L_114F: /* FF */ R7 = A;
page_1_L_1150: /* FF */ R7 = A;
page_1_L_1151: /* FF */ R7 = A;
page_1_L_1152: /* 20 00 */ if_set(bit_0x00, L_1154);
page_1_L_1154: /* 80 00 */ goto L_1156; // short jump
page_1_L_1156: /* 00 */ /* idle padding / synchronization */
page_1_L_1157: /* FF */ R7 = A;
page_1_L_1158: /* FF */ R7 = A;
page_1_L_1159: /* 00 */ /* idle padding / synchronization */
page_1_L_115A: /* 00 */ /* idle padding / synchronization */
page_1_L_115B: /* 70 FF */ if (A != 0) goto L_115C;
page_1_L_115C: /* FF */ R7 = A;
page_1_L_115D: /* FF */ R7 = A;
page_1_L_115E: /* FF */ R7 = A;
page_1_L_115F: /* 20 00 */ if_set(bit_0x00, L_1161);
page_1_L_1161: /* A0 00 */ carry |= !bit_0x00;
page_1_L_1163: /* 00 */ /* idle padding / synchronization */
page_1_L_1164: /* FF */ R7 = A;
page_1_L_1165: /* FF */ R7 = A;
page_1_L_1166: /* 00 */ /* idle padding / synchronization */
page_1_L_1167: /* 00 */ /* idle padding / synchronization */
page_1_L_1168: /* 70 FF */ if (A != 0) goto L_1169;
page_1_L_1169: /* FF */ R7 = A;
page_1_L_116A: /* FF */ R7 = A;
page_1_L_116B: /* FF */ R7 = A;
page_1_L_116C: /* 20 00 */ if_set(bit_0x00, L_116E);
page_1_L_116E: /* C0 00 */ push(iram_0x00);
page_1_L_1170: /* 00 */ /* idle padding / synchronization */
page_1_L_1171: /* FF */ R7 = A;
page_1_L_1172: /* FF */ R7 = A;
page_1_L_1173: /* 00 */ /* idle padding / synchronization */

/* FUNCTION page 1 0x1174: recovered_firmware_routine */
page_1_L_1174: /* 00 */ /* idle padding / synchronization */
page_1_L_1175: /* 70 FF */ if (A != 0) goto L_1176;
page_1_L_1176: /* FF */ R7 = A;
page_1_L_1177: /* FF */ R7 = A;
page_1_L_1178: /* FF */ R7 = A;

/* FUNCTION page 1 0x1179: recovered_firmware_routine */
page_1_L_1179: /* 20 00 */ if_set(bit_0x00, L_117B);
page_1_L_117A: /* 00 */ /* idle padding / synchronization */
page_1_L_117B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_117C: /* 00 */ /* idle padding / synchronization */
page_1_L_117D: /* 00 */ /* idle padding / synchronization */

/* FUNCTION page 1 0x117E: recovered_firmware_routine */
page_1_L_117E: /* FF */ R7 = A;
page_1_L_117F: /* FF */ R7 = A;
page_1_L_1180: /* 00 */ /* idle padding / synchronization */
page_1_L_1181: /* 00 */ /* idle padding / synchronization */
page_1_L_1182: /* 70 FF */ if (A != 0) goto L_1183;

/* FUNCTION page 1 0x1183: recovered_firmware_routine */
page_1_L_1183: /* FF */ R7 = A;
page_1_L_1184: /* FF */ R7 = A;
page_1_L_1185: /* FF */ R7 = A;
page_1_L_1186: /* 20 01 */ if_set(bit_0x01, L_1188);

/* FUNCTION page 1 0x1188: recovered_firmware_routine */
page_1_L_1188: /* 00 */ /* idle padding / synchronization */
page_1_L_1189: /* 00 */ /* idle padding / synchronization */
page_1_L_118A: /* 00 */ /* idle padding / synchronization */
page_1_L_118B: /* FF */ R7 = A;
page_1_L_118C: /* FF */ R7 = A;

/* FUNCTION page 1 0x118D: recovered_firmware_routine */
page_1_L_118D: /* 00 */ /* idle padding / synchronization */
page_1_L_118E: /* 00 */ /* idle padding / synchronization */
page_1_L_118F: /* 70 FF */ if (A != 0) goto L_1190;
page_1_L_1190: /* FF */ R7 = A;
page_1_L_1191: /* FF */ R7 = A;

/* FUNCTION page 1 0x1192: recovered_firmware_routine */
page_1_L_1192: /* FF */ R7 = A;
page_1_L_1193: /* 20 01 */ if_set(bit_0x01, L_1195);
page_1_L_1195: /* 20 00 */ if_set(bit_0x00, L_1197);
page_1_L_1196: /* 00 */ /* idle padding / synchronization */

/* FUNCTION page 1 0x1197: recovered_firmware_routine */
page_1_L_1197: /* 00 */ /* idle padding / synchronization */
page_1_L_1198: /* FF */ R7 = A;
page_1_L_1199: /* FF */ R7 = A;
page_1_L_119A: /* 00 */ /* idle padding / synchronization */
page_1_L_119B: /* 00 */ /* idle padding / synchronization */

/* FUNCTION page 1 0x119C: recovered_firmware_routine */
page_1_L_119C: /* 70 FF */ if (A != 0) goto L_119D;
page_1_L_119D: /* FF */ R7 = A;
page_1_L_119E: /* FF */ R7 = A;
page_1_L_119F: /* FF */ R7 = A;
page_1_L_11A0: /* 20 01 */ if_set(bit_0x01, L_11A2);
page_1_L_11A2: /* 40 00 */ if (carry) goto L_11A4;
page_1_L_11A4: /* 00 */ /* idle padding / synchronization */
page_1_L_11A5: /* FF */ R7 = A;

/* FUNCTION page 1 0x11A6: recovered_firmware_routine */
page_1_L_11A6: /* FF */ R7 = A;
page_1_L_11A7: /* 00 */ /* idle padding / synchronization */
page_1_L_11A8: /* 00 */ /* idle padding / synchronization */
page_1_L_11A9: /* 70 FF */ if (A != 0) goto L_11AA;
page_1_L_11AA: /* FF */ R7 = A;

/* FUNCTION page 1 0x11AB: recovered_firmware_routine */
page_1_L_11AB: /* FF */ R7 = A;
page_1_L_11AC: /* FF */ R7 = A;
page_1_L_11AD: /* 20 01 */ if_set(bit_0x01, L_11AF);
page_1_L_11AF: /* 60 00 */ if (A == 0) goto L_11B1;
page_1_L_11B1: /* 00 */ /* idle padding / synchronization */
page_1_L_11B2: /* FF */ R7 = A;
page_1_L_11B3: /* FF */ R7 = A;
page_1_L_11B4: /* 00 */ /* idle padding / synchronization */
page_1_L_11B5: /* 00 */ /* idle padding / synchronization */
page_1_L_11B6: /* 70 FF */ if (A != 0) goto L_11B7;
page_1_L_11B7: /* FF */ R7 = A;
page_1_L_11B8: /* FF */ R7 = A;
page_1_L_11B9: /* FF */ R7 = A;
page_1_L_11BA: /* 20 01 */ if_set(bit_0x01, L_11BC);
page_1_L_11BC: /* 80 00 */ goto L_11BE; // short jump
page_1_L_11BE: /* 00 */ /* idle padding / synchronization */
page_1_L_11BF: /* FF */ R7 = A;
page_1_L_11C0: /* FF */ R7 = A;
page_1_L_11C1: /* 00 */ /* idle padding / synchronization */
page_1_L_11C2: /* 00 */ /* idle padding / synchronization */
page_1_L_11C3: /* 70 FF */ if (A != 0) goto L_11C4;
page_1_L_11C4: /* FF */ R7 = A;
page_1_L_11C5: /* FF */ R7 = A;
page_1_L_11C6: /* FF */ R7 = A;
page_1_L_11C7: /* 20 01 */ if_set(bit_0x01, L_11C9);

/* FUNCTION page 1 0x11C9: recovered_firmware_routine */
page_1_L_11C9: /* A0 00 */ carry |= !bit_0x00;
page_1_L_11CB: /* 00 */ /* idle padding / synchronization */
page_1_L_11CC: /* FF */ R7 = A;
page_1_L_11CD: /* FF */ R7 = A;
page_1_L_11CE: /* 00 */ /* idle padding / synchronization */
page_1_L_11CF: /* 00 */ /* idle padding / synchronization */
page_1_L_11D0: /* 70 FF */ if (A != 0) goto L_11D1;
page_1_L_11D1: /* FF */ R7 = A;
page_1_L_11D2: /* FF */ R7 = A;
page_1_L_11D3: /* FF */ R7 = A;
page_1_L_11D4: /* 20 01 */ if_set(bit_0x01, L_11D6);
page_1_L_11D6: /* C0 00 */ push(iram_0x00);
page_1_L_11D8: /* 00 */ /* idle padding / synchronization */
page_1_L_11D9: /* FF */ R7 = A;
page_1_L_11DA: /* FF */ R7 = A;
page_1_L_11DB: /* 00 */ /* idle padding / synchronization */
page_1_L_11DC: /* 00 */ /* idle padding / synchronization */

/* FUNCTION page 1 0x11DD: recovered_firmware_routine */
page_1_L_11DD: /* 70 FF */ if (A != 0) goto L_11DE;
page_1_L_11DE: /* FF */ R7 = A;
page_1_L_11DF: /* FF */ R7 = A;
page_1_L_11E0: /* FF */ R7 = A;
page_1_L_11E1: /* 20 01 */ if_set(bit_0x01, L_11E3);

/* FUNCTION page 1 0x11E2: recovered_firmware_routine */
page_1_L_11E2: /* 01 */ goto L_1000; // AJMP
page_1_L_11E3: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_11E4: /* 00 */ /* idle padding / synchronization */
page_1_L_11E5: /* 00 */ /* idle padding / synchronization */
page_1_L_11E6: /* FF */ R7 = A;
page_1_L_11E7: /* FF */ R7 = A;
page_1_L_11E8: /* 00 */ /* idle padding / synchronization */
page_1_L_11E9: /* 00 */ /* idle padding / synchronization */
page_1_L_11EA: /* 41 */ goto L_1200; // AJMP

/* FUNCTION page 1 0x1200: recovered_firmware_routine */
page_1_L_1200: /* FF */ R7 = A;
page_1_L_1201: /* FF */ R7 = A;
page_1_L_1202: /* 13 */ A = rotate_right_through_carry(A);

/* FUNCTION page 1 0x1203: recovered_firmware_routine */
page_1_L_1203: /* 90 63 FF */ DPTR = 0x63FF;
page_1_L_1206: /* FF */ R7 = A;
page_1_L_1207: /* FF */ R7 = A;
page_1_L_1208: /* 00 */ /* idle padding / synchronization */
page_1_L_1209: /* FF */ R7 = A;

/* FUNCTION page 1 0x120A: recovered_firmware_routine */
page_1_L_120A: /* FF */ R7 = A;
page_1_L_120B: /* 00 */ /* idle padding / synchronization */
page_1_L_120C: /* 00 */ /* idle padding / synchronization */
page_1_L_120D: /* FF */ R7 = A;
page_1_L_120E: /* FF */ R7 = A;
page_1_L_120F: /* 15 07 */ iram_0x07--;
page_1_L_1211: /* 32 */ return_from_interrupt();
page_1_L_1236: /* 13 */ A = rotate_right_through_carry(A);

/* FUNCTION page 1 0x1237: recovered_firmware_routine */
page_1_L_1237: /* 7C 12 */ R4 = 0x12;
page_1_L_1239: /* FF */ R7 = A;
page_1_L_123A: /* FF */ R7 = A;
page_1_L_123B: /* FF */ R7 = A;

/* FUNCTION page 1 0x123C: recovered_firmware_routine */
page_1_L_123C: /* 01 */ goto L_1000; // AJMP

/* VERIFIED FUNCTION page 1 0x1303: bank1_indirect_xdata_entry_vector */
page_1_L_1303: /* E2 */ A = read_xdata(R0);
page_1_L_1304: /* 01 */ goto L_1000; // AJMP
page_1_L_1403: /* 00 */ /* idle padding / synchronization */
page_1_L_1404: /* FF */ R7 = A;
page_1_L_1405: /* FF */ R7 = A;
page_1_L_1406: /* 00 */ /* idle padding / synchronization */
page_1_L_1407: /* 00 */ /* idle padding / synchronization */
page_1_L_1408: /* 00 */ /* idle padding / synchronization */
page_1_L_1409: /* 05 13 */ iram_0x13++;
page_1_L_140B: /* 8B 41 */ iram_0x41 = R3;
page_1_L_140D: /* 00 */ /* idle padding / synchronization */
page_1_L_140E: /* 00 */ /* idle padding / synchronization */
page_1_L_140F: /* 00 */ /* idle padding / synchronization */
page_1_L_1410: /* 00 */ /* idle padding / synchronization */
page_1_L_1411: /* FF */ R7 = A;
page_1_L_1412: /* FF */ R7 = A;
page_1_L_1413: /* 00 */ /* idle padding / synchronization */
page_1_L_1414: /* 00 */ /* idle padding / synchronization */
page_1_L_1415: /* FF */ R7 = A;
page_1_L_1416: /* FF */ R7 = A;
page_1_L_1417: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_1418: /* 90 32 00 */ DPTR = 0x3200;
page_1_L_141B: /* 00 */ /* idle padding / synchronization */
page_1_L_141C: /* 00 */ /* idle padding / synchronization */
page_1_L_141D: /* 02 FF FF */ goto L_FFFF; // long jump

/* FUNCTION page 1 0x1598: recovered_firmware_routine */
page_1_L_1598: /* 7F 00 */ R7 = 0x00;
page_1_L_159A: /* 00 */ /* idle padding / synchronization */
page_1_L_159B: /* 00 */ /* idle padding / synchronization */
page_1_L_159C: /* 00 */ /* idle padding / synchronization */
page_1_L_159D: /* 15 75 */ iram_0x75--;
page_1_L_159F: /* E1 FF */ goto L_17FF; // AJMP

/* FUNCTION page 1 0x15BB: recovered_firmware_routine */
page_1_L_15BB: /* 01 */ goto L_1000; // AJMP

/* FUNCTION page 1 0x16D3: recovered_firmware_routine */
page_1_L_16D3: /* 03 */ A = rotate_right(A);
page_1_L_16D4: /* 51 */ call sub_1200(); // ACALL
page_1_L_16D5: /* 03 */ A = rotate_right(A);
page_1_L_16D6: /* 53 03 A2 */ iram_0x03 &= 0xA2;
page_1_L_16D9: /* 03 */ A = rotate_right(A);
page_1_L_16DA: /* 54 03 */ A &= 0x03;
page_1_L_16DC: /* 55 03 */ A &= iram_0x03;
page_1_L_16DE: /* 46 */ A |= @R0;
page_1_L_16DF: /* 03 */ A = rotate_right(A);
page_1_L_16E0: /* 58 */ A &= R0;
page_1_L_16E1: /* 03 */ A = rotate_right(A);
page_1_L_16E2: /* 56 */ A &= @R0;
page_1_L_16E3: /* 03 */ A = rotate_right(A);
page_1_L_16E4: /* 57 */ A &= @R1;
page_1_L_16E5: /* 03 */ A = rotate_right(A);
page_1_L_16E6: /* 4F */ A |= R7;
page_1_L_16E7: /* 03 */ A = rotate_right(A);
page_1_L_16E8: /* 71 */ call sub_1300(); // ACALL
page_1_L_16E9: /* 03 */ A = rotate_right(A);
page_1_L_16EA: /* 99 */ A -= R1 + carry;
page_1_L_16EB: /* 03 */ A = rotate_right(A);
page_1_L_16EC: /* 46 */ A |= @R0;
page_1_L_16ED: /* 03 */ A = rotate_right(A);
page_1_L_16EE: /* 46 */ A |= @R0;
page_1_L_16EF: /* 03 */ A = rotate_right(A);
page_1_L_16F0: /* 4D */ A |= R5;
page_1_L_16F1: /* 03 */ A = rotate_right(A);
page_1_L_16F2: /* 5A */ A &= R2;
page_1_L_16F3: /* 03 */ A = rotate_right(A);
page_1_L_16F4: /* 5B */ A &= R3;
page_1_L_16F5: /* 03 */ A = rotate_right(A);
page_1_L_16F6: /* 5C */ A &= R4;
page_1_L_16F7: /* 03 */ A = rotate_right(A);
page_1_L_16F8: /* 80 03 */ goto L_16FD; // short jump
page_1_L_16FD: /* 03 */ A = rotate_right(A);
page_1_L_16FE: /* 96 */ A -= @R0 + carry;
page_1_L_16FF: /* 03 */ A = rotate_right(A);
page_1_L_1700: /* 81 03 */ goto L_1403; // AJMP
page_1_L_17FF: /* 03 */ A = rotate_right(A);
page_1_L_1800: /* 46 */ A |= @R0;
page_1_L_1801: /* 03 */ A = rotate_right(A);
page_1_L_1802: /* 46 */ A |= @R0;
page_1_L_1803: /* 03 */ A = rotate_right(A);
page_1_L_1804: /* 46 */ A |= @R0;
page_1_L_1805: /* 03 */ A = rotate_right(A);
page_1_L_1806: /* 46 */ A |= @R0;
page_1_L_1807: /* 03 */ A = rotate_right(A);
page_1_L_1808: /* 4D */ A |= R5;
page_1_L_1809: /* 03 */ A = rotate_right(A);
page_1_L_180A: /* 46 */ A |= @R0;
page_1_L_180B: /* 03 */ A = rotate_right(A);
page_1_L_180C: /* 7D 03 */ R5 = 0x03;
page_1_L_180E: /* 46 */ A |= @R0;
page_1_L_180F: /* 03 */ A = rotate_right(A);
page_1_L_1810: /* 7F 03 */ R7 = 0x03;
page_1_L_1812: /* 46 */ A |= @R0;
page_1_L_1813: /* 03 */ A = rotate_right(A);
page_1_L_1814: /* 46 */ A |= @R0;
page_1_L_1815: /* 03 */ A = rotate_right(A);
page_1_L_1816: /* 59 */ A &= R1;
page_1_L_1817: /* 03 */ A = rotate_right(A);
page_1_L_1818: /* 46 */ A |= @R0;
page_1_L_1819: /* 03 */ A = rotate_right(A);
page_1_L_181A: /* 94 03 */ A = A - 0x03 - carry;
page_1_L_181C: /* 46 */ A |= @R0;
page_1_L_181D: /* 03 */ A = rotate_right(A);
page_1_L_181E: /* 46 */ A |= @R0;
page_1_L_181F: /* 03 */ A = rotate_right(A);
page_1_L_1820: /* 46 */ A |= @R0;
page_1_L_1821: /* 03 */ A = rotate_right(A);
page_1_L_1822: /* 46 */ A |= @R0;
page_1_L_1823: /* 03 */ A = rotate_right(A);
page_1_L_1824: /* 46 */ A |= @R0;
page_1_L_1825: /* 03 */ A = rotate_right(A);
page_1_L_1826: /* 46 */ A |= @R0;
page_1_L_1827: /* 03 */ A = rotate_right(A);
page_1_L_1828: /* 46 */ A |= @R0;
page_1_L_1829: /* 03 */ A = rotate_right(A);
page_1_L_182A: /* 46 */ A |= @R0;
page_1_L_182B: /* 03 */ A = rotate_right(A);
page_1_L_182C: /* 46 */ A |= @R0;
page_1_L_182D: /* 03 */ A = rotate_right(A);
page_1_L_182E: /* 46 */ A |= @R0;
page_1_L_182F: /* 03 */ A = rotate_right(A);
page_1_L_1830: /* 46 */ A |= @R0;
page_1_L_1831: /* 03 */ A = rotate_right(A);
page_1_L_1832: /* 46 */ A |= @R0;
page_1_L_1833: /* 03 */ A = rotate_right(A);
page_1_L_1834: /* 7D 03 */ R5 = 0x03;
page_1_L_1836: /* 46 */ A |= @R0;
page_1_L_1837: /* 03 */ A = rotate_right(A);
page_1_L_1838: /* 7F 03 */ R7 = 0x03;
page_1_L_183A: /* 46 */ A |= @R0;
page_1_L_183B: /* 03 */ A = rotate_right(A);
page_1_L_183C: /* B7 03 B8 */ if (R1 != 0x03) goto L_17F7;
page_1_L_183F: /* 03 */ A = rotate_right(A);
page_1_L_1840: /* B9 03 4A */ if (R1 != 0x03) goto L_188D;
page_1_L_1843: /* 03 */ A = rotate_right(A);
page_1_L_1844: /* 4D */ A |= R5;
page_1_L_1845: /* 03 */ A = rotate_right(A);
page_1_L_1846: /* 46 */ A |= @R0;
page_1_L_1847: /* 03 */ A = rotate_right(A);
page_1_L_1848: /* 46 */ A |= @R0;
page_1_L_1849: /* 03 */ A = rotate_right(A);
page_1_L_184A: /* 46 */ A |= @R0;
page_1_L_184B: /* 03 */ A = rotate_right(A);
page_1_L_184C: /* 46 */ A |= @R0;
page_1_L_184D: /* 03 */ A = rotate_right(A);
page_1_L_184E: /* 46 */ A |= @R0;
page_1_L_184F: /* 03 */ A = rotate_right(A);
page_1_L_1850: /* 46 */ A |= @R0;
page_1_L_1851: /* 03 */ A = rotate_right(A);
page_1_L_1852: /* 46 */ A |= @R0;
page_1_L_1853: /* 03 */ A = rotate_right(A);
page_1_L_1854: /* 46 */ A |= @R0;
page_1_L_1855: /* 03 */ A = rotate_right(A);
page_1_L_1856: /* 46 */ A |= @R0;
page_1_L_1857: /* 03 */ A = rotate_right(A);
page_1_L_1858: /* 46 */ A |= @R0;
page_1_L_1859: /* 03 */ A = rotate_right(A);
page_1_L_185A: /* 46 */ A |= @R0;
page_1_L_185B: /* 03 */ A = rotate_right(A);
page_1_L_185C: /* 46 */ A |= @R0;
page_1_L_185D: /* 03 */ A = rotate_right(A);
page_1_L_185E: /* 46 */ A |= @R0;
page_1_L_185F: /* 03 */ A = rotate_right(A);
page_1_L_1860: /* 46 */ A |= @R0;
page_1_L_1861: /* 03 */ A = rotate_right(A);
page_1_L_1862: /* 46 */ A |= @R0;
page_1_L_1863: /* 03 */ A = rotate_right(A);
page_1_L_1864: /* 46 */ A |= @R0;
page_1_L_1865: /* 03 */ A = rotate_right(A);
page_1_L_1866: /* 46 */ A |= @R0;
page_1_L_1867: /* 03 */ A = rotate_right(A);
page_1_L_1868: /* 46 */ A |= @R0;
page_1_L_1869: /* 03 */ A = rotate_right(A);
page_1_L_186A: /* 46 */ A |= @R0;
page_1_L_186B: /* 03 */ A = rotate_right(A);
page_1_L_186C: /* 46 */ A |= @R0;
page_1_L_186D: /* 03 */ A = rotate_right(A);
page_1_L_186E: /* 46 */ A |= @R0;
page_1_L_186F: /* 03 */ A = rotate_right(A);
page_1_L_1870: /* 51 */ call sub_1A00(); // ACALL
page_1_L_1871: /* 03 */ A = rotate_right(A);
page_1_L_1872: /* 46 */ A |= @R0;
page_1_L_1873: /* 03 */ A = rotate_right(A);
page_1_L_1874: /* 46 */ A |= @R0;
page_1_L_1875: /* 03 */ A = rotate_right(A);
page_1_L_1876: /* 4D */ A |= R5;
page_1_L_1877: /* 03 */ A = rotate_right(A);
page_1_L_1878: /* 46 */ A |= @R0;
page_1_L_1879: /* 03 */ A = rotate_right(A);
page_1_L_187A: /* 91 */ call sub_1C00(); // ACALL
page_1_L_187B: /* 03 */ A = rotate_right(A);
page_1_L_187C: /* 46 */ A |= @R0;
page_1_L_187D: /* 03 */ A = rotate_right(A);
page_1_L_187E: /* 46 */ A |= @R0;
page_1_L_187F: /* 03 */ A = rotate_right(A);
page_1_L_1880: /* 46 */ A |= @R0;
page_1_L_1881: /* 03 */ A = rotate_right(A);
page_1_L_1882: /* 46 */ A |= @R0;
page_1_L_1883: /* 03 */ A = rotate_right(A);
page_1_L_1884: /* 52 03 */ iram_0x03 &= A;
page_1_L_1886: /* 46 */ A |= @R0;
page_1_L_1887: /* 03 */ A = rotate_right(A);
page_1_L_1888: /* 46 */ A |= @R0;
page_1_L_1889: /* 03 */ A = rotate_right(A);
page_1_L_188A: /* 4D */ A |= R5;
page_1_L_188B: /* 03 */ A = rotate_right(A);
page_1_L_188C: /* 46 */ A |= @R0;
page_1_L_188D: /* 03 */ A = rotate_right(A);
page_1_L_188E: /* 46 */ A |= @R0;
page_1_L_188F: /* 03 */ A = rotate_right(A);
page_1_L_1890: /* 46 */ A |= @R0;
page_1_L_1891: /* 03 */ A = rotate_right(A);
page_1_L_1892: /* 46 */ A |= @R0;
page_1_L_1893: /* 03 */ A = rotate_right(A);
page_1_L_1894: /* 4D */ A |= R5;
page_1_L_1895: /* 03 */ A = rotate_right(A);
page_1_L_1896: /* 46 */ A |= @R0;
page_1_L_1897: /* 03 */ A = rotate_right(A);
page_1_L_1898: /* 59 */ A &= R1;
page_1_L_1899: /* 03 */ A = rotate_right(A);
page_1_L_189A: /* 46 */ A |= @R0;
page_1_L_189B: /* 03 */ A = rotate_right(A);
page_1_L_189C: /* 94 03 */ A = A - 0x03 - carry;
page_1_L_189E: /* 46 */ A |= @R0;
page_1_L_189F: /* 03 */ A = rotate_right(A);
page_1_L_18A0: /* 71 */ call sub_1B00(); // ACALL
page_1_L_18A1: /* 03 */ A = rotate_right(A);
page_1_L_18A2: /* 72 */ carry |= bit_0x00;
page_1_L_18A3: /* 03 */ A = rotate_right(A);
page_1_L_18A4: /* 73 */ goto code_read(A + DPTR);

/* VERIFIED FUNCTION page 1 0x1A03: expansion_module_feature_probe_1 */
page_1_L_1A03: /* 54 80 */ A &= 0x80;
page_1_L_1A05: /* FF */ R7 = A;
page_1_L_1A06: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_1A07: /* 95 E0 */ A = A - ACC - carry;
page_1_L_1A09: /* 4F */ A |= R7;
page_1_L_1A0A: /* 60 0C */ if (A == 0) goto L_1A18;
page_1_L_1A0C: /* 7F 03 */ R7 = 0x03;
page_1_L_1A0E: /* 7D 49 */ R5 = 0x49;
page_1_L_1A10: /* 7C 03 */ R4 = 0x03;
page_1_L_1A12: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1A15: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1A18: /* 90 15 8B */ DPTR = 0x158B;
page_1_L_1A1B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_1A1C: /* 54 80 */ A &= 0x80;
page_1_L_1A1E: /* FF */ R7 = A;
page_1_L_1A1F: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_1A20: /* 95 E0 */ A = A - ACC - carry;
page_1_L_1A22: /* 4F */ A |= R7;
page_1_L_1A23: /* 70 03 */ if (A != 0) goto L_1A28;
page_1_L_1A25: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1A28: /* 7F 03 */ R7 = 0x03;
page_1_L_1A2A: /* 7D 9E */ R5 = 0x9E;
page_1_L_1A2C: /* 7C 03 */ R4 = 0x03;
page_1_L_1A2E: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1A31: /* 02 A0 69 */ goto L_A069; // long jump

/* VERIFIED FUNCTION page 1 0x1A41: expansion_module_feature_probe_2 */
page_1_L_1A41: /* 90 15 91 */ DPTR = 0x1591;
page_1_L_1A44: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_1A45: /* 54 80 */ A &= 0x80;
page_1_L_1A47: /* FF */ R7 = A;
page_1_L_1A48: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_1A49: /* 95 E0 */ A = A - ACC - carry;
page_1_L_1A4B: /* 4F */ A |= R7;
page_1_L_1A4C: /* 60 15 */ if (A == 0) goto L_1A63;
page_1_L_1A4E: /* 7F 02 */ R7 = 0x02;
page_1_L_1A50: /* 7D 9E */ R5 = 0x9E;
page_1_L_1A52: /* 7C 03 */ R4 = 0x03;
page_1_L_1A54: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1A57: /* 7F 03 */ R7 = 0x03;
page_1_L_1A59: /* 7D B0 */ R5 = 0xB0;
page_1_L_1A5B: /* 7C 03 */ R4 = 0x03;
page_1_L_1A5D: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1A60: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1A63: /* 90 15 8B */ DPTR = 0x158B;
page_1_L_1A66: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_1A67: /* 54 80 */ A &= 0x80;
page_1_L_1A69: /* FF */ R7 = A;
page_1_L_1A6A: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_1A6B: /* 95 E0 */ A = A - ACC - carry;
page_1_L_1A6D: /* 4F */ A |= R7;
page_1_L_1A6E: /* 70 03 */ if (A != 0) goto L_1A73;
page_1_L_1A70: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1A73: /* 7F 02 */ R7 = 0x02;
page_1_L_1A75: /* 7D 9E */ R5 = 0x9E;
page_1_L_1A77: /* 7C 03 */ R4 = 0x03;
page_1_L_1A79: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1A7C: /* 02 A0 69 */ goto L_A069; // long jump

/* VERIFIED FUNCTION page 1 0x1B03: expansion_module_presence_check */
page_1_L_1B03: /* 7F 00 */ R7 = 0x00;
page_1_L_1B05: /* 90 12 4E */ DPTR = 0x124E;

/* FUNCTION page 1 0x1B06: recovered_firmware_routine */
page_1_L_1B06: /* 12 4E E0 */ call sub_4EE0();
page_1_L_1B08: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_1B09: /* 4F */ A |= R7;
page_1_L_1B0A: /* 70 03 */ if (A != 0) goto L_1B0F;
page_1_L_1B0C: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1B0F: /* E4 */ A = 0;
page_1_L_1B10: /* FF */ R7 = A;
page_1_L_1B11: /* 7D 52 */ R5 = 0x52;
page_1_L_1B13: /* 7C 03 */ R4 = 0x03;
page_1_L_1B15: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1B18: /* 02 A0 69 */ goto L_A069; // long jump

/* VERIFIED FUNCTION page 1 0x1B20: expansion_module_channel_enable_sequence */
page_1_L_1B20: /* 09 */ R1 += 1;
page_1_L_1B21: /* E4 */ A = 0;
page_1_L_1B22: /* FF */ R7 = A;
page_1_L_1B23: /* 7D BC */ R5 = 0xBC;
page_1_L_1B25: /* 7C 03 */ R4 = 0x03;
page_1_L_1B27: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1B2A: /* 90 15 94 */ DPTR = 0x1594;
page_1_L_1B2D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_1B2E: /* 54 80 */ A &= 0x80;
page_1_L_1B30: /* FF */ R7 = A;
page_1_L_1B31: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_1B32: /* 95 E0 */ A = A - ACC - carry;
page_1_L_1B34: /* 4F */ A |= R7;
page_1_L_1B35: /* 60 1F */ if (A == 0) goto L_1B56;
page_1_L_1B37: /* 90 0C 22 */ DPTR = 0x0C22;
page_1_L_1B3A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_1B3B: /* FF */ R7 = A;
page_1_L_1B3C: /* 60 10 */ if (A == 0) goto L_1B4E;
page_1_L_1B3E: /* 70 03 */ if (A != 0) goto L_1B43;
page_1_L_1B40: /* 02 A0 69 */ goto L_A069; // long jump

/* VERIFIED FUNCTION page 1 0x1B43: expansion_module_mode_command_dispatch */
page_1_L_1B43: /* 90 14 AF */ DPTR = 0x14AF;
page_1_L_1B46: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_1B47: /* 64 04 */ A ^= 0x04;
page_1_L_1B49: /* 60 03 */ if (A == 0) goto L_1B4E;
page_1_L_1B4B: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1B4E: /* 7F 05 */ R7 = 0x05;
page_1_L_1B50: /* 12 2C 59 */ call sub_2C59();
page_1_L_1B53: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1B56: /* 7F 03 */ R7 = 0x03;
page_1_L_1B58: /* 7D 46 */ R5 = 0x46;
page_1_L_1B5A: /* 7C 03 */ R4 = 0x03;
page_1_L_1B5C: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1B5F: /* 02 A0 69 */ goto L_A069; // long jump

/* VERIFIED FUNCTION page 1 0x1C03: expansion_module_code_table_selector */
page_1_L_1C03: /* 7C 02 */ R4 = 0x02;
page_1_L_1C05: /* 12 0A 5E */ call sub_0A5E();
page_1_L_1C08: /* 90 96 9E */ DPTR = 0x969E;
page_1_L_1C0B: /* E4 */ A = 0;
page_1_L_1C0C: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_1C0D: /* 24 C1 */ A += 0xC1;
page_1_L_1C0F: /* F5 82 */ DPL = A;
page_1_L_1C11: /* E4 */ A = 0;
page_1_L_1C12: /* 34 0F */ A += 0x0F + carry;
page_1_L_1C14: /* F5 83 */ DPH = A;
page_1_L_1C16: /* E5 82 */ A = DPL;
page_1_L_1C18: /* 25 61 */ A += iram_0x61;
page_1_L_1C1A: /* F5 82 */ DPL = A;
page_1_L_1C1C: /* E4 */ A = 0;
page_1_L_1C1D: /* 35 83 */ A -= DPH + carry;
page_1_L_1C1F: /* AF 82 */ R7 = DPL;
page_1_L_1C21: /* FE */ R6 = A;
page_1_L_1C22: /* 7C 0F */ R4 = 0x0F;
page_1_L_1C24: /* 7D BB */ R5 = 0xBB;
page_1_L_1C26: /* 7B 03 */ R3 = 0x03;
page_1_L_1C28: /* 7A 00 */ R2 = 0x00;
page_1_L_1C2A: /* 12 6E FB */ call sub_6EFB();
page_1_L_1C2D: /* 02 A0 69 */ goto L_A069; // long jump

/* VERIFIED FUNCTION page 1 0x1C66: expansion_module_status_command_sequence */
page_1_L_1C66: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_1C67: /* 95 E0 */ A = A - ACC - carry;
page_1_L_1C69: /* 4F */ A |= R7;
page_1_L_1C6A: /* 70 03 */ if (A != 0) goto L_1C6F;
page_1_L_1C6C: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1C6F: /* 7F 03 */ R7 = 0x03;
page_1_L_1C71: /* 12 2C 59 */ call sub_2C59();
page_1_L_1C74: /* 90 0C 1E */ DPTR = 0x0C1E;
page_1_L_1C77: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_1C78: /* 54 07 */ A &= 0x07;
page_1_L_1C7A: /* 64 03 */ A ^= 0x03;
page_1_L_1C7C: /* 60 03 */ if (A == 0) goto L_1C81;
page_1_L_1C7E: /* 02 A0 69 */ goto L_A069; // long jump
page_1_L_1C81: /* 7F 03 */ R7 = 0x03;
page_1_L_1C83: /* 7D 46 */ R5 = 0x46;
page_1_L_1C85: /* 7C 03 */ R4 = 0x03;
page_1_L_1C87: /* 12 A1 FB */ call sub_A1FB();
page_1_L_1C8A: /* 02 A0 69 */ goto L_A069; // long jump

/* VERIFIED FUNCTION page 1 0x2A74: configuration_code_table_lookup */
page_1_L_2A74: /* AC 49 */ R4 = iram_0x49;
page_1_L_2A76: /* 90 AA C1 */ DPTR = 0xAAC1;
page_1_L_2A79: /* E5 40 */ A = iram_0x40;
page_1_L_2A7B: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_2A7C: /* 02 AA B7 */ goto L_AAB7; // long jump

/* VERIFIED FUNCTION page 1 0x2A7F: configuration_option_dispatch */
page_1_L_2A7F: /* 74 0E */ A = 0x0E;
page_1_L_2A81: /* 12 AA FF */ call sub_AAFF();
page_1_L_2A84: /* 50 16 */ if (!carry) goto L_2A9C;
page_1_L_2A86: /* 12 AB 0D */ call sub_AB0D();
page_1_L_2A89: /* 40 05 */ if (carry) goto L_2A90;
page_1_L_2A8B: /* 74 21 */ A = 0x21;
page_1_L_2A8D: /* 02 AA B7 */ goto L_AAB7; // long jump
page_1_L_2A90: /* 12 AC 49 */ call sub_AC49();
page_1_L_2A93: /* 90 AA C4 */ DPTR = 0xAAC4;
page_1_L_2A96: /* E5 40 */ A = iram_0x40;
page_1_L_2A98: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_2A99: /* 02 AA B7 */ goto L_AAB7; // long jump
page_1_L_2A9C: /* E5 40 */ A = iram_0x40;
page_1_L_2A9E: /* 90 AA BE */ DPTR = 0xAABE;
page_1_L_2AA1: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_2AA2: /* B4 1E 02 */ if (A != 0x1E) goto L_2AA7;
page_1_L_2AA5: /* 80 10 */ goto L_2AB7; // short jump
page_1_L_2AA7: /* C0 E0 */ push(ACC);
page_1_L_2AA9: /* 12 AC 91 */ call sub_AC91();
page_1_L_2AAC: /* D0 E0 */ ACC = pop();
page_1_L_2AAE: /* 80 07 */ goto L_2AB7; // short jump
page_1_L_2AB7: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x2C59: configuration_register_pair_writer */
page_1_L_2C59: /* 90 02 B7 */ DPTR = 0x02B7;
page_1_L_2C5C: /* 74 BE */ A = 0xBE;
page_1_L_2C5E: /* 12 09 AA */ call sub_09AA();
page_1_L_2C61: /* 90 02 B9 */ DPTR = 0x02B9;
page_1_L_2C64: /* 74 BF */ A = 0xBF;
page_1_L_2C66: /* 12 09 AA */ call sub_09AA();
page_1_L_2C69: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x4EE0: module_channel_value_reader */
page_1_L_4EE0: /* ED */ A = R5;
page_1_L_4EE1: /* 30 E0 */ if_clear(bit_0xE0, L_4EE3);
page_1_L_4EE3: /* 52 EC */ sfr_0xEC &= A;
page_1_L_4EE5: /* 7E 00 */ R6 = 0x00;
page_1_L_4EE7: /* 7B 02 */ R3 = 0x02;
page_1_L_4EE9: /* 24 23 */ A += 0x23;
page_1_L_4EEB: /* F9 */ R1 = A;
page_1_L_4EEC: /* EE */ A = R6;
page_1_L_4EED: /* 34 13 */ A += 0x13 + carry;
page_1_L_4EEF: /* FA */ R2 = A;
page_1_L_4EF0: /* 12 78 A4 */ call sub_78A4();
page_1_L_4EF3: /* 8E 72 */ iram_0x72 = R6;
page_1_L_4EF5: /* F5 73 */ iram_0x73 = A;
page_1_L_4EF7: /* EC */ A = R4;
page_1_L_4EF8: /* 24 22 */ A += 0x22;
page_1_L_4EFA: /* F9 */ R1 = A;
page_1_L_4EFB: /* EE */ A = R6;
page_1_L_4EFC: /* 34 13 */ A += 0x13 + carry;
page_1_L_4EFE: /* FA */ R2 = A;
page_1_L_4EFF: /* 12 78 A4 */ call sub_78A4();
page_1_L_4F02: /* FE */ R6 = A;
page_1_L_4F03: /* E4 */ A = 0;
page_1_L_4F04: /* EE */ A = R6;
page_1_L_4F05: /* 42 72 */ iram_0x72 |= A;
page_1_L_4F07: /* 74 FE */ A = 0xFE;
page_1_L_4F09: /* 25 73 */ A += iram_0x73;
page_1_L_4F0B: /* F5 73 */ iram_0x73 = A;
page_1_L_4F0D: /* 74 FF */ A = 0xFF;
page_1_L_4F0F: /* 35 72 */ A -= iram_0x72 + carry;
page_1_L_4F11: /* F5 72 */ iram_0x72 = A;
page_1_L_4F13: /* EC */ A = R4;
page_1_L_4F14: /* 7E 00 */ R6 = 0x00;
page_1_L_4F16: /* 24 01 */ A += 0x01;
page_1_L_4F18: /* F9 */ R1 = A;
page_1_L_4F19: /* EE */ A = R6;
page_1_L_4F1A: /* 34 13 */ A += 0x13 + carry;
page_1_L_4F1C: /* FA */ R2 = A;
page_1_L_4F1D: /* 12 78 A4 */ call sub_78A4();
page_1_L_4F20: /* 8E 70 */ iram_0x70 = R6;
page_1_L_4F22: /* F5 71 */ iram_0x71 = A;
page_1_L_4F24: /* EC */ A = R4;
page_1_L_4F25: /* 24 00 */ A += 0x00;
page_1_L_4F27: /* F9 */ R1 = A;
page_1_L_4F28: /* EE */ A = R6;
page_1_L_4F29: /* 34 13 */ A += 0x13 + carry;
page_1_L_4F2B: /* FA */ R2 = A;
page_1_L_4F2C: /* 12 78 A4 */ call sub_78A4();
page_1_L_4F2F: /* FE */ R6 = A;
page_1_L_4F30: /* E4 */ A = 0;
page_1_L_4F31: /* EE */ A = R6;
page_1_L_4F32: /* 42 70 */ iram_0x70 |= A;
page_1_L_4F34: /* 80 4F */ goto L_4F85; // short jump
page_1_L_4F35: /* 4F */ A |= R7;
page_1_L_4F36: /* EC */ A = R4;
page_1_L_4F37: /* 7E 00 */ R6 = 0x00;
page_1_L_4F39: /* 7B 02 */ R3 = 0x02;
page_1_L_4F3B: /* 24 23 */ A += 0x23;
page_1_L_4F3D: /* F9 */ R1 = A;
page_1_L_4F3E: /* EE */ A = R6;
page_1_L_4F3F: /* 34 13 */ A += 0x13 + carry;
page_1_L_4F41: /* FA */ R2 = A;
page_1_L_4F42: /* 12 78 A4 */ call sub_78A4();
page_1_L_4F45: /* 8E 72 */ iram_0x72 = R6;
page_1_L_4F47: /* F5 73 */ iram_0x73 = A;
page_1_L_4F49: /* EC */ A = R4;
page_1_L_4F4A: /* 24 22 */ A += 0x22;
page_1_L_4F4C: /* F9 */ R1 = A;
page_1_L_4F4D: /* EE */ A = R6;
page_1_L_4F4E: /* 34 13 */ A += 0x13 + carry;
page_1_L_4F50: /* FA */ R2 = A;
page_1_L_4F51: /* 12 78 A4 */ call sub_78A4();
page_1_L_4F54: /* FE */ R6 = A;
page_1_L_4F55: /* E4 */ A = 0;
page_1_L_4F56: /* EE */ A = R6;
page_1_L_4F57: /* 42 72 */ iram_0x72 |= A;
page_1_L_4F59: /* EC */ A = R4;
page_1_L_4F5A: /* 7E 00 */ R6 = 0x00;
page_1_L_4F5C: /* 24 01 */ A += 0x01;
page_1_L_4F5E: /* F9 */ R1 = A;
page_1_L_4F5F: /* EE */ A = R6;
page_1_L_4F60: /* 34 13 */ A += 0x13 + carry;
page_1_L_4F62: /* FA */ R2 = A;
page_1_L_4F63: /* 12 78 A4 */ call sub_78A4();
page_1_L_4F66: /* 8E 70 */ iram_0x70 = R6;
page_1_L_4F68: /* F5 71 */ iram_0x71 = A;
page_1_L_4F6A: /* 74 00 */ A = 0x00;
page_1_L_4F6C: /* 2C */ A += R4;
page_1_L_4F6D: /* F9 */ R1 = A;
page_1_L_4F6E: /* EE */ A = R6;
page_1_L_4F6F: /* 34 13 */ A += 0x13 + carry;
page_1_L_4F71: /* FA */ R2 = A;
page_1_L_4F72: /* 12 78 A4 */ call sub_78A4();
page_1_L_4F75: /* FE */ R6 = A;
page_1_L_4F76: /* E4 */ A = 0;
page_1_L_4F77: /* EE */ A = R6;
page_1_L_4F78: /* 42 70 */ iram_0x70 |= A;
page_1_L_4F7A: /* 74 02 */ A = 0x02;
page_1_L_4F7C: /* 25 71 */ A += iram_0x71;
page_1_L_4F7E: /* F5 71 */ iram_0x71 = A;
page_1_L_4F80: /* E4 */ A = 0;
page_1_L_4F81: /* 35 70 */ A -= iram_0x70 + carry;
page_1_L_4F83: /* F5 70 */ iram_0x70 = A;
page_1_L_4F85: /* E5 70 */ A = iram_0x70;
page_1_L_4F87: /* 30 E3 */ if_clear(bit_0xE3, L_4F89);
page_1_L_4F89: /* 03 */ A = rotate_right(A);
page_1_L_4F8A: /* 43 70 F0 */ iram_0x70 |= 0xF0;
page_1_L_4F8C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_4F8D: /* E5 72 */ A = iram_0x72;
page_1_L_4F8F: /* 30 E3 */ if_clear(bit_0xE3, L_4F91);
page_1_L_4F91: /* 03 */ A = rotate_right(A);
page_1_L_4F92: /* 43 72 F0 */ iram_0x72 |= 0xF0;
page_1_L_4F94: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_4F95: /* AB 6D */ R3 = iram_0x6D;
page_1_L_4F97: /* AA 6E */ R2 = iram_0x6E;
page_1_L_4F99: /* A9 6F */ R1 = iram_0x6F;
page_1_L_4F9B: /* 12 79 F1 */ call sub_79F1();
page_1_L_4F9E: /* FF */ R7 = A;
page_1_L_4F9F: /* AE F0 */ R6 = B;
page_1_L_4FA1: /* D3 */ carry = 1;
page_1_L_4FA2: /* 95 73 */ A = A - iram_0x73 - carry;
page_1_L_4FA4: /* E5 72 */ A = iram_0x72;
page_1_L_4FA6: /* 64 80 */ A ^= 0x80;
page_1_L_4FA8: /* F8 */ R0 = A;
page_1_L_4FA9: /* EE */ A = R6;
page_1_L_4FAA: /* 64 80 */ A ^= 0x80;
page_1_L_4FAC: /* 98 */ A -= R0 + carry;
page_1_L_4FAD: /* 50 12 */ if (!carry) goto L_4FC1;
page_1_L_4FAF: /* C3 */ carry = 0;
page_1_L_4FB0: /* EF */ A = R7;
page_1_L_4FB1: /* 95 71 */ A = A - iram_0x71 - carry;
page_1_L_4FB3: /* E5 70 */ A = iram_0x70;
page_1_L_4FB5: /* 64 80 */ A ^= 0x80;
page_1_L_4FB7: /* F8 */ R0 = A;
page_1_L_4FB8: /* EE */ A = R6;
page_1_L_4FB9: /* 64 80 */ A ^= 0x80;
page_1_L_4FBB: /* 98 */ A -= R0 + carry;
page_1_L_4FBC: /* 40 03 */ if (carry) goto L_4FC1;
page_1_L_4FBE: /* 7F 01 */ R7 = 0x01;
page_1_L_4FC0: /* 22 */ return;
page_1_L_4FC1: /* 7F 00 */ R7 = 0x00;
page_1_L_4FC3: /* 22 */ return;
page_1_L_6702: /* 54 0F */ A &= 0x0F;
page_1_L_6704: /* FF */ R7 = A;
page_1_L_6705: /* AD 47 */ R5 = iram_0x47;
page_1_L_6707: /* 12 C3 5D */ call sub_C35D();
page_1_L_670A: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x6776: equipment_alert_and_service_annunciation_bank1 */
page_1_L_6776: /* E7 */ A = read_xdata(R1);
page_1_L_6777: /* E1 02 */ goto L_6702; // AJMP

/* VERIFIED FUNCTION page 1 0x6EFB: dual_dptr_xdata_block_transfer_bank1 */
page_1_L_6EFB: /* 68 */ A ^= R0;
page_1_L_6EFC: /* 14 */ A--;
page_1_L_6EFD: /* F5 82 */ DPL = A;
page_1_L_6EFF: /* 8E 83 */ DPH = R6;
page_1_L_6F01: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_6F02: /* F5 65 */ iram_0x65 = A;
page_1_L_6F04: /* 05 69 */ iram_0x69++;
page_1_L_6F06: /* E5 69 */ A = iram_0x69;
page_1_L_6F08: /* AE 68 */ R6 = iram_0x68;
page_1_L_6F0A: /* 70 02 */ if (A != 0) goto L_6F0E;
page_1_L_6F0C: /* 05 68 */ iram_0x68++;
page_1_L_6F0E: /* 14 */ A--;
page_1_L_6F0F: /* F5 82 */ DPL = A;
page_1_L_6F11: /* 8E 83 */ DPH = R6;
page_1_L_6F13: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_6F14: /* F5 67 */ iram_0x67 = A;
page_1_L_6F16: /* 75 66 09 */ iram_0x66 = 0x09; // initialize SFR
page_1_L_6F19: /* 02 EF C7 */ goto L_EFC7; // long jump

/* VERIFIED FUNCTION page 1 0x78A4: conditional_xdata_byte_read_bank1 */
page_1_L_78A4: /* F9 */ R1 = A;
page_1_L_78A5: /* 69 */ A ^= R1;
page_1_L_78A6: /* E5 62 */ A = iram_0x62;
page_1_L_78A8: /* 75 F0 06 */ B = 0x06; // initialize SFR
page_1_L_78AB: /* A4 24 */ A, B = multiply(A, B);
page_1_L_78AD: /* D0 F5 */ sfr_0xF5 = pop();
page_1_L_78AF: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_78B1: /* 34 14 */ A += 0x14 + carry;
page_1_L_78B3: /* F5 83 */ DPH = A;
page_1_L_78B5: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_78B6: /* 70 03 */ if (A != 0) goto L_78BB;
page_1_L_78B8: /* 02 F9 69 */ goto L_F969; // long jump
page_1_L_78BB: /* 90 0C E8 */ DPTR = 0x0CE8;
page_1_L_78BE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_78BF: /* 44 01 */ A |= 0x01;
page_1_L_78C1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_78C2: /* 02 F9 69 */ goto L_F969; // long jump

/* FUNCTION page 1 0x78F5: recovered_firmware_routine */
page_1_L_78F5: /* 73 */ goto code_read(A + DPTR);

/* VERIFIED FUNCTION page 1 0x7926: equipment_alert_bit_setter_20 */
page_1_L_7926: /* 14 */ A--;
page_1_L_7927: /* F5 83 */ DPH = A;
page_1_L_7929: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_792A: /* 60 3D */ if (A == 0) goto L_7969;
page_1_L_792C: /* 90 0C E8 */ DPTR = 0x0CE8;
page_1_L_792F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7930: /* 44 20 */ A |= 0x20;
page_1_L_7932: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7933: /* 80 34 */ goto L_7969; // short jump

/* VERIFIED FUNCTION page 1 0x793A: equipment_alert_bit_setter_40 */
page_1_L_793A: /* A4 24 */ A, B = multiply(A, B);
page_1_L_793C: /* D0 F5 */ sfr_0xF5 = pop();
page_1_L_793E: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_7940: /* 34 14 */ A += 0x14 + carry;
page_1_L_7942: /* F5 83 */ DPH = A;
page_1_L_7944: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7945: /* 60 22 */ if (A == 0) goto L_7969;
page_1_L_7947: /* 90 0C E8 */ DPTR = 0x0CE8;
page_1_L_794A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_794B: /* 44 40 */ A |= 0x40;
page_1_L_794D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_794E: /* 80 19 */ goto L_7969; // short jump
page_1_L_7969: /* 05 62 */ iram_0x62++;
page_1_L_796B: /* 02 F8 63 */ goto L_F863; // long jump

/* VERIFIED FUNCTION page 1 0x798F: module_buffer_byte_reader */
page_1_L_798F: /* 0C */ R4 += 1;
page_1_L_7990: /* EA */ A = R2;
page_1_L_7991: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7992: /* FF */ R7 = A;
page_1_L_7993: /* 12 B7 FF */ call sub_B7FF();
page_1_L_7996: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x79C5: xdata_neighbor_addition_bank1 */
page_1_L_79C5: /* 81 40 */ goto L_7C40; // AJMP

/* VERIFIED FUNCTION page 1 0x79F1: module_command_nibble_dispatch_bank1 */
page_1_L_79F1: /* 54 0F */ A &= 0x0F;
page_1_L_79F3: /* FF */ R7 = A;
page_1_L_79F4: /* AD 47 */ R5 = iram_0x47;
page_1_L_79F6: /* 12 C2 C1 */ call sub_C2C1();
page_1_L_79F9: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x7AA8: module_command_flag_clear */
page_1_L_7AA8: /* C2 C1 */ clear_bit(0xC1);
page_1_L_7AAA: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x7ACF: module_buffer_increment_and_dispatch */
page_1_L_7ACF: /* 06 */ @R0 += 1;
page_1_L_7AD0: /* 7F 02 */ R7 = 0x02;
page_1_L_7AD2: /* 12 FC F7 */ call sub_FCF7();
page_1_L_7AD5: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x7B9C: module_command_value_dispatch */
page_1_L_7B9C: /* FF */ R7 = A;
page_1_L_7B9D: /* AD 47 */ R5 = iram_0x47;
page_1_L_7B9F: /* 12 C2 C1 */ call sub_C2C1();
page_1_L_7BA2: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x7BEE: module_status_pair_dispatch */
page_1_L_7BEE: /* A8 E0 */ R0 = ACC;
page_1_L_7BF0: /* FF */ R7 = A;
page_1_L_7BF1: /* 12 B7 FF */ call sub_B7FF();
page_1_L_7BF4: /* 90 C9 A9 */ DPTR = 0xC9A9;
page_1_L_7BF7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7BF8: /* FF */ R7 = A;
page_1_L_7BF9: /* 12 B7 FF */ call sub_B7FF();
page_1_L_7BFC: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x7C26: module_scaled_value_writer */
page_1_L_7C26: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7C27: /* 75 F0 3A */ B = 0x3A; // initialize SFR
page_1_L_7C2A: /* A4 24 */ A, B = multiply(A, B);
page_1_L_7C2C: /* AB F5 */ R3 = sfr_0xF5;
page_1_L_7C2E: /* 82 E5 */ carry &= bit_0xE5;
page_1_L_7C30: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7C31: /* 34 C9 */ A += 0xC9 + carry;

/* VERIFIED FUNCTION page 1 0x7C32: module_paged_buffer_indexer_bank1 */
page_1_L_7C32: /* C9 */ exchange(A, R1);
page_1_L_7C33: /* AF 82 */ R7 = DPL;
page_1_L_7C35: /* F5 63 */ iram_0x63 = A;
page_1_L_7C37: /* 8F 64 */ iram_0x64 = R7;
page_1_L_7C39: /* 05 64 */ iram_0x64++;
page_1_L_7C3B: /* E5 64 */ A = iram_0x64;
page_1_L_7C3D: /* AE 63 */ R6 = iram_0x63;
page_1_L_7C3F: /* 70 02 */ if (A != 0) goto L_7C43;
page_1_L_7C40: /* 02 05 63 */ goto L_0563; // long jump
page_1_L_7C41: /* 05 63 */ iram_0x63++;
page_1_L_7C43: /* 14 */ A--;
page_1_L_7C44: /* F5 82 */ DPL = A;
page_1_L_7C46: /* 8E 83 */ DPH = R6;
page_1_L_7C48: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7C49: /* FF */ R7 = A;
page_1_L_7C4A: /* 12 B7 FF */ call sub_B7FF();
page_1_L_7C4D: /* 15 62 */ iram_0x62--;
page_1_L_7C4F: /* E5 62 */ A = iram_0x62;
page_1_L_7C51: /* 70 E6 */ if (A != 0) goto L_7C39;
page_1_L_7C53: /* 90 0C EC */ DPTR = 0x0CEC;
page_1_L_7C56: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7C57: /* FF */ R7 = A;
page_1_L_7C58: /* 90 0C F0 */ DPTR = 0x0CF0;
page_1_L_7C5B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7C5C: /* B5 07 04 */ if (A != iram_0x07) goto L_7C63;
page_1_L_7C5F: /* 74 FF */ A = 0xFF;
page_1_L_7C61: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7C62: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x7C63: module_rate_counter_update */
page_1_L_7C63: /* 90 0C F0 */ DPTR = 0x0CF0;
page_1_L_7C66: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7C67: /* 04 */ A++;
page_1_L_7C68: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7C69: /* 75 F0 97 */ B = 0x97; // initialize SFR
page_1_L_7C6C: /* 84 E5 */ A, B = divide(A, B);
page_1_L_7C6E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM

/* VERIFIED FUNCTION page 1 0x7C6F: module_command_dispatch_by_mode */
page_1_L_7C6F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7C70: /* E5 46 */ A = iram_0x46;
page_1_L_7C72: /* 54 0F */ A &= 0x0F;
page_1_L_7C74: /* FF */ R7 = A;
page_1_L_7C75: /* AD 47 */ R5 = iram_0x47;
page_1_L_7C77: /* 12 BF 44 */ call sub_BF44();
page_1_L_7C7A: /* 22 */ return;

/* FUNCTION page 1 0x7CA0: recovered_firmware_routine */
page_1_L_7CA0: /* 0C */ R4 += 1;
page_1_L_7CA1: /* EE */ A = R6;
page_1_L_7CA2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7CA3: /* 75 F0 17 */ B = 0x17; // initialize SFR
page_1_L_7CA6: /* A4 24 */ A, B = multiply(A, B);
page_1_L_7CA8: /* 11 */ call sub_7800(); // ACALL
page_1_L_7CA9: /* F5 82 */ DPL = A;
page_1_L_7CAB: /* E5 F0 */ A = B;
page_1_L_7CAD: /* 34 BE */ A += 0xBE + carry;
page_1_L_7CAF: /* AF 82 */ R7 = DPL;
page_1_L_7CB1: /* F5 63 */ iram_0x63 = A;
page_1_L_7CB3: /* 8F 64 */ iram_0x64 = R7;
page_1_L_7CB5: /* 05 64 */ iram_0x64++;
page_1_L_7CB7: /* E5 64 */ A = iram_0x64;
page_1_L_7CB9: /* AE 63 */ R6 = iram_0x63;
page_1_L_7CBB: /* 70 02 */ if (A != 0) goto L_7CBF;
page_1_L_7CBD: /* 05 63 */ iram_0x63++;
page_1_L_7CBF: /* 14 */ A--;
page_1_L_7CC0: /* F5 82 */ DPL = A;
page_1_L_7CC2: /* 8E 83 */ DPH = R6;
page_1_L_7CC4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7CC5: /* FF */ R7 = A;
page_1_L_7CC6: /* 12 B7 FF */ call sub_B7FF();
page_1_L_7CC9: /* 15 62 */ iram_0x62--;
page_1_L_7CCB: /* E5 62 */ A = iram_0x62;
page_1_L_7CCD: /* 70 E6 */ if (A != 0) goto L_7CB5;
page_1_L_7CCF: /* 90 0C EF */ DPTR = 0x0CEF;
page_1_L_7CD2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7CD3: /* FF */ R7 = A;
page_1_L_7CD4: /* 90 0C EE */ DPTR = 0x0CEE;
page_1_L_7CD7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7CD8: /* B5 07 04 */ if (A != iram_0x07) goto L_7CDF;
page_1_L_7CDB: /* 74 FF */ A = 0xFF;
page_1_L_7CDD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7CDE: /* 22 */ return;
page_1_L_7CDF: /* 90 0C EE */ DPTR = 0x0CEE;
page_1_L_7CE2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7CE3: /* 04 */ A++;
page_1_L_7CE4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7CE5: /* 75 F0 81 */ B = 0x81; // initialize SFR
page_1_L_7CE8: /* 84 E5 */ A, B = divide(A, B);
page_1_L_7CEA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7CEB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_7CEC: /* E5 46 */ A = iram_0x46;
page_1_L_7CEE: /* 54 0F */ A &= 0x0F;
page_1_L_7CF0: /* FF */ R7 = A;
page_1_L_7CF1: /* AD 47 */ R5 = iram_0x47;
page_1_L_7CF3: /* 12 BF 44 */ call sub_BF44();
page_1_L_7CF6: /* 22 */ return;

/* FUNCTION page 1 0x7CFE: recovered_firmware_routine */
page_1_L_7CFE: /* 03 */ A = rotate_right(A);
page_1_L_7CFF: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x7D4B: module_measurement_value_reader */
page_1_L_7D4B: /* FF */ R7 = A;
page_1_L_7D4C: /* 90 13 48 */ DPTR = 0x1348;
page_1_L_7D4F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7D50: /* FE */ R6 = A;
page_1_L_7D51: /* EF */ A = R7;
page_1_L_7D52: /* 5E */ A &= R6;
page_1_L_7D53: /* 60 32 */ if (A == 0) goto L_7D87;
page_1_L_7D55: /* E5 63 */ A = iram_0x63;
page_1_L_7D57: /* 24 05 */ A += 0x05;
page_1_L_7D59: /* F5 82 */ DPL = A;
page_1_L_7D5B: /* E4 */ A = 0;
page_1_L_7D5C: /* 35 62 */ A -= iram_0x62 + carry;
page_1_L_7D5E: /* F5 83 */ DPH = A;
page_1_L_7D60: /* E4 */ A = 0;
page_1_L_7D61: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_7D62: /* FE */ R6 = A;
page_1_L_7D63: /* 74 01 */ A = 0x01;
page_1_L_7D65: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_7D66: /* 8E 64 */ iram_0x64 = R6;
page_1_L_7D68: /* F5 65 */ iram_0x65 = A;
page_1_L_7D6A: /* AF 66 */ R7 = iram_0x66;
page_1_L_7D6C: /* 12 B7 FF */ call sub_B7FF();
page_1_L_7D6F: /* 85 65 82 */ DPL = iram_0x65;
page_1_L_7D72: /* 85 64 83 */ DPH = iram_0x64;
page_1_L_7D75: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7D76: /* FF */ R7 = A;
page_1_L_7D77: /* 12 B7 FF */ call sub_B7FF();
page_1_L_7D7A: /* 85 65 82 */ DPL = iram_0x65;
page_1_L_7D7D: /* 85 64 83 */ DPH = iram_0x64;
page_1_L_7D80: /* A3 */ DPTR++;
page_1_L_7D81: /* A3 */ DPTR++;
page_1_L_7D82: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_7D83: /* FF */ R7 = A;
page_1_L_7D84: /* 12 B7 FF */ call sub_B7FF();
page_1_L_7D87: /* 74 0D */ A = 0x0D;
page_1_L_7D89: /* 25 63 */ A += iram_0x63;
page_1_L_7D8B: /* F5 63 */ iram_0x63 = A;
page_1_L_7D8D: /* E4 */ A = 0;
page_1_L_7D8E: /* 35 62 */ A -= iram_0x62 + carry;
page_1_L_7D90: /* F5 62 */ iram_0x62 = A;
page_1_L_7D92: /* AF 66 */ R7 = iram_0x66;
page_1_L_7D94: /* 05 66 */ iram_0x66++;
page_1_L_7D96: /* EF */ A = R7;
page_1_L_7D97: /* C3 */ carry = 0;
page_1_L_7D98: /* 94 14 */ A = A - 0x14 - carry;
page_1_L_7D9A: /* 50 03 */ if (!carry) goto L_7D9F;
page_1_L_7D9C: /* 02 FD 1B */ goto L_FD1B; // long jump
page_1_L_7D9F: /* 22 */ return;
page_1_L_7FC6: /* FF */ R7 = A;
page_1_L_7FC7: /* FF */ R7 = A;
page_1_L_7FC8: /* FF */ R7 = A;
page_1_L_7FC9: /* FF */ R7 = A;
page_1_L_7FCA: /* FF */ R7 = A;
page_1_L_7FCB: /* FF */ R7 = A;
page_1_L_7FCC: /* FF */ R7 = A;
page_1_L_7FCD: /* FF */ R7 = A;
page_1_L_7FCE: /* FF */ R7 = A;
page_1_L_7FCF: /* FF */ R7 = A;
page_1_L_7FD0: /* FF */ R7 = A;
page_1_L_7FD1: /* FF */ R7 = A;
page_1_L_7FD2: /* FF */ R7 = A;
page_1_L_7FD3: /* FF */ R7 = A;
page_1_L_7FD4: /* FF */ R7 = A;
page_1_L_7FD5: /* FF */ R7 = A;
page_1_L_7FD6: /* FF */ R7 = A;
page_1_L_7FD7: /* FF */ R7 = A;
page_1_L_7FD8: /* FF */ R7 = A;
page_1_L_7FD9: /* FF */ R7 = A;
page_1_L_7FDA: /* FF */ R7 = A;
page_1_L_7FDB: /* FF */ R7 = A;
page_1_L_7FDC: /* FF */ R7 = A;
page_1_L_7FDD: /* FF */ R7 = A;
page_1_L_7FDE: /* FF */ R7 = A;
page_1_L_7FDF: /* FF */ R7 = A;
page_1_L_7FE0: /* FF */ R7 = A;
page_1_L_7FE1: /* FF */ R7 = A;
page_1_L_7FE2: /* FF */ R7 = A;
page_1_L_7FE3: /* FF */ R7 = A;
page_1_L_7FE4: /* FF */ R7 = A;
page_1_L_7FE5: /* FF */ R7 = A;
page_1_L_7FE6: /* FF */ R7 = A;
page_1_L_7FE7: /* FF */ R7 = A;
page_1_L_7FE8: /* FF */ R7 = A;
page_1_L_7FE9: /* FF */ R7 = A;
page_1_L_7FEA: /* FF */ R7 = A;
page_1_L_7FEB: /* FF */ R7 = A;
page_1_L_7FEC: /* FF */ R7 = A;
page_1_L_7FED: /* FF */ R7 = A;
page_1_L_7FEE: /* FF */ R7 = A;
page_1_L_7FEF: /* FF */ R7 = A;
page_1_L_7FF0: /* FF */ R7 = A;
page_1_L_7FF1: /* FF */ R7 = A;
page_1_L_7FF2: /* FF */ R7 = A;
page_1_L_7FF3: /* FF */ R7 = A;
page_1_L_7FF4: /* FF */ R7 = A;
page_1_L_7FF5: /* FF */ R7 = A;
page_1_L_7FF6: /* FF */ R7 = A;
page_1_L_7FF7: /* FF */ R7 = A;
page_1_L_7FF8: /* FF */ R7 = A;
page_1_L_7FF9: /* FF */ R7 = A;
page_1_L_7FFA: /* FF */ R7 = A;
page_1_L_7FFB: /* FF */ R7 = A;
page_1_L_7FFC: /* FF */ R7 = A;
page_1_L_7FFD: /* FF */ R7 = A;
page_1_L_7FFE: /* FF */ R7 = A;
page_1_L_7FFF: /* FF */ R7 = A;
page_1_L_8000: /* 03 */ A = rotate_right(A);
page_1_L_8001: /* FC */ R4 = A;
page_1_L_8002: /* 00 */ /* idle padding / synchronization */
page_1_L_8003: /* 32 */ return_from_interrupt();
page_1_L_8004: /* 03 */ A = rotate_right(A);
page_1_L_8005: /* E8 */ A = R0;
page_1_L_8006: /* 06 */ @R0 += 1;
page_1_L_8007: /* 40 0A */ if (carry) goto L_8013;
page_1_L_8009: /* 8C 02 */ iram_0x02 = R4;
page_1_L_800B: /* EE */ A = R6;
page_1_L_800C: /* 01 */ goto L_8000; // AJMP
page_1_L_800E: /* 00 */ /* idle padding / synchronization */
page_1_L_800F: /* B4 00 B4 */ if (A != 0x00) goto L_7FC6;
page_1_L_8012: /* 0A */ R2 += 1;
page_1_L_8013: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_8014: /* 0C */ R4 += 1;
page_1_L_8015: /* 08 */ R0 += 1;
page_1_L_8016: /* 6D */ A ^= R5;
page_1_L_8017: /* 00 */ /* idle padding / synchronization */
page_1_L_8018: /* FA */ R2 = A;
page_1_L_8019: /* 00 */ /* idle padding / synchronization */
page_1_L_801A: /* 32 */ return_from_interrupt();

/* VERIFIED FUNCTION page 1 0x8087: module_bank_entry_jump_8000 */
page_1_L_8087: /* 01 */ goto L_8000; // AJMP

/* VERIFIED FUNCTION page 1 0x811A: module_bank_entry_jump_8000_alt */
page_1_L_811A: /* 01 */ goto L_8000; // AJMP
page_1_L_812C: /* 01 */ goto L_8000; // AJMP
page_1_L_81F0: /* 7E 00 */ R6 = 0x00;
page_1_L_81F2: /* 7D 3C */ R5 = 0x3C;
page_1_L_81F4: /* 12 79 26 */ call sub_7926();
page_1_L_81F7: /* EF */ A = R7;
page_1_L_81F8: /* 2B */ A += R3;
page_1_L_81F9: /* FB */ R3 = A;
page_1_L_81FA: /* EE */ A = R6;
page_1_L_81FB: /* 3A */ A += R2 + carry;
page_1_L_81FC: /* FA */ R2 = A;
page_1_L_81FD: /* A3 */ DPTR++;
page_1_L_81FE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_81FF: /* FF */ R7 = A;
page_1_L_8200: /* 7E 00 */ R6 = 0x00;
page_1_L_8202: /* 7C 02 */ R4 = 0x02;
page_1_L_8204: /* 7D 58 */ R5 = 0x58;
page_1_L_8206: /* 12 79 26 */ call sub_7926();
page_1_L_8209: /* EF */ A = R7;
page_1_L_820A: /* 2B */ A += R3;
page_1_L_820B: /* FB */ R3 = A;
page_1_L_820C: /* EE */ A = R6;
page_1_L_820D: /* 3A */ A += R2 + carry;
page_1_L_820E: /* FA */ R2 = A;
page_1_L_820F: /* A3 */ DPTR++;
page_1_L_8210: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_8211: /* FF */ R7 = A;
page_1_L_8212: /* 7E 00 */ R6 = 0x00;
page_1_L_8214: /* 7C 0E */ R4 = 0x0E;
page_1_L_8216: /* 7D 10 */ R5 = 0x10;
page_1_L_8218: /* 12 79 26 */ call sub_7926();
page_1_L_821B: /* EF */ A = R7;
page_1_L_821C: /* 2B */ A += R3;
page_1_L_821D: /* FF */ R7 = A;
page_1_L_821E: /* EE */ A = R6;
page_1_L_821F: /* 3A */ A += R2 + carry;
page_1_L_8220: /* FE */ R6 = A;
page_1_L_8221: /* E4 */ A = 0;
page_1_L_8222: /* FC */ R4 = A;
page_1_L_8223: /* FD */ R5 = A;
page_1_L_8224: /* 12 7C 6F */ call sub_7C6F();
page_1_L_8227: /* 90 17 F4 */ DPTR = 0x17F4;
page_1_L_822A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_822B: /* FF */ R7 = A;
page_1_L_822C: /* E4 */ A = 0;
page_1_L_822D: /* FC */ R4 = A;
page_1_L_822E: /* FD */ R5 = A;
page_1_L_822F: /* FE */ R6 = A;
page_1_L_8230: /* 12 7C 6F */ call sub_7C6F();
page_1_L_8233: /* 7F A0 */ R7 = 0xA0;
page_1_L_8235: /* 7E 8C */ R6 = 0x8C;
page_1_L_8237: /* 7D 00 */ R5 = 0x00;
page_1_L_8239: /* 7C 00 */ R4 = 0x00;
page_1_L_823B: /* 12 7A CF */ call sub_7ACF();
page_1_L_823E: /* 12 7A A8 */ call sub_7AA8();
page_1_L_8241: /* 8F 62 */ iram_0x62 = R7;
page_1_L_8243: /* 8E 61 */ iram_0x61 = R6;
page_1_L_8245: /* 8D 60 */ iram_0x60 = R5;
page_1_L_8247: /* 8C 5F */ iram_0x5F = R4;
page_1_L_8249: /* 7F FF */ R7 = 0xFF;
page_1_L_824B: /* 7E FF */ R6 = 0xFF;
page_1_L_824D: /* 7D FF */ R5 = 0xFF;
page_1_L_824F: /* 7C FF */ R4 = 0xFF;
page_1_L_8251: /* 12 7C 6F */ call sub_7C6F();
page_1_L_8254: /* 90 06 29 */ DPTR = 0x0629;
page_1_L_8257: /* 12 7B EE */ call sub_7BEE();
page_1_L_825A: /* 12 7B 9C */ call sub_7B9C();
page_1_L_825D: /* 70 0F */ if (A != 0) goto L_826E;
page_1_L_825F: /* AF 62 */ R7 = iram_0x62;
page_1_L_8261: /* AE 61 */ R6 = iram_0x61;
page_1_L_8263: /* AD 60 */ R5 = iram_0x60;
page_1_L_8265: /* AC 5F */ R4 = iram_0x5F;
page_1_L_8267: /* 90 06 29 */ DPTR = 0x0629;
page_1_L_826A: /* 12 7C 26 */ call sub_7C26();
page_1_L_826D: /* 22 */ return;
page_1_L_826E: /* 90 06 29 */ DPTR = 0x0629;
page_1_L_8271: /* 12 7B EE */ call sub_7BEE();
page_1_L_8274: /* 12 7C 6F */ call sub_7C6F();
page_1_L_8277: /* AF 62 */ R7 = iram_0x62;
page_1_L_8279: /* AE 61 */ R6 = iram_0x61;
page_1_L_827B: /* AD 60 */ R5 = iram_0x60;
page_1_L_827D: /* AC 5F */ R4 = iram_0x5F;
page_1_L_827F: /* 12 7B 9C */ call sub_7B9C();
page_1_L_8282: /* 50 11 */ if (!carry) goto L_8295;
page_1_L_8284: /* E5 62 */ A = iram_0x62;
page_1_L_8286: /* 24 80 */ A += 0x80;
page_1_L_8288: /* FF */ R7 = A;
page_1_L_8289: /* 90 06 2C */ DPTR = 0x062C;
page_1_L_828C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_828D: /* FE */ R6 = A;
page_1_L_828E: /* C3 */ carry = 0;
page_1_L_828F: /* EF */ A = R7;
page_1_L_8290: /* 9E */ A -= R6 + carry;
page_1_L_8291: /* F5 63 */ iram_0x63 = A;
page_1_L_8293: /* 80 0B */ goto L_82A0; // short jump
page_1_L_8295: /* 90 06 2C */ DPTR = 0x062C;
page_1_L_8298: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_8299: /* FF */ R7 = A;
page_1_L_829A: /* C3 */ carry = 0;
page_1_L_829B: /* E5 62 */ A = iram_0x62;
page_1_L_829D: /* 9F */ A -= R7 + carry;
page_1_L_829E: /* F5 63 */ iram_0x63 = A;
page_1_L_82A0: /* E5 63 */ A = iram_0x63;
page_1_L_82A2: /* D3 */ carry = 1;
page_1_L_82A3: /* 94 00 */ A = A - 0x00 - carry;
page_1_L_82A5: /* 40 1B */ if (carry) goto L_82C2;
page_1_L_82A7: /* E5 63 */ A = iram_0x63;
page_1_L_82A9: /* C3 */ carry = 0;
page_1_L_82AA: /* 94 06 */ A = A - 0x06 - carry;
page_1_L_82AC: /* 50 14 */ if (!carry) goto L_82C2;
page_1_L_82AE: /* E4 */ A = 0;
page_1_L_82AF: /* 90 06 1C */ DPTR = 0x061C;
page_1_L_82B2: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_82B3: /* AF 62 */ R7 = iram_0x62;
page_1_L_82B5: /* AE 61 */ R6 = iram_0x61;
page_1_L_82B7: /* AD 60 */ R5 = iram_0x60;
page_1_L_82B9: /* AC 5F */ R4 = iram_0x5F;
page_1_L_82BB: /* 90 06 29 */ DPTR = 0x0629;
page_1_L_82BE: /* 12 7C 26 */ call sub_7C26();
page_1_L_82C1: /* 22 */ return;
page_1_L_82C2: /* 90 06 1C */ DPTR = 0x061C;
page_1_L_82C5: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_82C6: /* D3 */ carry = 1;
page_1_L_82C7: /* 94 03 */ A = A - 0x03 - carry;
page_1_L_82C9: /* 40 0B */ if (carry) goto L_82D6;
page_1_L_82CB: /* 7F 1A */ R7 = 0x1A;
page_1_L_82CD: /* E4 */ A = 0;
page_1_L_82CE: /* FD */ R5 = A;
page_1_L_82CF: /* 7B 03 */ R3 = 0x03;
page_1_L_82D1: /* FA */ R2 = A;
page_1_L_82D2: /* 12 67 76 */ call sub_6776();
page_1_L_82D5: /* 22 */ return;
page_1_L_82D6: /* 90 06 1C */ DPTR = 0x061C;
page_1_L_82D9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_82DA: /* 04 */ A++;
page_1_L_82DB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_82DC: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x89B6: menu_dispatch_table_selector_bank1 */
page_1_L_89B6: /* 8F 64 */ iram_0x64 = R7;
page_1_L_89B8: /* 8C 65 */ iram_0x65 = R4;
page_1_L_89BA: /* 8D 66 */ iram_0x66 = R5;
page_1_L_89BC: /* E4 */ A = 0;
page_1_L_89BD: /* F5 67 */ iram_0x67 = A;
page_1_L_89BF: /* EF */ A = R7;
page_1_L_89C0: /* B4 09 00 */ if (A != 0x09) goto L_89C3;
page_1_L_89C3: /* 40 03 */ if (carry) goto L_89C8;
page_1_L_89C5: /* 02 8A 84 */ goto L_8A84; // long jump
page_1_L_89C8: /* 90 89 CF */ DPTR = 0x89CF;
page_1_L_89CB: /* F8 */ R0 = A;
page_1_L_89CC: /* 28 */ A += R0;
page_1_L_89CD: /* 28 */ A += R0;
page_1_L_89CE: /* 73 */ goto code_read(A + DPTR);
page_1_L_8A84: /* 7F 16 */ R7 = 0x16;
page_1_L_8A86: /* E4 */ A = 0;
page_1_L_8A87: /* FD */ R5 = A;
page_1_L_8A88: /* E5 64 */ A = iram_0x64;
page_1_L_8A8A: /* FB */ R3 = A;
page_1_L_8A8B: /* 7A 00 */ R2 = 0x00;
page_1_L_8A8D: /* 12 67 76 */ call sub_6776();
page_1_L_8A90: /* AF 67 */ R7 = iram_0x67;
page_1_L_8A92: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x8A93: alarm_dispatch_table_selector_bank1 */
page_1_L_8A93: /* 8F 64 */ iram_0x64 = R7;
page_1_L_8A95: /* 8C 65 */ iram_0x65 = R4;
page_1_L_8A97: /* 8D 66 */ iram_0x66 = R5;
page_1_L_8A99: /* E4 */ A = 0;
page_1_L_8A9A: /* F5 67 */ iram_0x67 = A;
page_1_L_8A9C: /* EF */ A = R7;
page_1_L_8A9D: /* B4 09 00 */ if (A != 0x09) goto L_8AA0;
page_1_L_8AA0: /* 40 03 */ if (carry) goto L_8AA5;
page_1_L_8AA2: /* 02 8B 82 */ goto L_8B82; // long jump
page_1_L_8AA5: /* 90 8A AC */ DPTR = 0x8AAC;
page_1_L_8AA8: /* F8 */ R0 = A;
page_1_L_8AA9: /* 28 */ A += R0;
page_1_L_8AAA: /* 28 */ A += R0;
page_1_L_8AAB: /* 73 */ goto code_read(A + DPTR);
page_1_L_8B82: /* 7F 16 */ R7 = 0x16;
page_1_L_8B84: /* E4 */ A = 0;
page_1_L_8B85: /* FD */ R5 = A;
page_1_L_8B86: /* E5 64 */ A = iram_0x64;
page_1_L_8B88: /* FB */ R3 = A;
page_1_L_8B89: /* 7A 00 */ R2 = 0x00;
page_1_L_8B8B: /* 12 67 76 */ call sub_6776();
page_1_L_8B8E: /* AF 67 */ R7 = iram_0x67;
page_1_L_8B90: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x8B91: setup_dispatch_table_selector_bank1 */
page_1_L_8B91: /* 8F 5F */ iram_0x5F = R7;
page_1_L_8B93: /* 8C 60 */ iram_0x60 = R4;
page_1_L_8B95: /* 8D 61 */ iram_0x61 = R5;
page_1_L_8B97: /* E4 */ A = 0;
page_1_L_8B98: /* F5 62 */ iram_0x62 = A;
page_1_L_8B9A: /* EF */ A = R7;
page_1_L_8B9B: /* B4 09 00 */ if (A != 0x09) goto L_8B9E;
page_1_L_8B9E: /* 40 03 */ if (carry) goto L_8BA3;
page_1_L_8BA0: /* 02 8C D7 */ goto L_8CD7; // long jump
page_1_L_8BA3: /* 90 8B AA */ DPTR = 0x8BAA;
page_1_L_8BA6: /* F8 */ R0 = A;
page_1_L_8BA7: /* 28 */ A += R0;
page_1_L_8BA8: /* 28 */ A += R0;
page_1_L_8BA9: /* 73 */ goto code_read(A + DPTR);
page_1_L_8CD7: /* 7F 16 */ R7 = 0x16;
page_1_L_8CD9: /* E4 */ A = 0;
page_1_L_8CDA: /* FD */ R5 = A;
page_1_L_8CDB: /* E5 5F */ A = iram_0x5F;
page_1_L_8CDD: /* FB */ R3 = A;
page_1_L_8CDE: /* 7A 00 */ R2 = 0x00;
page_1_L_8CE0: /* 12 67 76 */ call sub_6776();
page_1_L_8CE3: /* AF 62 */ R7 = iram_0x62;
page_1_L_8CE5: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x8E07: patient_mode_dispatch_table_selector_bank1 */
page_1_L_8E07: /* 8F 64 */ iram_0x64 = R7;
page_1_L_8E09: /* 8C 65 */ iram_0x65 = R4;
page_1_L_8E0B: /* 8D 66 */ iram_0x66 = R5;
page_1_L_8E0D: /* E4 */ A = 0;
page_1_L_8E0E: /* F5 67 */ iram_0x67 = A;
page_1_L_8E10: /* EF */ A = R7;
page_1_L_8E11: /* B4 09 00 */ if (A != 0x09) goto L_8E14;
page_1_L_8E14: /* 40 03 */ if (carry) goto L_8E19;
page_1_L_8E16: /* 02 8E EC */ goto L_8EEC; // long jump
page_1_L_8E19: /* 90 8E 20 */ DPTR = 0x8E20;
page_1_L_8E1C: /* F8 */ R0 = A;
page_1_L_8E1D: /* 28 */ A += R0;
page_1_L_8E1E: /* 28 */ A += R0;
page_1_L_8E1F: /* 73 */ goto code_read(A + DPTR);
page_1_L_8EEC: /* 7F 16 */ R7 = 0x16;
page_1_L_8EEE: /* E4 */ A = 0;
page_1_L_8EEF: /* FD */ R5 = A;
page_1_L_8EF0: /* E5 64 */ A = iram_0x64;
page_1_L_8EF2: /* FB */ R3 = A;
page_1_L_8EF3: /* 7A 00 */ R2 = 0x00;
page_1_L_8EF5: /* 12 67 76 */ call sub_6776();
page_1_L_8EF8: /* AF 67 */ R7 = iram_0x67;
page_1_L_8EFA: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x9106: equipment_alert_threshold_writer_ee39 */
page_1_L_9106: /* 90 EE 39 */ DPTR = 0xEE39;
page_1_L_9109: /* EF */ A = R7;
page_1_L_910A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_910B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_910C: /* D3 */ carry = 1;
page_1_L_910D: /* 94 0C */ A = A - 0x0C - carry;
page_1_L_910F: /* 40 09 */ if (carry) goto L_911A;
page_1_L_9111: /* 7F B2 */ R7 = 0xB2;
page_1_L_9113: /* E4 */ A = 0;
page_1_L_9114: /* FD */ R5 = A;
page_1_L_9115: /* FB */ R3 = A;
page_1_L_9116: /* FA */ R2 = A;
page_1_L_9117: /* 12 67 76 */ call sub_6776();
page_1_L_911A: /* 7F 00 */ R7 = 0x00;
page_1_L_911C: /* 7E 00 */ R6 = 0x00;
page_1_L_911E: /* 7D 00 */ R5 = 0x00;
page_1_L_9120: /* 7C 00 */ R4 = 0x00;
page_1_L_9122: /* 12 7C 6F */ call sub_7C6F();
page_1_L_9125: /* 90 EE 3A */ DPTR = 0xEE3A;
page_1_L_9128: /* 12 7B EE */ call sub_7BEE();
page_1_L_912B: /* 12 7B 9C */ call sub_7B9C();
page_1_L_912E: /* 50 09 */ if (!carry) goto L_9139;
page_1_L_9130: /* 7F B3 */ R7 = 0xB3;
page_1_L_9132: /* E4 */ A = 0;
page_1_L_9133: /* FD */ R5 = A;
page_1_L_9134: /* FB */ R3 = A;
page_1_L_9135: /* FA */ R2 = A;
page_1_L_9136: /* 12 67 76 */ call sub_6776();
page_1_L_9139: /* 90 EE 3E */ DPTR = 0xEE3E;
page_1_L_913C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_913D: /* FF */ R7 = A;
page_1_L_913E: /* 90 EE 39 */ DPTR = 0xEE39;
page_1_L_9141: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9142: /* FB */ R3 = A;
page_1_L_9143: /* 75 F0 05 */ B = 0x05; // initialize SFR
page_1_L_9146: /* A4 24 */ A, B = multiply(A, B);
page_1_L_9148: /* 65 F5 */ A ^= sfr_0xF5;
page_1_L_914A: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_914C: /* 34 6A */ A += 0x6A + carry;
page_1_L_914E: /* F5 83 */ DPH = A;
page_1_L_9150: /* EF */ A = R7;
page_1_L_9151: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9152: /* 90 EE 3A */ DPTR = 0xEE3A;
page_1_L_9155: /* 12 7B EE */ call sub_7BEE();
page_1_L_9158: /* EB */ A = R3;
page_1_L_9159: /* 75 F0 05 */ B = 0x05; // initialize SFR
page_1_L_915C: /* A4 24 */ A, B = multiply(A, B);
page_1_L_915E: /* 61 */ goto L_9300; // AJMP

/* VERIFIED FUNCTION page 1 0x916A: equipment_alert_threshold_writer_ee36 */
page_1_L_916A: /* 90 EE 36 */ DPTR = 0xEE36;
page_1_L_916D: /* EF */ A = R7;
page_1_L_916E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_916F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9170: /* D3 */ carry = 1;
page_1_L_9171: /* 94 0C */ A = A - 0x0C - carry;
page_1_L_9173: /* 40 09 */ if (carry) goto L_917E;
page_1_L_9175: /* 7F B2 */ R7 = 0xB2;
page_1_L_9177: /* E4 */ A = 0;
page_1_L_9178: /* FD */ R5 = A;
page_1_L_9179: /* FB */ R3 = A;
page_1_L_917A: /* FA */ R2 = A;
page_1_L_917B: /* 12 67 76 */ call sub_6776();
page_1_L_917E: /* 90 EE 36 */ DPTR = 0xEE36;
page_1_L_9181: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9182: /* 75 F0 05 */ B = 0x05; // initialize SFR
page_1_L_9185: /* A4 24 */ A, B = multiply(A, B);
page_1_L_9187: /* 61 */ goto L_9300; // AJMP

/* VERIFIED FUNCTION page 1 0x932C: configuration_option_validator */
page_1_L_932C: /* EF */ A = R7;
page_1_L_932D: /* 14 */ A--;
page_1_L_932E: /* 60 15 */ if (A == 0) goto L_9345;
page_1_L_9330: /* 14 */ A--;
page_1_L_9331: /* 60 0F */ if (A == 0) goto L_9342;
page_1_L_9333: /* 24 FA */ A += 0xFA;
page_1_L_9335: /* 60 11 */ if (A == 0) goto L_9348;
page_1_L_9337: /* 24 F8 */ A += 0xF8;
page_1_L_9339: /* 60 10 */ if (A == 0) goto L_934B;
page_1_L_933B: /* 24 0C */ A += 0x0C;
page_1_L_933D: /* 70 0F */ if (A != 0) goto L_934E;
page_1_L_933F: /* 7F 01 */ R7 = 0x01;
page_1_L_9341: /* 22 */ return;
page_1_L_9342: /* 7F 02 */ R7 = 0x02;
page_1_L_9344: /* 22 */ return;
page_1_L_9345: /* 7F 03 */ R7 = 0x03;
page_1_L_9347: /* 22 */ return;
page_1_L_9348: /* 7F 04 */ R7 = 0x04;
page_1_L_934A: /* 22 */ return;
page_1_L_934B: /* 7F 00 */ R7 = 0x00;
page_1_L_934D: /* 22 */ return;
page_1_L_934E: /* 7F B1 */ R7 = 0xB1;
page_1_L_9350: /* E4 */ A = 0;
page_1_L_9351: /* FD */ R5 = A;
page_1_L_9352: /* FB */ R3 = A;
page_1_L_9353: /* FA */ R2 = A;
page_1_L_9354: /* 12 67 76 */ call sub_6776();
page_1_L_9357: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x9358: module_status_register_writer_ee62 */
page_1_L_9358: /* 90 EE 62 */ DPTR = 0xEE62;
page_1_L_935B: /* EF */ A = R7;
page_1_L_935C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_935D: /* 12 96 84 */ call sub_9684();
page_1_L_9360: /* EF */ A = R7;
page_1_L_9361: /* 4E */ A |= R6;
page_1_L_9362: /* 60 5E */ if (A == 0) goto L_93C2;
page_1_L_9364: /* 90 EE 62 */ DPTR = 0xEE62;
page_1_L_9367: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9368: /* FD */ R5 = A;
page_1_L_9369: /* EF */ A = R7;
page_1_L_936A: /* 24 04 */ A += 0x04;
page_1_L_936C: /* F5 82 */ DPL = A;
page_1_L_936E: /* E4 */ A = 0;
page_1_L_936F: /* 3E */ A += R6 + carry;
page_1_L_9370: /* F5 83 */ DPH = A;
page_1_L_9372: /* ED */ A = R5;
page_1_L_9373: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9374: /* 8F 82 */ DPL = R7;
page_1_L_9376: /* 8E 83 */ DPH = R6;
page_1_L_9378: /* E4 */ A = 0;
page_1_L_9379: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_937A: /* A3 */ DPTR++;
page_1_L_937B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_937C: /* 90 6A C1 */ DPTR = 0x6AC1;
page_1_L_937F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9380: /* 70 14 */ if (A != 0) goto L_9396;
page_1_L_9382: /* 90 6A C4 */ DPTR = 0x6AC4;
page_1_L_9385: /* EE */ A = R6;
page_1_L_9386: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9387: /* A3 */ DPTR++;
page_1_L_9388: /* EF */ A = R7;
page_1_L_9389: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_938A: /* F5 82 */ DPL = A;
page_1_L_938C: /* 8E 83 */ DPH = R6;
page_1_L_938E: /* A3 */ DPTR++;
page_1_L_938F: /* A3 */ DPTR++;
page_1_L_9390: /* E4 */ A = 0;
page_1_L_9391: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9392: /* A3 */ DPTR++;
page_1_L_9393: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9394: /* 80 1C */ goto L_93B2; // short jump
page_1_L_9396: /* 90 6A C2 */ DPTR = 0x6AC2;
page_1_L_9399: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_939A: /* FC */ R4 = A;
page_1_L_939B: /* A3 */ DPTR++;
page_1_L_939C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_939D: /* FD */ R5 = A;
page_1_L_939E: /* F5 82 */ DPL = A;
page_1_L_93A0: /* 8C 83 */ DPH = R4;
page_1_L_93A2: /* EE */ A = R6;
page_1_L_93A3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_93A4: /* A3 */ DPTR++;
page_1_L_93A5: /* EF */ A = R7;
page_1_L_93A6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_93A7: /* F5 82 */ DPL = A;
page_1_L_93A9: /* 8E 83 */ DPH = R6;
page_1_L_93AB: /* A3 */ DPTR++;
page_1_L_93AC: /* A3 */ DPTR++;
page_1_L_93AD: /* EC */ A = R4;
page_1_L_93AE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_93AF: /* A3 */ DPTR++;
page_1_L_93B0: /* ED */ A = R5;
page_1_L_93B1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_93B2: /* 90 6A C2 */ DPTR = 0x6AC2;
page_1_L_93B5: /* EE */ A = R6;
page_1_L_93B6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_93B7: /* A3 */ DPTR++;
page_1_L_93B8: /* EF */ A = R7;
page_1_L_93B9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_93BA: /* 90 6A C1 */ DPTR = 0x6AC1;
page_1_L_93BD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_93BE: /* 04 */ A++;
page_1_L_93BF: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_93C0: /* D2 3A */ set_bit(0x3A);
page_1_L_93C2: /* 22 */ return;
page_1_L_93F5: /* DA */ if (--R2 != 0) goto L_93F6;
page_1_L_93F6: /* 80 0C */ goto L_9404; // short jump
page_1_L_9404: /* 90 6A C1 */ DPTR = 0x6AC1;
page_1_L_9407: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9408: /* D3 */ carry = 1;
page_1_L_9409: /* 94 0A */ A = A - 0x0A - carry;
page_1_L_940B: /* 40 09 */ if (carry) goto L_9416;
page_1_L_940D: /* 7F B5 */ R7 = 0xB5;
page_1_L_940F: /* E4 */ A = 0;
page_1_L_9410: /* FD */ R5 = A;
page_1_L_9411: /* FB */ R3 = A;
page_1_L_9412: /* FA */ R2 = A;
page_1_L_9413: /* 12 67 76 */ call sub_6776();
page_1_L_9416: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x9684: module_table_entry_scanner */
page_1_L_9684: /* 7E 6A */ R6 = 0x6A;
page_1_L_9686: /* 7F D3 */ R7 = 0xD3;
page_1_L_9688: /* E4 */ A = 0;
page_1_L_9689: /* FD */ R5 = A;
page_1_L_968A: /* ED */ A = R5;
page_1_L_968B: /* C3 */ carry = 0;
page_1_L_968C: /* 94 0A */ A = A - 0x0A - carry;
page_1_L_968E: /* 50 17 */ if (!carry) goto L_96A7;
page_1_L_9690: /* EF */ A = R7;
page_1_L_9691: /* 24 04 */ A += 0x04;
page_1_L_9693: /* F5 82 */ DPL = A;
page_1_L_9695: /* E4 */ A = 0;
page_1_L_9696: /* 3E */ A += R6 + carry;
page_1_L_9697: /* F5 83 */ DPH = A;
page_1_L_9699: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_969A: /* 70 01 */ if (A != 0) goto L_969D;
page_1_L_969C: /* 22 */ return;
page_1_L_969D: /* 0D */ R5 += 1;
page_1_L_969E: /* 74 05 */ A = 0x05;
page_1_L_96A0: /* 2F */ A += R7;
page_1_L_96A1: /* FF */ R7 = A;
page_1_L_96A2: /* E4 */ A = 0;
page_1_L_96A3: /* 3E */ A += R6 + carry;
page_1_L_96A4: /* FE */ R6 = A;
page_1_L_96A5: /* 80 E3 */ goto L_968A; // short jump
page_1_L_96A7: /* 7F B6 */ R7 = 0xB6;
page_1_L_96A9: /* E4 */ A = 0;
page_1_L_96AA: /* FD */ R5 = A;
page_1_L_96AB: /* FB */ R3 = A;
page_1_L_96AC: /* FA */ R2 = A;
page_1_L_96AD: /* 12 67 76 */ call sub_6776();
page_1_L_96B0: /* 7E 00 */ R6 = 0x00;
page_1_L_96B2: /* 7F 00 */ R7 = 0x00;
page_1_L_96B4: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x9B42: module_feature_enable_sequence */
page_1_L_9B42: /* 90 EE 30 */ DPTR = 0xEE30;
page_1_L_9B45: /* EF */ A = R7;
page_1_L_9B46: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9B47: /* 12 9E FC */ call sub_9EFC();
page_1_L_9B4A: /* EF */ A = R7;
page_1_L_9B4B: /* 64 07 */ A ^= 0x07;
page_1_L_9B4D: /* 60 41 */ if (A == 0) goto L_9B90;
page_1_L_9B4F: /* 7F 01 */ R7 = 0x01;
page_1_L_9B51: /* 12 1A 41 */ call sub_1A41();
page_1_L_9B54: /* 7F 01 */ R7 = 0x01;
page_1_L_9B56: /* 90 EE 30 */ DPTR = 0xEE30;
page_1_L_9B59: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9B5A: /* FD */ R5 = A;
page_1_L_9B5B: /* 12 1B 06 */ call sub_1B06();
page_1_L_9B5E: /* 90 EE 30 */ DPTR = 0xEE30;
page_1_L_9B61: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9B62: /* FF */ R7 = A;
page_1_L_9B63: /* 12 9B 91 */ call sub_9B91();
page_1_L_9B66: /* 7F 01 */ R7 = 0x01;
page_1_L_9B68: /* 12 1B 20 */ call sub_1B20();
page_1_L_9B6B: /* 90 EE 31 */ DPTR = 0xEE31;
page_1_L_9B6E: /* EE */ A = R6;
page_1_L_9B6F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9B70: /* A3 */ DPTR++;
page_1_L_9B71: /* EF */ A = R7;
page_1_L_9B72: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9B73: /* 90 EE 32 */ DPTR = 0xEE32;
page_1_L_9B76: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9B77: /* 54 BF */ A &= 0xBF;
page_1_L_9B79: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9B7A: /* 7F 01 */ R7 = 0x01;
page_1_L_9B7C: /* 90 EE 31 */ DPTR = 0xEE31;
page_1_L_9B7F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9B80: /* FC */ R4 = A;
page_1_L_9B81: /* A3 */ DPTR++;
page_1_L_9B82: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9B83: /* FD */ R5 = A;
page_1_L_9B84: /* 12 1B 43 */ call sub_1B43();
page_1_L_9B87: /* 90 13 4C */ DPTR = 0x134C;
page_1_L_9B8A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9B8B: /* B4 05 02 */ if (A != 0x05) goto L_9B90;
page_1_L_9B8E: /* D2 00 */ set_bit(0x00);
page_1_L_9B90: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x9B91: module_fault_threshold_alert */
page_1_L_9B91: /* 90 EE 33 */ DPTR = 0xEE33;
page_1_L_9B94: /* EF */ A = R7;
page_1_L_9B95: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9B96: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9B97: /* C3 */ carry = 0;
page_1_L_9B98: /* 94 10 */ A = A - 0x10 - carry;
page_1_L_9B9A: /* 40 0C */ if (carry) goto L_9BA8;
page_1_L_9B9C: /* 7F C7 */ R7 = 0xC7;
page_1_L_9B9E: /* E4 */ A = 0;
page_1_L_9B9F: /* FD */ R5 = A;
page_1_L_9BA0: /* FB */ R3 = A;
page_1_L_9BA1: /* FA */ R2 = A;
page_1_L_9BA2: /* 12 67 76 */ call sub_6776();
page_1_L_9BA5: /* 02 9C C5 */ goto L_9CC5; // long jump
page_1_L_9BA8: /* 90 EE 33 */ DPTR = 0xEE33;
page_1_L_9BAB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9BAC: /* 75 F0 07 */ B = 0x07; // initialize SFR
page_1_L_9BAF: /* A4 24 */ A, B = multiply(A, B);
page_1_L_9BB1: /* C7 */ @R1 = A;
page_1_L_9BB2: /* F5 82 */ DPL = A;
page_1_L_9BB4: /* E4 */ A = 0;
page_1_L_9BB5: /* 34 80 */ A += 0x80 + carry;
page_1_L_9BB7: /* F5 83 */ DPH = A;
page_1_L_9BB9: /* E4 */ A = 0;
page_1_L_9BBA: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_9BBB: /* 60 07 */ if (A == 0) goto L_9BC4;
page_1_L_9BBD: /* 90 6A B1 */ DPTR = 0x6AB1;
page_1_L_9BC0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9BC1: /* 44 20 */ A |= 0x20;
page_1_L_9BC3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9BC4: /* 90 EE 33 */ DPTR = 0xEE33;
page_1_L_9BC7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9BC8: /* FF */ R7 = A;
page_1_L_9BC9: /* 90 6A BC */ DPTR = 0x6ABC;
page_1_L_9BCC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9BCD: /* 64 05 */ A ^= 0x05;
page_1_L_9BCF: /* 60 20 */ if (A == 0) goto L_9BF1;
page_1_L_9BD1: /* EF */ A = R7;
page_1_L_9BD2: /* 64 06 */ A ^= 0x06;
page_1_L_9BD4: /* 60 1B */ if (A == 0) goto L_9BF1;
page_1_L_9BD6: /* 90 13 56 */ DPTR = 0x1356;
page_1_L_9BD9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9BDA: /* 70 15 */ if (A != 0) goto L_9BF1;
page_1_L_9BDC: /* 90 14 33 */ DPTR = 0x1433;
page_1_L_9BDF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9BE0: /* 90 13 59 */ DPTR = 0x1359;
page_1_L_9BE3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9BE4: /* 90 13 56 */ DPTR = 0x1356;
page_1_L_9BE7: /* 74 01 */ A = 0x01;
page_1_L_9BE9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9BEA: /* 90 13 57 */ DPTR = 0x1357;
page_1_L_9BED: /* EF */ A = R7;
page_1_L_9BEE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9BEF: /* D2 03 */ set_bit(0x03);
page_1_L_9BF1: /* EF */ A = R7;
page_1_L_9BF2: /* 75 F0 07 */ B = 0x07; // initialize SFR
page_1_L_9BF5: /* A4 24 */ A, B = multiply(A, B);
page_1_L_9BF7: /* C9 */ exchange(A, R1);
page_1_L_9BF8: /* F5 82 */ DPL = A;
page_1_L_9BFA: /* E4 */ A = 0;
page_1_L_9BFB: /* 34 80 */ A += 0x80 + carry;
page_1_L_9BFD: /* F5 83 */ DPH = A;
page_1_L_9BFF: /* E4 */ A = 0;
page_1_L_9C00: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_9C01: /* 60 06 */ if (A == 0) goto L_9C09;
page_1_L_9C03: /* 20 39 */ if_set(bit_0x39, L_9C05);
page_1_L_9C05: /* 03 */ A = rotate_right(A);
page_1_L_9C06: /* 12 DF 5B */ call sub_DF5B();
page_1_L_9C08: /* 5B */ A &= R3;
page_1_L_9C09: /* 90 EE 33 */ DPTR = 0xEE33;
page_1_L_9C0C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9C0D: /* 75 F0 07 */ B = 0x07; // initialize SFR
page_1_L_9C10: /* A4 24 */ A, B = multiply(A, B);
page_1_L_9C12: /* C5 F5 */ exchange(A, sfr_0xF5);
page_1_L_9C14: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_9C16: /* 34 80 */ A += 0x80 + carry;
page_1_L_9C18: /* F5 83 */ DPH = A;
page_1_L_9C1A: /* E4 */ A = 0;
page_1_L_9C1B: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_9C1C: /* 60 05 */ if (A == 0) goto L_9C23;
page_1_L_9C1E: /* 7F 04 */ R7 = 0x04;
page_1_L_9C20: /* 12 93 58 */ call sub_9358();
page_1_L_9C23: /* 90 EE 33 */ DPTR = 0xEE33;
page_1_L_9C26: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9C27: /* 75 F0 07 */ B = 0x07; // initialize SFR
page_1_L_9C2A: /* A4 24 */ A, B = multiply(A, B);
page_1_L_9C2C: /* C6 */ @R0 = A;
page_1_L_9C2D: /* F5 82 */ DPL = A;
page_1_L_9C2F: /* E4 */ A = 0;
page_1_L_9C30: /* 34 80 */ A += 0x80 + carry;
page_1_L_9C32: /* F5 83 */ DPH = A;
page_1_L_9C34: /* E4 */ A = 0;
page_1_L_9C35: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_9C36: /* 60 5B */ if (A == 0) goto L_9C93;
page_1_L_9C38: /* 7F 01 */ R7 = 0x01;
page_1_L_9C3A: /* 12 1B 20 */ call sub_1B20();
page_1_L_9C3D: /* 90 EE 34 */ DPTR = 0xEE34;
page_1_L_9C40: /* EE */ A = R6;
page_1_L_9C41: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9C42: /* A3 */ DPTR++;
page_1_L_9C43: /* EF */ A = R7;
page_1_L_9C44: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9C45: /* 90 EE 35 */ DPTR = 0xEE35;
page_1_L_9C48: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9C49: /* 44 04 */ A |= 0x04;
page_1_L_9C4B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9C4C: /* 7F 01 */ R7 = 0x01;
page_1_L_9C4E: /* 90 EE 34 */ DPTR = 0xEE34;
page_1_L_9C51: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9C52: /* FC */ R4 = A;
page_1_L_9C53: /* A3 */ DPTR++;
page_1_L_9C54: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9C55: /* FD */ R5 = A;
page_1_L_9C56: /* 12 1B 43 */ call sub_1B43();
page_1_L_9C59: /* E4 */ A = 0;
page_1_L_9C5A: /* 90 6A BA */ DPTR = 0x6ABA;
page_1_L_9C5D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9C5E: /* 7F 04 */ R7 = 0x04;
page_1_L_9C60: /* 12 91 6A */ call sub_916A();
page_1_L_9C63: /* 12 DD C0 */ call sub_DDC0();
page_1_L_9C66: /* 12 DE CB */ call sub_DECB();
page_1_L_9C69: /* 12 DE 4B */ call sub_DE4B();
page_1_L_9C6C: /* 12 DE 6A */ call sub_DE6A();
page_1_L_9C6F: /* 12 DE 89 */ call sub_DE89();
page_1_L_9C72: /* 7F 01 */ R7 = 0x01;
page_1_L_9C74: /* 90 EE 3A */ DPTR = 0xEE3A;
page_1_L_9C77: /* 12 7C 32 */ call sub_7C32();
page_1_L_9C7A: /* 00 */ /* idle padding / synchronization */
page_1_L_9C7B: /* 00 */ /* idle padding / synchronization */
page_1_L_9C7C: /* 00 */ /* idle padding / synchronization */
page_1_L_9C7D: /* 0A */ R2 += 1;
page_1_L_9C7E: /* 90 EE 3E */ DPTR = 0xEE3E;
page_1_L_9C81: /* 74 18 */ A = 0x18;
page_1_L_9C83: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9C84: /* 12 91 06 */ call sub_9106();
page_1_L_9C87: /* 90 6B 2A */ DPTR = 0x6B2A;
page_1_L_9C8A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9C8B: /* 44 10 */ A |= 0x10;
page_1_L_9C8D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9C8E: /* 7F 05 */ R7 = 0x05;
page_1_L_9C90: /* 12 16 D3 */ call sub_16D3();
page_1_L_9C93: /* 90 EE 33 */ DPTR = 0xEE33;
page_1_L_9C96: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9C97: /* 75 F0 07 */ B = 0x07; // initialize SFR
page_1_L_9C9A: /* A4 24 */ A, B = multiply(A, B);
page_1_L_9C9C: /* CA */ exchange(A, R2);
page_1_L_9C9D: /* F5 82 */ DPL = A;
page_1_L_9C9F: /* E4 */ A = 0;
page_1_L_9CA0: /* 34 80 */ A += 0x80 + carry;
page_1_L_9CA2: /* F5 83 */ DPH = A;
page_1_L_9CA4: /* E4 */ A = 0;
page_1_L_9CA5: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_9CA6: /* 60 03 */ if (A == 0) goto L_9CAB;
page_1_L_9CA8: /* 12 1C 66 */ call sub_1C66();
page_1_L_9CAB: /* 90 EE 33 */ DPTR = 0xEE33;
page_1_L_9CAE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9CAF: /* 75 F0 07 */ B = 0x07; // initialize SFR
page_1_L_9CB2: /* A4 24 */ A, B = multiply(A, B);
page_1_L_9CB4: /* CB */ exchange(A, R3);
page_1_L_9CB5: /* F5 82 */ DPL = A;
page_1_L_9CB7: /* E4 */ A = 0;
page_1_L_9CB8: /* 34 80 */ A += 0x80 + carry;
page_1_L_9CBA: /* F5 83 */ DPH = A;
page_1_L_9CBC: /* E4 */ A = 0;
page_1_L_9CBD: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_9CBE: /* 60 05 */ if (A == 0) goto L_9CC5;
page_1_L_9CC0: /* 7F 01 */ R7 = 0x01;
page_1_L_9CC2: /* 12 9C CB */ call sub_9CCB();
page_1_L_9CC5: /* 7F 42 */ R7 = 0x42;
page_1_L_9CC7: /* 12 16 D3 */ call sub_16D3();
page_1_L_9CCA: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x9CCB: expansion_module_enable_flag */
page_1_L_9CCB: /* EF */ A = R7;
page_1_L_9CCC: /* 60 08 */ if (A == 0) goto L_9CD6;
page_1_L_9CCE: /* 90 19 E1 */ DPTR = 0x19E1;
page_1_L_9CD1: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9CD2: /* 44 01 */ A |= 0x01;
page_1_L_9CD4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9CD5: /* 22 */ return;
page_1_L_9CD6: /* 90 19 E1 */ DPTR = 0x19E1;
page_1_L_9CD9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9CDA: /* 54 FE */ A &= 0xFE;
page_1_L_9CDC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_9CDD: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0x9EFC: expansion_module_status_read */
page_1_L_9EFC: /* 90 6C 22 */ DPTR = 0x6C22;
page_1_L_9EFF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_9F00: /* FF */ R7 = A;
page_1_L_9F01: /* 22 */ return;
page_1_L_A039: /* C3 */ carry = 0;
page_1_L_A03A: /* 90 6B E6 */ DPTR = 0x6BE6;
page_1_L_A03D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A03E: /* 94 1E */ A = A - 0x1E - carry;
page_1_L_A040: /* 90 6B E5 */ DPTR = 0x6BE5;
page_1_L_A043: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A044: /* 64 80 */ A ^= 0x80;
page_1_L_A046: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_A048: /* 50 45 */ if (!carry) goto L_A08F;
page_1_L_A04A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A04B: /* FC */ R4 = A;
page_1_L_A04C: /* A3 */ DPTR++;
page_1_L_A04D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A04E: /* FD */ R5 = A;
page_1_L_A04F: /* AE 04 */ R6 = iram_0x04;
page_1_L_A051: /* 78 02 */ R0 = 0x02;
page_1_L_A053: /* C3 */ carry = 0;
page_1_L_A054: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A055: /* CE */ exchange(A, R6);
page_1_L_A056: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A057: /* CE */ exchange(A, R6);
page_1_L_A058: /* D8 */ if (--R0 != 0) goto L_A059;
page_1_L_A059: /* F9 */ R1 = A;
page_1_L_A05A: /* 24 9B */ A += 0x9B;
page_1_L_A05C: /* F5 82 */ DPL = A;
page_1_L_A05E: /* EE */ A = R6;
page_1_L_A05F: /* 34 6C */ A += 0x6C + carry;
page_1_L_A061: /* F5 83 */ DPH = A;
page_1_L_A063: /* 12 7C 32 */ call sub_7C32();
page_1_L_A066: /* 00 */ /* idle padding / synchronization */
page_1_L_A067: /* 00 */ /* idle padding / synchronization */
page_1_L_A068: /* 00 */ /* idle padding / synchronization */
page_1_L_A069: /* 00 */ /* idle padding / synchronization */
page_1_L_A06A: /* ED */ A = R5;
page_1_L_A06B: /* 25 E0 */ A += ACC;
page_1_L_A06D: /* FF */ R7 = A;
page_1_L_A06E: /* EC */ A = R4;
page_1_L_A06F: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A070: /* FE */ R6 = A;
page_1_L_A071: /* 74 27 */ A = 0x27;
page_1_L_A073: /* 2F */ A += R7;
page_1_L_A074: /* F5 82 */ DPL = A;
page_1_L_A076: /* EE */ A = R6;
page_1_L_A077: /* 34 6C */ A += 0x6C + carry;
page_1_L_A079: /* F5 83 */ DPH = A;
page_1_L_A07B: /* E4 */ A = 0;
page_1_L_A07C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A07D: /* A3 */ DPTR++;
page_1_L_A07E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A07F: /* 90 6B E6 */ DPTR = 0x6BE6;
page_1_L_A082: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A083: /* 04 */ A++;
page_1_L_A084: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A085: /* 70 06 */ if (A != 0) goto L_A08D;
page_1_L_A087: /* 90 6B E5 */ DPTR = 0x6BE5;
page_1_L_A08A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A08B: /* 04 */ A++;
page_1_L_A08C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A08D: /* 80 AA */ goto L_A039; // short jump
page_1_L_A08F: /* E4 */ A = 0;
page_1_L_A090: /* 90 6B E5 */ DPTR = 0x6BE5;
page_1_L_A093: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A094: /* A3 */ DPTR++;
page_1_L_A095: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A096: /* C3 */ carry = 0;
page_1_L_A097: /* 90 6B E6 */ DPTR = 0x6BE6;
page_1_L_A09A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A09B: /* 94 0A */ A = A - 0x0A - carry;
page_1_L_A09D: /* 90 6B E5 */ DPTR = 0x6BE5;
page_1_L_A0A0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A0A1: /* 64 80 */ A ^= 0x80;
page_1_L_A0A3: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_A0A5: /* 50 45 */ if (!carry) goto L_A0EC;
page_1_L_A0A7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A0A8: /* FC */ R4 = A;
page_1_L_A0A9: /* A3 */ DPTR++;
page_1_L_A0AA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A0AB: /* FD */ R5 = A;
page_1_L_A0AC: /* AE 04 */ R6 = iram_0x04;
page_1_L_A0AE: /* 78 02 */ R0 = 0x02;
page_1_L_A0B0: /* C3 */ carry = 0;
page_1_L_A0B1: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A0B2: /* CE */ exchange(A, R6);
page_1_L_A0B3: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A0B4: /* CE */ exchange(A, R6);
page_1_L_A0B5: /* D8 */ if (--R0 != 0) goto L_A0B6;
page_1_L_A0B6: /* F9 */ R1 = A;
page_1_L_A0B7: /* 24 F6 */ A += 0xF6;
page_1_L_A0B9: /* F5 82 */ DPL = A;
page_1_L_A0BB: /* EE */ A = R6;
page_1_L_A0BC: /* 34 6B */ A += 0x6B + carry;
page_1_L_A0BE: /* F5 83 */ DPH = A;
page_1_L_A0C0: /* 12 7C 32 */ call sub_7C32();
page_1_L_A0C3: /* 00 */ /* idle padding / synchronization */
page_1_L_A0C4: /* 00 */ /* idle padding / synchronization */
page_1_L_A0C5: /* 00 */ /* idle padding / synchronization */
page_1_L_A0C6: /* 00 */ /* idle padding / synchronization */
page_1_L_A0C7: /* ED */ A = R5;
page_1_L_A0C8: /* 25 E0 */ A += ACC;
page_1_L_A0CA: /* FF */ R7 = A;
page_1_L_A0CB: /* EC */ A = R4;
page_1_L_A0CC: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A0CD: /* FE */ R6 = A;
page_1_L_A0CE: /* 74 C6 */ A = 0xC6;
page_1_L_A0D0: /* 2F */ A += R7;
page_1_L_A0D1: /* F5 82 */ DPL = A;
page_1_L_A0D3: /* EE */ A = R6;
page_1_L_A0D4: /* 34 6B */ A += 0x6B + carry;
page_1_L_A0D6: /* F5 83 */ DPH = A;
page_1_L_A0D8: /* E4 */ A = 0;
page_1_L_A0D9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0DA: /* A3 */ DPTR++;
page_1_L_A0DB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0DC: /* 90 6B E6 */ DPTR = 0x6BE6;
page_1_L_A0DF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A0E0: /* 04 */ A++;
page_1_L_A0E1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0E2: /* 70 06 */ if (A != 0) goto L_A0EA;
page_1_L_A0E4: /* 90 6B E5 */ DPTR = 0x6BE5;
page_1_L_A0E7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A0E8: /* 04 */ A++;
page_1_L_A0E9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0EA: /* 80 AA */ goto L_A096; // short jump
page_1_L_A0EC: /* E4 */ A = 0;
page_1_L_A0ED: /* 90 6B 3A */ DPTR = 0x6B3A;
page_1_L_A0F0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0F1: /* 90 6B EC */ DPTR = 0x6BEC;
page_1_L_A0F4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0F5: /* 90 6C 1E */ DPTR = 0x6C1E;
page_1_L_A0F8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0F9: /* A3 */ DPTR++;
page_1_L_A0FA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0FB: /* 90 6B A7 */ DPTR = 0x6BA7;
page_1_L_A0FE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A0FF: /* 90 6B 56 */ DPTR = 0x6B56;
page_1_L_A102: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A103: /* 90 6B C3 */ DPTR = 0x6BC3;
page_1_L_A106: /* 04 */ A++;
page_1_L_A107: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A108: /* E4 */ A = 0;
page_1_L_A109: /* 90 6B EE */ DPTR = 0x6BEE;
page_1_L_A10C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A10D: /* A3 */ DPTR++;
page_1_L_A10E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A10F: /* 90 6B C1 */ DPTR = 0x6BC1;
page_1_L_A112: /* 74 FF */ A = 0xFF;
page_1_L_A114: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A115: /* A3 */ DPTR++;
page_1_L_A116: /* 74 9C */ A = 0x9C;
page_1_L_A118: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A119: /* 90 6C 23 */ DPTR = 0x6C23;
page_1_L_A11C: /* 74 05 */ A = 0x05;
page_1_L_A11E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A11F: /* A3 */ DPTR++;
page_1_L_A120: /* 74 46 */ A = 0x46;
page_1_L_A122: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A123: /* E4 */ A = 0;
page_1_L_A124: /* 90 6B BC */ DPTR = 0x6BBC;
page_1_L_A127: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A128: /* 90 6B F2 */ DPTR = 0x6BF2;
page_1_L_A12B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A12C: /* 90 6B F2 */ DPTR = 0x6BF2;
page_1_L_A12F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A130: /* FF */ R7 = A;
page_1_L_A131: /* C3 */ carry = 0;
page_1_L_A132: /* 94 08 */ A = A - 0x08 - carry;
page_1_L_A134: /* 50 18 */ if (!carry) goto L_A14E;
page_1_L_A136: /* EF */ A = R7;
page_1_L_A137: /* 25 E0 */ A += ACC;
page_1_L_A139: /* 24 65 */ A += 0x65;
page_1_L_A13B: /* F5 82 */ DPL = A;
page_1_L_A13D: /* E4 */ A = 0;
page_1_L_A13E: /* 34 6C */ A += 0x6C + carry;
page_1_L_A140: /* F5 83 */ DPH = A;
page_1_L_A142: /* E4 */ A = 0;
page_1_L_A143: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A144: /* A3 */ DPTR++;
page_1_L_A145: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A146: /* 90 6B F2 */ DPTR = 0x6BF2;
page_1_L_A149: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A14A: /* 04 */ A++;
page_1_L_A14B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A14C: /* 80 DE */ goto L_A12C; // short jump
page_1_L_A14E: /* E4 */ A = 0;
page_1_L_A14F: /* 90 6B AF */ DPTR = 0x6BAF;
page_1_L_A152: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A153: /* 90 6B 9B */ DPTR = 0x6B9B;
page_1_L_A156: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A157: /* 90 6B C5 */ DPTR = 0x6BC5;
page_1_L_A15A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A15B: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_A15E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A15F: /* FF */ R7 = A;
page_1_L_A160: /* A3 */ DPTR++;
page_1_L_A161: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A162: /* 90 6C 75 */ DPTR = 0x6C75;
page_1_L_A165: /* CF */ exchange(A, R7);
page_1_L_A166: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A167: /* A3 */ DPTR++;
page_1_L_A168: /* EF */ A = R7;
page_1_L_A169: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A16A: /* E4 */ A = 0;
page_1_L_A16B: /* 90 6C 7C */ DPTR = 0x6C7C;
page_1_L_A16E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A16F: /* 90 6B 59 */ DPTR = 0x6B59;
page_1_L_A172: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A173: /* A3 */ DPTR++;
page_1_L_A174: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A175: /* 90 6D 13 */ DPTR = 0x6D13;
page_1_L_A178: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A179: /* FE */ R6 = A;
page_1_L_A17A: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_A17D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A17E: /* FF */ R7 = A;
page_1_L_A17F: /* 6E */ A ^= R6;
page_1_L_A180: /* 60 29 */ if (A == 0) goto L_A1AB;
page_1_L_A182: /* 90 6D 13 */ DPTR = 0x6D13;
page_1_L_A185: /* EF */ A = R7;
page_1_L_A186: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A187: /* E4 */ A = 0;
page_1_L_A188: /* 90 6C 77 */ DPTR = 0x6C77;
page_1_L_A18B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A18C: /* 90 6D 18 */ DPTR = 0x6D18;
page_1_L_A18F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A190: /* A3 */ DPTR++;
page_1_L_A191: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A192: /* 90 6B 2B */ DPTR = 0x6B2B;
page_1_L_A195: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A196: /* A3 */ DPTR++;
page_1_L_A197: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A198: /* 90 6A A6 */ DPTR = 0x6AA6;
page_1_L_A19B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A19C: /* A3 */ DPTR++;
page_1_L_A19D: /* 74 06 */ A = 0x06;
page_1_L_A19F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A1A0: /* E4 */ A = 0;
page_1_L_A1A1: /* 90 6B AC */ DPTR = 0x6BAC;
page_1_L_A1A4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A1A5: /* 90 6D 14 */ DPTR = 0x6D14;
page_1_L_A1A8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A1A9: /* A3 */ DPTR++;
page_1_L_A1AA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A1AB: /* 12 93 2C */ call sub_932C();
page_1_L_A1AE: /* EF */ A = R7;
page_1_L_A1AF: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_A1B2: /* A4 24 */ A, B = multiply(A, B);
page_1_L_A1B4: /* 5C */ A &= R4;
page_1_L_A1B5: /* F5 82 */ DPL = A;
page_1_L_A1B7: /* E4 */ A = 0;
page_1_L_A1B8: /* 34 72 */ A += 0x72 + carry;
page_1_L_A1BA: /* F5 83 */ DPH = A;
page_1_L_A1BC: /* E4 */ A = 0;
page_1_L_A1BD: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_A1BE: /* FF */ R7 = A;
page_1_L_A1BF: /* 74 01 */ A = 0x01;
page_1_L_A1C1: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_A1C2: /* 90 6B F4 */ DPTR = 0x6BF4;
page_1_L_A1C5: /* CF */ exchange(A, R7);
page_1_L_A1C6: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A1C7: /* A3 */ DPTR++;
page_1_L_A1C8: /* EF */ A = R7;
page_1_L_A1C9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A1CA: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_A1CD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A1CE: /* FF */ R7 = A;
page_1_L_A1CF: /* 12 93 2C */ call sub_932C();
page_1_L_A1D2: /* EF */ A = R7;
page_1_L_A1D3: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_A1D6: /* A4 24 */ A, B = multiply(A, B);
page_1_L_A1D8: /* 60 F5 */ if (A == 0) goto L_A1CF;
page_1_L_A1DA: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_A1DC: /* 34 72 */ A += 0x72 + carry;
page_1_L_A1DE: /* F5 83 */ DPH = A;
page_1_L_A1E0: /* E4 */ A = 0;
page_1_L_A1E1: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_A1E2: /* FF */ R7 = A;
page_1_L_A1E3: /* 74 01 */ A = 0x01;
page_1_L_A1E5: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_A1E6: /* 90 6B B7 */ DPTR = 0x6BB7;
page_1_L_A1E9: /* CF */ exchange(A, R7);
page_1_L_A1EA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A1EB: /* A3 */ DPTR++;
page_1_L_A1EC: /* EF */ A = R7;
page_1_L_A1ED: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A1EE: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_A1F1: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A1F2: /* FF */ R7 = A;
page_1_L_A1F3: /* 12 93 2C */ call sub_932C();
page_1_L_A1F6: /* EF */ A = R7;
page_1_L_A1F7: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_A1FA: /* A4 24 */ A, B = multiply(A, B);

/* VERIFIED FUNCTION page 1 0xA1FB: expansion_module_table_and_channel_setup */
page_1_L_A1FB: /* 24 62 */ A += 0x62;
page_1_L_A1FC: /* 62 F5 */ sfr_0xF5 ^= A;
page_1_L_A1FD: /* F5 82 */ DPL = A;
page_1_L_A1FE: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_A1FF: /* E4 */ A = 0;
page_1_L_A200: /* 34 72 */ A += 0x72 + carry;
page_1_L_A202: /* F5 83 */ DPH = A;
page_1_L_A204: /* E4 */ A = 0;
page_1_L_A205: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_A206: /* FF */ R7 = A;
page_1_L_A207: /* 74 01 */ A = 0x01;
page_1_L_A209: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_A20A: /* 90 6C 20 */ DPTR = 0x6C20;
page_1_L_A20D: /* CF */ exchange(A, R7);
page_1_L_A20E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A20F: /* A3 */ DPTR++;
page_1_L_A210: /* EF */ A = R7;
page_1_L_A211: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A212: /* 12 C4 19 */ call sub_C419();
page_1_L_A215: /* 90 6D 18 */ DPTR = 0x6D18;
page_1_L_A218: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A219: /* 70 02 */ if (A != 0) goto L_A21D;
page_1_L_A21B: /* A3 */ DPTR++;
page_1_L_A21C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A21D: /* 60 48 */ if (A == 0) goto L_A267;
page_1_L_A21F: /* 90 6B 9D */ DPTR = 0x6B9D;
page_1_L_A222: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A223: /* FE */ R6 = A;
page_1_L_A224: /* A3 */ DPTR++;
page_1_L_A225: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A226: /* FF */ R7 = A;
page_1_L_A227: /* 7C 00 */ R4 = 0x00;
page_1_L_A229: /* 7D 09 */ R5 = 0x09;
page_1_L_A22B: /* 12 79 26 */ call sub_7926();
page_1_L_A22E: /* 0D */ R5 += 1;
page_1_L_A22F: /* 12 79 3A */ call sub_793A();
page_1_L_A232: /* 90 6B DF */ DPTR = 0x6BDF;
page_1_L_A235: /* EE */ A = R6;
page_1_L_A236: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A237: /* A3 */ DPTR++;
page_1_L_A238: /* EF */ A = R7;
page_1_L_A239: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A23A: /* AC 06 */ R4 = iram_0x06;
page_1_L_A23C: /* FD */ R5 = A;
page_1_L_A23D: /* E4 */ A = 0;
page_1_L_A23E: /* 90 6D 18 */ DPTR = 0x6D18;
page_1_L_A241: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A242: /* A3 */ DPTR++;
page_1_L_A243: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A244: /* 90 6C 77 */ DPTR = 0x6C77;
page_1_L_A247: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A248: /* 90 6B F5 */ DPTR = 0x6BF5;
page_1_L_A24B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A24C: /* 25 E0 */ A += ACC;
page_1_L_A24E: /* FF */ R7 = A;
page_1_L_A24F: /* 90 6B F4 */ DPTR = 0x6BF4;
page_1_L_A252: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A253: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A254: /* FE */ R6 = A;
page_1_L_A255: /* 74 06 */ A = 0x06;
page_1_L_A257: /* 2F */ A += R7;
page_1_L_A258: /* F5 82 */ DPL = A;
page_1_L_A25A: /* EE */ A = R6;
page_1_L_A25B: /* 34 03 */ A += 0x03 + carry;
page_1_L_A25D: /* F5 83 */ DPH = A;
page_1_L_A25F: /* EC */ A = R4;
page_1_L_A260: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A261: /* A3 */ DPTR++;
page_1_L_A262: /* ED */ A = R5;
page_1_L_A263: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A264: /* 02 A2 F4 */ goto L_A2F4; // long jump
page_1_L_A267: /* 90 6B F5 */ DPTR = 0x6BF5;
page_1_L_A26A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A26B: /* 25 E0 */ A += ACC;
page_1_L_A26D: /* FF */ R7 = A;
page_1_L_A26E: /* 90 6B F4 */ DPTR = 0x6BF4;
page_1_L_A271: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A272: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A273: /* FE */ R6 = A;
page_1_L_A274: /* 74 06 */ A = 0x06;
page_1_L_A276: /* 2F */ A += R7;
page_1_L_A277: /* F5 82 */ DPL = A;
page_1_L_A279: /* EE */ A = R6;
page_1_L_A27A: /* 34 03 */ A += 0x03 + carry;
page_1_L_A27C: /* F5 83 */ DPH = A;
page_1_L_A27E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A27F: /* FE */ R6 = A;
page_1_L_A280: /* A3 */ DPTR++;
page_1_L_A281: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A282: /* FF */ R7 = A;
page_1_L_A283: /* D3 */ carry = 1;
page_1_L_A284: /* 94 20 */ A = A - 0x20 - carry;
page_1_L_A286: /* EE */ A = R6;
page_1_L_A287: /* 94 03 */ A = A - 0x03 - carry;
page_1_L_A289: /* 40 0F */ if (carry) goto L_A29A;
page_1_L_A28B: /* 90 6A C6 */ DPTR = 0x6AC6;
page_1_L_A28E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A28F: /* FC */ R4 = A;
page_1_L_A290: /* A3 */ DPTR++;
page_1_L_A291: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A292: /* FD */ R5 = A;
page_1_L_A293: /* C3 */ carry = 0;
page_1_L_A294: /* EF */ A = R7;
page_1_L_A295: /* 9D */ A -= R5 + carry;
page_1_L_A296: /* EE */ A = R6;
page_1_L_A297: /* 9C */ A -= R4 + carry;
page_1_L_A298: /* 40 37 */ if (carry) goto L_A2D1;
page_1_L_A29A: /* 90 6B F4 */ DPTR = 0x6BF4;
page_1_L_A29D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A29E: /* FE */ R6 = A;
page_1_L_A29F: /* A3 */ DPTR++;
page_1_L_A2A0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A2A1: /* FF */ R7 = A;
page_1_L_A2A2: /* 90 72 0E */ DPTR = 0x720E;
page_1_L_A2A5: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_A2A8: /* 12 7C 63 */ call sub_7C63();
page_1_L_A2AB: /* EE */ A = R6;
page_1_L_A2AC: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_A2AF: /* A4 25 */ A, B = multiply(A, B);
page_1_L_A2B1: /* 83 */ A = read_code_byte(A + DPTR); // table lookup
page_1_L_A2B2: /* F5 83 */ DPH = A;
page_1_L_A2B4: /* E4 */ A = 0;
page_1_L_A2B5: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_A2B6: /* FC */ R4 = A;
page_1_L_A2B7: /* 74 01 */ A = 0x01;
page_1_L_A2B9: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_A2BA: /* FD */ R5 = A;
page_1_L_A2BB: /* EF */ A = R7;
page_1_L_A2BC: /* 25 E0 */ A += ACC;
page_1_L_A2BE: /* FF */ R7 = A;
page_1_L_A2BF: /* EE */ A = R6;
page_1_L_A2C0: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A2C1: /* FE */ R6 = A;
page_1_L_A2C2: /* 74 06 */ A = 0x06;
page_1_L_A2C4: /* 2F */ A += R7;
page_1_L_A2C5: /* F5 82 */ DPL = A;
page_1_L_A2C7: /* EE */ A = R6;
page_1_L_A2C8: /* 34 03 */ A += 0x03 + carry;
page_1_L_A2CA: /* F5 83 */ DPH = A;
page_1_L_A2CC: /* EC */ A = R4;
page_1_L_A2CD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A2CE: /* A3 */ DPTR++;
page_1_L_A2CF: /* ED */ A = R5;
page_1_L_A2D0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A2D1: /* 90 6B F5 */ DPTR = 0x6BF5;
page_1_L_A2D4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A2D5: /* 25 E0 */ A += ACC;
page_1_L_A2D7: /* FF */ R7 = A;
page_1_L_A2D8: /* 90 6B F4 */ DPTR = 0x6BF4;
page_1_L_A2DB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A2DC: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_A2DD: /* FE */ R6 = A;
page_1_L_A2DE: /* 74 06 */ A = 0x06;
page_1_L_A2E0: /* 2F */ A += R7;
page_1_L_A2E1: /* F5 82 */ DPL = A;
page_1_L_A2E3: /* EE */ A = R6;
page_1_L_A2E4: /* 34 03 */ A += 0x03 + carry;
page_1_L_A2E6: /* F5 83 */ DPH = A;
page_1_L_A2E8: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A2E9: /* FF */ R7 = A;
page_1_L_A2EA: /* A3 */ DPTR++;
page_1_L_A2EB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_A2EC: /* 90 6B DF */ DPTR = 0x6BDF;
page_1_L_A2EF: /* CF */ exchange(A, R7);
page_1_L_A2F0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A2F1: /* A3 */ DPTR++;
page_1_L_A2F2: /* EF */ A = R7;
page_1_L_A2F3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A2F4: /* 90 6B B4 */ DPTR = 0x6BB4;
page_1_L_A2F7: /* 74 01 */ A = 0x01;
page_1_L_A2F9: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A2FA: /* 7F 19 */ R7 = 0x19;
page_1_L_A2FC: /* 12 D9 60 */ call sub_D960();
page_1_L_A2FF: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xA999: clear_module_configuration_state */
page_1_L_A999: /* E4 */ A = 0;
page_1_L_A99A: /* 90 6B AC */ DPTR = 0x6BAC;
page_1_L_A99D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_A99E: /* 22 */ return;
page_1_L_AAB7: /* 90 EE 24 */ DPTR = 0xEE24;
page_1_L_AABA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AABB: /* A3 */ DPTR++;
page_1_L_AABC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AABD: /* 7F 03 */ R7 = 0x03;
page_1_L_AABF: /* 7C EE */ R4 = 0xEE;
page_1_L_AAC1: /* 7D 24 */ R5 = 0x24;
page_1_L_AAC3: /* 12 8E 07 */ call sub_8E07();
page_1_L_AAC6: /* 12 DE EA */ call sub_DEEA();
page_1_L_AAC9: /* 90 EE 26 */ DPTR = 0xEE26;
page_1_L_AACC: /* 74 14 */ A = 0x14;
page_1_L_AACE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AACF: /* 7F 03 */ R7 = 0x03;
page_1_L_AAD1: /* 7C EE */ R4 = 0xEE;
page_1_L_AAD3: /* 7D 26 */ R5 = 0x26;
page_1_L_AAD5: /* 12 8B 91 */ call sub_8B91();
page_1_L_AAD8: /* 12 DE EA */ call sub_DEEA();
page_1_L_AADB: /* 12 DD D6 */ call sub_DDD6();
page_1_L_AADE: /* 90 6B 3C */ DPTR = 0x6B3C;
page_1_L_AAE1: /* 74 01 */ A = 0x01;
page_1_L_AAE3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AAE4: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xAAFF: module_error_report_and_state_read */
page_1_L_AAFF: /* E4 */ A = 0;
page_1_L_AB00: /* FD */ R5 = A;
page_1_L_AB01: /* FB */ R3 = A;
page_1_L_AB02: /* FA */ R2 = A;
page_1_L_AB03: /* 12 67 76 */ call sub_6776();
page_1_L_AB06: /* 90 6C 78 */ DPTR = 0x6C78;
page_1_L_AB09: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AB0A: /* FE */ R6 = A;
page_1_L_AB0B: /* A3 */ DPTR++;
page_1_L_AB0C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM

/* FUNCTION page 1 0xAB0D: recovered_firmware_routine */
page_1_L_AB0D: /* FF */ R7 = A;
page_1_L_AB0E: /* 7C 00 */ R4 = 0x00;
page_1_L_AB10: /* 7D 03 */ R5 = 0x03;
page_1_L_AB12: /* 12 79 26 */ call sub_7926();
page_1_L_AB15: /* AC 06 */ R4 = iram_0x06;
page_1_L_AB17: /* AD 07 */ R5 = iram_0x07;
page_1_L_AB19: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_AB1C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AB1D: /* FE */ R6 = A;
page_1_L_AB1E: /* A3 */ DPTR++;
page_1_L_AB1F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AB20: /* 78 02 */ R0 = 0x02;
page_1_L_AB22: /* C3 */ carry = 0;
page_1_L_AB23: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_AB24: /* CE */ exchange(A, R6);
page_1_L_AB25: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_AB26: /* CE */ exchange(A, R6);
page_1_L_AB27: /* D8 */ if (--R0 != 0) goto L_AB28;
page_1_L_AB28: /* F9 */ R1 = A;
page_1_L_AB29: /* C3 */ carry = 0;
page_1_L_AB2A: /* 9D */ A -= R5 + carry;
page_1_L_AB2B: /* EC */ A = R4;
page_1_L_AB2C: /* 64 80 */ A ^= 0x80;
page_1_L_AB2E: /* F8 */ R0 = A;
page_1_L_AB2F: /* EE */ A = R6;
page_1_L_AB30: /* 64 80 */ A ^= 0x80;
page_1_L_AB32: /* 98 */ A -= R0 + carry;
page_1_L_AB33: /* 50 22 */ if (!carry) goto L_AB57;
page_1_L_AB35: /* 90 6B BD */ DPTR = 0x6BBD;
page_1_L_AB38: /* E4 */ A = 0;
page_1_L_AB39: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_1_L_AB3C: /* 12 79 C5 */ call sub_79C5();
page_1_L_AB3F: /* FE */ R6 = A;
page_1_L_AB40: /* D3 */ carry = 1;
page_1_L_AB41: /* E5 F0 */ A = B;
page_1_L_AB43: /* 94 2D */ A = A - 0x2D - carry;
page_1_L_AB45: /* EE */ A = R6;
page_1_L_AB46: /* 64 80 */ A ^= 0x80;
page_1_L_AB48: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_AB4A: /* 40 12 */ if (carry) goto L_AB5E;
page_1_L_AB4C: /* 7F 0F */ R7 = 0x0F;
page_1_L_AB4E: /* 12 9B 42 */ call sub_9B42();
page_1_L_AB51: /* 7F 2B */ R7 = 0x2B;
page_1_L_AB53: /* 12 D9 60 */ call sub_D960();
page_1_L_AB56: /* 22 */ return;
page_1_L_AB57: /* E4 */ A = 0;
page_1_L_AB58: /* 90 6B BD */ DPTR = 0x6BBD;
page_1_L_AB5B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AB5C: /* A3 */ DPTR++;
page_1_L_AB5D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AB5E: /* 22 */ return;

/* FUNCTION page 1 0xAC49: recovered_firmware_routine */
page_1_L_AC49: /* 0D */ R5 += 1;
page_1_L_AC4A: /* 12 DE 2B */ call sub_DE2B();
page_1_L_AC4D: /* 12 DE CB */ call sub_DECB();
page_1_L_AC50: /* 12 DE 4B */ call sub_DE4B();
page_1_L_AC53: /* 90 6B B5 */ DPTR = 0x6BB5;
page_1_L_AC56: /* E4 */ A = 0;
page_1_L_AC57: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AC58: /* A3 */ DPTR++;
page_1_L_AC59: /* 74 05 */ A = 0x05;
page_1_L_AC5B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AC5C: /* 90 6B 38 */ DPTR = 0x6B38;
page_1_L_AC5F: /* 74 03 */ A = 0x03;
page_1_L_AC61: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AC62: /* 22 */ return;

/* FUNCTION page 1 0xAC91: recovered_firmware_routine */
page_1_L_AC91: /* EE */ A = R6;
page_1_L_AC92: /* 25 E0 */ A += ACC;
page_1_L_AC94: /* FF */ R7 = A;
page_1_L_AC95: /* C4 */ A = swap_nibbles(A);
page_1_L_AC96: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_AC97: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_AC98: /* 54 03 */ A &= 0x03;
page_1_L_AC9A: /* 30 E0 */ if_clear(bit_0xE0, L_AC9C);
page_1_L_AC9C: /* 4A */ A |= R2;
page_1_L_AC9D: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_ACA0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_ACA1: /* FF */ R7 = A;
page_1_L_ACA2: /* 12 93 2C */ call sub_932C();
page_1_L_ACA5: /* EF */ A = R7;
page_1_L_ACA6: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_ACA9: /* A4 24 */ A, B = multiply(A, B);
page_1_L_ACAB: /* 6C */ A ^= R4;
page_1_L_ACAC: /* F5 82 */ DPL = A;
page_1_L_ACAE: /* E4 */ A = 0;
page_1_L_ACAF: /* 34 72 */ A += 0x72 + carry;
page_1_L_ACB1: /* F5 83 */ DPH = A;
page_1_L_ACB3: /* 74 01 */ A = 0x01;
page_1_L_ACB5: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_ACB6: /* 24 00 */ A += 0x00;
page_1_L_ACB8: /* FF */ R7 = A;
page_1_L_ACB9: /* E4 */ A = 0;
page_1_L_ACBA: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_ACBB: /* 34 01 */ A += 0x01 + carry;
page_1_L_ACBD: /* FE */ R6 = A;
page_1_L_ACBE: /* 7C 00 */ R4 = 0x00;
page_1_L_ACC0: /* 7D 02 */ R5 = 0x02;
page_1_L_ACC2: /* 12 79 8F */ call sub_798F();
page_1_L_ACC5: /* EE */ A = R6;
page_1_L_ACC6: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_ACC7: /* 95 E0 */ A = A - ACC - carry;
page_1_L_ACC9: /* FD */ R5 = A;
page_1_L_ACCA: /* FC */ R4 = A;
page_1_L_ACCB: /* 12 7C 6F */ call sub_7C6F();
page_1_L_ACCE: /* 90 6B B2 */ DPTR = 0x6BB2;
page_1_L_ACD1: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_ACD2: /* FE */ R6 = A;
page_1_L_ACD3: /* A3 */ DPTR++;
page_1_L_ACD4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_ACD5: /* FF */ R7 = A;
page_1_L_ACD6: /* EE */ A = R6;
page_1_L_ACD7: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_ACD8: /* 95 E0 */ A = A - ACC - carry;
page_1_L_ACDA: /* FD */ R5 = A;
page_1_L_ACDB: /* FC */ R4 = A;
page_1_L_ACDC: /* 12 7A CF */ call sub_7ACF();
page_1_L_ACDF: /* 90 EE 29 */ DPTR = 0xEE29;
page_1_L_ACE2: /* 12 7C 26 */ call sub_7C26();
page_1_L_ACE5: /* 80 3D */ goto L_AD24; // short jump
page_1_L_ACE6: /* 3D */ A += R5 + carry;
page_1_L_ACE7: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_ACEA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_ACEB: /* FF */ R7 = A;
page_1_L_ACEC: /* 12 93 2C */ call sub_932C();
page_1_L_ACEF: /* EF */ A = R7;
page_1_L_ACF0: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_ACF3: /* A4 24 */ A, B = multiply(A, B);
page_1_L_ACF5: /* 6C */ A ^= R4;
page_1_L_ACF6: /* F5 82 */ DPL = A;
page_1_L_ACF8: /* E4 */ A = 0;
page_1_L_ACF9: /* 34 72 */ A += 0x72 + carry;
page_1_L_ACFB: /* F5 83 */ DPH = A;
page_1_L_ACFD: /* E4 */ A = 0;
page_1_L_ACFE: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_ACFF: /* FE */ R6 = A;
page_1_L_AD00: /* 74 01 */ A = 0x01;
page_1_L_AD02: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_AD03: /* FF */ R7 = A;
page_1_L_AD04: /* EE */ A = R6;
page_1_L_AD05: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_AD06: /* 95 E0 */ A = A - ACC - carry;
page_1_L_AD08: /* FD */ R5 = A;
page_1_L_AD09: /* FC */ R4 = A;
page_1_L_AD0A: /* 12 7C 6F */ call sub_7C6F();
page_1_L_AD0D: /* 90 6B B2 */ DPTR = 0x6BB2;
page_1_L_AD10: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD11: /* FE */ R6 = A;
page_1_L_AD12: /* A3 */ DPTR++;
page_1_L_AD13: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD14: /* FF */ R7 = A;
page_1_L_AD15: /* EE */ A = R6;
page_1_L_AD16: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_AD17: /* 95 E0 */ A = A - ACC - carry;
page_1_L_AD19: /* FD */ R5 = A;
page_1_L_AD1A: /* FC */ R4 = A;
page_1_L_AD1B: /* 12 7A CF */ call sub_7ACF();
page_1_L_AD1E: /* 90 EE 29 */ DPTR = 0xEE29;
page_1_L_AD21: /* 12 7C 26 */ call sub_7C26();
page_1_L_AD24: /* 90 EE 2C */ DPTR = 0xEE2C;
page_1_L_AD27: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD28: /* FF */ R7 = A;
page_1_L_AD29: /* 30 E7 */ if_clear(bit_0xE7, L_AD2B);
page_1_L_AD2B: /* 1C */ R4 -= 1;
page_1_L_AD2C: /* 90 EE 29 */ DPTR = 0xEE29;
page_1_L_AD2F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD30: /* 30 E7 */ if_clear(bit_0xE7, L_AD32);
page_1_L_AD32: /* 05 EF */ sfr_0xEF++;
page_1_L_AD34: /* 64 80 */ A ^= 0x80;
page_1_L_AD36: /* 60 10 */ if (A == 0) goto L_AD48;
page_1_L_AD37: /* 10 90 */ if_set_and_clear(bit_0x90, L_AD39);
page_1_L_AD38: /* 90 EE 2B */ DPTR = 0xEE2B;
page_1_L_AD39: /* EE */ A = R6;
page_1_L_AD3A: /* 2B */ A += R3;
page_1_L_AD3B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD3C: /* 24 01 */ A += 0x01;
page_1_L_AD3E: /* FF */ R7 = A;
page_1_L_AD3F: /* 90 EE 2A */ DPTR = 0xEE2A;
page_1_L_AD42: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD43: /* 34 00 */ A += 0x00 + carry;
page_1_L_AD45: /* FE */ R6 = A;
page_1_L_AD46: /* 80 08 */ goto L_AD50; // short jump
page_1_L_AD47: /* 08 */ R0 += 1;
page_1_L_AD48: /* 90 EE 2A */ DPTR = 0xEE2A;
page_1_L_AD4B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD4C: /* FE */ R6 = A;
page_1_L_AD4D: /* A3 */ DPTR++;
page_1_L_AD4E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD4F: /* FF */ R7 = A;
page_1_L_AD50: /* D3 */ carry = 1;
page_1_L_AD51: /* 90 6B AE */ DPTR = 0x6BAE;
page_1_L_AD54: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD55: /* 9F */ A -= R7 + carry;
page_1_L_AD56: /* EE */ A = R6;
page_1_L_AD57: /* 64 80 */ A ^= 0x80;
page_1_L_AD59: /* F8 */ R0 = A;
page_1_L_AD5A: /* 90 6B AD */ DPTR = 0x6BAD;
page_1_L_AD5D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD5E: /* 64 80 */ A ^= 0x80;
page_1_L_AD60: /* 98 */ A -= R0 + carry;
page_1_L_AD61: /* 40 24 */ if (carry) goto L_AD87;
page_1_L_AD63: /* D3 */ carry = 1;
page_1_L_AD64: /* 90 6B B3 */ DPTR = 0x6BB3;
page_1_L_AD67: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD68: /* 94 64 */ A = A - 0x64 - carry;
page_1_L_AD6A: /* 90 6B B2 */ DPTR = 0x6BB2;
page_1_L_AD6D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD6E: /* 64 80 */ A ^= 0x80;
page_1_L_AD70: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_AD72: /* 40 13 */ if (carry) goto L_AD87;
page_1_L_AD74: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_AD77: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_AD78: /* B4 04 06 */ if (A != 0x04) goto L_AD81;
page_1_L_AD7B: /* 7F 0E */ R7 = 0x0E;
page_1_L_AD7D: /* 12 9B 42 */ call sub_9B42();
page_1_L_AD80: /* 22 */ return;
page_1_L_AD81: /* 7F 03 */ R7 = 0x03;
page_1_L_AD83: /* 12 9B 42 */ call sub_9B42();
page_1_L_AD86: /* 22 */ return;
page_1_L_AD87: /* 12 DE 6A */ call sub_DE6A();
page_1_L_AD8A: /* 90 6B B5 */ DPTR = 0x6BB5;
page_1_L_AD8D: /* E4 */ A = 0;
page_1_L_AD8E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AD8F: /* A3 */ DPTR++;
page_1_L_AD90: /* 74 0C */ A = 0x0C;
page_1_L_AD92: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AD93: /* 90 6B 38 */ DPTR = 0x6B38;
page_1_L_AD96: /* 74 04 */ A = 0x04;
page_1_L_AD98: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_AD99: /* 22 */ return;

/* FUNCTION page 1 0xB7FF: recovered_firmware_routine */
page_1_L_B7FF: /* EC */ A = R4;
page_1_L_B800: /* 64 80 */ A ^= 0x80;
page_1_L_B802: /* 98 */ A -= R0 + carry;
page_1_L_B803: /* 40 06 */ if (carry) goto L_B80B;
page_1_L_B805: /* AE 04 */ R6 = iram_0x04;
page_1_L_B807: /* AF 05 */ R7 = iram_0x05;
page_1_L_B809: /* 80 00 */ goto L_B80B; // short jump
page_1_L_B80B: /* 90 6B C1 */ DPTR = 0x6BC1;
page_1_L_B80E: /* EE */ A = R6;
page_1_L_B80F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B810: /* A3 */ DPTR++;
page_1_L_B811: /* EF */ A = R7;
page_1_L_B812: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B813: /* 90 6B EE */ DPTR = 0x6BEE;
page_1_L_B816: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B817: /* FE */ R6 = A;
page_1_L_B818: /* A3 */ DPTR++;
page_1_L_B819: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B81A: /* FF */ R7 = A;
page_1_L_B81B: /* 7C 00 */ R4 = 0x00;
page_1_L_B81D: /* 7D 06 */ R5 = 0x06;
page_1_L_B81F: /* 12 79 3A */ call sub_793A();
page_1_L_B822: /* ED */ A = R5;
page_1_L_B823: /* 4C */ A |= R4;
page_1_L_B824: /* 60 03 */ if (A == 0) goto L_B829;
page_1_L_B826: /* 02 BA 53 */ goto L_BA53; // long jump
page_1_L_B829: /* 90 6B AF */ DPTR = 0x6BAF;
page_1_L_B82C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B82D: /* 04 */ A++;
page_1_L_B82E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B82F: /* 54 07 */ A &= 0x07;
page_1_L_B831: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B832: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B833: /* FF */ R7 = A;
page_1_L_B834: /* 25 E0 */ A += ACC;
page_1_L_B836: /* 24 65 */ A += 0x65;
page_1_L_B838: /* F5 82 */ DPL = A;
page_1_L_B83A: /* E4 */ A = 0;
page_1_L_B83B: /* 34 6C */ A += 0x6C + carry;
page_1_L_B83D: /* F5 83 */ DPH = A;
page_1_L_B83F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B840: /* FD */ R5 = A;
page_1_L_B841: /* A3 */ DPTR++;
page_1_L_B842: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B843: /* 90 6D 16 */ DPTR = 0x6D16;
page_1_L_B846: /* CD */ exchange(A, R5);
page_1_L_B847: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B848: /* A3 */ DPTR++;
page_1_L_B849: /* ED */ A = R5;
page_1_L_B84A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B84B: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_B84E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B84F: /* FC */ R4 = A;
page_1_L_B850: /* A3 */ DPTR++;
page_1_L_B851: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B852: /* FD */ R5 = A;
page_1_L_B853: /* EF */ A = R7;
page_1_L_B854: /* 25 E0 */ A += ACC;
page_1_L_B856: /* 24 65 */ A += 0x65;
page_1_L_B858: /* F5 82 */ DPL = A;
page_1_L_B85A: /* E4 */ A = 0;
page_1_L_B85B: /* 34 6C */ A += 0x6C + carry;
page_1_L_B85D: /* F5 83 */ DPH = A;
page_1_L_B85F: /* EC */ A = R4;
page_1_L_B860: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B861: /* A3 */ DPTR++;
page_1_L_B862: /* ED */ A = R5;
page_1_L_B863: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B864: /* 90 6B C3 */ DPTR = 0x6BC3;
page_1_L_B867: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B868: /* FF */ R7 = A;
page_1_L_B869: /* B4 01 27 */ if (A != 0x01) goto L_B893;
page_1_L_B86C: /* 90 6D 16 */ DPTR = 0x6D16;
page_1_L_B86F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B870: /* FA */ R2 = A;
page_1_L_B871: /* A3 */ DPTR++;
page_1_L_B872: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B873: /* FB */ R3 = A;
page_1_L_B874: /* C3 */ carry = 0;
page_1_L_B875: /* ED */ A = R5;
page_1_L_B876: /* 9B */ A -= R3 + carry;
page_1_L_B877: /* FD */ R5 = A;
page_1_L_B878: /* EC */ A = R4;
page_1_L_B879: /* 9A */ A -= R2 + carry;
page_1_L_B87A: /* FC */ R4 = A;
page_1_L_B87B: /* C3 */ carry = 0;
page_1_L_B87C: /* ED */ A = R5;
page_1_L_B87D: /* 94 EC */ A = A - 0xEC - carry;
page_1_L_B87F: /* EC */ A = R4;
page_1_L_B880: /* 64 80 */ A ^= 0x80;
page_1_L_B882: /* 94 7F */ A = A - 0x7F - carry;
page_1_L_B884: /* 50 0D */ if (!carry) goto L_B893;
page_1_L_B886: /* 90 6B 56 */ DPTR = 0x6B56;
page_1_L_B889: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B88A: /* 04 */ A++;
page_1_L_B88B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B88C: /* E4 */ A = 0;
page_1_L_B88D: /* 90 6B C3 */ DPTR = 0x6BC3;
page_1_L_B890: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B891: /* 80 2F */ goto L_B8C2; // short jump
page_1_L_B893: /* EF */ A = R7;
page_1_L_B894: /* 70 2C */ if (A != 0) goto L_B8C2;
page_1_L_B896: /* 90 6D 16 */ DPTR = 0x6D16;
page_1_L_B899: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B89A: /* FE */ R6 = A;
page_1_L_B89B: /* A3 */ DPTR++;
page_1_L_B89C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B89D: /* FF */ R7 = A;
page_1_L_B89E: /* C3 */ carry = 0;
page_1_L_B89F: /* 90 6A B8 */ DPTR = 0x6AB8;
page_1_L_B8A2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8A3: /* 9F */ A -= R7 + carry;
page_1_L_B8A4: /* FF */ R7 = A;
page_1_L_B8A5: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_B8A8: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8A9: /* 9E */ A -= R6 + carry;
page_1_L_B8AA: /* FE */ R6 = A;
page_1_L_B8AB: /* D3 */ carry = 1;
page_1_L_B8AC: /* EF */ A = R7;
page_1_L_B8AD: /* 94 F0 */ A = A - 0xF0 - carry;
page_1_L_B8AF: /* EE */ A = R6;
page_1_L_B8B0: /* 64 80 */ A ^= 0x80;
page_1_L_B8B2: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_B8B4: /* 40 0C */ if (carry) goto L_B8C2;
page_1_L_B8B6: /* 90 6B 56 */ DPTR = 0x6B56;
page_1_L_B8B9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8BA: /* 04 */ A++;
page_1_L_B8BB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B8BC: /* 90 6B C3 */ DPTR = 0x6BC3;
page_1_L_B8BF: /* 74 01 */ A = 0x01;
page_1_L_B8C1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B8C2: /* D3 */ carry = 1;
page_1_L_B8C3: /* 90 6B EF */ DPTR = 0x6BEF;
page_1_L_B8C6: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8C7: /* 94 73 */ A = A - 0x73 - carry;
page_1_L_B8C9: /* 90 6B EE */ DPTR = 0x6BEE;
page_1_L_B8CC: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8CD: /* 94 00 */ A = A - 0x00 - carry;
page_1_L_B8CF: /* 50 03 */ if (!carry) goto L_B8D4;
page_1_L_B8D1: /* 02 B9 E8 */ goto L_B9E8; // long jump
page_1_L_B8D4: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_B8D7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8D8: /* FE */ R6 = A;
page_1_L_B8D9: /* A3 */ DPTR++;
page_1_L_B8DA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8DB: /* FF */ R7 = A;
page_1_L_B8DC: /* C3 */ carry = 0;
page_1_L_B8DD: /* 90 6D 17 */ DPTR = 0x6D17;
page_1_L_B8E0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8E1: /* 9F */ A -= R7 + carry;
page_1_L_B8E2: /* FF */ R7 = A;
page_1_L_B8E3: /* 90 6D 16 */ DPTR = 0x6D16;
page_1_L_B8E6: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8E7: /* 9E */ A -= R6 + carry;
page_1_L_B8E8: /* FE */ R6 = A;
page_1_L_B8E9: /* 12 7D 4B */ call sub_7D4B();
page_1_L_B8EC: /* D3 */ carry = 1;
page_1_L_B8ED: /* EF */ A = R7;
page_1_L_B8EE: /* 94 0A */ A = A - 0x0A - carry;
page_1_L_B8F0: /* EE */ A = R6;
page_1_L_B8F1: /* 64 80 */ A ^= 0x80;
page_1_L_B8F3: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_B8F5: /* 40 03 */ if (carry) goto L_B8FA;
page_1_L_B8F7: /* 02 B9 E3 */ goto L_B9E3; // long jump
page_1_L_B8FA: /* 90 6B BC */ DPTR = 0x6BBC;
page_1_L_B8FD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B8FE: /* 04 */ A++;
page_1_L_B8FF: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B900: /* C3 */ carry = 0;
page_1_L_B901: /* 94 0F */ A = A - 0x0F - carry;
page_1_L_B903: /* 50 03 */ if (!carry) goto L_B908;
page_1_L_B905: /* 02 B9 E8 */ goto L_B9E8; // long jump
page_1_L_B908: /* 90 6B 56 */ DPTR = 0x6B56;
page_1_L_B90B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B90C: /* C3 */ carry = 0;
page_1_L_B90D: /* 94 05 */ A = A - 0x05 - carry;
page_1_L_B90F: /* 40 03 */ if (carry) goto L_B914;
page_1_L_B911: /* 02 B9 D4 */ goto L_B9D4; // long jump
page_1_L_B914: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_B917: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B918: /* FF */ R7 = A;
page_1_L_B919: /* 12 93 2C */ call sub_932C();
page_1_L_B91C: /* EF */ A = R7;
page_1_L_B91D: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_B920: /* A4 24 */ A, B = multiply(A, B);
page_1_L_B922: /* 66 */ A ^= @R0;
page_1_L_B923: /* F5 82 */ DPL = A;
page_1_L_B925: /* E4 */ A = 0;
page_1_L_B926: /* 34 72 */ A += 0x72 + carry;
page_1_L_B928: /* F5 83 */ DPH = A;
page_1_L_B92A: /* E4 */ A = 0;
page_1_L_B92B: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_B92C: /* FE */ R6 = A;
page_1_L_B92D: /* 74 01 */ A = 0x01;
page_1_L_B92F: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_B930: /* FF */ R7 = A;
page_1_L_B931: /* 90 6B BF */ DPTR = 0x6BBF;
page_1_L_B934: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B935: /* FC */ R4 = A;
page_1_L_B936: /* A3 */ DPTR++;
page_1_L_B937: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B938: /* FD */ R5 = A;
page_1_L_B939: /* C3 */ carry = 0;
page_1_L_B93A: /* 90 6B EF */ DPTR = 0x6BEF;
page_1_L_B93D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B93E: /* 9D */ A -= R5 + carry;
page_1_L_B93F: /* FD */ R5 = A;
page_1_L_B940: /* 90 6B EE */ DPTR = 0x6BEE;
page_1_L_B943: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B944: /* 9C */ A -= R4 + carry;
page_1_L_B945: /* FC */ R4 = A;
page_1_L_B946: /* C3 */ carry = 0;
page_1_L_B947: /* ED */ A = R5;
page_1_L_B948: /* 9F */ A -= R7 + carry;
page_1_L_B949: /* EC */ A = R4;
page_1_L_B94A: /* 9E */ A -= R6 + carry;
page_1_L_B94B: /* 40 03 */ if (carry) goto L_B950;
page_1_L_B94D: /* 02 B9 D4 */ goto L_B9D4; // long jump
page_1_L_B950: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_B953: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B954: /* 14 */ A--;
page_1_L_B955: /* 60 22 */ if (A == 0) goto L_B979;
page_1_L_B957: /* 14 */ A--;
page_1_L_B958: /* 60 13 */ if (A == 0) goto L_B96D;
page_1_L_B95A: /* 24 FE */ A += 0xFE;
page_1_L_B95C: /* 60 03 */ if (A == 0) goto L_B961;
page_1_L_B95E: /* 02 B9 DE */ goto L_B9DE; // long jump
page_1_L_B961: /* 7F 02 */ R7 = 0x02;
page_1_L_B963: /* 12 9B 42 */ call sub_9B42();
page_1_L_B966: /* 7F 0A */ R7 = 0x0A;
page_1_L_B968: /* 12 D9 60 */ call sub_D960();
page_1_L_B96B: /* 80 71 */ goto L_B9DE; // short jump
page_1_L_B96D: /* 7F 02 */ R7 = 0x02;
page_1_L_B96F: /* 12 9B 42 */ call sub_9B42();
page_1_L_B972: /* 7F 0A */ R7 = 0x0A;
page_1_L_B974: /* 12 D9 60 */ call sub_D960();
page_1_L_B977: /* 80 65 */ goto L_B9DE; // short jump
page_1_L_B979: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_B97C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B97D: /* FF */ R7 = A;
page_1_L_B97E: /* 12 93 2C */ call sub_932C();
page_1_L_B981: /* EF */ A = R7;
page_1_L_B982: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_B985: /* A4 24 */ A, B = multiply(A, B);
page_1_L_B987: /* 68 */ A ^= R0;
page_1_L_B988: /* F5 82 */ DPL = A;
page_1_L_B98A: /* E4 */ A = 0;
page_1_L_B98B: /* 34 72 */ A += 0x72 + carry;
page_1_L_B98D: /* F5 83 */ DPH = A;
page_1_L_B98F: /* E4 */ A = 0;
page_1_L_B990: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_B991: /* FE */ R6 = A;
page_1_L_B992: /* 74 01 */ A = 0x01;
page_1_L_B994: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_B995: /* FF */ R7 = A;
page_1_L_B996: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_B999: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B99A: /* FC */ R4 = A;
page_1_L_B99B: /* A3 */ DPTR++;
page_1_L_B99C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B99D: /* FD */ R5 = A;
page_1_L_B99E: /* D3 */ carry = 1;
page_1_L_B99F: /* 9F */ A -= R7 + carry;
page_1_L_B9A0: /* EE */ A = R6;
page_1_L_B9A1: /* 64 80 */ A ^= 0x80;
page_1_L_B9A3: /* F8 */ R0 = A;
page_1_L_B9A4: /* EC */ A = R4;
page_1_L_B9A5: /* 64 80 */ A ^= 0x80;
page_1_L_B9A7: /* 98 */ A -= R0 + carry;
page_1_L_B9A8: /* 50 12 */ if (!carry) goto L_B9BC;
page_1_L_B9AA: /* C3 */ carry = 0;
page_1_L_B9AB: /* ED */ A = R5;
page_1_L_B9AC: /* 94 28 */ A = A - 0x28 - carry;
page_1_L_B9AE: /* EC */ A = R4;
page_1_L_B9AF: /* 64 80 */ A ^= 0x80;
page_1_L_B9B1: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_B9B3: /* 40 07 */ if (carry) goto L_B9BC;
page_1_L_B9B5: /* 90 0C 10 */ DPTR = 0x0C10;
page_1_L_B9B8: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B9B9: /* 30 E1 */ if_clear(bit_0xE1, L_B9BB);
page_1_L_B9BB: /* 0C */ R4 += 1;
page_1_L_B9BC: /* 7F 02 */ R7 = 0x02;
page_1_L_B9BE: /* 12 9B 42 */ call sub_9B42();
page_1_L_B9C1: /* 7F 0A */ R7 = 0x0A;
page_1_L_B9C3: /* 12 D9 60 */ call sub_D960();
page_1_L_B9C6: /* 80 16 */ goto L_B9DE; // short jump
page_1_L_B9C7: /* 16 */ @R0 -= 1;
page_1_L_B9C8: /* 7F 0D */ R7 = 0x0D;
page_1_L_B9CA: /* 12 9B 42 */ call sub_9B42();
page_1_L_B9CD: /* 7F 05 */ R7 = 0x05;
page_1_L_B9CF: /* 12 D9 60 */ call sub_D960();
page_1_L_B9D2: /* 80 0A */ goto L_B9DE; // short jump
page_1_L_B9D4: /* 7F 01 */ R7 = 0x01;
page_1_L_B9D6: /* 12 9B 42 */ call sub_9B42();
page_1_L_B9D9: /* 7F 0C */ R7 = 0x0C;
page_1_L_B9DB: /* 12 D9 60 */ call sub_D960();
page_1_L_B9DE: /* 12 A9 99 */ call sub_A999();
page_1_L_B9E1: /* 80 05 */ goto L_B9E8; // short jump
page_1_L_B9E3: /* E4 */ A = 0;
page_1_L_B9E4: /* 90 6B BC */ DPTR = 0x6BBC;
page_1_L_B9E7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_B9E8: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_B9EB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B9EC: /* FE */ R6 = A;
page_1_L_B9ED: /* A3 */ DPTR++;
page_1_L_B9EE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B9EF: /* FF */ R7 = A;
page_1_L_B9F0: /* C3 */ carry = 0;
page_1_L_B9F1: /* 90 6B 5C */ DPTR = 0x6B5C;
page_1_L_B9F4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B9F5: /* 9F */ A -= R7 + carry;
page_1_L_B9F6: /* FF */ R7 = A;
page_1_L_B9F7: /* 90 6B 5B */ DPTR = 0x6B5B;
page_1_L_B9FA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_B9FB: /* 9E */ A -= R6 + carry;
page_1_L_B9FC: /* FE */ R6 = A;
page_1_L_B9FD: /* 90 6B A3 */ DPTR = 0x6BA3;
page_1_L_BA00: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_BA01: /* A3 */ DPTR++;
page_1_L_BA02: /* EF */ A = R7;
page_1_L_BA03: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_BA04: /* AA 06 */ R2 = iram_0x06;
page_1_L_BA06: /* FB */ R3 = A;
page_1_L_BA07: /* 90 6B EE */ DPTR = 0x6BEE;
page_1_L_BA0A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BA0B: /* FE */ R6 = A;
page_1_L_BA0C: /* A3 */ DPTR++;
page_1_L_BA0D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BA0E: /* FF */ R7 = A;
page_1_L_BA0F: /* C3 */ carry = 0;
page_1_L_BA10: /* 90 6C 24 */ DPTR = 0x6C24;
page_1_L_BA13: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BA14: /* 9F */ A -= R7 + carry;
page_1_L_BA15: /* FF */ R7 = A;
page_1_L_BA16: /* 90 6C 23 */ DPTR = 0x6C23;
page_1_L_BA19: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BA1A: /* 9E */ A -= R6 + carry;
page_1_L_BA1B: /* FE */ R6 = A;
page_1_L_BA1C: /* 90 6B F0 */ DPTR = 0x6BF0;
page_1_L_BA1F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_BA20: /* A3 */ DPTR++;
page_1_L_BA21: /* EF */ A = R7;
page_1_L_BA22: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_BA23: /* 7C 00 */ R4 = 0x00;
page_1_L_BA25: /* 7D 05 */ R5 = 0x05;
page_1_L_BA27: /* 12 79 26 */ call sub_7926();
page_1_L_BA2A: /* D3 */ carry = 1;
page_1_L_BA2B: /* EB */ A = R3;
page_1_L_BA2C: /* 9F */ A -= R7 + carry;
page_1_L_BA2D: /* EE */ A = R6;
page_1_L_BA2E: /* 64 80 */ A ^= 0x80;
page_1_L_BA30: /* F8 */ R0 = A;
page_1_L_BA31: /* EA */ A = R2;
page_1_L_BA32: /* 64 80 */ A ^= 0x80;
page_1_L_BA34: /* 98 */ A -= R0 + carry;
page_1_L_BA35: /* 40 17 */ if (carry) goto L_BA4E;
page_1_L_BA37: /* 90 6B 9B */ DPTR = 0x6B9B;
page_1_L_BA3A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BA3B: /* 04 */ A++;
page_1_L_BA3C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_BA3D: /* D3 */ carry = 1;
page_1_L_BA3E: /* 94 04 */ A = A - 0x04 - carry;
page_1_L_BA40: /* 40 11 */ if (carry) goto L_BA53;
page_1_L_BA42: /* 7F 01 */ R7 = 0x01;
page_1_L_BA44: /* 12 9B 42 */ call sub_9B42();
page_1_L_BA47: /* 7F 0D */ R7 = 0x0D;
page_1_L_BA49: /* 12 D9 60 */ call sub_D960();
page_1_L_BA4C: /* 80 05 */ goto L_BA53; // short jump
page_1_L_BA4E: /* E4 */ A = 0;
page_1_L_BA4F: /* 90 6B 9B */ DPTR = 0x6B9B;
page_1_L_BA52: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_BA53: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_BA56: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BA57: /* FF */ R7 = A;
page_1_L_BA58: /* A3 */ DPTR++;
page_1_L_BA59: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BA5A: /* 90 6C 75 */ DPTR = 0x6C75;
page_1_L_BA5D: /* CF */ exchange(A, R7);
page_1_L_BA5E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_BA5F: /* A3 */ DPTR++;
page_1_L_BA60: /* EF */ A = R7;
page_1_L_BA61: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_BA62: /* 22 */ return;

/* FUNCTION page 1 0xBF44: recovered_firmware_routine */
page_1_L_BF44: /* 80 40 */ goto L_BF86; // short jump
page_1_L_BF86: /* 7C 26 */ R4 = 0x26;
page_1_L_BF88: /* 90 6B E6 */ DPTR = 0x6BE6;
page_1_L_BF8B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BF8C: /* 25 E0 */ A += ACC;
page_1_L_BF8E: /* FF */ R7 = A;
page_1_L_BF8F: /* 90 6B E5 */ DPTR = 0x6BE5;
page_1_L_BF92: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_BF93: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_BF94: /* FE */ R6 = A;
page_1_L_BF95: /* 74 C6 */ A = 0xC6;
page_1_L_BF97: /* 2F */ A += R7;
page_1_L_BF98: /* F5 82 */ DPL = A;
page_1_L_BF9A: /* EE */ A = R6;
page_1_L_BF9B: /* 34 6B */ A += 0x6B + carry;
page_1_L_BF9D: /* F5 83 */ DPH = A;
page_1_L_BF9F: /* E4 */ A = 0;
page_1_L_BFA0: /* 75 F0 01 */ B = 0x01; // initialize SFR
page_1_L_BFA3: /* 12 79 C5 */ call sub_79C5();
page_1_L_BFA6: /* 22 */ return;

/* FUNCTION page 1 0xC2C1: recovered_firmware_routine */
page_1_L_C2C1: /* 07 */ @R1 += 1;
page_1_L_C2C2: /* AC 06 */ R4 = iram_0x06;
page_1_L_C2C4: /* AF 03 */ R7 = iram_0x03;
page_1_L_C2C6: /* AE 02 */ R6 = iram_0x02;
page_1_L_C2C8: /* 12 79 8F */ call sub_798F();
page_1_L_C2CB: /* EE */ A = R6;
page_1_L_C2CC: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_C2CD: /* 95 E0 */ A = A - ACC - carry;
page_1_L_C2CF: /* FD */ R5 = A;
page_1_L_C2D0: /* FC */ R4 = A;
page_1_L_C2D1: /* 12 7A A8 */ call sub_7AA8();
page_1_L_C2D4: /* 12 7C 6F */ call sub_7C6F();
page_1_L_C2D7: /* 90 6B A5 */ DPTR = 0x6BA5;
page_1_L_C2DA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C2DB: /* FE */ R6 = A;
page_1_L_C2DC: /* A3 */ DPTR++;
page_1_L_C2DD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C2DE: /* FF */ R7 = A;
page_1_L_C2DF: /* EE */ A = R6;
page_1_L_C2E0: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_C2E1: /* 95 E0 */ A = A - ACC - carry;
page_1_L_C2E3: /* FD */ R5 = A;
page_1_L_C2E4: /* FC */ R4 = A;
page_1_L_C2E5: /* 12 7C FE */ call sub_7CFE();
page_1_L_C2E8: /* 12 7C A0 */ call sub_7CA0();
page_1_L_C2EB: /* 90 6B 4D */ DPTR = 0x6B4D;
page_1_L_C2EE: /* EE */ A = R6;
page_1_L_C2EF: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C2F0: /* A3 */ DPTR++;
page_1_L_C2F1: /* EF */ A = R7;
page_1_L_C2F2: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C2F3: /* C3 */ carry = 0;
page_1_L_C2F4: /* 94 EC */ A = A - 0xEC - carry;
page_1_L_C2F6: /* EE */ A = R6;
page_1_L_C2F7: /* 64 80 */ A ^= 0x80;
page_1_L_C2F9: /* 94 7F */ A = A - 0x7F - carry;
page_1_L_C2FB: /* 50 0C */ if (!carry) goto L_C309;
page_1_L_C2FD: /* 90 6B 4D */ DPTR = 0x6B4D;
page_1_L_C300: /* 74 FF */ A = 0xFF;
page_1_L_C302: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C303: /* A3 */ DPTR++;
page_1_L_C304: /* 74 EC */ A = 0xEC;
page_1_L_C306: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C307: /* 80 17 */ goto L_C320; // short jump
page_1_L_C309: /* D3 */ carry = 1;
page_1_L_C30A: /* 90 6B 4E */ DPTR = 0x6B4E;
page_1_L_C30D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C30E: /* 94 14 */ A = A - 0x14 - carry;
page_1_L_C310: /* 90 6B 4D */ DPTR = 0x6B4D;
page_1_L_C313: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C314: /* 64 80 */ A ^= 0x80;
page_1_L_C316: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_C318: /* 40 06 */ if (carry) goto L_C320;
page_1_L_C31A: /* E4 */ A = 0;
page_1_L_C31B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C31C: /* A3 */ DPTR++;
page_1_L_C31D: /* 74 14 */ A = 0x14;
page_1_L_C31F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C320: /* 7F 02 */ R7 = 0x02;
page_1_L_C322: /* 7C EE */ R4 = 0xEE;
page_1_L_C324: /* 7D 30 */ R5 = 0x30;
page_1_L_C326: /* 12 8E 07 */ call sub_8E07();
page_1_L_C329: /* EF */ A = R7;
page_1_L_C32A: /* 60 0A */ if (A == 0) goto L_C336;
page_1_L_C32C: /* 7F 60 */ R7 = 0x60;
page_1_L_C32E: /* 12 DE F9 */ call sub_DEF9();
page_1_L_C331: /* 7F 26 */ R7 = 0x26;
page_1_L_C333: /* 12 D9 60 */ call sub_D960();
page_1_L_C336: /* 90 6B 4D */ DPTR = 0x6B4D;
page_1_L_C339: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C33A: /* FE */ R6 = A;
page_1_L_C33B: /* A3 */ DPTR++;
page_1_L_C33C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C33D: /* FF */ R7 = A;
page_1_L_C33E: /* 90 EE 31 */ DPTR = 0xEE31;
page_1_L_C341: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C342: /* 2F */ A += R7;
page_1_L_C343: /* FF */ R7 = A;
page_1_L_C344: /* 90 EE 30 */ DPTR = 0xEE30;
page_1_L_C347: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C348: /* 3E */ A += R6 + carry;
page_1_L_C349: /* FE */ R6 = A;
page_1_L_C34A: /* C3 */ carry = 0;
page_1_L_C34B: /* 64 80 */ A ^= 0x80;
page_1_L_C34D: /* 94 80 */ A = A - 0x80 - carry;
page_1_L_C34F: /* 50 06 */ if (!carry) goto L_C357;
page_1_L_C351: /* E4 */ A = 0;
page_1_L_C352: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C353: /* A3 */ DPTR++;
page_1_L_C354: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C355: /* 80 33 */ goto L_C38A; // short jump
page_1_L_C357: /* 90 6A C6 */ DPTR = 0x6AC6;
page_1_L_C35A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C35B: /* FC */ R4 = A;
page_1_L_C35C: /* A3 */ DPTR++;

/* FUNCTION page 1 0xC35D: recovered_firmware_routine */
page_1_L_C35D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C35E: /* FD */ R5 = A;
page_1_L_C35F: /* D3 */ carry = 1;
page_1_L_C360: /* EF */ A = R7;
page_1_L_C361: /* 9D */ A -= R5 + carry;
page_1_L_C362: /* EC */ A = R4;
page_1_L_C363: /* 64 80 */ A ^= 0x80;
page_1_L_C365: /* F8 */ R0 = A;
page_1_L_C366: /* EE */ A = R6;
page_1_L_C367: /* 64 80 */ A ^= 0x80;
page_1_L_C369: /* 98 */ A -= R0 + carry;
page_1_L_C36A: /* 40 0A */ if (carry) goto L_C376;
page_1_L_C36C: /* 90 EE 30 */ DPTR = 0xEE30;
page_1_L_C36F: /* EC */ A = R4;
page_1_L_C370: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C371: /* A3 */ DPTR++;
page_1_L_C372: /* ED */ A = R5;
page_1_L_C373: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C374: /* 80 14 */ goto L_C38A; // short jump
page_1_L_C376: /* 90 6B 4D */ DPTR = 0x6B4D;
page_1_L_C379: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C37A: /* FE */ R6 = A;
page_1_L_C37B: /* A3 */ DPTR++;
page_1_L_C37C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C37D: /* FF */ R7 = A;
page_1_L_C37E: /* 90 EE 31 */ DPTR = 0xEE31;
page_1_L_C381: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C382: /* 2F */ A += R7;
page_1_L_C383: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C384: /* 90 EE 30 */ DPTR = 0xEE30;
page_1_L_C387: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C388: /* 3E */ A += R6 + carry;
page_1_L_C389: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C38A: /* 90 EE 2F */ DPTR = 0xEE2F;
page_1_L_C38D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C38E: /* B4 04 26 */ if (A != 0x04) goto L_C3B7;
page_1_L_C391: /* A3 */ DPTR++;
page_1_L_C392: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C393: /* FE */ R6 = A;
page_1_L_C394: /* A3 */ DPTR++;
page_1_L_C395: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C396: /* FF */ R7 = A;
page_1_L_C397: /* D3 */ carry = 1;
page_1_L_C398: /* 94 20 */ A = A - 0x20 - carry;
page_1_L_C39A: /* EE */ A = R6;
page_1_L_C39B: /* 94 03 */ A = A - 0x03 - carry;
page_1_L_C39D: /* 50 18 */ if (!carry) goto L_C3B7;
page_1_L_C39F: /* EF */ A = R7;
page_1_L_C3A0: /* 4E */ A |= R6;
page_1_L_C3A1: /* 60 14 */ if (A == 0) goto L_C3B7;
page_1_L_C3A3: /* 90 EE 30 */ DPTR = 0xEE30;
page_1_L_C3A6: /* 74 03 */ A = 0x03;
page_1_L_C3A8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C3A9: /* A3 */ DPTR++;
page_1_L_C3AA: /* 74 20 */ A = 0x20;
page_1_L_C3AC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C3AD: /* 90 6C 83 */ DPTR = 0x6C83;
page_1_L_C3B0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3B1: /* 70 09 */ if (A != 0) goto L_C3BC;
page_1_L_C3B3: /* 04 */ A++;
page_1_L_C3B4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C3B5: /* 80 05 */ goto L_C3BC; // short jump
page_1_L_C3B7: /* E4 */ A = 0;
page_1_L_C3B8: /* 90 6C 83 */ DPTR = 0x6C83;
page_1_L_C3BB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C3BC: /* 7F 03 */ R7 = 0x03;
page_1_L_C3BE: /* 7C EE */ R4 = 0xEE;
page_1_L_C3C0: /* 7D 30 */ R5 = 0x30;
page_1_L_C3C2: /* 12 8E 07 */ call sub_8E07();
page_1_L_C3C5: /* 12 DE EA */ call sub_DEEA();
page_1_L_C3C8: /* 22 */ return;

/* FUNCTION page 1 0xC3D4: recovered_firmware_routine */
page_1_L_C3D4: /* 90 6B F5 */ DPTR = 0x6BF5;
page_1_L_C3D7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3D8: /* FF */ R7 = A;
page_1_L_C3D9: /* 22 */ return;

/* FUNCTION page 1 0xC3DA: recovered_firmware_routine */
page_1_L_C3DA: /* 90 6B 38 */ DPTR = 0x6B38;
page_1_L_C3DD: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3DE: /* FF */ R7 = A;
page_1_L_C3DF: /* 22 */ return;

/* FUNCTION page 1 0xC3E0: recovered_firmware_routine */
page_1_L_C3E0: /* 90 6A 9F */ DPTR = 0x6A9F;
page_1_L_C3E3: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3E4: /* FF */ R7 = A;
page_1_L_C3E5: /* 22 */ return;

/* FUNCTION page 1 0xC3E6: recovered_firmware_routine */
page_1_L_C3E6: /* 90 6B EC */ DPTR = 0x6BEC;
page_1_L_C3E9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3EA: /* FF */ R7 = A;
page_1_L_C3EB: /* 22 */ return;

/* FUNCTION page 1 0xC3EC: recovered_firmware_routine */
page_1_L_C3EC: /* 90 6B 5B */ DPTR = 0x6B5B;
page_1_L_C3EF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3F0: /* FE */ R6 = A;
page_1_L_C3F1: /* A3 */ DPTR++;
page_1_L_C3F2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3F3: /* FF */ R7 = A;
page_1_L_C3F4: /* 22 */ return;

/* FUNCTION page 1 0xC3F5: recovered_firmware_routine */
page_1_L_C3F5: /* 90 6B DA */ DPTR = 0x6BDA;
page_1_L_C3F8: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3F9: /* FE */ R6 = A;
page_1_L_C3FA: /* A3 */ DPTR++;
page_1_L_C3FB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C3FC: /* FF */ R7 = A;
page_1_L_C3FD: /* 22 */ return;

/* FUNCTION page 1 0xC3FE: recovered_firmware_routine */
page_1_L_C3FE: /* 90 6B B2 */ DPTR = 0x6BB2;
page_1_L_C401: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C402: /* FE */ R6 = A;
page_1_L_C403: /* A3 */ DPTR++;
page_1_L_C404: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C405: /* FF */ R7 = A;
page_1_L_C406: /* 22 */ return;

/* FUNCTION page 1 0xC407: recovered_firmware_routine */
page_1_L_C407: /* 90 6B AD */ DPTR = 0x6BAD;
page_1_L_C40A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C40B: /* FE */ R6 = A;
page_1_L_C40C: /* A3 */ DPTR++;
page_1_L_C40D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C40E: /* FF */ R7 = A;
page_1_L_C40F: /* 22 */ return;

/* FUNCTION page 1 0xC419: recovered_firmware_routine */
page_1_L_C419: /* 90 6B 38 */ DPTR = 0x6B38;
page_1_L_C41C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C41D: /* D3 */ carry = 1;
page_1_L_C41E: /* 94 07 */ A = A - 0x07 - carry;
page_1_L_C420: /* 50 45 */ if (!carry) goto L_C467;
page_1_L_C422: /* 90 6B F4 */ DPTR = 0x6BF4;
page_1_L_C425: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C426: /* FE */ R6 = A;
page_1_L_C427: /* A3 */ DPTR++;
page_1_L_C428: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C429: /* FF */ R7 = A;
page_1_L_C42A: /* 90 72 12 */ DPTR = 0x7212;
page_1_L_C42D: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_C430: /* 12 7C 63 */ call sub_7C63();
page_1_L_C433: /* EE */ A = R6;
page_1_L_C434: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_C437: /* A4 25 */ A, B = multiply(A, B);
page_1_L_C439: /* 83 */ A = read_code_byte(A + DPTR); // table lookup
page_1_L_C43A: /* F5 83 */ DPH = A;
page_1_L_C43C: /* E4 */ A = 0;
page_1_L_C43D: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C43E: /* FC */ R4 = A;
page_1_L_C43F: /* 74 01 */ A = 0x01;
page_1_L_C441: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C442: /* FD */ R5 = A;
page_1_L_C443: /* 90 72 10 */ DPTR = 0x7210;
page_1_L_C446: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_C449: /* EF */ A = R7;
page_1_L_C44A: /* 12 7C 63 */ call sub_7C63();
page_1_L_C44D: /* EE */ A = R6;
page_1_L_C44E: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_C451: /* A4 25 */ A, B = multiply(A, B);
page_1_L_C453: /* 83 */ A = read_code_byte(A + DPTR); // table lookup
page_1_L_C454: /* F5 83 */ DPH = A;
page_1_L_C456: /* 74 01 */ A = 0x01;
page_1_L_C458: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C459: /* 2D */ A += R5;
page_1_L_C45A: /* FE */ R6 = A;
page_1_L_C45B: /* E4 */ A = 0;
page_1_L_C45C: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C45D: /* 3C */ A += R4 + carry;
page_1_L_C45E: /* 90 6B 4F */ DPTR = 0x6B4F;
page_1_L_C461: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C462: /* A3 */ DPTR++;
page_1_L_C463: /* CE */ exchange(A, R6);
page_1_L_C464: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C465: /* 80 24 */ goto L_C48B; // short jump
page_1_L_C467: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_C46A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C46B: /* FF */ R7 = A;
page_1_L_C46C: /* 12 93 2C */ call sub_932C();
page_1_L_C46F: /* EF */ A = R7;
page_1_L_C470: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_C473: /* A4 24 */ A, B = multiply(A, B);
page_1_L_C475: /* 6A */ A ^= R2;
page_1_L_C476: /* F5 82 */ DPL = A;
page_1_L_C478: /* E4 */ A = 0;
page_1_L_C479: /* 34 72 */ A += 0x72 + carry;
page_1_L_C47B: /* F5 83 */ DPH = A;
page_1_L_C47D: /* E4 */ A = 0;
page_1_L_C47E: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C47F: /* FF */ R7 = A;
page_1_L_C480: /* 74 01 */ A = 0x01;
page_1_L_C482: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C483: /* 90 6B 4F */ DPTR = 0x6B4F;
page_1_L_C486: /* CF */ exchange(A, R7);
page_1_L_C487: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C488: /* A3 */ DPTR++;
page_1_L_C489: /* EF */ A = R7;
page_1_L_C48A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C48B: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_C48E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C48F: /* FF */ R7 = A;
page_1_L_C490: /* 12 93 2C */ call sub_932C();
page_1_L_C493: /* EF */ A = R7;
page_1_L_C494: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_C497: /* A4 24 */ A, B = multiply(A, B);
page_1_L_C499: /* 6E */ A ^= R6;
page_1_L_C49A: /* F5 82 */ DPL = A;
page_1_L_C49C: /* E4 */ A = 0;
page_1_L_C49D: /* 34 72 */ A += 0x72 + carry;
page_1_L_C49F: /* F5 83 */ DPH = A;
page_1_L_C4A1: /* E4 */ A = 0;
page_1_L_C4A2: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C4A3: /* FE */ R6 = A;
page_1_L_C4A4: /* 74 01 */ A = 0x01;
page_1_L_C4A6: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C4A7: /* FF */ R7 = A;
page_1_L_C4A8: /* C0 06 */ push(iram_0x06);
page_1_L_C4AA: /* C0 07 */ push(iram_0x07);
page_1_L_C4AC: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_C4AF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C4B0: /* FF */ R7 = A;
page_1_L_C4B1: /* 12 93 2C */ call sub_932C();
page_1_L_C4B4: /* EF */ A = R7;
page_1_L_C4B5: /* 75 F0 17 */ B = 0x17; // initialize SFR
page_1_L_C4B8: /* A4 24 */ A, B = multiply(A, B);
page_1_L_C4BA: /* 12 F5 82 */ call sub_F582();
page_1_L_C4BD: /* E4 */ A = 0;
page_1_L_C4BE: /* 34 80 */ A += 0x80 + carry;
page_1_L_C4C0: /* F5 83 */ DPH = A;
page_1_L_C4C2: /* D0 07 */ iram_0x07 = pop();
page_1_L_C4C4: /* D0 06 */ iram_0x06 = pop();
page_1_L_C4C6: /* C3 */ carry = 0;
page_1_L_C4C7: /* 74 01 */ A = 0x01;
page_1_L_C4C9: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C4CA: /* 9F */ A -= R7 + carry;
page_1_L_C4CB: /* FF */ R7 = A;
page_1_L_C4CC: /* E4 */ A = 0;
page_1_L_C4CD: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C4CE: /* 9E */ A -= R6 + carry;
page_1_L_C4CF: /* FE */ R6 = A;
page_1_L_C4D0: /* 90 6B 4F */ DPTR = 0x6B4F;
page_1_L_C4D3: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C4D4: /* FC */ R4 = A;
page_1_L_C4D5: /* A3 */ DPTR++;
page_1_L_C4D6: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C4D7: /* FD */ R5 = A;
page_1_L_C4D8: /* 90 6B 06 */ DPTR = 0x6B06;
page_1_L_C4DB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C4DC: /* 2D */ A += R5;
page_1_L_C4DD: /* FD */ R5 = A;
page_1_L_C4DE: /* 90 6B 05 */ DPTR = 0x6B05;
page_1_L_C4E1: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C4E2: /* 3C */ A += R4 + carry;
page_1_L_C4E3: /* FC */ R4 = A;
page_1_L_C4E4: /* C3 */ carry = 0;
page_1_L_C4E5: /* ED */ A = R5;
page_1_L_C4E6: /* 9F */ A -= R7 + carry;
page_1_L_C4E7: /* EE */ A = R6;
page_1_L_C4E8: /* 64 80 */ A ^= 0x80;
page_1_L_C4EA: /* F8 */ R0 = A;
page_1_L_C4EB: /* EC */ A = R4;
page_1_L_C4EC: /* 64 80 */ A ^= 0x80;
page_1_L_C4EE: /* 98 */ A -= R0 + carry;
page_1_L_C4EF: /* 50 06 */ if (!carry) goto L_C4F7;
page_1_L_C4F1: /* AE 04 */ R6 = iram_0x04;
page_1_L_C4F3: /* AF 05 */ R7 = iram_0x05;
page_1_L_C4F5: /* 80 45 */ goto L_C53C; // short jump
page_1_L_C4F7: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_C4FA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C4FB: /* FF */ R7 = A;
page_1_L_C4FC: /* 12 93 2C */ call sub_932C();
page_1_L_C4FF: /* EF */ A = R7;
page_1_L_C500: /* 75 F0 14 */ B = 0x14; // initialize SFR
page_1_L_C503: /* A4 24 */ A, B = multiply(A, B);
page_1_L_C505: /* 6E */ A ^= R6;
page_1_L_C506: /* F5 82 */ DPL = A;
page_1_L_C508: /* E4 */ A = 0;
page_1_L_C509: /* 34 72 */ A += 0x72 + carry;
page_1_L_C50B: /* F5 83 */ DPH = A;
page_1_L_C50D: /* E4 */ A = 0;
page_1_L_C50E: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C50F: /* FE */ R6 = A;
page_1_L_C510: /* 74 01 */ A = 0x01;
page_1_L_C512: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C513: /* FF */ R7 = A;
page_1_L_C514: /* C0 06 */ push(iram_0x06);
page_1_L_C516: /* C0 07 */ push(iram_0x07);
page_1_L_C518: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_C51B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C51C: /* FF */ R7 = A;
page_1_L_C51D: /* 12 93 2C */ call sub_932C();
page_1_L_C520: /* EF */ A = R7;
page_1_L_C521: /* 75 F0 17 */ B = 0x17; // initialize SFR
page_1_L_C524: /* A4 24 */ A, B = multiply(A, B);
page_1_L_C526: /* 12 F5 82 */ call sub_F582();
page_1_L_C529: /* E4 */ A = 0;
page_1_L_C52A: /* 34 80 */ A += 0x80 + carry;
page_1_L_C52C: /* F5 83 */ DPH = A;
page_1_L_C52E: /* D0 07 */ iram_0x07 = pop();
page_1_L_C530: /* D0 06 */ iram_0x06 = pop();
page_1_L_C532: /* C3 */ carry = 0;
page_1_L_C533: /* 74 01 */ A = 0x01;
page_1_L_C535: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C536: /* 9F */ A -= R7 + carry;
page_1_L_C537: /* FF */ R7 = A;
page_1_L_C538: /* E4 */ A = 0;
page_1_L_C539: /* 93 */ A = read_code_byte(A + DPTR);
page_1_L_C53A: /* 9E */ A -= R6 + carry;
page_1_L_C53B: /* FE */ R6 = A;
page_1_L_C53C: /* 90 6B 5B */ DPTR = 0x6B5B;
page_1_L_C53F: /* EE */ A = R6;
page_1_L_C540: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C541: /* A3 */ DPTR++;
page_1_L_C542: /* EF */ A = R7;
page_1_L_C543: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C544: /* 24 CE */ A += 0xCE;
page_1_L_C546: /* FF */ R7 = A;
page_1_L_C547: /* EE */ A = R6;
page_1_L_C548: /* 34 FF */ A += 0xFF + carry;
page_1_L_C54A: /* FE */ R6 = A;
page_1_L_C54B: /* 90 6B 05 */ DPTR = 0x6B05;
page_1_L_C54E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C54F: /* FC */ R4 = A;
page_1_L_C550: /* A3 */ DPTR++;
page_1_L_C551: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_C552: /* FD */ R5 = A;
page_1_L_C553: /* C3 */ carry = 0;
page_1_L_C554: /* 9F */ A -= R7 + carry;
page_1_L_C555: /* EE */ A = R6;
page_1_L_C556: /* 64 80 */ A ^= 0x80;
page_1_L_C558: /* F8 */ R0 = A;
page_1_L_C559: /* EC */ A = R4;
page_1_L_C55A: /* 64 80 */ A ^= 0x80;
page_1_L_C55C: /* 98 */ A -= R0 + carry;
page_1_L_C55D: /* 50 06 */ if (!carry) goto L_C565;
page_1_L_C55F: /* AE 04 */ R6 = iram_0x04;
page_1_L_C561: /* AF 05 */ R7 = iram_0x05;
page_1_L_C563: /* 80 00 */ goto L_C565; // short jump
page_1_L_C565: /* 90 6B DA */ DPTR = 0x6BDA;
page_1_L_C568: /* EE */ A = R6;
page_1_L_C569: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C56A: /* A3 */ DPTR++;
page_1_L_C56B: /* EF */ A = R7;
page_1_L_C56C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_C56D: /* 7F 23 */ R7 = 0x23;
page_1_L_C56F: /* 12 D9 60 */ call sub_D960();
page_1_L_C572: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xD960: expansion_module_channel_command_dispatch */
page_1_L_D960: /* 90 18 5F */ DPTR = 0x185F;
page_1_L_D963: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D964: /* FE */ R6 = A;
page_1_L_D965: /* 64 01 */ A ^= 0x01;
page_1_L_D967: /* 60 12 */ if (A == 0) goto L_D97B;
page_1_L_D969: /* EE */ A = R6;
page_1_L_D96A: /* 64 05 */ A ^= 0x05;
page_1_L_D96C: /* 60 0D */ if (A == 0) goto L_D97B;
page_1_L_D96E: /* EE */ A = R6;
page_1_L_D96F: /* 64 06 */ A ^= 0x06;
page_1_L_D971: /* 60 08 */ if (A == 0) goto L_D97B;
page_1_L_D973: /* EE */ A = R6;
page_1_L_D974: /* 64 07 */ A ^= 0x07;
page_1_L_D976: /* 60 03 */ if (A == 0) goto L_D97B;
page_1_L_D978: /* 02 DA C7 */ goto L_DAC7; // long jump
page_1_L_D97B: /* 90 18 AB */ DPTR = 0x18AB;
page_1_L_D97E: /* EE */ A = R6;
page_1_L_D97F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D980: /* A3 */ DPTR++;
page_1_L_D981: /* 74 02 */ A = 0x02;
page_1_L_D983: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D984: /* A3 */ DPTR++;
page_1_L_D985: /* EF */ A = R7;
page_1_L_D986: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D987: /* 90 6A B7 */ DPTR = 0x6AB7;
page_1_L_D98A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D98B: /* FD */ R5 = A;
page_1_L_D98C: /* A3 */ DPTR++;
page_1_L_D98D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D98E: /* 90 18 AE */ DPTR = 0x18AE;
page_1_L_D991: /* CD */ exchange(A, R5);
page_1_L_D992: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D993: /* A3 */ DPTR++;
page_1_L_D994: /* ED */ A = R5;
page_1_L_D995: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D996: /* 90 6A CD */ DPTR = 0x6ACD;
page_1_L_D999: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D99A: /* 90 18 B0 */ DPTR = 0x18B0;
page_1_L_D99D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D99E: /* EF */ A = R7;
page_1_L_D99F: /* 64 27 */ A ^= 0x27;
page_1_L_D9A1: /* 60 20 */ if (A == 0) goto L_D9C3;
page_1_L_D9A3: /* 90 6B 05 */ DPTR = 0x6B05;
page_1_L_D9A6: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D9A7: /* FF */ R7 = A;
page_1_L_D9A8: /* A3 */ DPTR++;
page_1_L_D9A9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D9AA: /* 90 18 B1 */ DPTR = 0x18B1;
page_1_L_D9AD: /* CF */ exchange(A, R7);
page_1_L_D9AE: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9AF: /* A3 */ DPTR++;
page_1_L_D9B0: /* EF */ A = R7;
page_1_L_D9B1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9B2: /* 90 6A CA */ DPTR = 0x6ACA;
page_1_L_D9B5: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D9B6: /* FF */ R7 = A;
page_1_L_D9B7: /* A3 */ DPTR++;
page_1_L_D9B8: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D9B9: /* 90 18 B3 */ DPTR = 0x18B3;
page_1_L_D9BC: /* CF */ exchange(A, R7);
page_1_L_D9BD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9BE: /* A3 */ DPTR++;
page_1_L_D9BF: /* EF */ A = R7;
page_1_L_D9C0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9C1: /* 80 16 */ goto L_D9D9; // short jump
page_1_L_D9C3: /* 12 C3 FE */ call sub_C3FE();
page_1_L_D9C6: /* 90 18 B1 */ DPTR = 0x18B1;
page_1_L_D9C9: /* EE */ A = R6;
page_1_L_D9CA: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9CB: /* A3 */ DPTR++;
page_1_L_D9CC: /* EF */ A = R7;
page_1_L_D9CD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9CE: /* 12 C4 07 */ call sub_C407();
page_1_L_D9D1: /* 90 18 B3 */ DPTR = 0x18B3;
page_1_L_D9D4: /* EE */ A = R6;
page_1_L_D9D5: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9D6: /* A3 */ DPTR++;
page_1_L_D9D7: /* EF */ A = R7;
page_1_L_D9D8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9D9: /* 90 6A CC */ DPTR = 0x6ACC;
page_1_L_D9DC: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D9DD: /* 90 18 B5 */ DPTR = 0x18B5;
page_1_L_D9E0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9E1: /* 12 9E FC */ call sub_9EFC();
page_1_L_D9E4: /* 90 18 B6 */ DPTR = 0x18B6;
page_1_L_D9E7: /* EF */ A = R7;
page_1_L_D9E8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9E9: /* B4 02 19 */ if (A != 0x02) goto L_DA05;
page_1_L_D9EC: /* 12 C3 DA */ call sub_C3DA();
page_1_L_D9EF: /* 90 18 B7 */ DPTR = 0x18B7;
page_1_L_D9F2: /* EF */ A = R7;
page_1_L_D9F3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_D9F4: /* 90 6A CE */ DPTR = 0x6ACE;
page_1_L_D9F7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D9F8: /* FF */ R7 = A;
page_1_L_D9F9: /* A3 */ DPTR++;
page_1_L_D9FA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_D9FB: /* 90 18 B8 */ DPTR = 0x18B8;
page_1_L_D9FE: /* CF */ exchange(A, R7);
page_1_L_D9FF: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA00: /* A3 */ DPTR++;
page_1_L_DA01: /* EF */ A = R7;
page_1_L_DA02: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA03: /* 80 55 */ goto L_DA5A; // short jump
page_1_L_DA05: /* 90 18 B6 */ DPTR = 0x18B6;
page_1_L_DA08: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA09: /* B4 04 19 */ if (A != 0x04) goto L_DA25;
page_1_L_DA0C: /* 12 C3 E0 */ call sub_C3E0();
page_1_L_DA0F: /* 90 18 B7 */ DPTR = 0x18B7;
page_1_L_DA12: /* EF */ A = R7;
page_1_L_DA13: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA14: /* 90 6A BF */ DPTR = 0x6ABF;
page_1_L_DA17: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA18: /* FF */ R7 = A;
page_1_L_DA19: /* A3 */ DPTR++;
page_1_L_DA1A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA1B: /* 90 18 B8 */ DPTR = 0x18B8;
page_1_L_DA1E: /* CF */ exchange(A, R7);
page_1_L_DA1F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA20: /* A3 */ DPTR++;
page_1_L_DA21: /* EF */ A = R7;
page_1_L_DA22: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA23: /* 80 35 */ goto L_DA5A; // short jump
page_1_L_DA25: /* 90 18 B6 */ DPTR = 0x18B6;
page_1_L_DA28: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA29: /* B4 03 25 */ if (A != 0x03) goto L_DA51;
page_1_L_DA2C: /* 12 C3 E6 */ call sub_C3E6();
page_1_L_DA2F: /* 90 18 B7 */ DPTR = 0x18B7;
page_1_L_DA32: /* EF */ A = R7;
page_1_L_DA33: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA34: /* 90 6A A2 */ DPTR = 0x6AA2;
page_1_L_DA37: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA38: /* FE */ R6 = A;
page_1_L_DA39: /* A3 */ DPTR++;
page_1_L_DA3A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA3B: /* FF */ R7 = A;
page_1_L_DA3C: /* C3 */ carry = 0;
page_1_L_DA3D: /* 90 6A B0 */ DPTR = 0x6AB0;
page_1_L_DA40: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA41: /* 9F */ A -= R7 + carry;
page_1_L_DA42: /* 90 18 B9 */ DPTR = 0x18B9;
page_1_L_DA45: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA46: /* 90 6A AF */ DPTR = 0x6AAF;
page_1_L_DA49: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA4A: /* 9E */ A -= R6 + carry;
page_1_L_DA4B: /* 90 18 B8 */ DPTR = 0x18B8;
page_1_L_DA4E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA4F: /* 80 09 */ goto L_DA5A; // short jump
page_1_L_DA51: /* E4 */ A = 0;
page_1_L_DA52: /* 90 18 B7 */ DPTR = 0x18B7;
page_1_L_DA55: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA56: /* A3 */ DPTR++;
page_1_L_DA57: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA58: /* A3 */ DPTR++;
page_1_L_DA59: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA5A: /* 7F 02 */ R7 = 0x02;
page_1_L_DA5C: /* 7C 18 */ R4 = 0x18;
page_1_L_DA5E: /* 7D BA */ R5 = 0xBA;
page_1_L_DA60: /* 12 8E 07 */ call sub_8E07();
page_1_L_DA63: /* 12 C3 D4 */ call sub_C3D4();
page_1_L_DA66: /* 90 18 BC */ DPTR = 0x18BC;
page_1_L_DA69: /* EF */ A = R7;
page_1_L_DA6A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA6B: /* 90 6D CB */ DPTR = 0x6DCB;
page_1_L_DA6E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA6F: /* FF */ R7 = A;
page_1_L_DA70: /* A3 */ DPTR++;
page_1_L_DA71: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA72: /* 90 18 BD */ DPTR = 0x18BD;
page_1_L_DA75: /* CF */ exchange(A, R7);
page_1_L_DA76: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA77: /* A3 */ DPTR++;
page_1_L_DA78: /* EF */ A = R7;
page_1_L_DA79: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA7A: /* 90 18 B6 */ DPTR = 0x18B6;
page_1_L_DA7D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA7E: /* B4 04 25 */ if (A != 0x04) goto L_DAA6;
page_1_L_DA81: /* 90 6A A8 */ DPTR = 0x6AA8;
page_1_L_DA84: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA85: /* FE */ R6 = A;
page_1_L_DA86: /* A3 */ DPTR++;
page_1_L_DA87: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA88: /* FF */ R7 = A;
page_1_L_DA89: /* 90 18 BF */ DPTR = 0x18BF;
page_1_L_DA8C: /* EE */ A = R6;
page_1_L_DA8D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA8E: /* A3 */ DPTR++;
page_1_L_DA8F: /* EF */ A = R7;
page_1_L_DA90: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA91: /* C3 */ carry = 0;
page_1_L_DA92: /* 90 6A C0 */ DPTR = 0x6AC0;
page_1_L_DA95: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA96: /* 9F */ A -= R7 + carry;
page_1_L_DA97: /* 90 18 C2 */ DPTR = 0x18C2;
page_1_L_DA9A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DA9B: /* 90 6A BF */ DPTR = 0x6ABF;
page_1_L_DA9E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DA9F: /* 9E */ A -= R6 + carry;
page_1_L_DAA0: /* 90 18 C1 */ DPTR = 0x18C1;
page_1_L_DAA3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DAA4: /* 80 16 */ goto L_DABC; // short jump
page_1_L_DAA6: /* 12 C3 EC */ call sub_C3EC();
page_1_L_DAA9: /* 90 18 BF */ DPTR = 0x18BF;
page_1_L_DAAC: /* EE */ A = R6;
page_1_L_DAAD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DAAE: /* A3 */ DPTR++;
page_1_L_DAAF: /* EF */ A = R7;
page_1_L_DAB0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DAB1: /* 12 C3 F5 */ call sub_C3F5();
page_1_L_DAB4: /* 90 18 C1 */ DPTR = 0x18C1;
page_1_L_DAB7: /* EE */ A = R6;
page_1_L_DAB8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DAB9: /* A3 */ DPTR++;
page_1_L_DABA: /* EF */ A = R7;
page_1_L_DABB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DABC: /* 90 12 70 */ DPTR = 0x1270;
page_1_L_DABF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DAC0: /* 90 18 C3 */ DPTR = 0x18C3;
page_1_L_DAC3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DAC4: /* 12 15 98 */ call sub_1598();
page_1_L_DAC7: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDDC0: initialize_all_module_dispatch_tables */
page_1_L_DDC0: /* E4 */ A = 0;
page_1_L_DDC1: /* FF */ R7 = A;
page_1_L_DDC2: /* FD */ R5 = A;
page_1_L_DDC3: /* FC */ R4 = A;
page_1_L_DDC4: /* 12 8A 93 */ call sub_8A93();
page_1_L_DDC7: /* E4 */ A = 0;
page_1_L_DDC8: /* FF */ R7 = A;
page_1_L_DDC9: /* FD */ R5 = A;
page_1_L_DDCA: /* FC */ R4 = A;
page_1_L_DDCB: /* 12 89 B6 */ call sub_89B6();
page_1_L_DDCE: /* E4 */ A = 0;
page_1_L_DDCF: /* FF */ R7 = A;
page_1_L_DDD0: /* FD */ R5 = A;
page_1_L_DDD1: /* FC */ R4 = A;
page_1_L_DDD2: /* 12 8E 07 */ call sub_8E07();
page_1_L_DDD5: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDDD6: enable_all_module_dispatch_tables */
page_1_L_DDD6: /* 7F 01 */ R7 = 0x01;
page_1_L_DDD8: /* E4 */ A = 0;
page_1_L_DDD9: /* FD */ R5 = A;
page_1_L_DDDA: /* FC */ R4 = A;
page_1_L_DDDB: /* 12 8A 93 */ call sub_8A93();
page_1_L_DDDE: /* 7F 01 */ R7 = 0x01;
page_1_L_DDE0: /* E4 */ A = 0;
page_1_L_DDE1: /* FD */ R5 = A;
page_1_L_DDE2: /* FC */ R4 = A;
page_1_L_DDE3: /* 12 89 B6 */ call sub_89B6();
page_1_L_DDE6: /* 7F 01 */ R7 = 0x01;
page_1_L_DDE8: /* E4 */ A = 0;
page_1_L_DDE9: /* FD */ R5 = A;
page_1_L_DDEA: /* FC */ R4 = A;
page_1_L_DDEB: /* 12 8E 07 */ call sub_8E07();
page_1_L_DDEE: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDE2B: initialize_module_channel_group_b7 */
page_1_L_DE2B: /* 7F 02 */ R7 = 0x02;
page_1_L_DE2D: /* 7C 6D */ R4 = 0x6D;
page_1_L_DE2F: /* 7D B7 */ R5 = 0xB7;
page_1_L_DE31: /* 12 8E 07 */ call sub_8E07();
page_1_L_DE34: /* 12 DE EA */ call sub_DEEA();
page_1_L_DE37: /* E4 */ A = 0;
page_1_L_DE38: /* 90 6D B7 */ DPTR = 0x6DB7;
page_1_L_DE3B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DE3C: /* A3 */ DPTR++;
page_1_L_DE3D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DE3E: /* 7F 03 */ R7 = 0x03;
page_1_L_DE40: /* 7C 6D */ R4 = 0x6D;
page_1_L_DE42: /* 7D B7 */ R5 = 0xB7;
page_1_L_DE44: /* 12 8E 07 */ call sub_8E07();
page_1_L_DE47: /* 12 DE EA */ call sub_DEEA();
page_1_L_DE4A: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDE4B: initialize_module_channel_group_b9 */
page_1_L_DE4B: /* 7F 02 */ R7 = 0x02;
page_1_L_DE4D: /* 7C 6D */ R4 = 0x6D;
page_1_L_DE4F: /* 7D B9 */ R5 = 0xB9;
page_1_L_DE51: /* 12 8A 93 */ call sub_8A93();
page_1_L_DE54: /* 12 DE EA */ call sub_DEEA();
page_1_L_DE57: /* 90 6D BA */ DPTR = 0x6DBA;
page_1_L_DE5A: /* 74 0D */ A = 0x0D;
page_1_L_DE5C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DE5D: /* 7F 03 */ R7 = 0x03;
page_1_L_DE5F: /* 7C 6D */ R4 = 0x6D;
page_1_L_DE61: /* 7D B9 */ R5 = 0xB9;
page_1_L_DE63: /* 12 8A 93 */ call sub_8A93();
page_1_L_DE66: /* 12 DE EA */ call sub_DEEA();
page_1_L_DE69: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDE6A: initialize_module_channel_group_bb */
page_1_L_DE6A: /* 7F 02 */ R7 = 0x02;
page_1_L_DE6C: /* 7C 6D */ R4 = 0x6D;
page_1_L_DE6E: /* 7D BB */ R5 = 0xBB;
page_1_L_DE70: /* 12 8A 93 */ call sub_8A93();
page_1_L_DE73: /* 12 DE EA */ call sub_DEEA();
page_1_L_DE76: /* 90 6D BB */ DPTR = 0x6DBB;
page_1_L_DE79: /* 74 0D */ A = 0x0D;
page_1_L_DE7B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DE7C: /* 7F 03 */ R7 = 0x03;
page_1_L_DE7E: /* 7C 6D */ R4 = 0x6D;
page_1_L_DE80: /* 7D BB */ R5 = 0xBB;
page_1_L_DE82: /* 12 8A 93 */ call sub_8A93();
page_1_L_DE85: /* 12 DE EA */ call sub_DEEA();
page_1_L_DE88: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDE89: initialize_module_channel_group_bd */
page_1_L_DE89: /* 7F 02 */ R7 = 0x02;
page_1_L_DE8B: /* 7C 6D */ R4 = 0x6D;
page_1_L_DE8D: /* 7D BD */ R5 = 0xBD;
page_1_L_DE8F: /* 12 8E 07 */ call sub_8E07();
page_1_L_DE92: /* 12 DE EA */ call sub_DEEA();
page_1_L_DE95: /* 90 6D BD */ DPTR = 0x6DBD;
page_1_L_DE98: /* 74 0F */ A = 0x0F;
page_1_L_DE9A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DE9B: /* A3 */ DPTR++;
page_1_L_DE9C: /* 74 FF */ A = 0xFF;
page_1_L_DE9E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DE9F: /* 7F 03 */ R7 = 0x03;
page_1_L_DEA1: /* 7C 6D */ R4 = 0x6D;
page_1_L_DEA3: /* 7D BD */ R5 = 0xBD;
page_1_L_DEA5: /* 12 8E 07 */ call sub_8E07();
page_1_L_DEA8: /* 12 DE EA */ call sub_DEEA();
page_1_L_DEAB: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDECB: initialize_module_channel_group_c0 */
page_1_L_DECB: /* 7F 02 */ R7 = 0x02;
page_1_L_DECD: /* 7C 6D */ R4 = 0x6D;
page_1_L_DECF: /* 7D C0 */ R5 = 0xC0;
page_1_L_DED1: /* 12 89 B6 */ call sub_89B6();
page_1_L_DED4: /* 12 DE EA */ call sub_DEEA();
page_1_L_DED7: /* 90 6D C0 */ DPTR = 0x6DC0;
page_1_L_DEDA: /* 74 08 */ A = 0x08;
page_1_L_DEDC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DEDD: /* 7F 03 */ R7 = 0x03;
page_1_L_DEDF: /* 7C 6D */ R4 = 0x6D;
page_1_L_DEE1: /* 7D C0 */ R5 = 0xC0;
page_1_L_DEE3: /* 12 89 B6 */ call sub_89B6();
page_1_L_DEE6: /* 12 DE EA */ call sub_DEEA();
page_1_L_DEE9: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDEEA: module_channel_initialization_dispatch */
page_1_L_DEEA: /* EF */ A = R7;
page_1_L_DEEB: /* B4 04 0A */ if (A != 0x04) goto L_DEF8;
page_1_L_DEEE: /* 7F 60 */ R7 = 0x60;
page_1_L_DEF0: /* 12 DE F9 */ call sub_DEF9();
page_1_L_DEF3: /* 7F 26 */ R7 = 0x26;
page_1_L_DEF5: /* 12 D9 60 */ call sub_D960();
page_1_L_DEF8: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDEF9: module_channel_register_setup */
page_1_L_DEF9: /* 90 EE 36 */ DPTR = 0xEE36;
page_1_L_DEFC: /* EF */ A = R7;
page_1_L_DEFD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DEFE: /* 7F 17 */ R7 = 0x17;
page_1_L_DF00: /* 12 93 58 */ call sub_9358();
page_1_L_DF03: /* 7F 01 */ R7 = 0x01;
page_1_L_DF05: /* 12 1B 20 */ call sub_1B20();
page_1_L_DF08: /* 90 EE 37 */ DPTR = 0xEE37;
page_1_L_DF0B: /* EE */ A = R6;
page_1_L_DF0C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DF0D: /* A3 */ DPTR++;
page_1_L_DF0E: /* EF */ A = R7;
page_1_L_DF0F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DF10: /* 90 EE 38 */ DPTR = 0xEE38;
page_1_L_DF13: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DF14: /* 44 10 */ A |= 0x10;
page_1_L_DF16: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DF17: /* 90 EE 36 */ DPTR = 0xEE36;
page_1_L_DF1A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DF1B: /* 90 6B 36 */ DPTR = 0x6B36;
page_1_L_DF1E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DF1F: /* 7F 01 */ R7 = 0x01;
page_1_L_DF21: /* 90 EE 37 */ DPTR = 0xEE37;
page_1_L_DF24: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DF25: /* FC */ R4 = A;
page_1_L_DF26: /* A3 */ DPTR++;
page_1_L_DF27: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DF28: /* FD */ R5 = A;
page_1_L_DF29: /* 12 1B 43 */ call sub_1B43();
page_1_L_DF2C: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xDF5B: module_channel_register_cleanup */
page_1_L_DF5B: /* 7F 01 */ R7 = 0x01;
page_1_L_DF5D: /* 12 1B 20 */ call sub_1B20();
page_1_L_DF60: /* 90 EE 36 */ DPTR = 0xEE36;
page_1_L_DF63: /* EE */ A = R6;
page_1_L_DF64: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DF65: /* A3 */ DPTR++;
page_1_L_DF66: /* EF */ A = R7;
page_1_L_DF67: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DF68: /* 90 EE 37 */ DPTR = 0xEE37;
page_1_L_DF6B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DF6C: /* 54 F7 */ A &= 0xF7;
page_1_L_DF6E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DF6F: /* 7F 01 */ R7 = 0x01;
page_1_L_DF71: /* 90 EE 36 */ DPTR = 0xEE36;
page_1_L_DF74: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DF75: /* FC */ R4 = A;
page_1_L_DF76: /* A3 */ DPTR++;
page_1_L_DF77: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_DF78: /* FD */ R5 = A;
page_1_L_DF79: /* 12 1B 43 */ call sub_1B43();
page_1_L_DF7C: /* E4 */ A = 0;
page_1_L_DF7D: /* 90 6D C9 */ DPTR = 0x6DC9;
page_1_L_DF80: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_DF81: /* 22 */ return;
page_1_L_ED86: /* E5 61 */ A = iram_0x61;
page_1_L_ED88: /* 70 03 */ if (A != 0) goto L_ED8D;
page_1_L_ED8A: /* 02 F1 04 */ goto L_F104; // long jump
page_1_L_ED8D: /* 15 61 */ iram_0x61--;
page_1_L_ED8F: /* E5 60 */ A = iram_0x60;
page_1_L_ED91: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_ED94: /* A4 24 */ A, B = multiply(A, B);
page_1_L_ED96: /* 8A F5 */ sfr_0xF5 = R2;
page_1_L_ED98: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_ED9A: /* 34 6E */ A += 0x6E + carry;
page_1_L_ED9C: /* F5 83 */ DPH = A;
page_1_L_ED9E: /* E5 82 */ A = DPL;
page_1_L_EDA0: /* 25 61 */ A += iram_0x61;
page_1_L_EDA2: /* F5 82 */ DPL = A;
page_1_L_EDA4: /* E4 */ A = 0;
page_1_L_EDA5: /* 35 83 */ A -= DPH + carry;
page_1_L_EDA7: /* F5 83 */ DPH = A;
page_1_L_EDA9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EDAA: /* F5 62 */ iram_0x62 = A;
page_1_L_EDAC: /* F4 */ A = ~A;
page_1_L_EDAD: /* 60 D7 */ if (A == 0) goto L_ED86;
page_1_L_EDAF: /* 75 F0 05 */ B = 0x05; // initialize SFR
page_1_L_EDB2: /* E5 62 */ A = iram_0x62;
page_1_L_EDB4: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EDB6: /* C7 */ @R1 = A;
page_1_L_EDB7: /* F5 82 */ DPL = A;
page_1_L_EDB9: /* E5 F0 */ A = B;
page_1_L_EDBB: /* 34 13 */ A += 0x13 + carry;
page_1_L_EDBD: /* F5 83 */ DPH = A;
page_1_L_EDBF: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EDC0: /* 60 C4 */ if (A == 0) goto L_ED86;
page_1_L_EDC2: /* 75 F0 05 */ B = 0x05; // initialize SFR
page_1_L_EDC5: /* E5 62 */ A = iram_0x62;
page_1_L_EDC7: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EDC9: /* C8 */ exchange(A, R0);
page_1_L_EDCA: /* F5 82 */ DPL = A;
page_1_L_EDCC: /* E5 F0 */ A = B;
page_1_L_EDCE: /* 34 13 */ A += 0x13 + carry;
page_1_L_EDD0: /* F5 83 */ DPH = A;
page_1_L_EDD2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EDD3: /* 25 E0 */ A += ACC;
page_1_L_EDD5: /* F5 3C */ iram_0x3C = A;
page_1_L_EDD7: /* 75 F0 05 */ B = 0x05; // initialize SFR
page_1_L_EDDA: /* E5 62 */ A = iram_0x62;
page_1_L_EDDC: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EDDE: /* C9 */ exchange(A, R1);
page_1_L_EDDF: /* F5 82 */ DPL = A;
page_1_L_EDE1: /* E5 F0 */ A = B;
page_1_L_EDE3: /* 34 13 */ A += 0x13 + carry;
page_1_L_EDE5: /* F5 83 */ DPH = A;
page_1_L_EDE7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EDE8: /* 25 E0 */ A += ACC;
page_1_L_EDEA: /* F5 3D */ iram_0x3D = A;
page_1_L_EDEC: /* AF 3C */ R7 = iram_0x3C;
page_1_L_EDEE: /* 25 3C */ A += iram_0x3C;
page_1_L_EDF0: /* FF */ R7 = A;
page_1_L_EDF1: /* E4 */ A = 0;
page_1_L_EDF2: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_EDF3: /* CF */ exchange(A, R7);
page_1_L_EDF4: /* 24 01 */ A += 0x01;
page_1_L_EDF6: /* CF */ exchange(A, R7);
page_1_L_EDF7: /* 34 00 */ A += 0x00 + carry;
page_1_L_EDF9: /* C3 */ carry = 0;
page_1_L_EDFA: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EDFB: /* EF */ A = R7;
page_1_L_EDFC: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EDFD: /* F5 3B */ iram_0x3B = A;
page_1_L_EDFF: /* 75 F0 05 */ B = 0x05; // initialize SFR
page_1_L_EE02: /* E5 62 */ A = iram_0x62;
page_1_L_EE04: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EE06: /* CA */ exchange(A, R2);
page_1_L_EE07: /* F5 82 */ DPL = A;
page_1_L_EE09: /* E5 F0 */ A = B;
page_1_L_EE0B: /* 34 13 */ A += 0x13 + carry;
page_1_L_EE0D: /* F5 83 */ DPH = A;
page_1_L_EE0F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EE10: /* F5 3E */ iram_0x3E = A;
page_1_L_EE12: /* F4 */ A = ~A;
page_1_L_EE13: /* 70 03 */ if (A != 0) goto L_EE18;
page_1_L_EE15: /* 02 F0 0F */ goto L_F00F; // long jump
page_1_L_EE18: /* E5 60 */ A = iram_0x60;
page_1_L_EE19: /* 60 60 */ if (A == 0) goto L_EE7B;
page_1_L_EE1A: /* 60 4B */ if (A == 0) goto L_EE67;
page_1_L_EE1B: /* 4B */ A |= R3;
page_1_L_EE1C: /* E5 3E */ A = iram_0x3E;
page_1_L_EE1E: /* 70 12 */ if (A != 0) goto L_EE32;
page_1_L_EE20: /* E5 3E */ A = iram_0x3E;
page_1_L_EE22: /* 70 43 */ if (A != 0) goto L_EE67;
page_1_L_EE24: /* 90 14 AF */ DPTR = 0x14AF;
page_1_L_EE27: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EE28: /* FF */ R7 = A;
page_1_L_EE29: /* 54 07 */ A &= 0x07;
page_1_L_EE2B: /* B4 03 04 */ if (A != 0x03) goto L_EE32;
page_1_L_EE2E: /* EF */ A = R7;
page_1_L_EE2F: /* 30 E6 */ if_clear(bit_0xE6, L_EE31);
page_1_L_EE31: /* 35 90 */ A -= P1 + carry;
page_1_L_EE32: /* 90 6E CA */ DPTR = 0x6ECA;
page_1_L_EE33: /* 6E */ A ^= R6;
page_1_L_EE34: /* CA */ exchange(A, R2);
page_1_L_EE35: /* E5 3C */ A = iram_0x3C;
page_1_L_EE37: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EE38: /* E5 3D */ A = iram_0x3D;
page_1_L_EE3A: /* 04 */ A++;
page_1_L_EE3B: /* A3 */ DPTR++;
page_1_L_EE3C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EE3D: /* E5 60 */ A = iram_0x60;
page_1_L_EE3F: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EE42: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EE44: /* 86 F5 */ sfr_0xF5 = @R0;
page_1_L_EE46: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_EE48: /* 34 6E */ A += 0x6E + carry;
page_1_L_EE4A: /* F5 83 */ DPH = A;
page_1_L_EE4C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EE4D: /* FF */ R7 = A;
page_1_L_EE4E: /* A3 */ DPTR++;
page_1_L_EE4F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EE50: /* 90 6E CC */ DPTR = 0x6ECC;
page_1_L_EE53: /* CF */ exchange(A, R7);
page_1_L_EE54: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EE55: /* A3 */ DPTR++;
page_1_L_EE56: /* EF */ A = R7;
page_1_L_EE57: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EE58: /* 90 6E C9 */ DPTR = 0x6EC9;
page_1_L_EE5B: /* 74 13 */ A = 0x13;
page_1_L_EE5D: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EE5E: /* 7F 03 */ R7 = 0x03;
page_1_L_EE60: /* 7C 6E */ R4 = 0x6E;
page_1_L_EE62: /* 7D C9 */ R5 = 0xC9;
page_1_L_EE64: /* 12 11 06 */ call sub_1106();
page_1_L_EE66: /* 06 */ @R0 += 1;
page_1_L_EE67: /* E5 60 */ A = iram_0x60;
page_1_L_EE69: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EE6C: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EE6E: /* 86 F5 */ sfr_0xF5 = @R0;
page_1_L_EE70: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_EE72: /* 34 6E */ A += 0x6E + carry;
page_1_L_EE74: /* F5 83 */ DPH = A;
page_1_L_EE76: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EE77: /* FC */ R4 = A;
page_1_L_EE78: /* A3 */ DPTR++;
page_1_L_EE79: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EE7A: /* FD */ R5 = A;
page_1_L_EE7B: /* EC */ A = R4;
page_1_L_EE7C: /* C3 */ carry = 0;
page_1_L_EE7D: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EE7E: /* ED */ A = R5;
page_1_L_EE7F: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EE80: /* 75 F0 06 */ B = 0x06; // initialize SFR
page_1_L_EE83: /* 84 E5 */ A, B = divide(A, B);
page_1_L_EE85: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EE86: /* 64 01 */ A ^= 0x01;
page_1_L_EE88: /* 60 03 */ if (A == 0) goto L_EE8D;
page_1_L_EE8A: /* 02 EF 3B */ goto L_EF3B; // long jump
page_1_L_EE8D: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EE90: /* E5 3E */ A = iram_0x3E;
page_1_L_EE92: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EE94: /* B4 F5 82 */ if (A != 0xF5) goto L_EE19;
page_1_L_EE97: /* E5 F0 */ A = B;
page_1_L_EE99: /* 34 16 */ A += 0x16 + carry;
page_1_L_EE9B: /* F5 83 */ DPH = A;
page_1_L_EE9D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EE9E: /* 70 03 */ if (A != 0) goto L_EEA3;
page_1_L_EEA0: /* 02 EF 3B */ goto L_EF3B; // long jump
page_1_L_EEA3: /* 90 6E 09 */ DPTR = 0x6E09;
page_1_L_EEA6: /* 74 16 */ A = 0x16;
page_1_L_EEA8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EEA9: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EEAC: /* E5 3E */ A = iram_0x3E;
page_1_L_EEAE: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EEB0: /* B5 F5 82 */ if (A != sfr_0xF5) goto L_EE35;
page_1_L_EEB3: /* E5 F0 */ A = B;
page_1_L_EEB5: /* 34 16 */ A += 0x16 + carry;
page_1_L_EEB7: /* F5 83 */ DPH = A;
page_1_L_EEB9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EEBA: /* 90 6E 0D */ DPTR = 0x6E0D;
page_1_L_EEBD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EEBE: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EEC1: /* E5 3E */ A = iram_0x3E;
page_1_L_EEC3: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EEC5: /* B6 F5 82 */ if (R0 != 0xF5) goto L_EE4A;
page_1_L_EEC8: /* E5 F0 */ A = B;
page_1_L_EECA: /* 34 16 */ A += 0x16 + carry;
page_1_L_EECC: /* F5 83 */ DPH = A;
page_1_L_EECE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EECF: /* 25 E0 */ A += ACC;
page_1_L_EED1: /* 90 6E 0A */ DPTR = 0x6E0A;
page_1_L_EED4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EED5: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EED8: /* E5 3E */ A = iram_0x3E;
page_1_L_EEDA: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EEDC: /* B7 F5 82 */ if (R1 != 0xF5) goto L_EE61;
page_1_L_EEDF: /* E5 F0 */ A = B;
page_1_L_EEE1: /* 34 16 */ A += 0x16 + carry;
page_1_L_EEE3: /* F5 83 */ DPH = A;
page_1_L_EEE5: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EEE6: /* 25 E0 */ A += ACC;
page_1_L_EEE8: /* 90 6E 0E */ DPTR = 0x6E0E;
page_1_L_EEEB: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EEEC: /* 90 6E 0B */ DPTR = 0x6E0B;
page_1_L_EEED: /* 6E */ A ^= R6;
page_1_L_EEEE: /* 0B */ R3 += 1;
page_1_L_EEEF: /* EC */ A = R4;
page_1_L_EEF0: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EEF1: /* A3 */ DPTR++;
page_1_L_EEF2: /* ED */ A = R5;
page_1_L_EEF3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EEF4: /* 90 6E 0E */ DPTR = 0x6E0E;
page_1_L_EEF7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EEF8: /* C3 */ carry = 0;
page_1_L_EEF9: /* 94 32 */ A = A - 0x32 - carry;
page_1_L_EEFB: /* 50 35 */ if (!carry) goto L_EF32;
page_1_L_EEFD: /* 90 14 03 */ DPTR = 0x1403;
page_1_L_EF00: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF01: /* 70 05 */ if (A != 0) goto L_EF08;
page_1_L_EF03: /* E5 60 */ A = iram_0x60;
page_1_L_EF05: /* B4 04 2A */ if (A != 0x04) goto L_EF32;
page_1_L_EF08: /* E5 60 */ A = iram_0x60;
page_1_L_EF09: /* 60 75 */ if (A == 0) goto L_EF80;
page_1_L_EF0A: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EF0B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EF0C: /* 0B */ R3 += 1;
page_1_L_EF0D: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EF0F: /* 86 F5 */ sfr_0xF5 = @R0;
page_1_L_EF11: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_EF13: /* 34 6E */ A += 0x6E + carry;
page_1_L_EF15: /* F5 83 */ DPH = A;
page_1_L_EF17: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF18: /* C3 */ carry = 0;
page_1_L_EF19: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EF1A: /* FE */ R6 = A;
page_1_L_EF1B: /* A3 */ DPTR++;
page_1_L_EF1C: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF1D: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EF1E: /* 64 25 */ A ^= 0x25;
page_1_L_EF20: /* 4E */ A |= R6;
page_1_L_EF21: /* 60 0F */ if (A == 0) goto L_EF32;
page_1_L_EF23: /* 90 6E 0D */ DPTR = 0x6E0D;
page_1_L_EF26: /* 74 01 */ A = 0x01;
page_1_L_EF28: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EF29: /* A3 */ DPTR++;
page_1_L_EF2A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF2B: /* FF */ R7 = A;
page_1_L_EF2C: /* 90 6E 0A */ DPTR = 0x6E0A;
page_1_L_EF2F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF30: /* 2F */ A += R7;
page_1_L_EF31: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EF32: /* 7F 03 */ R7 = 0x03;
page_1_L_EF34: /* 7C 6E */ R4 = 0x6E;
page_1_L_EF36: /* 7D 09 */ R5 = 0x09;
page_1_L_EF38: /* 12 11 06 */ call sub_1106();
page_1_L_EF3B: /* E5 60 */ A = iram_0x60;
page_1_L_EF3D: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EF40: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EF42: /* 84 F5 */ A, B = divide(A, B);
page_1_L_EF44: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_EF46: /* 34 6E */ A += 0x6E + carry;
page_1_L_EF48: /* F5 83 */ DPH = A;
page_1_L_EF4A: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF4B: /* FC */ R4 = A;
page_1_L_EF4C: /* A3 */ DPTR++;
page_1_L_EF4D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF4E: /* FD */ R5 = A;
page_1_L_EF4F: /* EC */ A = R4;
page_1_L_EF50: /* C3 */ carry = 0;
page_1_L_EF51: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EF52: /* ED */ A = R5;
page_1_L_EF53: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EF54: /* 75 F0 06 */ B = 0x06; // initialize SFR
page_1_L_EF57: /* 84 E5 */ A, B = divide(A, B);
page_1_L_EF59: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EF5A: /* 64 01 */ A ^= 0x01;
page_1_L_EF5C: /* 60 03 */ if (A == 0) goto L_EF61;
page_1_L_EF5E: /* 02 F0 0F */ goto L_F00F; // long jump
page_1_L_EF61: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EF64: /* E5 3E */ A = iram_0x3E;
page_1_L_EF66: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EF68: /* B4 F5 82 */ if (A != 0xF5) goto L_EEED;
page_1_L_EF6B: /* E5 F0 */ A = B;
page_1_L_EF6D: /* 34 16 */ A += 0x16 + carry;
page_1_L_EF6F: /* F5 83 */ DPH = A;
page_1_L_EF71: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF72: /* 70 03 */ if (A != 0) goto L_EF77;
page_1_L_EF74: /* 02 F0 0F */ goto L_F00F; // long jump
page_1_L_EF77: /* 90 6E 09 */ DPTR = 0x6E09;
page_1_L_EF7A: /* 74 16 */ A = 0x16;
page_1_L_EF7C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EF7D: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EF80: /* E5 3E */ A = iram_0x3E;
page_1_L_EF82: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EF84: /* B5 F5 82 */ if (A != sfr_0xF5) goto L_EF09;
page_1_L_EF87: /* E5 F0 */ A = B;
page_1_L_EF89: /* 34 16 */ A += 0x16 + carry;
page_1_L_EF8B: /* F5 83 */ DPH = A;
page_1_L_EF8D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EF8E: /* 90 6E 0D */ DPTR = 0x6E0D;
page_1_L_EF91: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EF92: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EF95: /* E5 3E */ A = iram_0x3E;
page_1_L_EF97: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EF99: /* B6 F5 82 */ if (R0 != 0xF5) goto L_EF1E;
page_1_L_EF9C: /* E5 F0 */ A = B;
page_1_L_EF9E: /* 34 16 */ A += 0x16 + carry;
page_1_L_EFA0: /* F5 83 */ DPH = A;
page_1_L_EFA2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EFA3: /* 25 E0 */ A += ACC;
page_1_L_EFA5: /* 90 6E 0A */ DPTR = 0x6E0A;
page_1_L_EFA8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EFA9: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EFAC: /* E5 3E */ A = iram_0x3E;
page_1_L_EFAE: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EFB0: /* B7 F5 82 */ if (R1 != 0xF5) goto L_EF35;
page_1_L_EFB3: /* E5 F0 */ A = B;
page_1_L_EFB5: /* 34 16 */ A += 0x16 + carry;
page_1_L_EFB7: /* F5 83 */ DPH = A;
page_1_L_EFB9: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EFBA: /* 25 E0 */ A += ACC;
page_1_L_EFBC: /* 90 6E 0E */ DPTR = 0x6E0E;
page_1_L_EFBF: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EFC0: /* 90 6E 0B */ DPTR = 0x6E0B;
page_1_L_EFC3: /* EC */ A = R4;
page_1_L_EFC4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EFC5: /* A3 */ DPTR++;
page_1_L_EFC6: /* ED */ A = R5;
page_1_L_EFC7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EFC8: /* 90 6E 0E */ DPTR = 0x6E0E;
page_1_L_EFCB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EFCC: /* C3 */ carry = 0;
page_1_L_EFCD: /* 94 32 */ A = A - 0x32 - carry;
page_1_L_EFCF: /* 50 35 */ if (!carry) goto L_F006;
page_1_L_EFD1: /* 90 14 03 */ DPTR = 0x1403;
page_1_L_EFD4: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EFD5: /* 70 05 */ if (A != 0) goto L_EFDC;
page_1_L_EFD7: /* E5 60 */ A = iram_0x60;
page_1_L_EFD9: /* B4 04 2A */ if (A != 0x04) goto L_F006;
page_1_L_EFDC: /* E5 60 */ A = iram_0x60;
page_1_L_EFDE: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_EFE1: /* A4 24 */ A, B = multiply(A, B);
page_1_L_EFE3: /* 84 F5 */ A, B = divide(A, B);
page_1_L_EFE5: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_EFE7: /* 34 6E */ A += 0x6E + carry;
page_1_L_EFE9: /* F5 83 */ DPH = A;
page_1_L_EFEB: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EFEC: /* C3 */ carry = 0;
page_1_L_EFED: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EFEE: /* FE */ R6 = A;
page_1_L_EFEF: /* A3 */ DPTR++;
page_1_L_EFF0: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EFF1: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_EFF2: /* 64 25 */ A ^= 0x25;
page_1_L_EFF4: /* 4E */ A |= R6;
page_1_L_EFF5: /* 60 0F */ if (A == 0) goto L_F006;
page_1_L_EFF7: /* 90 6E 0D */ DPTR = 0x6E0D;
page_1_L_EFFA: /* 74 01 */ A = 0x01;
page_1_L_EFFC: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_EFFD: /* A3 */ DPTR++;
page_1_L_EFFE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_EFFF: /* FF */ R7 = A;
page_1_L_F000: /* 90 6E 0A */ DPTR = 0x6E0A;
page_1_L_F003: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_F004: /* 2F */ A += R7;
page_1_L_F005: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_F006: /* 7F 03 */ R7 = 0x03;
page_1_L_F008: /* 7C 6E */ R4 = 0x6E;
page_1_L_F00A: /* 7D 09 */ R5 = 0x09;
page_1_L_F00C: /* 12 11 06 */ call sub_1106();
page_1_L_F00F: /* E4 */ A = 0;
page_1_L_F010: /* F5 5F */ iram_0x5F = A;
page_1_L_F012: /* 75 F0 05 */ B = 0x05; // initialize SFR
page_1_L_F015: /* E5 62 */ A = iram_0x62;
page_1_L_F017: /* A4 24 */ A, B = multiply(A, B);
page_1_L_F019: /* CA */ exchange(A, R2);
page_1_L_F01A: /* F5 82 */ DPL = A;
page_1_L_F01C: /* E5 F0 */ A = B;
page_1_L_F01E: /* 34 13 */ A += 0x13 + carry;
page_1_L_F020: /* F5 83 */ DPH = A;
page_1_L_F022: /* E5 82 */ A = DPL;
page_1_L_F024: /* 25 5F */ A += iram_0x5F;
page_1_L_F026: /* F5 82 */ DPL = A;
page_1_L_F028: /* E4 */ A = 0;
page_1_L_F029: /* 35 83 */ A -= DPH + carry;
page_1_L_F02B: /* F5 83 */ DPH = A;
page_1_L_F02D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_F02E: /* F5 3E */ iram_0x3E = A;
page_1_L_F030: /* B4 0C 00 */ if (A != 0x0C) goto L_F033;
page_1_L_F033: /* 40 03 */ if (carry) goto L_F038;
page_1_L_F035: /* 02 F0 F6 */ goto L_F0F6; // long jump
page_1_L_F038: /* 90 F0 3F */ DPTR = 0xF03F;
page_1_L_F03B: /* F8 */ R0 = A;
page_1_L_F03C: /* 28 */ A += R0;
page_1_L_F03D: /* 28 */ A += R0;
page_1_L_F03E: /* 73 */ goto code_read(A + DPTR);
page_1_L_F0F6: /* 05 5F */ iram_0x5F++;
page_1_L_F0F8: /* E5 5F */ A = iram_0x5F;
page_1_L_F0FA: /* 64 02 */ A ^= 0x02;
page_1_L_F0FC: /* 60 03 */ if (A == 0) goto L_F101;
page_1_L_F0FE: /* 02 F0 12 */ goto L_F012; // long jump
page_1_L_F101: /* 02 ED 86 */ goto L_ED86; // long jump
page_1_L_F104: /* 22 */ return;
page_1_L_F57B: /* FE */ R6 = A;
page_1_L_F57C: /* F5 5F */ iram_0x5F = A;
page_1_L_F57E: /* 30 E7 */ if_clear(bit_0xE7, L_F580);
page_1_L_F580: /* 0C */ R4 += 1;
page_1_L_F581: /* 74 A0 */ A = 0xA0;

/* VERIFIED FUNCTION page 1 0xF582: paged_measurement_table_scheduler */
page_1_L_F582: /* A0 25 */ carry |= !bit_0x25;
page_1_L_F583: /* 25 60 */ A += iram_0x60;
page_1_L_F584: /* 60 F5 */ if (A == 0) goto L_F57B;
page_1_L_F585: /* F5 60 */ iram_0x60 = A;
page_1_L_F586: /* 60 74 */ if (A == 0) goto L_F5FC;
page_1_L_F587: /* 74 01 */ A = 0x01;
page_1_L_F588: /* 01 */ goto L_F000; // AJMP
page_1_L_F589: /* 35 5F */ A -= iram_0x5F + carry;
page_1_L_F58B: /* F5 5F */ iram_0x5F = A;
page_1_L_F58C: /* 5F */ A &= R7;
page_1_L_F58D: /* C3 */ carry = 0;
page_1_L_F58E: /* 74 A0 */ A = 0xA0;
page_1_L_F590: /* 95 60 */ A = A - iram_0x60 - carry;
page_1_L_F592: /* F5 62 */ iram_0x62 = A;
page_1_L_F594: /* 74 01 */ A = 0x01;
page_1_L_F596: /* 95 5F */ A = A - iram_0x5F - carry;
page_1_L_F598: /* F5 61 */ iram_0x61 = A;
page_1_L_F59A: /* 7E 9C */ R6 = 0x9C;
page_1_L_F59C: /* 7F 56 */ R7 = 0x56;
page_1_L_F59E: /* C0 06 */ push(iram_0x06);
page_1_L_F5A0: /* C0 07 */ push(iram_0x07);
page_1_L_F5A2: /* E5 60 */ A = iram_0x60;
page_1_L_F5A4: /* 25 E0 */ A += ACC;
page_1_L_F5A6: /* FF */ R7 = A;
page_1_L_F5A7: /* E5 5F */ A = iram_0x5F;
page_1_L_F5A9: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_F5AA: /* FE */ R6 = A;
page_1_L_F5AB: /* 74 56 */ A = 0x56;
page_1_L_F5AD: /* 2F */ A += R7;
page_1_L_F5AE: /* F5 82 */ DPL = A;
page_1_L_F5B0: /* EE */ A = R6;
page_1_L_F5B1: /* 34 75 */ A += 0x75 + carry;
page_1_L_F5B3: /* AD 82 */ R5 = DPL;
page_1_L_F5B5: /* FC */ R4 = A;
page_1_L_F5B6: /* E5 62 */ A = iram_0x62;
page_1_L_F5B8: /* 25 E0 */ A += ACC;
page_1_L_F5BA: /* FB */ R3 = A;
page_1_L_F5BB: /* E5 61 */ A = iram_0x61;
page_1_L_F5BD: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_F5BE: /* FA */ R2 = A;
page_1_L_F5BF: /* D0 07 */ iram_0x07 = pop();
page_1_L_F5C1: /* D0 06 */ iram_0x06 = pop();
page_1_L_F5C3: /* 12 6E FB */ call sub_6EFB();
page_1_L_F5C6: /* E5 62 */ A = iram_0x62;
page_1_L_F5C8: /* 25 E0 */ A += ACC;
page_1_L_F5CA: /* FF */ R7 = A;
page_1_L_F5CB: /* E5 61 */ A = iram_0x61;
page_1_L_F5CD: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_F5CE: /* FE */ R6 = A;
page_1_L_F5CF: /* 74 56 */ A = 0x56;
page_1_L_F5D1: /* 2F */ A += R7;
page_1_L_F5D2: /* F5 82 */ DPL = A;
page_1_L_F5D4: /* EE */ A = R6;
page_1_L_F5D5: /* 34 9C */ A += 0x9C + carry;
page_1_L_F5D7: /* AF 82 */ R7 = DPL;
page_1_L_F5D9: /* FE */ R6 = A;
page_1_L_F5DA: /* 7C 75 */ R4 = 0x75;
page_1_L_F5DC: /* 7D 56 */ R5 = 0x56;
page_1_L_F5DE: /* E5 60 */ A = iram_0x60;
page_1_L_F5E0: /* 25 E0 */ A += ACC;
page_1_L_F5E2: /* FB */ R3 = A;
page_1_L_F5E3: /* E5 5F */ A = iram_0x5F;
page_1_L_F5E5: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_F5E6: /* FA */ R2 = A;
page_1_L_F5E7: /* 12 6E FB */ call sub_6EFB();
page_1_L_F5EA: /* 12 FA 6C */ call sub_FA6C();
page_1_L_F5ED: /* 22 */ return;
page_1_L_F5FC: /* F5 5F */ iram_0x5F = A;
page_1_L_F5FE: /* 30 E7 */ if_clear(bit_0xE7, L_F600);
page_1_L_F600: /* 0C */ R4 += 1;
page_1_L_F601: /* 74 A0 */ A = 0xA0;
page_1_L_F603: /* 25 60 */ A += iram_0x60;
page_1_L_F605: /* F5 60 */ iram_0x60 = A;
page_1_L_F607: /* 74 01 */ A = 0x01;
page_1_L_F609: /* 35 5F */ A -= iram_0x5F + carry;
page_1_L_F60B: /* F5 5F */ iram_0x5F = A;
page_1_L_F60C: /* 5F */ A &= R7;
page_1_L_F60D: /* C3 */ carry = 0;
page_1_L_F60E: /* 74 A0 */ A = 0xA0;
page_1_L_F610: /* 95 60 */ A = A - iram_0x60 - carry;
page_1_L_F612: /* F5 62 */ iram_0x62 = A;
page_1_L_F614: /* 74 01 */ A = 0x01;
page_1_L_F616: /* 95 5F */ A = A - iram_0x5F - carry;
page_1_L_F618: /* F5 61 */ iram_0x61 = A;
page_1_L_F61A: /* 7E A2 */ R6 = 0xA2;
page_1_L_F61C: /* 7F D6 */ R7 = 0xD6;
page_1_L_F61E: /* C0 06 */ push(iram_0x06);
page_1_L_F620: /* C0 07 */ push(iram_0x07);
page_1_L_F622: /* E5 60 */ A = iram_0x60;
page_1_L_F624: /* 25 E0 */ A += ACC;
page_1_L_F626: /* FF */ R7 = A;
page_1_L_F627: /* E5 5F */ A = iram_0x5F;
page_1_L_F629: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_F62A: /* FE */ R6 = A;
page_1_L_F62B: /* 74 D6 */ A = 0xD6;
page_1_L_F62D: /* 2F */ A += R7;
page_1_L_F62E: /* F5 82 */ DPL = A;
page_1_L_F630: /* EE */ A = R6;
page_1_L_F631: /* 34 7B */ A += 0x7B + carry;
page_1_L_F633: /* AD 82 */ R5 = DPL;
page_1_L_F635: /* FC */ R4 = A;
page_1_L_F636: /* E5 62 */ A = iram_0x62;
page_1_L_F638: /* 25 E0 */ A += ACC;
page_1_L_F63A: /* FB */ R3 = A;
page_1_L_F63B: /* E5 61 */ A = iram_0x61;
page_1_L_F63D: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_F63E: /* FA */ R2 = A;
page_1_L_F63F: /* D0 07 */ iram_0x07 = pop();
page_1_L_F641: /* D0 06 */ iram_0x06 = pop();
page_1_L_F643: /* 12 6E FB */ call sub_6EFB();
page_1_L_F646: /* E5 62 */ A = iram_0x62;
page_1_L_F648: /* 25 E0 */ A += ACC;
page_1_L_F64A: /* FF */ R7 = A;
page_1_L_F64B: /* E5 61 */ A = iram_0x61;
page_1_L_F64D: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_F64E: /* FE */ R6 = A;
page_1_L_F64F: /* 74 D6 */ A = 0xD6;
page_1_L_F651: /* 2F */ A += R7;
page_1_L_F652: /* F5 82 */ DPL = A;
page_1_L_F654: /* EE */ A = R6;
page_1_L_F655: /* 34 A2 */ A += 0xA2 + carry;
page_1_L_F657: /* AF 82 */ R7 = DPL;
page_1_L_F659: /* FE */ R6 = A;
page_1_L_F65A: /* 7C 7B */ R4 = 0x7B;
page_1_L_F65C: /* 7D D6 */ R5 = 0xD6;
page_1_L_F65E: /* E5 60 */ A = iram_0x60;
page_1_L_F660: /* 25 E0 */ A += ACC;
page_1_L_F662: /* FB */ R3 = A;
page_1_L_F663: /* E5 5F */ A = iram_0x5F;
page_1_L_F665: /* 33 */ A = rotate_left_through_carry(A);
page_1_L_F666: /* FA */ R2 = A;
page_1_L_F667: /* 12 6E FB */ call sub_6EFB();
page_1_L_F66A: /* 12 FA 6C */ call sub_FA6C();
page_1_L_F66D: /* 22 */ return;
page_1_L_F863: /* 14 */ A--;
page_1_L_F864: /* 26 */ A += @R0;
page_1_L_F865: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_F866: /* 90 14 28 */ DPTR = 0x1428;
page_1_L_F869: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_F86A: /* 90 14 27 */ DPTR = 0x1427;
page_1_L_F86D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_F86E: /* 90 14 29 */ DPTR = 0x1429;
page_1_L_F871: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_F872: /* 90 12 73 */ DPTR = 0x1273;
page_1_L_F875: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_F876: /* 90 19 0D */ DPTR = 0x190D;
page_1_L_F879: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_F87A: /* 90 12 45 */ DPTR = 0x1245;
page_1_L_F87D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_F87E: /* 90 19 0C */ DPTR = 0x190C;
page_1_L_F881: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_F882: /* 7F 0C */ R7 = 0x0C;
page_1_L_F884: /* 12 16 D3 */ call sub_16D3();
page_1_L_F887: /* 7F 0D */ R7 = 0x0D;
page_1_L_F889: /* 12 16 D3 */ call sub_16D3();
page_1_L_F88C: /* 7F 0E */ R7 = 0x0E;
page_1_L_F88E: /* 12 16 D3 */ call sub_16D3();
page_1_L_F891: /* 7F 10 */ R7 = 0x10;
page_1_L_F893: /* 12 16 D3 */ call sub_16D3();
page_1_L_F896: /* 7F 11 */ R7 = 0x11;
page_1_L_F898: /* 12 16 D3 */ call sub_16D3();
page_1_L_F89B: /* 22 */ return;
page_1_L_F969: /* C9 */ exchange(A, R1);
page_1_L_F96A: /* F5 82 */ DPL = A;
page_1_L_F96C: /* E5 F0 */ A = B;
page_1_L_F96E: /* 34 13 */ A += 0x13 + carry;
page_1_L_F970: /* F5 83 */ DPH = A;
page_1_L_F972: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_F973: /* FB */ R3 = A;
page_1_L_F974: /* 12 15 BB */ call sub_15BB();
page_1_L_F977: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xFA6C: periodic_module_status_counter */
page_1_L_FA6C: /* 90 19 AE */ DPTR = 0x19AE;
page_1_L_FA6F: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FA70: /* 04 */ A++;
page_1_L_FA71: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FA72: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FA73: /* B4 09 08 */ if (A != 0x09) goto L_FA7E;
page_1_L_FA76: /* E4 */ A = 0;
page_1_L_FA77: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FA78: /* 12 FB 32 */ call sub_FB32();
page_1_L_FA7B: /* 12 2A 7F */ call sub_2A7F();
page_1_L_FA7E: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xFB32: clear_module_status_flag */
page_1_L_FB32: /* 12 2A 74 */ call sub_2A74();
page_1_L_FB35: /* 90 19 9F */ DPTR = 0x199F;
page_1_L_FB38: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FB39: /* 54 FE */ A &= 0xFE;
page_1_L_FB3B: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FB3C: /* 22 */ return;

/* VERIFIED FUNCTION page 1 0xFCF7: module_table_value_lookup_and_store */
page_1_L_FCF7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FCF8: /* 0B */ R3 += 1;
page_1_L_FCF9: /* A4 24 */ A, B = multiply(A, B);
page_1_L_FCFB: /* 86 F5 */ sfr_0xF5 = @R0;
page_1_L_FCFD: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_FCFF: /* 34 6E */ A += 0x6E + carry;
page_1_L_FD01: /* F5 83 */ DPH = A;
page_1_L_FD03: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FD04: /* C3 */ carry = 0;
page_1_L_FD05: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FD06: /* FC */ R4 = A;
page_1_L_FD07: /* A3 */ DPTR++;
page_1_L_FD08: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FD09: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FD0A: /* FD */ R5 = A;
page_1_L_FD0B: /* 64 C5 */ A ^= 0xC5;
page_1_L_FD0D: /* 4C */ A |= R4;
page_1_L_FD0E: /* 60 27 */ if (A == 0) goto L_FD37;
page_1_L_FD10: /* E9 */ A = R1;
page_1_L_FD11: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_FD14: /* A4 24 */ A, B = multiply(A, B);
page_1_L_FD16: /* 84 F5 */ A, B = divide(A, B);
page_1_L_FD18: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_FD1A: /* 34 6E */ A += 0x6E + carry;
page_1_L_FD1B: /* 6E */ A ^= R6;
page_1_L_FD1C: /* F5 83 */ DPH = A;
page_1_L_FD1E: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FD1F: /* C3 */ carry = 0;
page_1_L_FD20: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FD21: /* FE */ R6 = A;
page_1_L_FD22: /* A3 */ DPTR++;
page_1_L_FD23: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FD24: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FD25: /* FF */ R7 = A;
page_1_L_FD26: /* 64 C5 */ A ^= 0xC5;
page_1_L_FD28: /* 4E */ A |= R6;
page_1_L_FD29: /* 60 0C */ if (A == 0) goto L_FD37;
page_1_L_FD2B: /* ED */ A = R5;
page_1_L_FD2C: /* 64 C6 */ A ^= 0xC6;
page_1_L_FD2E: /* 4C */ A |= R4;
page_1_L_FD2F: /* 60 06 */ if (A == 0) goto L_FD37;
page_1_L_FD31: /* EF */ A = R7;
page_1_L_FD32: /* 64 C6 */ A ^= 0xC6;
page_1_L_FD34: /* 4E */ A |= R6;
page_1_L_FD35: /* 70 37 */ if (A != 0) goto L_FD6E;
page_1_L_FD37: /* 90 6E C4 */ DPTR = 0x6EC4;
page_1_L_FD3A: /* 74 07 */ A = 0x07;
page_1_L_FD3C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FD3D: /* E5 3B */ A = iram_0x3B;
page_1_L_FD3F: /* C3 */ carry = 0;
page_1_L_FD40: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FD41: /* FF */ R7 = A;
page_1_L_FD42: /* 24 F7 */ A += 0xF7;
page_1_L_FD44: /* A3 */ DPTR++;
page_1_L_FD45: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FD46: /* EF */ A = R7;
page_1_L_FD47: /* 24 09 */ A += 0x09;
page_1_L_FD49: /* A3 */ DPTR++;
page_1_L_FD4A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FD4B: /* A3 */ DPTR++;
page_1_L_FD4C: /* 74 0D */ A = 0x0D;
page_1_L_FD4E: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FD4F: /* E4 */ A = 0;
page_1_L_FD50: /* A3 */ DPTR++;
page_1_L_FD51: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FD52: /* 7F 03 */ R7 = 0x03;
page_1_L_FD54: /* 7C 6E */ R4 = 0x6E;
page_1_L_FD56: /* 7D C4 */ R5 = 0xC4;
page_1_L_FD58: /* 12 11 06 */ call sub_1106();
page_1_L_FD5B: /* 90 6E C7 */ DPTR = 0x6EC7;
page_1_L_FD5E: /* 74 0C */ A = 0x0C;
page_1_L_FD60: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FD61: /* A3 */ DPTR++;
page_1_L_FD62: /* 74 05 */ A = 0x05;
page_1_L_FD64: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FD65: /* 7F 03 */ R7 = 0x03;
page_1_L_FD67: /* 7C 6E */ R4 = 0x6E;
page_1_L_FD69: /* 7D C4 */ R5 = 0xC4;
page_1_L_FD6B: /* 12 11 06 */ call sub_1106();
page_1_L_FD6E: /* 22 */ return;

/* FUNCTION page 1 0xFD90: recovered_firmware_routine */
page_1_L_FD90: /* C3 */ carry = 0;
page_1_L_FD91: /* ED */ A = R5;
page_1_L_FD92: /* 94 98 */ A = A - 0x98 - carry;
page_1_L_FD94: /* EC */ A = R4;
page_1_L_FD95: /* 94 01 */ A = A - 0x01 - carry;
page_1_L_FD97: /* 40 24 */ if (carry) goto L_FDBD;
page_1_L_FD99: /* EF */ A = R7;
page_1_L_FD9A: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_FD9D: /* A4 24 */ A, B = multiply(A, B);
page_1_L_FD9F: /* 84 F5 */ A, B = divide(A, B);
page_1_L_FDA1: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_FDA3: /* 34 6E */ A += 0x6E + carry;
page_1_L_FDA5: /* F5 83 */ DPH = A;
page_1_L_FDA7: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FDA8: /* FE */ R6 = A;
page_1_L_FDA9: /* A3 */ DPTR++;
page_1_L_FDAA: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FDAB: /* FF */ R7 = A;
page_1_L_FDAC: /* D3 */ carry = 1;
page_1_L_FDAD: /* 94 43 */ A = A - 0x43 - carry;
page_1_L_FDAF: /* EE */ A = R6;
page_1_L_FDB0: /* 94 01 */ A = A - 0x01 - carry;
page_1_L_FDB2: /* 40 27 */ if (carry) goto L_FDDB;
page_1_L_FDB4: /* C3 */ carry = 0;
page_1_L_FDB5: /* EF */ A = R7;
page_1_L_FDB6: /* 94 98 */ A = A - 0x98 - carry;
page_1_L_FDB8: /* EE */ A = R6;
page_1_L_FDB9: /* 94 01 */ A = A - 0x01 - carry;
page_1_L_FDBB: /* 50 1E */ if (!carry) goto L_FDDB;
page_1_L_FDBD: /* 7F 0C */ R7 = 0x0C;
page_1_L_FDBF: /* 7D EE */ R5 = 0xEE;
page_1_L_FDC1: /* 7C 04 */ R4 = 0x04;
page_1_L_FDC3: /* E5 3C */ A = iram_0x3C;
page_1_L_FDC5: /* C3 */ carry = 0;
page_1_L_FDC6: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FDC7: /* FB */ R3 = A;
page_1_L_FDC8: /* 12 09 ED */ call sub_09ED();
page_1_L_FDCB: /* 7F EE */ R7 = 0xEE;
page_1_L_FDCD: /* 7E 04 */ R6 = 0x04;
page_1_L_FDCF: /* 12 0D DD */ call sub_0DDD();
page_1_L_FDD2: /* AC 06 */ R4 = iram_0x06;
page_1_L_FDD4: /* AD 07 */ R5 = iram_0x07;
page_1_L_FDD6: /* 7F 03 */ R7 = 0x03;
page_1_L_FDD8: /* 12 11 06 */ call sub_1106();
page_1_L_FDDB: /* 90 EE 24 */ DPTR = 0xEE24;
page_1_L_FDDE: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FDDF: /* F9 */ R1 = A;
page_1_L_FDE0: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_FDE3: /* A4 24 */ A, B = multiply(A, B);
page_1_L_FDE5: /* 86 F5 */ sfr_0xF5 = @R0;
page_1_L_FDE7: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_FDE9: /* 34 6E */ A += 0x6E + carry;
page_1_L_FDEB: /* F5 83 */ DPH = A;
page_1_L_FDED: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FDEE: /* C3 */ carry = 0;
page_1_L_FDEF: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FDF0: /* FC */ R4 = A;
page_1_L_FDF1: /* A3 */ DPTR++;
page_1_L_FDF2: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FDF3: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FDF4: /* FD */ R5 = A;
page_1_L_FDF5: /* 64 AA */ A ^= 0xAA;
page_1_L_FDF7: /* 4C */ A |= R4;
page_1_L_FDF8: /* 60 27 */ if (A == 0) goto L_FE21;
page_1_L_FDFA: /* E9 */ A = R1;
page_1_L_FDFB: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_FDFE: /* A4 24 */ A, B = multiply(A, B);
page_1_L_FE00: /* 84 F5 */ A, B = divide(A, B);
page_1_L_FE02: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_FE04: /* 34 6E */ A += 0x6E + carry;
page_1_L_FE06: /* F5 83 */ DPH = A;
page_1_L_FE08: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FE09: /* C3 */ carry = 0;
page_1_L_FE0A: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FE0B: /* FE */ R6 = A;
page_1_L_FE0C: /* A3 */ DPTR++;
page_1_L_FE0D: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FE0E: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FE0F: /* FF */ R7 = A;
page_1_L_FE10: /* 64 AA */ A ^= 0xAA;
page_1_L_FE12: /* 4E */ A |= R6;
page_1_L_FE13: /* 60 0C */ if (A == 0) goto L_FE21;
page_1_L_FE15: /* ED */ A = R5;
page_1_L_FE16: /* 64 AB */ A ^= 0xAB;
page_1_L_FE18: /* 4C */ A |= R4;
page_1_L_FE19: /* 60 06 */ if (A == 0) goto L_FE21;
page_1_L_FE1B: /* EF */ A = R7;
page_1_L_FE1C: /* 64 AB */ A ^= 0xAB;
page_1_L_FE1E: /* 4E */ A |= R6;
page_1_L_FE1F: /* 70 33 */ if (A != 0) goto L_FE54;
page_1_L_FE21: /* 90 6E C4 */ DPTR = 0x6EC4;
page_1_L_FE24: /* 74 07 */ A = 0x07;
page_1_L_FE26: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FE27: /* E5 3B */ A = iram_0x3B;
page_1_L_FE29: /* C3 */ carry = 0;
page_1_L_FE2A: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FE2B: /* FF */ R7 = A;
page_1_L_FE2C: /* 24 F7 */ A += 0xF7;
page_1_L_FE2E: /* A3 */ DPTR++;
page_1_L_FE2F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FE30: /* EF */ A = R7;
page_1_L_FE31: /* 24 0A */ A += 0x0A;
page_1_L_FE33: /* A3 */ DPTR++;
page_1_L_FE34: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FE35: /* A3 */ DPTR++;
page_1_L_FE36: /* 74 11 */ A = 0x11;
page_1_L_FE38: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FE39: /* A3 */ DPTR++;
page_1_L_FE3A: /* 74 03 */ A = 0x03;
page_1_L_FE3C: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FE3D: /* FF */ R7 = A;
page_1_L_FE3E: /* 7C 6E */ R4 = 0x6E;
page_1_L_FE40: /* 7D C4 */ R5 = 0xC4;
page_1_L_FE42: /* 12 11 06 */ call sub_1106();
page_1_L_FE45: /* 90 6E C8 */ DPTR = 0x6EC8;
page_1_L_FE48: /* 74 02 */ A = 0x02;
page_1_L_FE4A: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FE4B: /* 7F 03 */ R7 = 0x03;
page_1_L_FE4D: /* 7C 6E */ R4 = 0x6E;
page_1_L_FE4F: /* 7D C4 */ R5 = 0xC4;
page_1_L_FE51: /* 12 11 06 */ call sub_1106();
page_1_L_FE54: /* 90 EE 24 */ DPTR = 0xEE24;
page_1_L_FE57: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FE58: /* F9 */ R1 = A;
page_1_L_FE59: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_FE5C: /* A4 24 */ A, B = multiply(A, B);
page_1_L_FE5E: /* 86 F5 */ sfr_0xF5 = @R0;
page_1_L_FE60: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_FE62: /* 34 6E */ A += 0x6E + carry;
page_1_L_FE64: /* F5 83 */ DPH = A;
page_1_L_FE66: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FE67: /* C3 */ carry = 0;
page_1_L_FE68: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FE69: /* FC */ R4 = A;
page_1_L_FE6A: /* A3 */ DPTR++;
page_1_L_FE6B: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FE6C: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FE6D: /* FD */ R5 = A;
page_1_L_FE6E: /* 64 C5 */ A ^= 0xC5;
page_1_L_FE70: /* 4C */ A |= R4;
page_1_L_FE71: /* 60 27 */ if (A == 0) goto L_FE9A;
page_1_L_FE73: /* E9 */ A = R1;
page_1_L_FE74: /* 75 F0 0B */ B = 0x0B; // initialize SFR
page_1_L_FE77: /* A4 24 */ A, B = multiply(A, B);
page_1_L_FE79: /* 84 F5 */ A, B = divide(A, B);
page_1_L_FE7B: /* 82 E4 */ carry &= bit_0xE4;
page_1_L_FE7D: /* 34 6E */ A += 0x6E + carry;
page_1_L_FE7F: /* F5 83 */ DPH = A;
page_1_L_FE81: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FE82: /* C3 */ carry = 0;
page_1_L_FE83: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FE84: /* FE */ R6 = A;
page_1_L_FE85: /* A3 */ DPTR++;
page_1_L_FE86: /* E0 */ A = read_xdata(DPTR); // memory-mapped hardware or external RAM
page_1_L_FE87: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FE88: /* FF */ R7 = A;
page_1_L_FE89: /* 64 C5 */ A ^= 0xC5;
page_1_L_FE8B: /* 4E */ A |= R6;
page_1_L_FE8C: /* 60 0C */ if (A == 0) goto L_FE9A;
page_1_L_FE8E: /* ED */ A = R5;
page_1_L_FE8F: /* 64 C6 */ A ^= 0xC6;
page_1_L_FE91: /* 4C */ A |= R4;
page_1_L_FE92: /* 60 06 */ if (A == 0) goto L_FE9A;
page_1_L_FE94: /* EF */ A = R7;
page_1_L_FE95: /* 64 C6 */ A ^= 0xC6;
page_1_L_FE97: /* 4E */ A |= R6;
page_1_L_FE98: /* 70 37 */ if (A != 0) goto L_FED1;
page_1_L_FE9A: /* 90 6E C4 */ DPTR = 0x6EC4;
page_1_L_FE9D: /* 74 07 */ A = 0x07;
page_1_L_FE9F: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FEA0: /* E5 3B */ A = iram_0x3B;
page_1_L_FEA2: /* C3 */ carry = 0;
page_1_L_FEA3: /* 13 */ A = rotate_right_through_carry(A);
page_1_L_FEA4: /* FF */ R7 = A;
page_1_L_FEA5: /* 24 F5 */ A += 0xF5;
page_1_L_FEA7: /* A3 */ DPTR++;
page_1_L_FEA8: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FEA9: /* EF */ A = R7;
page_1_L_FEAA: /* 24 0B */ A += 0x0B;
page_1_L_FEAC: /* A3 */ DPTR++;
page_1_L_FEAD: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FEAE: /* A3 */ DPTR++;
page_1_L_FEAF: /* 74 0D */ A = 0x0D;
page_1_L_FEB1: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FEB2: /* E4 */ A = 0;
page_1_L_FEB3: /* A3 */ DPTR++;
page_1_L_FEB4: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FEB5: /* 7F 03 */ R7 = 0x03;
page_1_L_FEB7: /* 7C 6E */ R4 = 0x6E;
page_1_L_FEB9: /* 7D C4 */ R5 = 0xC4;
page_1_L_FEBB: /* 12 11 06 */ call sub_1106();
page_1_L_FEBE: /* 90 6E C7 */ DPTR = 0x6EC7;
page_1_L_FEC1: /* 74 0C */ A = 0x0C;
page_1_L_FEC3: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FEC4: /* A3 */ DPTR++;
page_1_L_FEC5: /* 74 05 */ A = 0x05;
page_1_L_FEC7: /* F0 */ write_xdata(DPTR, A); // memory-mapped hardware or external RAM
page_1_L_FEC8: /* 7F 03 */ R7 = 0x03;
page_1_L_FECA: /* 7C 6E */ R4 = 0x6E;
page_1_L_FECC: /* 7D C4 */ R5 = 0xC4;
page_1_L_FECE: /* 12 11 06 */ call sub_1106();
page_1_L_FED1: /* 22 */ return;
page_1_L_FFFF: /* FF */ R7 = A;
