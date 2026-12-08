	  ; Owoshuma ASM Maker v3.1
	  ;
         .cseg
         .org	0

avr0000:  jmp    avr032E      ; 0000 940C 032E
          jmp    avr0000      ; 0002 940C 0000
          jmp    avr0000      ; 0004 940C 0000
          jmp    avr0000      ; 0006 940C 0000
          jmp    avr0000      ; 0008 940C 0000
          jmp    avr0000      ; 000A 940C 0000
          jmp    avr0000      ; 000C 940C 0000
          jmp    avr0000      ; 000E 940C 0000
          jmp    avr0000      ; 0010 940C 0000
          jmp    avr0000      ; 0012 940C 0000
          jmp    avr0000      ; 0014 940C 0000
          jmp    avr0000      ; 0016 940C 0000
          jmp    avr0000      ; 0018 940C 0000
          jmp    avr0000      ; 001A 940C 0000
          jmp    avr0000      ; 001C 940C 0000
          jmp    avr0000      ; 001E 940C 0000
          jmp    avr0000      ; 0020 940C 0000
          jmp    avr0000      ; 0022 940C 0000
          jmp    avr0000      ; 0024 940C 0000
          jmp    avr0000      ; 0026 940C 0000
          jmp    avr0000      ; 0028 940C 0000
          jmp    avr0000      ; 002A 940C 0000
          jmp    avr0000      ; 002C 940C 0000
          jmp    avr0000      ; 002E 940C 0000
          jmp    avr0000      ; 0030 940C 0000
          jmp    avr0000      ; 0032 940C 0000
          add    r0, r8       ; 0034 0C08
          adc    r17, ZL      ; 0035 1F1E
          add    r1, r14      ; 0036 0C1E
                              ; 0037 0008
          nop                 ; 0038 0000
          nop                 ; 0039 0000
          nop                 ; 003A 0000
          adc    r16, r19     ; 003B 1F03
          nop                 ; 003C 0000
          nop                 ; 003D 0000
          mulsu  r16, r16     ; 003E 0300
          adc    r17, ZH      ; 003F 1F1F
          nop                 ; 0040 0000
          nop                 ; 0041 0000
          adc    r16, r19     ; 0042 1F03
          adc    r17, ZH      ; 0043 1F1F
          nop                 ; 0044 0000
          mulsu  r16, r16     ; 0045 0300
          adc    r17, ZH      ; 0046 1F1F
          adc    r17, ZH      ; 0047 1F1F
          nop                 ; 0048 0000
          adc    r16, r19     ; 0049 1F03
          adc    r17, ZH      ; 004A 1F1F
          adc    r17, ZH      ; 004B 1F1F
          mulsu  r16, r16     ; 004C 0300
          adc    r17, ZH      ; 004D 1F1F
          adc    r17, ZH      ; 004E 1F1F
          adc    r17, ZH      ; 004F 1F1F
          adc    r16, r19     ; 0050 1F03
          adc    r17, ZH      ; 0051 1F1F
          adc    r17, ZH      ; 0052 1F1F
          adc    r17, ZH      ; 0053 1F1F
          cpc    r16, r2      ; 0054 0502
          cpc    r0, r4       ; 0055 0404
          cp     r0, r4       ; 0056 1404
                              ; 0057 0008
          rjmp   avrFD59      ; 0058 CD00
          adiw   YL, 0x2F     ; 0059 96AF
          andi   r24, 0x32    ; 005A 7382
          subi   r22, 0x54    ; 005B 5564
          cpi    r20, 0x86    ; 005C 3846
          eor    r2, r14      ; 005D 242E
          sub    r17, r14     ; 005E 191E
          cpse   r1, r21      ; 005F 1215
          add    r0, r15      ; 0060 0C0F
          cpc    r0, r25      ; 0061 0609
                              ; 0062 0003
          eor    r17, r16     ; 0063 2710
          fmulsu r22, r16     ; 0064 03E8
                              ; 0065 0064
                              ; 0066 000A
                              ; 0067 0001
          cpse   r0, r0       ; 0068 1000
          movw   r0 r0        ; 0069 0100
                              ; 006A 0010
                              ; 006B 0001
                              ; 006C 00C9
          nop                 ; 006D 0000
                              ; 006E 00A0
          andi   r16, 0xA2    ; 006F 7A02
          nop                 ; 0070 0000
          nop                 ; 0071 0000
          nop                 ; 0072 0000
          nop                 ; 0073 0000
          nop                 ; 0074 0000
          nop                 ; 0075 0000
                              ; 0076 0012
                              ; 0077 0001
                              ; 0078 0031
          nop                 ; 0079 0000
          nop                 ; 007A 0000
          nop                 ; 007B 0000
          nop                 ; 007C 0000
          nop                 ; 007D 0000
          nop                 ; 007E 0000
          nop                 ; 007F 0000
          nop                 ; 0080 0000
                              ; 0081 0005
                              ; 0082 0002
          nop                 ; 0083 0000
          nop                 ; 0084 0000
          nop                 ; 0085 0000
                              ; 0086 0008
                              ; 0087 002C
                              ; 0088 0005
                              ; 0089 0008
          and    r2, r0       ; 008A 2020
          ori    r20, 0x56    ; 008B 6546
          ori    r22, 0x5C    ; 008C 656C
          sbci   r23, 0xAA    ; 008D 4A7A
          ori    r22, 0xFF    ; 008E 6F6F
          and    r2, r0       ; 008F 2020
          sbci   r21, 0x90    ; 0090 4950
          and    r2, r0       ; 0091 2020
          nop                 ; 0092 0000
          and    r2, r0       ; 0093 2020
          sbci   r18, 0x40    ; 0094 4420
          sbci   r20, 0xD5    ; 0095 4D45
          and    r4, r15      ; 0096 204F
          cpi    r23, 0x36    ; 0097 3376
          cpi    r18, 0x0E    ; 0098 302E
          and    r3, r5       ; 0099 2035
          and    r2, r0       ; 009A 2020
          nop                 ; 009B 0000
                              ; 009C 0083
                              ; 009D 0004
                              ; 009E 0005
                              ; 009F 0006
                              ; 00A0 00A3
                              ; 00A1 0002
          fmul   r18, r22     ; 00A2 032E
          fmul   r19, r22     ; 00A3 033E
          fmul   r20, r22     ; 00A4 034E
          fmul   r21, r22     ; 00A5 035E
          fmul   r22, r22     ; 00A6 036E
          fmul   r23, r22     ; 00A7 037E
          fmulsu r16, r22     ; 00A8 038E
          fmulsu r17, r22     ; 00A9 039E
          fmulsu r18, r22     ; 00AA 03AE
          fmulsu r19, r22     ; 00AB 03BE
          fmulsu r20, r22     ; 00AC 03CE
          fmulsu r21, r22     ; 00AD 03DE
          nop                 ; 00AE 0000
          nop                 ; 00AF 0000
          nop                 ; 00B0 0000
          nop                 ; 00B1 0000
          nop                 ; 00B2 0000
          nop                 ; 00B3 0000
          nop                 ; 00B4 0000
          nop                 ; 00B5 0000
          nop                 ; 00B6 0000
          nop                 ; 00B7 0000
          nop                 ; 00B8 0000
          nop                 ; 00B9 0000
          nop                 ; 00BA 0000
          nop                 ; 00BB 0000
          nop                 ; 00BC 0000
          nop                 ; 00BD 0000
          nop                 ; 00BE 0000
          nop                 ; 00BF 0000
          nop                 ; 00C0 0000
          nop                 ; 00C1 0000
          nop                 ; 00C2 0000
          nop                 ; 00C3 0000
          nop                 ; 00C4 0000
          nop                 ; 00C5 0000
          nop                 ; 00C6 0000
          nop                 ; 00C7 0000
          nop                 ; 00C8 0000
          nop                 ; 00C9 0000
          nop                 ; 00CA 0000
          nop                 ; 00CB 0000
          nop                 ; 00CC 0000
          nop                 ; 00CD 0000
          nop                 ; 00CE 0000
          nop                 ; 00CF 0000
          nop                 ; 00D0 0000
          nop                 ; 00D1 0000
          nop                 ; 00D2 0000
          nop                 ; 00D3 0000
          nop                 ; 00D4 0000
          nop                 ; 00D5 0000
          nop                 ; 00D6 0000
          nop                 ; 00D7 0000
          nop                 ; 00D8 0000
          nop                 ; 00D9 0000
          nop                 ; 00DA 0000
          nop                 ; 00DB 0000
          nop                 ; 00DC 0000
          nop                 ; 00DD 0000
          nop                 ; 00DE 0000
          nop                 ; 00DF 0000
          nop                 ; 00E0 0000
          nop                 ; 00E1 0000
          nop                 ; 00E2 0000
          nop                 ; 00E3 0000
          nop                 ; 00E4 0000
          nop                 ; 00E5 0000
          nop                 ; 00E6 0000
          nop                 ; 00E7 0000
          nop                 ; 00E8 0000
          nop                 ; 00E9 0000
          nop                 ; 00EA 0000
          nop                 ; 00EB 0000
          nop                 ; 00EC 0000
          nop                 ; 00ED 0000
          nop                 ; 00EE 0000
          nop                 ; 00EF 0000
          nop                 ; 00F0 0000
          nop                 ; 00F1 0000
          nop                 ; 00F2 0000
          nop                 ; 00F3 0000
          nop                 ; 00F4 0000
          nop                 ; 00F5 0000
          nop                 ; 00F6 0000
          nop                 ; 00F7 0000
          nop                 ; 00F8 0000
          nop                 ; 00F9 0000
          nop                 ; 00FA 0000
          nop                 ; 00FB 0000
          nop                 ; 00FC 0000
          nop                 ; 00FD 0000
          nop                 ; 00FE 0000
          nop                 ; 00FF 0000
          nop                 ; 0100 0000
          nop                 ; 0101 0000
          nop                 ; 0102 0000
          nop                 ; 0103 0000
          nop                 ; 0104 0000
          nop                 ; 0105 0000
          nop                 ; 0106 0000
          nop                 ; 0107 0000
          nop                 ; 0108 0000
          nop                 ; 0109 0000
          nop                 ; 010A 0000
          nop                 ; 010B 0000
          nop                 ; 010C 0000
          nop                 ; 010D 0000
          nop                 ; 010E 0000
          nop                 ; 010F 0000
          nop                 ; 0110 0000
          nop                 ; 0111 0000
          nop                 ; 0112 0000
          nop                 ; 0113 0000
          nop                 ; 0114 0000
          nop                 ; 0115 0000
          nop                 ; 0116 0000
          nop                 ; 0117 0000
          nop                 ; 0118 0000
          nop                 ; 0119 0000
          nop                 ; 011A 0000
          nop                 ; 011B 0000
          nop                 ; 011C 0000
          nop                 ; 011D 0000
          nop                 ; 011E 0000
          nop                 ; 011F 0000
          nop                 ; 0120 0000
          nop                 ; 0121 0000
          nop                 ; 0122 0000
          nop                 ; 0123 0000
          nop                 ; 0124 0000
          nop                 ; 0125 0000
          nop                 ; 0126 0000
          nop                 ; 0127 0000
          nop                 ; 0128 0000
          nop                 ; 0129 0000
          nop                 ; 012A 0000
          nop                 ; 012B 0000
          nop                 ; 012C 0000
          nop                 ; 012D 0000
          nop                 ; 012E 0000
          nop                 ; 012F 0000
          nop                 ; 0130 0000
          nop                 ; 0131 0000
          nop                 ; 0132 0000
          nop                 ; 0133 0000
          nop                 ; 0134 0000
          nop                 ; 0135 0000
          nop                 ; 0136 0000
          nop                 ; 0137 0000
          nop                 ; 0138 0000
          nop                 ; 0139 0000
          nop                 ; 013A 0000
          nop                 ; 013B 0000
          nop                 ; 013C 0000
          nop                 ; 013D 0000
          nop                 ; 013E 0000
          nop                 ; 013F 0000
          nop                 ; 0140 0000
          nop                 ; 0141 0000
          nop                 ; 0142 0000
          nop                 ; 0143 0000
          nop                 ; 0144 0000
          nop                 ; 0145 0000
          nop                 ; 0146 0000
          nop                 ; 0147 0000
          nop                 ; 0148 0000
          nop                 ; 0149 0000
          nop                 ; 014A 0000
          nop                 ; 014B 0000
          nop                 ; 014C 0000
          nop                 ; 014D 0000
          nop                 ; 014E 0000
          nop                 ; 014F 0000
          nop                 ; 0150 0000
          nop                 ; 0151 0000
          nop                 ; 0152 0000
          nop                 ; 0153 0000
          nop                 ; 0154 0000
          nop                 ; 0155 0000
          nop                 ; 0156 0000
          nop                 ; 0157 0000
          nop                 ; 0158 0000
          nop                 ; 0159 0000
          nop                 ; 015A 0000
                              ; 015B 0096
          nop                 ; 015C 0000
          nop                 ; 015D 0000
          nop                 ; 015E 0000
          eor    r21, r3      ; 015F 2553
          and    r7, r5       ; 0160 2075
          eor    r20, r4      ; 0161 2544
          and    r7, r5       ; 0162 2075
          eor    r20, r6      ; 0163 2546
          and    r7, r5       ; 0164 2075
          eor    r21, r0      ; 0165 2550
                              ; 0166 0075
          eor    r21, r3      ; 0167 2553
          and    r7, r5       ; 0168 2075
          eor    r20, r4      ; 0169 2544
          sbci   r23, 0x65    ; 016A 4675
          andi   r18, 0x55    ; 016B 7525
          subi   r18, 0x00    ; 016C 5020
          andi   r18, 0x55    ; 016D 7525
          tst    r0           ; 016E 2000
          cpi    r16, 0xD0    ; 016F 3D00
          and    r2, r0       ; 0170 2020
          and    r2, r0       ; 0171 2020
          and    r2, r0       ; 0172 2020
          and    r2, r0       ; 0173 2020
          and    r2, r0       ; 0174 2020
          and    r2, r0       ; 0175 2020
          and    r2, r0       ; 0176 2020
          tst    r0           ; 0177 2000
          and    r4, r1       ; 0178 2041
          and    r2, r0       ; 0179 2020
          sbci   r18, 0x20    ; 017A 4220
          and    r2, r0       ; 017B 2020
          and    r2, r0       ; 017C 2020
          and    r4, r3       ; 017D 2043
          and    r2, r0       ; 017E 2020
                              ; 017F 0020
          and    r2, r0       ; 0180 2020
          and    r2, r0       ; 0181 2020
          sbci   r18, 0x40    ; 0182 4420
          ori    r22, 0xC5    ; 0183 6C65
          andi   r22, 0x91    ; 0184 7961
                              ; 0185 003A
          and    r2, r0       ; 0186 2020
          ori    r20, 0xF3    ; 0187 6F43
          ori    r22, 0xC9    ; 0188 6C69
          sbci   r18, 0x50    ; 0189 4520
          andi   r23, 0x22    ; 018A 7272
          andi   r22, 0x2F    ; 018B 726F
          and    r18, r0      ; 018C 2120
          eor    r16, r0      ; 018D 2500
          and    r7, r5       ; 018E 2075
          sbci   r18, 0x18    ; 018F 4128
          subi   r21, 0x45    ; 0190 5455
          or     r20, r15     ; 0191 294F
          eor    r16, r0      ; 0192 2500
          and    r7, r5       ; 0193 2075
          or     r18, r24     ; 0194 2B28
          andi   r18, 0x55    ; 0195 7525
                              ; 0196 0029
          andi   r20, 0x26    ; 0197 7246
          andi   r22, 0x15    ; 0198 7165
          ori    r23, 0x55    ; 0199 6575
          ori    r22, 0x3E    ; 019A 636E
          and    r7, r9       ; 019B 2079
          and    r2, r0       ; 019C 2020
          and    r2, r0       ; 019D 2020
                              ; 019E 0020
          andi   r21, 0x50    ; 019F 7550
          andi   r22, 0x3C    ; 01A0 736C
          and    r6, r5       ; 01A1 2065
          ori    r21, 0x97    ; 01A2 6957
          andi   r22, 0x44    ; 01A3 7464
          and    r6, r8       ; 01A4 2068
          and    r2, r0       ; 01A5 2020
                              ; 01A6 0020
          ori    r20, 0x54    ; 01A7 6544
          ori    r22, 0x1C    ; 01A8 616C
          and    r7, r9       ; 01A9 2079
          and    r2, r0       ; 01AA 2020
          and    r2, r0       ; 01AB 2020
          and    r2, r0       ; 01AC 2020
          and    r2, r0       ; 01AD 2020
                              ; 01AE 0020
          ori    r20, 0xE9    ; 01AF 6E49
          ori    r23, 0x54    ; 01B0 6574
          mov    r6, r23      ; 01B1 2E67
          and    r5, r7       ; 01B2 2057
          and    r2, r0       ; 01B3 2020
          and    r2, r0       ; 01B4 2020
          and    r2, r0       ; 01B5 2020
                              ; 01B6 0020
          andi   r20, 0x27    ; 01B7 7247
          andi   r22, 0x5F    ; 01B8 756F
          ori    r22, 0x4E    ; 01B9 646E
          and    r2, r0       ; 01BA 2020
          and    r2, r0       ; 01BB 2020
          and    r2, r0       ; 01BC 2020
          and    r2, r0       ; 01BD 2020
                              ; 01BE 0020
          andi   r21, 0x03    ; 01BF 7053
          ori    r22, 0x55    ; 01C0 6565
          and    r6, r4       ; 01C1 2064
          and    r2, r0       ; 01C2 2020
          and    r2, r0       ; 01C3 2020
          and    r2, r0       ; 01C4 2020
          and    r2, r0       ; 01C5 2020
                              ; 01C6 0020
          andi   r20, 0x29    ; 01C7 7249
          ori    r22, 0xEF    ; 01C8 6E6F
          subi   r18, 0x20    ; 01C9 5220
          ori    r22, 0xA5    ; 01CA 6A65
          ori    r22, 0x35    ; 01CB 6365
          and    r7, r4       ; 01CC 2074
          and    r2, r0       ; 01CD 2020
                              ; 01CE 0020
          ori    r20, 0x12    ; 01CF 6142
          ori    r22, 0xB3    ; 01D0 6B63
          ori    r20, 0x9C    ; 01D1 694C
          ori    r22, 0x87    ; 01D2 6867
          and    r7, r4       ; 01D3 2074
          and    r2, r0       ; 01D4 2020
          and    r2, r0       ; 01D5 2020
                              ; 01D6 0020
          ori    r20, 0xF3    ; 01D7 6F43
          andi   r22, 0x4E    ; 01D8 746E
          ori    r23, 0x12    ; 01D9 6172
          andi   r23, 0x43    ; 01DA 7473
          and    r2, r0       ; 01DB 2020
          and    r2, r0       ; 01DC 2020
          and    r2, r0       ; 01DD 2020
                              ; 01DE 0020
          ori    r21, 0xF6    ; 01DF 6F56
          andi   r22, 0x5C    ; 01E0 756C
          ori    r22, 0x5D    ; 01E1 656D
          and    r2, r0       ; 01E2 2020
          and    r2, r0       ; 01E3 2020
          and    r2, r0       ; 01E4 2020
          and    r2, r0       ; 01E5 2020
                              ; 01E6 0020
          ori    r21, 0xF4    ; 01E7 6F54
          ori    r22, 0x5E    ; 01E8 656E
          and    r2, r0       ; 01E9 2020
          and    r2, r0       ; 01EA 2020
          and    r2, r0       ; 01EB 2020
          and    r2, r0       ; 01EC 2020
          and    r2, r0       ; 01ED 2020
                              ; 01EE 0020
          ori    r21, 0x10    ; 01EF 6150
          andi   r23, 0x33    ; 01F0 7373
          ori    r23, 0xF7    ; 01F1 6F77
          ori    r23, 0x42    ; 01F2 6472
          and    r2, r0       ; 01F3 2020
          and    r2, r0       ; 01F4 2020
          and    r2, r0       ; 01F5 2020
                              ; 01F6 0020
          sbci   r20, 0x6F    ; 01F7 464F
                              ; 01F8 0046
          subi   r20, 0x51    ; 01F9 5541
                              ; 01FA 0054
          sbci   r20, 0xEF    ; 01FB 4E4F
                              ; 01FC 0020
                              ; 01FD 002B
          eor    r18, r11     ; 01FE 252B
                              ; 01FF 0075
          andi   r18, 0x55    ; 0200 7525
                              ; 0201 0020
          sbci   r18, 0xF0    ; 0202 4F20
          ori    r22, 0x4C    ; 0203 646C
          subi   r18, 0x00    ; 0204 5020
          andi   r22, 0x31    ; 0205 7361
          andi   r23, 0x73    ; 0206 7773
          andi   r22, 0x2F    ; 0207 726F
          and    r6, r4       ; 0208 2064
                              ; 0209 003A
          andi   r21, 0x27    ; 020A 7257
          ori    r22, 0xEF    ; 020B 6E6F
          and    r6, r7       ; 020C 2067
          ori    r21, 0x10    ; 020D 6150
          andi   r23, 0x33    ; 020E 7373
          ori    r23, 0xF7    ; 020F 6F77
          ori    r23, 0x42    ; 0210 6472
          and    r18, r0      ; 0211 2120
          tst    r0           ; 0212 2000
          ori    r20, 0x5E    ; 0213 654E
          tst    r7           ; 0214 2077
          ori    r21, 0x10    ; 0215 6150
          andi   r23, 0x33    ; 0216 7373
          ori    r23, 0xF7    ; 0217 6F77
          ori    r23, 0x42    ; 0218 6472
          cpi    r18, 0xA0    ; 0219 3A20
          sbci   r16, 0x30    ; 021A 4300
          ori    r22, 0xEF    ; 021B 6E6F
          ori    r22, 0x96    ; 021C 6966
          ori    r23, 0xD2    ; 021D 6D72
          subi   r18, 0x00    ; 021E 5020
          andi   r22, 0x31    ; 021F 7361
          andi   r23, 0x73    ; 0220 7773
          andi   r22, 0x2F    ; 0221 726F
                              ; 0222 0064
          ori    r21, 0x10    ; 0223 6150
          andi   r23, 0x33    ; 0224 7373
          ori    r23, 0xF7    ; 0225 6F77
          ori    r23, 0x42    ; 0226 6472
          sbci   r18, 0x30    ; 0227 4320
          ori    r22, 0x18    ; 0228 6168
          ori    r22, 0x7E    ; 0229 676E
          ori    r22, 0x45    ; 022A 6465
          tst    r0           ; 022B 2000
          sbci   r18, 0x80    ; 022C 4820
          ori    r22, 0x79    ; 022D 6769
          and    r6, r8       ; 022E 2068
          ori    r21, 0xF0    ; 022F 6F50
          ori    r23, 0x57    ; 0230 6577
          and    r7, r2       ; 0231 2072
                              ; 0232 0021
          and    r2, r0       ; 0233 2020
          subi   r18, 0x00    ; 0234 5020
          ori    r23, 0x52    ; 0235 6572
          andi   r23, 0x33    ; 0236 7373
          sbci   r18, 0xF0    ; 0237 4F20
          and    r4, r11      ; 0238 204B
                              ; 0239 0021
          and    r2, r0       ; 023A 2020
          and    r2, r0       ; 023B 2020
          sbci   r20, 0x54    ; 023C 4544
          sbci   r20, 0xFD    ; 023D 4F4D
          and    r18, r0      ; 023E 2120
          and    r18, r1      ; 023F 2121
          tst    r0           ; 0240 2000
          and    r2, r0       ; 0241 2020
          and    r2, r0       ; 0242 2020
          and    r2, r0       ; 0243 2020
                              ; 0244 003F
          subi   r18, 0x20    ; 0245 5220
          ori    r22, 0xD5    ; 0246 6D65
          ori    r22, 0x91    ; 0247 6961
          ori    r22, 0x9E    ; 0248 696E
          ori    r22, 0x7E    ; 0249 676E
          subi   r18, 0x50    ; 024A 5520
          ori    r23, 0x53    ; 024B 6573
                              ; 024C 003A
          ori    r20, 0x12    ; 024D 6142
          ori    r22, 0x1C    ; 024E 616C
          ori    r22, 0x3E    ; 024F 636E
          ori    r22, 0xE9    ; 0250 6E69
          and    r6, r7       ; 0251 2067
                              ; 0252 0020
          sbci   r20, 0x49    ; 0253 4449
          and    r3, r10      ; 0254 203A
          and    r2, r0       ; 0255 2020
          and    r2, r0       ; 0256 2020
          and    r2, r0       ; 0257 2020
          and    r2, r0       ; 0258 2020
          and    r2, r0       ; 0259 2020
          and    r2, r0       ; 025A 2020
          tst    r0           ; 025B 2000
          and    r2, r0       ; 025C 2020
          sbci   r18, 0x60    ; 025D 4620
          cpi    r20, 0xA5    ; 025E 3A45
          sbci   r16, 0xE0    ; 025F 4E00
          sbci   r20, 0xEF    ; 0260 4E4F
          sbci   r18, 0x6D    ; 0261 462D
          cpi    r20, 0xA5    ; 0262 3A45
          tst    r0           ; 0263 2000
          sbci   r20, 0x56    ; 0264 4546
          subi   r21, 0x22    ; 0265 5252
          cpi    r20, 0xAF    ; 0266 3A4F
          eor    r16, r0      ; 0267 2500
          eor    r22, r3      ; 0268 2563
                              ; 0269 0075
                              ; 026A 00FF
          and    r5, r15      ; 026B 205F
          and    r2, r0       ; 026C 2020
          and    r2, r0       ; 026D 2020
          and    r2, r0       ; 026E 2020
          and    r2, r0       ; 026F 2020
                              ; 0270 0020
          and    r2, r1       ; 0271 2021
          and    r2, r0       ; 0272 2020
          and    r2, r0       ; 0273 2020
          mov    r18, r0      ; 0274 2D20
          andi   r18, 0x55    ; 0275 7525
          and    r16, r0      ; 0276 2100
          and    r2, r0       ; 0277 2020
          and    r2, r0       ; 0278 2020
          and    r2, r0       ; 0279 2020
          and    r2, r0       ; 027A 2020
          and    r2, r0       ; 027B 2020
          tst    r0           ; 027C 2000
          subi   r18, 0x30    ; 027D 5320
          ori    r22, 0xE5    ; 027E 6E65
          ori    r23, 0x93    ; 027F 6973
          ori    r23, 0x94    ; 0280 6974
          ori    r23, 0x96    ; 0281 6976
          andi   r23, 0x94    ; 0282 7974
                              ; 0283 003A
          ori    r20, 0xF3    ; 0284 6F43
          ori    r22, 0xC9    ; 0285 6C69
          sbci   r18, 0x50    ; 0286 4520
          andi   r23, 0x22    ; 0287 7272
          andi   r22, 0x2F    ; 0288 726F
                              ; 0289 0020
          ori    r20, 0xFC    ; 028A 6F4C
          tst    r7           ; 028B 2077
          ori    r20, 0x12    ; 028C 6142
          andi   r23, 0x44    ; 028D 7474
          andi   r22, 0x25    ; 028E 7265
                              ; 028F 0079
          andi   r18, 0x55    ; 0290 7525
          eor    r18, r14     ; 0291 252E
                              ; 0292 0075
          rjmp   avr0314      ; 0293 C080
          nop                 ; 0294 0000
          nop                 ; 0295 0000
                              ; 0296 0001
          nop                 ; 0297 0000
          sbci   r18, 0xED    ; 0298 4E2D
          sbci   r20, 0xE1    ; 0299 4E41
          sbci   r16, 0x90    ; 029A 4900
          sbci   r20, 0x6E    ; 029B 464E
          nop                 ; 029C 0000
                              ; 029D 0006
                              ; 029E 0006
                              ; 029F 00D8
                              ; 02A0 0002
          cpc    r4, r13      ; 02A1 044D
                              ; 02A2 00DE
                              ; 02A3 0002
          cpc    r17, r11     ; 02A4 051B
                              ; 02A5 00E0
                              ; 02A6 0001
          cpc    r18, r0      ; 02A7 0520
                              ; 02A8 00E2
                              ; 02A9 0001
          cpc    r18, r1      ; 02AA 0521
                              ; 02AB 00E4
                              ; 02AC 0001
          cpc    r18, r2      ; 02AD 0522
                              ; 02AE 00E6
                              ; 02AF 0001
          cpc    r18, r3      ; 02B0 0523
                              ; 02B1 00E8
                              ; 02B2 0001
          cpc    r18, r4      ; 02B3 0524
                              ; 02B4 00EA
                              ; 02B5 0001
          cpc    r18, r5      ; 02B6 0525
                              ; 02B7 00EC
                              ; 02B8 0001
          cpc    r18, r6      ; 02B9 0526
                              ; 02BA 00EE
                              ; 02BB 0001
          cpc    r18, r7      ; 02BC 0527
                              ; 02BD 00F0
                              ; 02BE 0010
          cpc    r18, r13     ; 02BF 052D
                              ; 02C0 00F2
                              ; 02C1 0001
          cpc    r19, r13     ; 02C2 053D
          movw   r0 r4        ; 02C3 0102
                              ; 02C4 0001
          cpc    r19, r14     ; 02C5 053E
          movw   r0 r8        ; 02C6 0104
                              ; 02C7 0001
          cpc    r19, r15     ; 02C8 053F
          movw   r0 r12       ; 02C9 0106
                              ; 02CA 0001
          cpc    r20, r0      ; 02CB 0540
          movw   r0 r16       ; 02CC 0108
                              ; 02CD 0001
          cpc    r20, r1      ; 02CE 0541
          movw   r0 r20       ; 02CF 010A
                              ; 02D0 0001
          cpc    r21, r3      ; 02D1 0553
          movw   r0 r24       ; 02D2 010C
                              ; 02D3 0001
          cpc    r21, r4      ; 02D4 0554
          movw   r0 YL        ; 02D5 010E
                              ; 02D6 0001
          cpc    r21, r5      ; 02D7 0555
          movw   r2 r0        ; 02D8 0110
                              ; 02D9 0001
          cpc    r21, r6      ; 02DA 0556
          movw   r2 r4        ; 02DB 0112
                              ; 02DC 0011
          cpc    r21, r7      ; 02DD 0557
          movw   r2 r8        ; 02DE 0114
                              ; 02DF 0011
          cpc    r22, r8      ; 02E0 0568
          movw   r4 r12       ; 02E1 0126
                              ; 02E2 0002
          mulsu  r16, r16     ; 02E3 0300
          muls   YH, YH       ; 02E4 02DD
                              ; 02E5 0002
          mulsu  r16, r18     ; 02E6 0302
          muls   YH, YH       ; 02E7 02DD
                              ; 02E8 0011
          mulsu  r16, r20     ; 02E9 0304
          cpc    r10, r6      ; 02EA 04A6
                              ; 02EB 0002
          mulsu  r17, r21     ; 02EC 0315
          muls   YH, YH       ; 02ED 02DD
                              ; 02EE 0008
          mulsu  r17, r23     ; 02EF 0317
          cpc    r11, r7      ; 02F0 04B7
                              ; 02F1 0008
          fmul   r17, r23     ; 02F2 031F
          cpc    r11, r15     ; 02F3 04BF
                              ; 02F4 0008
          mulsu  r18, r23     ; 02F5 0327
          cpc    r12, r7      ; 02F6 04C7
                              ; 02F7 0002
          fmul   r18, r23     ; 02F8 032F
          muls   YH, YH       ; 02F9 02DD
                              ; 02FA 0002
          mulsu  r19, r17     ; 02FB 0331
          cpc    r13, r4      ; 02FC 04D4
                              ; 02FD 0002
          mulsu  r19, r19     ; 02FE 0333
          muls   YH, YH       ; 02FF 02DD
                              ; 0300 0003
          mulsu  r19, r21     ; 0301 0335
          muls   ZL, YL       ; 0302 02EC
                              ; 0303 0002
          fmul   r19, r16     ; 0304 0338
          muls   YH, YH       ; 0305 02DD
                              ; 0306 000C
          fmul   r19, r18     ; 0307 033A
          cpc    r13, r6      ; 0308 04D6
                              ; 0309 0003
          mulsu  r20, r22     ; 030A 0346
          muls   ZL, YL       ; 030B 02EC
                              ; 030C 0002
          fmul   r20, r17     ; 030D 0349
          muls   YH, YH       ; 030E 02DD
                              ; 030F 000C
          fmul   r20, r19     ; 0310 034B
          cpc    r14, r13     ; 0311 04ED
                              ; 0312 000C
          mulsu  r21, r23     ; 0313 0357
avr0314:  cpc    r14, r13     ; 0314 04ED
                              ; 0315 0002
          mulsu  r22, r19     ; 0316 0363
          muls   YH, YH       ; 0317 02DD
                              ; 0318 0002
          mulsu  r22, r21     ; 0319 0365
          muls   YH, YH       ; 031A 02DD
                              ; 031B 0002
          mulsu  r22, r23     ; 031C 0367
          muls   YH, YH       ; 031D 02DD
                              ; 031E 0002
          fmul   r22, r17     ; 031F 0369
          muls   YH, YH       ; 0320 02DD
                              ; 0321 0002
          fmul   r22, r19     ; 0322 036B
          muls   YH, YH       ; 0323 02DD
                              ; 0324 0002
          fmul   r22, r21     ; 0325 036D
          muls   YH, YH       ; 0326 02DD
                              ; 0327 0004
          cpc    r23, r9      ; 0328 0579
          cpc    r18, r6      ; 0329 0526
                              ; 032A 0004
          cpc    r24, r0      ; 032B 0580
          cpc    r18, r12     ; 032C 052C
          nop                 ; 032D 0000
avr032E:  cli                 ; 032E 94F8
          clr    ZL           ; 032F 27EE
          out    EEARH, ZL    ; 0330 BBEF
          ldi    ZH, 0x01     ; 0331 E0F1
          out    MCUCR, ZH    ; 0332 BFF5
          out    MCUCR, ZL    ; 0333 BFE5
          ldi    ZH, 0x18     ; 0334 E1F8
          wdr                 ; 0335 95A8
          in     XL, MCUCSR   ; 0336 B7A4
          andi   XL, 0xF7     ; 0337 7FA7
          out    MCUCSR, XL   ; 0338 BFA4
          sts    0x0060, ZH   ; 0339 93F0 0060
          sts    0x0060, ZL   ; 033B 93E0 0060
          ldi    ZL, 0x3A     ; 033D E3EA
          ldi    ZH, 0x05     ; 033E E0F5
avr033F:  lpm    r24, Z+      ; 033F 9185
          lpm    r25, Z+      ; 0340 9195
          sbiw   r24, 0x00    ; 0341 9700
           breq  avr034F      ; 0342 F061
          lpm    XL, Z+       ; 0343 91A5
          lpm    XH, Z+       ; 0344 91B5
          lpm    r0, Z+       ; 0345 9005
          lpm    r1, Z+       ; 0346 9015
          movw   r22 ZL       ; 0347 01BF
          movw   ZL r0        ; 0348 01F0
avr0349:  lpm    r0, Z+       ; 0349 9005
          st     X+, r0       ; 034A 920D
          sbiw   r24, 0x01    ; 034B 9701
           brne  avr0349      ; 034C F7E1
          movw   ZL r22       ; 034D 01FB
          rjmp   avr033F      ; 034E CFF0
avr034F:  ldi    ZL, 0xFF     ; 034F EFEF
          out    SPL, ZL      ; 0350 BFED
          ldi    ZL, 0x08     ; 0351 E0E8
          out    SPH, ZL      ; 0352 BFEE
          ldi    YL, 0x00     ; 0353 E0C0
          ldi    YH, 0x03     ; 0354 E0D3
          jmp    avr0F15      ; 0355 940C 0F15
avr0357:  st     -Y, XH       ; 0357 93BA
          st     -Y, XL       ; 0358 93AA
          ld     ZL, Y        ; 0359 81E8
          ldd    ZH, Y+1      ; 035A 81F9
          sbiw   ZL, 0x06     ; 035B 9736
          st     Y, ZL        ; 035C 83E8
          std    Y+1, ZH      ; 035D 83F9
          nop                 ; 035E 0000
          ldi    r24, 0x04    ; 035F E084
          ldi    r25, 0x00    ; 0360 E090
avr0361:  sbiw   r24, 0x01    ; 0361 9701
           brne  avr0361      ; 0362 F7F1
          ld     ZL, Y        ; 0363 81E8
          andi   ZL, 0x01     ; 0364 70E1
           breq  avr036A      ; 0365 F021
          ldi    r24, 0x05    ; 0366 E085
          ldi    r25, 0x00    ; 0367 E090
avr0368:  sbiw   r24, 0x01    ; 0368 9701
           brne  avr0368      ; 0369 F7F1
avr036A:  ld     ZL, Y        ; 036A 81E8
          andi   ZL, 0x02     ; 036B 70E2
           breq  avr0371      ; 036C F021
          ldi    r24, 0x0A    ; 036D E08A
          ldi    r25, 0x00    ; 036E E090
avr036F:  sbiw   r24, 0x01    ; 036F 9701
           brne  avr036F      ; 0370 F7F1
avr0371:  ld     ZL, Y        ; 0371 81E8
          andi   ZL, 0x04     ; 0372 70E4
           breq  avr0378      ; 0373 F021
          ldi    r24, 0x14    ; 0374 E184
          ldi    r25, 0x00    ; 0375 E090
avr0376:  sbiw   r24, 0x01    ; 0376 9701
           brne  avr0376      ; 0377 F7F1
avr0378:  ld     ZL, Y        ; 0378 81E8
          andi   ZL, 0x08     ; 0379 70E8
           breq  avr037F      ; 037A F021
          ldi    r24, 0x28    ; 037B E288
          ldi    r25, 0x00    ; 037C E090
avr037D:  sbiw   r24, 0x01    ; 037D 9701
           brne  avr037D      ; 037E F7F1
avr037F:  ld     ZL, Y        ; 037F 81E8
          andi   ZL, 0x10     ; 0380 71E0
           breq  avr0386      ; 0381 F021
          ldi    r24, 0x50    ; 0382 E580
          ldi    r25, 0x00    ; 0383 E090
avr0384:  sbiw   r24, 0x01    ; 0384 9701
           brne  avr0384      ; 0385 F7F1
avr0386:  ld     ZL, Y        ; 0386 81E8
          andi   ZL, 0x20     ; 0387 72E0
           breq  avr038D      ; 0388 F021
          ldi    r24, 0xA0    ; 0389 EA80
          ldi    r25, 0x00    ; 038A E090
avr038B:  sbiw   r24, 0x01    ; 038B 9701
           brne  avr038B      ; 038C F7F1
avr038D:  ld     ZL, Y        ; 038D 81E8
          andi   ZL, 0x40     ; 038E 74E0
           breq  avr0394      ; 038F F021
          ldi    r24, 0x40    ; 0390 E480
          ldi    r25, 0x01    ; 0391 E091
avr0392:  sbiw   r24, 0x01    ; 0392 9701
           brne  avr0392      ; 0393 F7F1
avr0394:  ld     ZL, Y        ; 0394 81E8
          andi   ZL, 0x80     ; 0395 78E0
           breq  avr039B      ; 0396 F021
          ldi    r24, 0x80    ; 0397 E880
          ldi    r25, 0x02    ; 0398 E092
avr0399:  sbiw   r24, 0x01    ; 0399 9701
           brne  avr0399      ; 039A F7F1
avr039B:  ldd    ZL, Y+1      ; 039B 81E9
          andi   ZL, 0x01     ; 039C 70E1
           breq  avr03A2      ; 039D F021
          ldi    r24, 0x00    ; 039E E080
          ldi    r25, 0x05    ; 039F E095
avr03A0:  sbiw   r24, 0x01    ; 03A0 9701
           brne  avr03A0      ; 03A1 F7F1
avr03A2:  ldd    ZL, Y+1      ; 03A2 81E9
          andi   ZL, 0x02     ; 03A3 70E2
           breq  avr03A9      ; 03A4 F021
          ldi    r24, 0x00    ; 03A5 E080
          ldi    r25, 0x0A    ; 03A6 E09A
avr03A7:  sbiw   r24, 0x01    ; 03A7 9701
           brne  avr03A7      ; 03A8 F7F1
avr03A9:  ldd    ZL, Y+1      ; 03A9 81E9
          andi   ZL, 0x04     ; 03AA 70E4
           breq  avr03B0      ; 03AB F021
          ldi    r24, 0x00    ; 03AC E080
          ldi    r25, 0x14    ; 03AD E194
avr03AE:  sbiw   r24, 0x01    ; 03AE 9701
           brne  avr03AE      ; 03AF F7F1
avr03B0:  ldd    ZL, Y+1      ; 03B0 81E9
          andi   ZL, 0x08     ; 03B1 70E8
           breq  avr03B7      ; 03B2 F021
          ldi    r24, 0x00    ; 03B3 E080
          ldi    r25, 0x28    ; 03B4 E298
avr03B5:  sbiw   r24, 0x01    ; 03B5 9701
           brne  avr03B5      ; 03B6 F7F1
avr03B7:  ldd    ZL, Y+1      ; 03B7 81E9
          andi   ZL, 0x10     ; 03B8 71E0
           breq  avr03BE      ; 03B9 F021
          ldi    r24, 0x00    ; 03BA E080
          ldi    r25, 0x50    ; 03BB E590
avr03BC:  sbiw   r24, 0x01    ; 03BC 9701
           brne  avr03BC      ; 03BD F7F1
avr03BE:  ldd    ZL, Y+1      ; 03BE 81E9
          andi   ZL, 0x20     ; 03BF 72E0
           breq  avr03C5      ; 03C0 F021
          ldi    r24, 0x00    ; 03C1 E080
          ldi    r25, 0xA0    ; 03C2 EA90
avr03C3:  sbiw   r24, 0x01    ; 03C3 9701
           brne  avr03C3      ; 03C4 F7F1
avr03C5:  ldd    ZL, Y+1      ; 03C5 81E9
          andi   ZL, 0x40     ; 03C6 74E0
           breq  avr03D0      ; 03C7 F041
          ldi    r24, 0x00    ; 03C8 E080
          ldi    r25, 0xA0    ; 03C9 EA90
avr03CA:  sbiw   r24, 0x01    ; 03CA 9701
           brne  avr03CA      ; 03CB F7F1
          ldi    r24, 0x00    ; 03CC E080
          ldi    r25, 0xA0    ; 03CD EA90
avr03CE:  sbiw   r24, 0x01    ; 03CE 9701
           brne  avr03CE      ; 03CF F7F1
avr03D0:  adiw   YL, 0x02     ; 03D0 9622
          ret                 ; 03D1 9508
avr03D2:  ldi    ZL, 0x00     ; 03D2 E0E0
          st     -Y, ZL       ; 03D3 93EA
          ldi    XL, 0x00     ; 03D4 E0A0
          call   avr211D      ; 03D5 940E 211D
          lds    ZL, 0x0524   ; 03D7 91E0 0524
          cpi    ZL, 0x00     ; 03D9 30E0
           breq  avr03DC      ; 03DA F009
          rjmp   avr0428      ; 03DB C04C
avr03DC:  lds    XL, 0x0525   ; 03DC 91A0 0525
          cpi    XL, 0x0A     ; 03DE 30AA
           brlo  avr03E9      ; 03DF F048
          lds    XL, 0x0540   ; 03E0 91A0 0540
          cpi    XL, 0x0A     ; 03E2 30AA
           brlt  avr03E9      ; 03E3 F02C
          ldi    ZL, 0x64     ; 03E4 E6E4
          ldi    ZH, 0x00     ; 03E5 E0F0
          cp     r6, ZL       ; 03E6 166E
          cpc    r7, ZH       ; 03E7 067F
           brsh  avr03F0      ; 03E8 F438
avr03E9:  ldi    ZL, 0x42     ; 03E9 E4E2
          ldi    ZH, 0x05     ; 03EA E0F5
          st     -Y, ZH       ; 03EB 93FA
          st     -Y, ZL       ; 03EC 93EA
          ldi    ZL, 0xBE     ; 03ED EBEE
          ldi    ZH, 0x02     ; 03EE E0F2
          rjmp   avr03F6      ; 03EF C006
avr03F0:  ldi    ZL, 0x42     ; 03F0 E4E2
          ldi    ZH, 0x05     ; 03F1 E0F5
          st     -Y, ZH       ; 03F2 93FA
          st     -Y, ZL       ; 03F3 93EA
          ldi    ZL, 0xCE     ; 03F4 ECEE
          ldi    ZH, 0x02     ; 03F5 E0F2
avr03F6:  st     -Y, ZH       ; 03F6 93FA
          st     -Y, ZL       ; 03F7 93EA
          lds    ZL, 0x0525   ; 03F8 91E0 0525
          clr    ZH           ; 03FA 27FF
          clr    r22          ; 03FB 2766
          clr    r23          ; 03FC 2777
          call   avr2636      ; 03FD 940E 2636
          lds    ZL, 0x0540   ; 03FF 91E0 0540
          call   avr25DA      ; 0401 940E 25DA
          call   avr2636      ; 0403 940E 2636
          movw   ZL r6        ; 0405 01F3
          clr    r22          ; 0406 2766
          clr    r23          ; 0407 2777
          call   avr2636      ; 0408 940E 2636
          movw   ZL r10       ; 040A 01F5
          clr    r22          ; 040B 2766
          clr    r23          ; 040C 2777
          call   avr2636      ; 040D 940E 2636
          ldi    r24, 0x10    ; 040F E180
          call   avr230C      ; 0410 940E 230C
          adiw   YL, 0x14     ; 0412 9664
          ldi    XL, 0x42     ; 0413 E4A2
          ldi    XH, 0x05     ; 0414 E0B5
          call   avr2162      ; 0415 940E 2162
          lds    ZL, 0x0550   ; 0417 91E0 0550
          cpi    ZL, 0x00     ; 0419 30E0
           brne  avr041F      ; 041A F421
          ldi    XL, 0x00     ; 041B E0A0
          ldi    XH, 0x03     ; 041C E0B3
          call   avr2162      ; 041D 940E 2162
avr041F:  lds    ZL, 0x0551   ; 041F 91E0 0551
          cpi    ZL, 0x00     ; 0421 30E0
           brne  avr0427      ; 0422 F421
          ldi    XL, 0x02     ; 0423 E0A2
          ldi    XH, 0x03     ; 0424 E0B3
          call   avr2162      ; 0425 940E 2162
avr0427:  rjmp   avr0436      ; 0427 C00E
avr0428:  lds    XL, 0x0524   ; 0428 91A0 0524
          cpi    XL, 0x01     ; 042A 30A1
           brne  avr0432      ; 042B F431
          ldi    XL, 0x00     ; 042C E0A0
          call   avr2142      ; 042D 940E 2142
          ldi    XL, 0xDF     ; 042F EDAF
          ldi    XH, 0x02     ; 0430 E0B2
          rjmp   avr0434      ; 0431 C002
avr0432:  ldi    XL, 0xEF     ; 0432 EEAF
          ldi    XH, 0x02     ; 0433 E0B2
avr0434:  call   avr2171      ; 0434 940E 2171
avr0436:  ret                 ; 0436 9508
avr0437:  ldi    ZL, 0x40     ; 0437 E4E0
          sts    0x007C, ZL   ; 0438 93E0 007C
          lds    ZL, 0x053E   ; 043A 91E0 053E
          cpi    ZL, 0x00     ; 043C 30E0
           breq  avr0444      ; 043D F031
          ldi    ZL, 0x00     ; 043E E0E0
          sts    0x00B0, ZL   ; 043F 93E0 00B0
          sts    0x00B1, ZL   ; 0441 93E0 00B1
          rjmp   avr044D      ; 0443 C009
avr0444:  lds    ZL, 0x053D   ; 0444 91E0 053D
          cpi    ZL, 0x00     ; 0446 30E0
           breq  avr044D      ; 0447 F029
          ldi    XL, 0x0E     ; 0448 E0AE
          muls   ZL, XL       ; 0449 02EA
          movw   ZL r0        ; 044A 01F0
          subi   ZL, 0x8E     ; 044B 58EE
          out    ?0x27?, ZL   ; 044C BDE7
avr044D:  call   avr212E      ; 044D 940E 212E
          ldi    XL, 0x00     ; 044F E0A0
          ldi    XH, 0x03     ; 0450 E0B3
          call   avr2171      ; 0451 940E 2171
          clr    r4           ; 0453 2444
          clr    r5           ; 0454 2455
          ldi    ZL, 0x01     ; 0455 E0E1
          sts    0x051D, ZL   ; 0456 93E0 051D
avr0458:  lds    XL, 0x051D   ; 0458 91A0 051D
          cpi    XL, 0x11     ; 045A 31A1
           brsh  avr0477      ; 045B F4D8
          lds    ZL, 0x051D   ; 045C 91E0 051D
          ldi    ZH, 0x00     ; 045E E0F0
          movw   r0 ZL        ; 045F 010F
          subi   ZL, 0xA9     ; 0460 5AE9
          sbci   ZH, 0xFA     ; 0461 4FFA
          ld     XL, Z        ; 0462 81A0
          ldi    XH, 0x00     ; 0463 E0B0
          sbrc   XL, 7        ; 0464 FDA7
          ldi    XH, 0xFF     ; 0465 EFBF
          movw   ZL r0        ; 0466 01F0
          subi   ZL, 0x98     ; 0467 59E8
          sbci   ZH, 0xFA     ; 0468 4FFA
          ld     ZL, Z        ; 0469 81E0
          ldi    ZH, 0x00     ; 046A E0F0
          sbrc   ZL, 7        ; 046B FDE7
          ldi    ZH, 0xFF     ; 046C EFFF
          add    ZL, XL       ; 046D 0FEA
          adc    ZH, XH       ; 046E 1FFB
          add    r4, ZL       ; 046F 0E4E
          adc    r5, ZH       ; 0470 1E5F
          lds    ZL, 0x051D   ; 0471 91E0 051D
          subi   ZL, 0xFF     ; 0473 5FEF
          sts    0x051D, ZL   ; 0474 93E0 051D
          rjmp   avr0458      ; 0476 CFE1
avr0477:  movw   ZL r4        ; 0477 01F2
          call   avr25D0      ; 0478 940E 25D0
          cpi    ZL, 0xE0     ; 047A 3EE0
          ldi    XL, 0x1D     ; 047B E1AD
          cpc    ZH, XL       ; 047C 07FA
           breq  avr047F      ; 047D F009
          ret                 ; 047E 9508
avr047F:  lds    XL, 0x044B   ; 047F 91A0 044B
          lds    XH, 0x044C   ; 0481 91B0 044C
          cpi    XL, 0x0F     ; 0483 30AF
          ldi    ZL, 0x09     ; 0484 E0E9
          cpc    XH, ZL       ; 0485 07BE
           brsh  avr0499      ; 0486 F490
          adiw   XL, 0x31     ; 0487 96D1
          cpi    XL, 0x10     ; 0488 31A0
          ldi    ZL, 0x08     ; 0489 E0E8
          cpc    XH, ZL       ; 048A 07BE
           brlo  avr0499      ; 048B F068
          lds    XL, 0x044B   ; 048C 91A0 044B
          lds    XH, 0x044C   ; 048E 91B0 044C
          ldi    ZL, 0x02     ; 0490 E0E2
          call   avr25ED      ; 0491 940E 25ED
          subi   ZL, 0xA0     ; 0493 5AE0
          sbci   ZH, 0x0F     ; 0494 40FF
          cpi    ZL, 0x77     ; 0495 37E7
          ldi    XL, 0x02     ; 0496 E0A2
          cpc    ZH, XL       ; 0497 07FA
           brlo  avr049A      ; 0498 F008
avr0499:  ret                 ; 0499 9508
avr049A:  lds    XL, 0x044D   ; 049A 91A0 044D
          lds    XH, 0x044E   ; 049C 91B0 044E
          cpi    XL, 0x3B     ; 049E 33AB
          ldi    ZL, 0x75     ; 049F E7E5
          cpc    XH, ZL       ; 04A0 07BE
           brlo  avr04A6      ; 04A1 F020
          lds    XL, 0x0527   ; 04A2 91A0 0527
          cpi    XL, 0x2F     ; 04A4 32AF
           brsh  avr04A7      ; 04A5 F408
avr04A6:  ret                 ; 04A6 9508
avr04A7:  ldi    ZL, 0x01     ; 04A7 E0E1
          sts    0x051D, ZL   ; 04A8 93E0 051D
avr04AA:  lds    XL, 0x051D   ; 04AA 91A0 051D
          cpi    XL, 0x0F     ; 04AC 30AF
           brlo  avr04AF      ; 04AD F008
          rjmp   avr05F7      ; 04AE C148
avr04AF:  lds    ZL, 0x051D   ; 04AF 91E0 051D
          sts    0x051F, ZL   ; 04B1 93E0 051F
          ldi    ZL, 0xFF     ; 04B3 EFEF
          ldi    ZH, 0x01     ; 04B4 E0F1
          sub    ZL, r10      ; 04B5 19EA
          sbc    ZH, r11      ; 04B6 09FB
          sts    0x0445, ZL   ; 04B7 93E0 0445
          sts    0x0446, ZH   ; 04B9 93F0 0446
          lds    ZL, 0x007A   ; 04BB 91E0 007A
          ori    ZL, 0x40     ; 04BD 64E0
          sts    0x007A, ZL   ; 04BE 93E0 007A
avr04C0:  lds    ZL, 0x007A   ; 04C0 91E0 007A
          andi   ZL, 0x40     ; 04C2 74E0
           brne  avr04C0      ; 04C3 F7E1
          lds    XL, 0x0445   ; 04C4 91A0 0445
          lds    XH, 0x0446   ; 04C6 91B0 0446
          rcall  avr0357      ; 04C8 DE8E
          cbi    ?0x05?, 2    ; 04C9 982A
          movw   XL r10       ; 04CA 01D5
          rcall  avr0357      ; 04CB DE8B
          sbi    ?0x05?, 2    ; 04CC 9A2A
          nop                 ; 04CD 0000
          ldi    r24, 0x05    ; 04CE E085
          ldi    r25, 0x00    ; 04CF E090
avr04D0:  sbiw   r24, 0x01    ; 04D0 9701
           brne  avr04D0      ; 04D1 F7F1
avr04D2:  lds    ZL, 0x051F   ; 04D2 91E0 051F
          subi   ZL, 0x01     ; 04D4 50E1
          sts    0x051F, ZL   ; 04D5 93E0 051F
          cpi    ZL, 0x00     ; 04D7 30E0
           breq  avr04E0      ; 04D8 F039
          nop                 ; 04D9 0000
          nop                 ; 04DA 0000
          ldi    r24, 0x05    ; 04DB E085
          ldi    r25, 0x00    ; 04DC E090
avr04DD:  sbiw   r24, 0x01    ; 04DD 9701
           brne  avr04DD      ; 04DE F7F1
          rjmp   avr04D2      ; 04DF CFF2
avr04E0:  ldi    ZL, 0x00     ; 04E0 E0E0
          out    ICR1L, ZL    ; 04E1 BDE4
          out    ICR1H, ZL    ; 04E2 BDE5
          lds    ZL, 0x007A   ; 04E3 91E0 007A
          ori    ZL, 0x40     ; 04E5 64E0
          sts    0x007A, ZL   ; 04E6 93E0 007A
avr04E8:  lds    ZL, 0x007A   ; 04E8 91E0 007A
          andi   ZL, 0x40     ; 04EA 74E0
           brne  avr04E8      ; 04EB F7E1
          lds    ZL, 0x0078   ; 04EC 91E0 0078
          lds    ZH, 0x0079   ; 04EE 91F0 0079
          sts    0x0437, ZL   ; 04F0 93E0 0437
          sts    0x0438, ZH   ; 04F2 93F0 0438
          lds    ZL, 0x007A   ; 04F4 91E0 007A
          ori    ZL, 0x40     ; 04F6 64E0
          sts    0x007A, ZL   ; 04F7 93E0 007A
avr04F9:  lds    ZL, 0x007A   ; 04F9 91E0 007A
          andi   ZL, 0x40     ; 04FB 74E0
           brne  avr04F9      ; 04FC F7E1
          lds    ZL, 0x0078   ; 04FD 91E0 0078
          lds    ZH, 0x0079   ; 04FF 91F0 0079
          sts    0x0439, ZL   ; 0501 93E0 0439
          sts    0x043A, ZH   ; 0503 93F0 043A
          lds    ZL, 0x007A   ; 0505 91E0 007A
          ori    ZL, 0x40     ; 0507 64E0
          sts    0x007A, ZL   ; 0508 93E0 007A
avr050A:  lds    ZL, 0x007A   ; 050A 91E0 007A
          andi   ZL, 0x40     ; 050C 74E0
           brne  avr050A      ; 050D F7E1
          lds    ZL, 0x0078   ; 050E 91E0 0078
          lds    ZH, 0x0079   ; 0510 91F0 0079
          sts    0x043B, ZL   ; 0512 93E0 043B
          sts    0x043C, ZH   ; 0514 93F0 043C
          lds    ZL, 0x007A   ; 0516 91E0 007A
          ori    ZL, 0x40     ; 0518 64E0
          sts    0x007A, ZL   ; 0519 93E0 007A
avr051B:  lds    ZL, 0x007A   ; 051B 91E0 007A
          andi   ZL, 0x40     ; 051D 74E0
           brne  avr051B      ; 051E F7E1
          lds    ZL, 0x0078   ; 051F 91E0 0078
          lds    ZH, 0x0079   ; 0521 91F0 0079
          sts    0x043D, ZL   ; 0523 93E0 043D
          sts    0x043E, ZH   ; 0525 93F0 043E
          lds    ZL, 0x007A   ; 0527 91E0 007A
          ori    ZL, 0x40     ; 0529 64E0
          sts    0x007A, ZL   ; 052A 93E0 007A
avr052C:  lds    ZL, 0x007A   ; 052C 91E0 007A
          andi   ZL, 0x40     ; 052E 74E0
           brne  avr052C      ; 052F F7E1
          lds    ZL, 0x0078   ; 0530 91E0 0078
          lds    ZH, 0x0079   ; 0532 91F0 0079
          sts    0x043F, ZL   ; 0534 93E0 043F
          sts    0x0440, ZH   ; 0536 93F0 0440
          lds    ZL, 0x007A   ; 0538 91E0 007A
          ori    ZL, 0x40     ; 053A 64E0
          sts    0x007A, ZL   ; 053B 93E0 007A
avr053D:  lds    ZL, 0x007A   ; 053D 91E0 007A
          andi   ZL, 0x40     ; 053F 74E0
           brne  avr053D      ; 0540 F7E1
          lds    ZL, 0x0078   ; 0541 91E0 0078
          lds    ZH, 0x0079   ; 0543 91F0 0079
          sts    0x0441, ZL   ; 0545 93E0 0441
          sts    0x0442, ZH   ; 0547 93F0 0442
          lds    ZL, 0x007A   ; 0549 91E0 007A
          ori    ZL, 0x40     ; 054B 64E0
          sts    0x007A, ZL   ; 054C 93E0 007A
avr054E:  lds    ZL, 0x007A   ; 054E 91E0 007A
          andi   ZL, 0x40     ; 0550 74E0
           brne  avr054E      ; 0551 F7E1
          lds    ZL, 0x0078   ; 0552 91E0 0078
          lds    ZH, 0x0079   ; 0554 91F0 0079
          sts    0x0443, ZL   ; 0556 93E0 0443
          sts    0x0444, ZH   ; 0558 93F0 0444
          ldi    ZL, 0xA3     ; 055A EAE3
          out    ICR1L, ZL    ; 055B BDE4
          ldi    ZL, 0x02     ; 055C E0E2
          out    ICR1H, ZL    ; 055D BDE5
          lds    ZL, 0x051D   ; 055E 91E0 051D
          ldi    XL, 0x6F     ; 0560 E6AF
          ldi    XH, 0x03     ; 0561 E0B3
          ldi    ZH, 0x00     ; 0562 E0F0
          lsl    ZL           ; 0563 0FEE
          rol    ZH           ; 0564 1FFF
          add    ZL, XL       ; 0565 0FEA
          adc    ZH, XH       ; 0566 1FFB
          lds    XL, 0x0437   ; 0567 91A0 0437
          lds    XH, 0x0438   ; 0569 91B0 0438
          st     Z, XL        ; 056B 83A0
          std    Z+1, XH      ; 056C 83B1
          lds    ZL, 0x051D   ; 056D 91E0 051D
          subi   ZL, 0xF2     ; 056F 5FE2
          ldi    XL, 0x6F     ; 0570 E6AF
          ldi    XH, 0x03     ; 0571 E0B3
          ldi    ZH, 0x00     ; 0572 E0F0
          lsl    ZL           ; 0573 0FEE
          rol    ZH           ; 0574 1FFF
          add    ZL, XL       ; 0575 0FEA
          adc    ZH, XH       ; 0576 1FFB
          lds    XL, 0x0439   ; 0577 91A0 0439
          lds    XH, 0x043A   ; 0579 91B0 043A
          st     Z, XL        ; 057B 83A0
          std    Z+1, XH      ; 057C 83B1
          lds    ZL, 0x051D   ; 057D 91E0 051D
          subi   ZL, 0xE4     ; 057F 5EE4
          ldi    XL, 0x6F     ; 0580 E6AF
          ldi    XH, 0x03     ; 0581 E0B3
          ldi    ZH, 0x00     ; 0582 E0F0
          lsl    ZL           ; 0583 0FEE
          rol    ZH           ; 0584 1FFF
          add    ZL, XL       ; 0585 0FEA
          adc    ZH, XH       ; 0586 1FFB
          lds    XL, 0x043B   ; 0587 91A0 043B
          lds    XH, 0x043C   ; 0589 91B0 043C
          st     Z, XL        ; 058B 83A0
          std    Z+1, XH      ; 058C 83B1
          lds    ZL, 0x051D   ; 058D 91E0 051D
          subi   ZL, 0xD6     ; 058F 5DE6
          ldi    XL, 0x6F     ; 0590 E6AF
          ldi    XH, 0x03     ; 0591 E0B3
          ldi    ZH, 0x00     ; 0592 E0F0
          lsl    ZL           ; 0593 0FEE
          rol    ZH           ; 0594 1FFF
          add    ZL, XL       ; 0595 0FEA
          adc    ZH, XH       ; 0596 1FFB
          lds    XL, 0x043D   ; 0597 91A0 043D
          lds    XH, 0x043E   ; 0599 91B0 043E
          st     Z, XL        ; 059B 83A0
          std    Z+1, XH      ; 059C 83B1
          lds    ZL, 0x051D   ; 059D 91E0 051D
          subi   ZL, 0xC8     ; 059F 5CE8
          ldi    XL, 0x6F     ; 05A0 E6AF
          ldi    XH, 0x03     ; 05A1 E0B3
          ldi    ZH, 0x00     ; 05A2 E0F0
          lsl    ZL           ; 05A3 0FEE
          rol    ZH           ; 05A4 1FFF
          add    ZL, XL       ; 05A5 0FEA
          adc    ZH, XH       ; 05A6 1FFB
          lds    XL, 0x043F   ; 05A7 91A0 043F
          lds    XH, 0x0440   ; 05A9 91B0 0440
          st     Z, XL        ; 05AB 83A0
          std    Z+1, XH      ; 05AC 83B1
          lds    ZL, 0x051D   ; 05AD 91E0 051D
          subi   ZL, 0xBA     ; 05AF 5BEA
          ldi    XL, 0x6F     ; 05B0 E6AF
          ldi    XH, 0x03     ; 05B1 E0B3
          ldi    ZH, 0x00     ; 05B2 E0F0
          lsl    ZL           ; 05B3 0FEE
          rol    ZH           ; 05B4 1FFF
          add    ZL, XL       ; 05B5 0FEA
          adc    ZH, XH       ; 05B6 1FFB
          lds    XL, 0x0441   ; 05B7 91A0 0441
          lds    XH, 0x0442   ; 05B9 91B0 0442
          st     Z, XL        ; 05BB 83A0
          std    Z+1, XH      ; 05BC 83B1
          lds    ZL, 0x051D   ; 05BD 91E0 051D
          subi   ZL, 0xAC     ; 05BF 5AEC
          ldi    XL, 0x6F     ; 05C0 E6AF
          ldi    XH, 0x03     ; 05C1 E0B3
          ldi    ZH, 0x00     ; 05C2 E0F0
          lsl    ZL           ; 05C3 0FEE
          rol    ZH           ; 05C4 1FFF
          add    ZL, XL       ; 05C5 0FEA
          adc    ZH, XH       ; 05C6 1FFB
          lds    XL, 0x0443   ; 05C7 91A0 0443
          lds    XH, 0x0444   ; 05C9 91B0 0444
          st     Z, XL        ; 05CB 83A0
          std    Z+1, XH      ; 05CC 83B1
          lds    XL, 0x051D   ; 05CD 91A0 051D
          cpi    XL, 0x0E     ; 05CF 30AE
           brsh  avr05F1      ; 05D0 F500
          ldi    ZL, 0x0F     ; 05D1 E0EF
          sub    ZL, XL       ; 05D2 1BEA
          sts    0x051F, ZL   ; 05D3 93E0 051F
          nop                 ; 05D5 0000
          ldi    r24, 0x05    ; 05D6 E085
          ldi    r25, 0x00    ; 05D7 E090
avr05D8:  sbiw   r24, 0x01    ; 05D8 9701
           brne  avr05D8      ; 05D9 F7F1
avr05DA:  lds    ZL, 0x051F   ; 05DA 91E0 051F
          subi   ZL, 0x01     ; 05DC 50E1
          sts    0x051F, ZL   ; 05DD 93E0 051F
          cpi    ZL, 0x00     ; 05DF 30E0
           breq  avr05E8      ; 05E0 F039
          nop                 ; 05E1 0000
          nop                 ; 05E2 0000
          ldi    r24, 0x05    ; 05E3 E085
          ldi    r25, 0x00    ; 05E4 E090
avr05E5:  sbiw   r24, 0x01    ; 05E5 9701
           brne  avr05E5      ; 05E6 F7F1
          rjmp   avr05DA      ; 05E7 CFF2
avr05E8:  movw   XL r8        ; 05E8 01D4
          subi   XL, 0xD1     ; 05E9 5DA1
          sbci   XH, 0x02     ; 05EA 40B2
          call   avr0357      ; 05EB 940E 0357
          ldi    r24, 0x03    ; 05ED E083
          ldi    r25, 0x00    ; 05EE E090
avr05EF:  sbiw   r24, 0x01    ; 05EF 9701
           brne  avr05EF      ; 05F0 F7F1
avr05F1:  lds    ZL, 0x051D   ; 05F1 91E0 051D
          subi   ZL, 0xFF     ; 05F3 5FEF
          sts    0x051D, ZL   ; 05F4 93E0 051D
          rjmp   avr04AA      ; 05F6 CEB3
avr05F7:  ldi    ZL, 0x00     ; 05F7 E0E0
          sts    0x051E, ZL   ; 05F8 93E0 051E
          ldi    ZL, 0x04     ; 05FA E0E4
          sts    0x051D, ZL   ; 05FB 93E0 051D
avr05FD:  lds    XL, 0x051D   ; 05FD 91A0 051D
          cpi    XL, 0x63     ; 05FF 36A3
           brlo  avr0602      ; 0600 F008
          rjmp   avr065E      ; 0601 C05C
avr0602:  lds    ZL, 0x051D   ; 0602 91E0 051D
          subi   ZL, 0x02     ; 0604 50E2
          ldi    XL, 0x6F     ; 0605 E6AF
          ldi    XH, 0x03     ; 0606 E0B3
          ldi    ZH, 0x00     ; 0607 E0F0
          lsl    ZL           ; 0608 0FEE
          rol    ZH           ; 0609 1FFF
          add    XL, ZL       ; 060A 0FAE
          adc    XH, ZH       ; 060B 1FBF
          call   avr262E      ; 060C 940E 262E
          movw   XL ZL        ; 060E 01DF
          sbiw   ZL, 0x1F     ; 060F 977F
           brlo  avr064F      ; 0610 F1F0
          movw   ZL XL        ; 0611 01FD
          cpi    ZL, 0x90     ; 0612 39E0
          ldi    XL, 0x01     ; 0613 E0A1
          cpc    ZH, XL       ; 0614 07FA
           brsh  avr064F      ; 0615 F5C8
          lds    ZL, 0x051D   ; 0616 91E0 051D
          ldi    XL, 0x6F     ; 0618 E6AF
          ldi    XH, 0x03     ; 0619 E0B3
          ldi    ZH, 0x00     ; 061A E0F0
          lsl    ZL           ; 061B 0FEE
          rol    ZH           ; 061C 1FFF
          add    XL, ZL       ; 061D 0FAE
          adc    XH, ZH       ; 061E 1FBF
          ld     r0, X+       ; 061F 900D
          ld     r1, X        ; 0620 901C
          lds    ZL, 0x051D   ; 0621 91E0 051D
          subi   ZL, 0x01     ; 0623 50E1
          ldi    XL, 0x6F     ; 0624 E6AF
          ldi    XH, 0x03     ; 0625 E0B3
          ldi    ZH, 0x00     ; 0626 E0F0
          lsl    ZL           ; 0627 0FEE
          rol    ZH           ; 0628 1FFF
          add    XL, ZL       ; 0629 0FAE
          adc    XH, ZH       ; 062A 1FBF
          call   avr262E      ; 062B 940E 262E
          movw   XL r0        ; 062D 01D0
          sub    XL, ZL       ; 062E 1BAE
          sbc    XH, ZH       ; 062F 0BBF
          sbiw   XL, 0x0B     ; 0630 971B
           brlo  avr064F      ; 0631 F0E8
          lds    ZL, 0x051D   ; 0632 91E0 051D
          subi   ZL, 0x01     ; 0634 50E1
          ldi    XL, 0x6F     ; 0635 E6AF
          ldi    XH, 0x03     ; 0636 E0B3
          ldi    ZH, 0x00     ; 0637 E0F0
          lsl    ZL           ; 0638 0FEE
          rol    ZH           ; 0639 1FFF
          add    XL, ZL       ; 063A 0FAE
          adc    XH, ZH       ; 063B 1FBF
          ld     r0, X+       ; 063C 900D
          ld     r1, X        ; 063D 901C
          lds    ZL, 0x051D   ; 063E 91E0 051D
          subi   ZL, 0x02     ; 0640 50E2
          ldi    XL, 0x6F     ; 0641 E6AF
          ldi    XH, 0x03     ; 0642 E0B3
          ldi    ZH, 0x00     ; 0643 E0F0
          lsl    ZL           ; 0644 0FEE
          rol    ZH           ; 0645 1FFF
          add    XL, ZL       ; 0646 0FAE
          adc    XH, ZH       ; 0647 1FBF
          call   avr262E      ; 0648 940E 262E
          movw   XL r0        ; 064A 01D0
          sub    XL, ZL       ; 064B 1BAE
          sbc    XH, ZH       ; 064C 0BBF
          sbiw   XL, 0x0B     ; 064D 971B
           brsh  avr0650      ; 064E F408
avr064F:  rjmp   avr0658      ; 064F C008
avr0650:  lds    ZL, 0x051D   ; 0650 91E0 051D
          subi   ZL, 0x02     ; 0652 50E2
          sts    0x051E, ZL   ; 0653 93E0 051E
          ldi    ZL, 0x64     ; 0655 E6E4
          sts    0x051D, ZL   ; 0656 93E0 051D
avr0658:  lds    ZL, 0x051D   ; 0658 91E0 051D
          subi   ZL, 0xFF     ; 065A 5FEF
          sts    0x051D, ZL   ; 065B 93E0 051D
          rjmp   avr05FD      ; 065D CF9F
avr065E:  lds    ZL, 0x051E   ; 065E 91E0 051E
          cpi    ZL, 0x00     ; 0660 30E0
           brne  avr066F      ; 0661 F469
          ldi    ZL, 0x01     ; 0662 E0E1
          sts    0x0526, ZL   ; 0663 93E0 0526
          ldi    ZL, 0x00     ; 0665 E0E0
          st     -Y, ZL       ; 0666 93EA
          ldi    XL, 0x01     ; 0667 E0A1
          call   avr211D      ; 0668 940E 211D
          ldi    XL, 0x0C     ; 066A E0AC
          ldi    XH, 0x03     ; 066B E0B3
          call   avr2171      ; 066C 940E 2171
          rjmp   avr06FA      ; 066E C08B
avr066F:  ldi    ZL, 0x00     ; 066F E0E0
          sts    0x0526, ZL   ; 0670 93E0 0526
          lds    ZL, 0x051E   ; 0672 91E0 051E
          clr    ZH           ; 0674 27FF
          clr    r22          ; 0675 2766
          clr    r23          ; 0676 2777
          call   avr2479      ; 0677 940E 2479
          ldi    XL, 0xCD     ; 0679 ECAD
          ldi    XH, 0xCC     ; 067A ECBC
          ldi    r24, 0xCC    ; 067B EC8C
          ldi    r25, 0x3F    ; 067C E39F
          call   avr2503      ; 067D 940E 2503
          ldi    XL, 0xCD     ; 067F ECAD
          ldi    XH, 0xCC     ; 0680 ECBC
          ldi    r24, 0x6C    ; 0681 E68C
          ldi    r25, 0x40    ; 0682 E490
          call   avr24B3      ; 0683 940E 24B3
          ldi    XL, 0x29     ; 0685 E2A9
          ldi    XH, 0x05     ; 0686 E0B5
          call   avr2440      ; 0687 940E 2440
          st     X, ZL        ; 0689 93EC
          lds    ZL, 0x0540   ; 068A 91E0 0540
          cpi    ZL, 0x00     ; 068C 30E0
           brne  avr06A7      ; 068D F4C9
          ldi    ZL, 0x03     ; 068E E0E3
          st     -Y, ZL       ; 068F 93EA
          ldi    XL, 0x01     ; 0690 E0A1
          call   avr211D      ; 0691 940E 211D
          ldi    ZL, 0x42     ; 0693 E4E2
          ldi    ZH, 0x05     ; 0694 E0F5
          st     -Y, ZH       ; 0695 93FA
          st     -Y, ZL       ; 0696 93EA
          ldi    ZL, 0x1B     ; 0697 E1EB
          ldi    ZH, 0x03     ; 0698 E0F3
          st     -Y, ZH       ; 0699 93FA
          st     -Y, ZL       ; 069A 93EA
          lds    ZL, 0x0529   ; 069B 91E0 0529
          clr    ZH           ; 069D 27FF
          clr    r22          ; 069E 2766
          clr    r23          ; 069F 2777
          call   avr2636      ; 06A0 940E 2636
          ldi    r24, 0x04    ; 06A2 E084
          call   avr230C      ; 06A3 940E 230C
          adiw   YL, 0x08     ; 06A5 9628
          rjmp   avr06C5      ; 06A6 C01E
avr06A7:  ldi    ZL, 0x04     ; 06A7 E0E4
          st     -Y, ZL       ; 06A8 93EA
          ldi    XL, 0x01     ; 06A9 E0A1
          call   avr211D      ; 06AA 940E 211D
          ldi    ZL, 0x42     ; 06AC E4E2
          ldi    ZH, 0x05     ; 06AD E0F5
          st     -Y, ZH       ; 06AE 93FA
          st     -Y, ZL       ; 06AF 93EA
          ldi    ZL, 0x25     ; 06B0 E2E5
          ldi    ZH, 0x03     ; 06B1 E0F3
          st     -Y, ZH       ; 06B2 93FA
          st     -Y, ZL       ; 06B3 93EA
          lds    ZL, 0x0529   ; 06B4 91E0 0529
          clr    ZH           ; 06B6 27FF
          clr    r22          ; 06B7 2766
          clr    r23          ; 06B8 2777
          call   avr2636      ; 06B9 940E 2636
          lds    ZL, 0x0540   ; 06BB 91E0 0540
          call   avr25DA      ; 06BD 940E 25DA
          call   avr2636      ; 06BF 940E 2636
          ldi    r24, 0x08    ; 06C1 E088
          call   avr230C      ; 06C2 940E 230C
          adiw   YL, 0x0C     ; 06C4 962C
avr06C5:  ldi    XL, 0x42     ; 06C5 E4A2
          ldi    XH, 0x05     ; 06C6 E0B5
          call   avr2162      ; 06C7 940E 2162
          clr    r12          ; 06C9 24CC
          clr    r13          ; 06CA 24DD
          ldi    ZL, 0x01     ; 06CB E0E1
          sts    0x051D, ZL   ; 06CC 93E0 051D
avr06CE:  lds    XL, 0x051D   ; 06CE 91A0 051D
          cpi    XL, 0x65     ; 06D0 36A5
           brsh  avr06E5      ; 06D1 F498
          lds    ZL, 0x051D   ; 06D2 91E0 051D
          ldi    XL, 0x4F     ; 06D4 E4AF
          ldi    XH, 0x04     ; 06D5 E0B4
          ldi    ZH, 0x00     ; 06D6 E0F0
          lsl    ZL           ; 06D7 0FEE
          rol    ZH           ; 06D8 1FFF
          add    XL, ZL       ; 06D9 0FAE
          adc    XH, ZH       ; 06DA 1FBF
          ldi    ZL, 0x00     ; 06DB E0E0
          ldi    ZH, 0x00     ; 06DC E0F0
          st     X+, ZL       ; 06DD 93ED
          st     X, ZH        ; 06DE 93FC
          lds    ZL, 0x051D   ; 06DF 91E0 051D
          subi   ZL, 0xFF     ; 06E1 5FEF
          sts    0x051D, ZL   ; 06E2 93E0 051D
          rjmp   avr06CE      ; 06E4 CFE9
avr06E5:  ldi    ZL, 0x00     ; 06E5 E0E0
          sts    0x0528, ZL   ; 06E6 93E0 0528
          sts    0x0522, ZL   ; 06E8 93E0 0522
          sts    0x052A, ZL   ; 06EA 93E0 052A
          ldi    XL, 0x0F     ; 06EC E0AF
          ldi    XH, 0x00     ; 06ED E0B0
          call   avr2651      ; 06EE 940E 2651
          lds    XL, 0x0525   ; 06F0 91A0 0525
          cp     ZL, XL       ; 06F2 17EA
           breq  avr06FA      ; 06F3 F031
          lds    ZL, 0x0525   ; 06F4 91E0 0525
          ldi    XL, 0x0F     ; 06F6 E0AF
          ldi    XH, 0x00     ; 06F7 E0B0
          call   avr2665      ; 06F8 940E 2665
avr06FA:  ldi    XL, 0x8A     ; 06FA E8AA
          ldi    XH, 0x02     ; 06FB E0B2
          call   avr23F2      ; 06FC 940E 23F2
          call   avr212E      ; 06FE 940E 212E
          rcall  avr03D2      ; 0700 DCD1
          ret                 ; 0701 9508
avr0702:  ldi    ZL, 0x00     ; 0702 E0E0
          st     -Y, ZL       ; 0703 93EA
          ldi    XL, 0x01     ; 0704 E0A1
          call   avr211D      ; 0705 940E 211D
          ldi    ZL, 0x00     ; 0707 E0E0
          sts    0x051D, ZL   ; 0708 93E0 051D
avr070A:  lds    XL, 0x051D   ; 070A 91A0 051D
          cpi    XL, 0x10     ; 070C 31A0
           brlo  avr070F      ; 070D F008
          rjmp   avr0759      ; 070E C04A
avr070F:  ldi    ZL, 0x00     ; 070F E0E0
          sts    0x0529, ZL   ; 0710 93E0 0529
          ldi    XL, 0xFA     ; 0712 EFAA
          ldi    XH, 0x00     ; 0713 E0B0
          call   avr23F2      ; 0714 940E 23F2
avr0716:  sbis   ?0x03?, 5    ; 0716 9B1D
          rjmp   avr075B      ; 0717 C043
          sbic   ?0x06?, 2    ; 0718 9932
          rjmp   avr071D      ; 0719 C003
          ldi    ZL, 0x04     ; 071A E0E4
          sts    0x0529, ZL   ; 071B 93E0 0529
avr071D:  sbic   ?0x06?, 3    ; 071D 9933
          rjmp   avr0722      ; 071E C003
          ldi    ZL, 0x03     ; 071F E0E3
          sts    0x0529, ZL   ; 0720 93E0 0529
avr0722:  sbic   ?0x06?, 4    ; 0722 9934
          rjmp   avr0727      ; 0723 C003
          ldi    ZL, 0x02     ; 0724 E0E2
          sts    0x0529, ZL   ; 0725 93E0 0529
avr0727:  sbic   ?0x06?, 5    ; 0727 9935
          rjmp   avr072C      ; 0728 C003
          ldi    ZL, 0x01     ; 0729 E0E1
          sts    0x0529, ZL   ; 072A 93E0 0529
avr072C:  lds    ZL, 0x0529   ; 072C 91E0 0529
          cpi    ZL, 0x00     ; 072E 30E0
           breq  avr074F      ; 072F F0F9
          lds    ZL, 0x051D   ; 0730 91E0 051D
          ldi    ZH, 0x00     ; 0732 E0F0
          subi   ZL, 0xD3     ; 0733 5DE3
          sbci   ZH, 0xFA     ; 0734 4FFA
          lds    XL, 0x0529   ; 0735 91A0 0529
          st     Z, XL        ; 0737 83A0
          ldi    ZL, 0x42     ; 0738 E4E2
          ldi    ZH, 0x05     ; 0739 E0F5
          st     -Y, ZH       ; 073A 93FA
          st     -Y, ZL       ; 073B 93EA
          ldi    ZL, 0xCB     ; 073C ECEB
          ldi    ZH, 0x02     ; 073D E0F2
          st     -Y, ZH       ; 073E 93FA
          st     -Y, ZL       ; 073F 93EA
          lds    ZL, 0x0529   ; 0740 91E0 0529
          clr    ZH           ; 0742 27FF
          clr    r22          ; 0743 2766
          clr    r23          ; 0744 2777
          call   avr2636      ; 0745 940E 2636
          ldi    r24, 0x04    ; 0747 E084
          call   avr230C      ; 0748 940E 230C
          adiw   YL, 0x08     ; 074A 9628
          ldi    XL, 0x42     ; 074B E4A2
          ldi    XH, 0x05     ; 074C E0B5
          call   avr2162      ; 074D 940E 2162
avr074F:  lds    ZL, 0x0529   ; 074F 91E0 0529
          cpi    ZL, 0x00     ; 0751 30E0
           breq  avr0716      ; 0752 F219
          lds    ZL, 0x051D   ; 0753 91E0 051D
          subi   ZL, 0xFF     ; 0755 5FEF
          sts    0x051D, ZL   ; 0756 93E0 051D
          rjmp   avr070A      ; 0758 CFB1
avr0759:  sbic   ?0x03?, 5    ; 0759 991D
          rjmp   avr0759      ; 075A CFFE
avr075B:  lds    ZL, 0x051D   ; 075B 91E0 051D
          sts    0x0529, ZL   ; 075D 93E0 0529
          sts    0x051D, ZL   ; 075F 93E0 051D
avr0761:  lds    XL, 0x051D   ; 0761 91A0 051D
          cpi    XL, 0x10     ; 0763 31A0
           brsh  avr0772      ; 0764 F468
          lds    ZL, 0x051D   ; 0765 91E0 051D
          ldi    ZH, 0x00     ; 0767 E0F0
          subi   ZL, 0xD3     ; 0768 5DE3
          sbci   ZH, 0xFA     ; 0769 4FFA
          ldi    XL, 0x00     ; 076A E0A0
          st     Z, XL        ; 076B 83A0
          lds    ZL, 0x051D   ; 076C 91E0 051D
          subi   ZL, 0xFF     ; 076E 5FEF
          sts    0x051D, ZL   ; 076F 93E0 051D
          rjmp   avr0761      ; 0771 CFEF
avr0772:  ret                 ; 0772 9508
avr0773:  ldi    ZL, 0x00     ; 0773 E0E0
          sts    0x051D, ZL   ; 0774 93E0 051D
avr0776:  lds    XL, 0x051D   ; 0776 91A0 051D
          cpi    XL, 0x10     ; 0778 31A0
           brsh  avr078E      ; 0779 F4A0
          ldi    XH, 0x00     ; 077A E0B0
          subi   XL, 0xF0     ; 077B 5FA0
          sbci   XH, 0xFF     ; 077C 4FBF
          call   avr2651      ; 077D 940E 2651
          mov    XL, ZL       ; 077F 2FAE
          lds    ZL, 0x051D   ; 0780 91E0 051D
          ldi    ZH, 0x00     ; 0782 E0F0
          subi   ZL, 0xD3     ; 0783 5DE3
          sbci   ZH, 0xFA     ; 0784 4FFA
          ld     ZL, Z        ; 0785 81E0
          cp     ZL, XL       ; 0786 17EA
           brne  avr078E      ; 0787 F431
          lds    ZL, 0x051D   ; 0788 91E0 051D
          subi   ZL, 0xFF     ; 078A 5FEF
          sts    0x051D, ZL   ; 078B 93E0 051D
          rjmp   avr0776      ; 078D CFE8
avr078E:  lds    XL, 0x051D   ; 078E 91A0 051D
          cpi    XL, 0x10     ; 0790 31A0
           brne  avr0794      ; 0791 F411
          ldi    ZL, 0x01     ; 0792 E0E1
          rjmp   avr0795      ; 0793 C001
avr0794:  ldi    ZL, 0x00     ; 0794 E0E0
avr0795:  ret                 ; 0795 9508
avr0796:  st     -Y, XH       ; 0796 93BA
          st     -Y, XL       ; 0797 93AA
          st     -Y, r17      ; 0798 931A
          st     -Y, r16      ; 0799 930A
          ldd    ZL, Y+2      ; 079A 81EA
          lsl    ZL           ; 079B 0FEE
          lsl    ZL           ; 079C 0FEE
          lsl    ZL           ; 079D 0FEE
          ori    ZL, 0x40     ; 079E 64E0
          mov    r16, ZL      ; 079F 2F0E
          ldi    r17, 0x00    ; 07A0 E010
avr07A1:  cpi    r17, 0x08    ; 07A1 3018
           brsh  avr07B0      ; 07A2 F468
          st     -Y, r16      ; 07A3 930A
          inc    r16          ; 07A4 9503
          ldd    ZL, Y+5      ; 07A5 81ED
          ldd    ZH, Y+6      ; 07A6 81FE
          adiw   ZL, 0x01     ; 07A7 9631
          std    Y+5, ZL      ; 07A8 83ED
          std    Y+6, ZH      ; 07A9 83FE
          sbiw   ZL, 0x01     ; 07AA 9731
          lpm    XL, Z        ; 07AB 91A4
          call   avr2115      ; 07AC 940E 2115
          subi   r17, 0xFF    ; 07AE 5F1F
          rjmp   avr07A1      ; 07AF CFF1
avr07B0:  ldd    r17, Y+1     ; 07B0 8119
          ld     r16, Y       ; 07B1 8108
          adiw   YL, 0x06     ; 07B2 9626
          ret                 ; 07B3 9508
avr07B4:  sbiw   YL, 0x30     ; 07B4 97E0
          ldi    r24, 0x18    ; 07B5 E188
          ldi    XL, 0x18     ; 07B6 E1A8
          ldi    XH, 0x00     ; 07B7 E0B0
          ldi    ZL, 0x44     ; 07B8 E4E4
          ldi    ZH, 0x01     ; 07B9 E0F1
          call   avr268A      ; 07BA 940E 268A
          call   avr267E      ; 07BC 940E 267E
          ldi    r16, 0x01    ; 07BE E001
          ldi    r19, 0x00    ; 07BF E030
          ldi    r18, 0x00    ; 07C0 E020
          std    Y+4, r6      ; 07C1 826C
          std    Y+5, r7      ; 07C2 827D
          movw   ZL YL        ; 07C3 01FE
          adiw   ZL, 0x06     ; 07C4 9636
          st     Z, r10       ; 07C5 82A0
          std    Z+1, r11     ; 07C6 82B1
          lds    ZL, 0x0540   ; 07C7 91E0 0540
          ldi    ZH, 0x00     ; 07C9 E0F0
          sbrc   ZL, 7        ; 07CA FDE7
          ldi    ZH, 0xFF     ; 07CB EFFF
          std    Y+8, ZL      ; 07CC 87E8
          std    Y+9, ZH      ; 07CD 87F9
          lds    ZL, 0x0554   ; 07CE 91E0 0554
          ldi    ZH, 0x00     ; 07D0 E0F0
          sbrc   ZL, 7        ; 07D1 FDE7
          ldi    ZH, 0xFF     ; 07D2 EFFF
          std    Y+10, ZL     ; 07D3 87EA
          std    Y+11, ZH     ; 07D4 87FB
          lds    ZL, 0x0555   ; 07D5 91E0 0555
          ldi    ZH, 0x00     ; 07D7 E0F0
          sbrc   ZL, 7        ; 07D8 FDE7
          ldi    ZH, 0xFF     ; 07D9 EFFF
          std    Y+12, ZL     ; 07DA 87EC
          std    Y+13, ZH     ; 07DB 87FD
          lds    ZL, 0x0556   ; 07DC 91E0 0556
          ldi    ZH, 0x00     ; 07DE E0F0
          sbrc   ZL, 7        ; 07DF FDE7
          ldi    ZH, 0xFF     ; 07E0 EFFF
          std    Y+14, ZL     ; 07E1 87EE
          std    Y+15, ZH     ; 07E2 87FF
          lds    ZL, 0x0541   ; 07E3 91E0 0541
          ldi    ZH, 0x00     ; 07E5 E0F0
          sbrc   ZL, 7        ; 07E6 FDE7
          ldi    ZH, 0xFF     ; 07E7 EFFF
          std    Y+16, ZL     ; 07E8 8BE8
          std    Y+17, ZH     ; 07E9 8BF9
          lds    ZL, 0x053D   ; 07EA 91E0 053D
          ldi    ZH, 0x00     ; 07EC E0F0
          sbrc   ZL, 7        ; 07ED FDE7
          ldi    ZH, 0xFF     ; 07EE EFFF
          std    Y+18, ZL     ; 07EF 8BEA
          std    Y+19, ZH     ; 07F0 8BFB
          lds    ZL, 0x053F   ; 07F1 91E0 053F
          ldi    ZH, 0x00     ; 07F3 E0F0
          sbrc   ZL, 7        ; 07F4 FDE7
          ldi    ZH, 0xFF     ; 07F5 EFFF
          std    Y+20, ZL     ; 07F6 8BEC
          std    Y+21, ZH     ; 07F7 8BFD
          lds    ZL, 0x053E   ; 07F8 91E0 053E
          ldi    ZH, 0x00     ; 07FA E0F0
          sbrc   ZL, 7        ; 07FB FDE7
          ldi    ZH, 0xFF     ; 07FC EFFF
          std    Y+22, ZL     ; 07FD 8BEE
          std    Y+23, ZH     ; 07FE 8BFF
          lds    ZL, 0x0553   ; 07FF 91E0 0553
          ldi    ZH, 0x00     ; 0801 E0F0
          sbrc   ZL, 7        ; 0802 FDE7
          ldi    ZH, 0xFF     ; 0803 EFFF
          std    Y+24, ZL     ; 0804 8FE8
          std    Y+25, ZH     ; 0805 8FF9
          ldi    XL, 0x10     ; 0806 E1A0
          ldi    XH, 0x00     ; 0807 E0B0
          call   avr2651      ; 0808 940E 2651
          cpi    ZL, 0x01     ; 080A 30E1
           brlo  avr080E      ; 080B F010
          cpi    ZL, 0x05     ; 080C 30E5
           brlo  avr080F      ; 080D F008
avr080E:  rjmp   avr0812      ; 080E C003
avr080F:  ldi    ZL, 0x01     ; 080F E0E1
          ldi    ZH, 0x00     ; 0810 E0F0
          rjmp   avr0814      ; 0811 C002
avr0812:  ldi    ZL, 0x00     ; 0812 E0E0
          ldi    ZH, 0x00     ; 0813 E0F0
avr0814:  std    Y+26, ZL     ; 0814 8FEA
          std    Y+27, ZH     ; 0815 8FFB
          lds    ZL, 0x053E   ; 0816 91E0 053E
          cpi    ZL, 0x00     ; 0818 30E0
           breq  avr0820      ; 0819 F031
          ldi    ZL, 0x00     ; 081A E0E0
          sts    0x00B0, ZL   ; 081B 93E0 00B0
          sts    0x00B1, ZL   ; 081D 93E0 00B1
          rjmp   avr0829      ; 081F C009
avr0820:  lds    ZL, 0x053D   ; 0820 91E0 053D
          cpi    ZL, 0x00     ; 0822 30E0
           breq  avr0829      ; 0823 F029
          ldi    XL, 0x0E     ; 0824 E0AE
          muls   ZL, XL       ; 0825 02EA
          movw   ZL r0        ; 0826 01F0
          subi   ZL, 0x8E     ; 0827 58EE
          out    ?0x27?, ZL   ; 0828 BDE7
avr0829:  call   avr212E      ; 0829 940E 212E
          clr    r4           ; 082B 2444
          clr    r5           ; 082C 2455
          ldi    ZL, 0x01     ; 082D E0E1
          sts    0x051D, ZL   ; 082E 93E0 051D
avr0830:  lds    XL, 0x051D   ; 0830 91A0 051D
          cpi    XL, 0x11     ; 0832 31A1
           brsh  avr084F      ; 0833 F4D8
          lds    ZL, 0x051D   ; 0834 91E0 051D
          ldi    ZH, 0x00     ; 0836 E0F0
          movw   r0 ZL        ; 0837 010F
          subi   ZL, 0xA9     ; 0838 5AE9
          sbci   ZH, 0xFA     ; 0839 4FFA
          ld     XL, Z        ; 083A 81A0
          ldi    XH, 0x00     ; 083B E0B0
          sbrc   XL, 7        ; 083C FDA7
          ldi    XH, 0xFF     ; 083D EFBF
          movw   ZL r0        ; 083E 01F0
          subi   ZL, 0x98     ; 083F 59E8
          sbci   ZH, 0xFA     ; 0840 4FFA
          ld     ZL, Z        ; 0841 81E0
          ldi    ZH, 0x00     ; 0842 E0F0
          sbrc   ZL, 7        ; 0843 FDE7
          ldi    ZH, 0xFF     ; 0844 EFFF
          add    ZL, XL       ; 0845 0FEA
          adc    ZH, XH       ; 0846 1FFB
          add    r4, ZL       ; 0847 0E4E
          adc    r5, ZH       ; 0848 1E5F
          lds    ZL, 0x051D   ; 0849 91E0 051D
          subi   ZL, 0xFF     ; 084B 5FEF
          sts    0x051D, ZL   ; 084C 93E0 051D
          rjmp   avr0830      ; 084E CFE1
avr084F:  movw   ZL r4        ; 084F 01F2
          ldi    XL, 0x03     ; 0850 E0A3
          ldi    XH, 0x00     ; 0851 E0B0
          call   avr25E5      ; 0852 940E 25E5
          cpi    ZL, 0x68     ; 0854 36E8
          ldi    XL, 0x16     ; 0855 E1A6
          cpc    ZH, XL       ; 0856 07FA
           breq  avr0859      ; 0857 F009
avr0858:  rjmp   $            ; 0858 CFFF
avr0859:  ldi    XL, 0x04     ; 0859 E0A4
          ldi    XH, 0x00     ; 085A E0B0
          call   avr264D      ; 085B 940E 264D
          movw   r22 ZL       ; 085D 01BF
          movw   r0 ZL        ; 085E 010F
          adiw   ZL, 0x31     ; 085F 96F1
          cpi    ZL, 0x11     ; 0860 31E1
          ldi    XL, 0x08     ; 0861 E0A8
          cpc    ZH, XL       ; 0862 07FA
           brlo  avr0874      ; 0863 F080
          movw   ZL r0        ; 0864 01F0
          subi   ZL, 0xD0     ; 0865 5DE0
          sbci   ZH, 0x07     ; 0866 40F7
          cpi    ZL, 0x3C     ; 0867 33EC
          ldi    XL, 0x01     ; 0868 E0A1
          cpc    ZH, XL       ; 0869 07FA
           brsh  avr0874      ; 086A F448
          movw   XL r22       ; 086B 01DB
          lds    ZL, 0x044B   ; 086C 91E0 044B
          lds    ZH, 0x044C   ; 086E 91F0 044C
          sub    XL, ZL       ; 0870 1BAE
          sbc    XH, ZH       ; 0871 0BBF
          sbiw   XL, 0x01     ; 0872 9711
           breq  avr0875      ; 0873 F009
avr0874:  rjmp   $            ; 0874 CFFF
avr0875:  lds    XL, 0x044D   ; 0875 91A0 044D
          lds    XH, 0x044E   ; 0877 91B0 044E
          cpi    XL, 0x18     ; 0879 31A8
          ldi    ZL, 0x79     ; 087A E7E9
          cpc    XH, ZL       ; 087B 07BE
           brlo  avr0881      ; 087C F020
          lds    XL, 0x0527   ; 087D 91A0 0527
          cpi    XL, 0x28     ; 087F 32A8
           brsh  avr0882      ; 0880 F408
avr0881:  rjmp   $            ; 0881 CFFF
avr0882:  lds    ZL, 0x0519   ; 0882 91E0 0519
          lds    ZH, 0x051A   ; 0884 91F0 051A
          lds    XL, 0x044B   ; 0886 91A0 044B
          lds    XH, 0x044C   ; 0888 91B0 044C
          cp     ZL, XL       ; 088A 17EA
          cpc    ZH, XH       ; 088B 07FB
           breq  avr088E      ; 088C F009
          rjmp   avr0EBD      ; 088D C62F
avr088E:  ldi    ZL, 0x68     ; 088E E6E8
          ldi    ZH, 0x00     ; 088F E0F0
          st     -Y, ZH       ; 0890 93FA
          st     -Y, ZL       ; 0891 93EA
          ldi    XL, 0x00     ; 0892 E0A0
          ldi    XH, 0x00     ; 0893 E0B0
          rcall  avr0796      ; 0894 DF01
avr0895:  sbic   ?0x06?, 2    ; 0895 9932
          rjmp   avr08A7      ; 0896 C010
          lds    XL, 0x0520   ; 0897 91A0 0520
          cpi    XL, 0x0B     ; 0899 30AB
           brsh  avr08A2      ; 089A F438
          lds    ZL, 0x0520   ; 089B 91E0 0520
          subi   ZL, 0xFF     ; 089D 5FEF
          sts    0x0520, ZL   ; 089E 93E0 0520
          ldi    ZL, 0x01     ; 08A0 E0E1
          rjmp   avr08A5      ; 08A1 C003
avr08A2:  ldi    ZL, 0x00     ; 08A2 E0E0
          sts    0x0520, ZL   ; 08A3 93E0 0520
avr08A5:  sts    0x0521, ZL   ; 08A5 93E0 0521
avr08A7:  sbic   ?0x06?, 4    ; 08A7 9934
          rjmp   avr08BA      ; 08A8 C011
          lds    XL, 0x0520   ; 08A9 91A0 0520
          cpi    XL, 0x01     ; 08AB 30A1
           brlo  avr08B4      ; 08AC F038
          lds    ZL, 0x0520   ; 08AD 91E0 0520
          subi   ZL, 0x01     ; 08AF 50E1
          sts    0x0520, ZL   ; 08B0 93E0 0520
          ldi    ZL, 0x00     ; 08B2 E0E0
          rjmp   avr08B8      ; 08B3 C004
avr08B4:  ldi    ZL, 0x0B     ; 08B4 E0EB
          sts    0x0520, ZL   ; 08B5 93E0 0520
          ldi    ZL, 0x01     ; 08B7 E0E1
avr08B8:  sts    0x0521, ZL   ; 08B8 93E0 0521
avr08BA:  sbis   ?0x06?, 2    ; 08BA 9B32
          rjmp   avr08C1      ; 08BB C005
          sbis   ?0x06?, 4    ; 08BC 9B34
          rjmp   avr08C1      ; 08BD C003
          cpi    r16, 0x00    ; 08BE 3000
           brne  avr08C1      ; 08BF F409
          rjmp   avr097B      ; 08C0 C0BA
avr08C1:  ldi    ZL, 0x00     ; 08C1 E0E0
          st     -Y, ZL       ; 08C2 93EA
          lds    XL, 0x0521   ; 08C3 91A0 0521
          call   avr211D      ; 08C5 940E 211D
          ldi    XL, 0x00     ; 08C7 E0A0
          call   avr2142      ; 08C8 940E 2142
          ldi    ZL, 0x00     ; 08CA E0E0
          st     -Y, ZL       ; 08CB 93EA
          lds    XL, 0x0521   ; 08CC 91A0 0521
          ldi    ZL, 0x01     ; 08CE E0E1
          sub    ZL, XL       ; 08CF 1BEA
          mov    XL, ZL       ; 08D0 2FAE
          call   avr211D      ; 08D1 940E 211D
          ldi    XL, 0xDD     ; 08D3 EDAD
          ldi    XH, 0x02     ; 08D4 E0B2
          call   avr2171      ; 08D5 940E 2171
          ldi    ZL, 0x00     ; 08D7 E0E0
          sts    0x051D, ZL   ; 08D8 93E0 051D
avr08DA:  lds    XL, 0x051D   ; 08DA 91A0 051D
          cpi    XL, 0x02     ; 08DC 30A2
           brlo  avr08DF      ; 08DD F008
          rjmp   avr097B      ; 08DE C09C
avr08DF:  lds    ZL, 0x0520   ; 08DF 91E0 0520
          add    ZL, XL       ; 08E1 0FEA
          lds    XL, 0x0521   ; 08E2 91A0 0521
          sub    ZL, XL       ; 08E4 1BEA
          sts    0x0529, ZL   ; 08E5 93E0 0529
          ldi    ZL, 0x01     ; 08E7 E0E1
          st     -Y, ZL       ; 08E8 93EA
          lds    XL, 0x051D   ; 08E9 91A0 051D
          call   avr211D      ; 08EB 940E 211D
          lds    ZL, 0x0529   ; 08ED 91E0 0529
          ldi    ZH, 0x00     ; 08EF E0F0
          movw   XL YL        ; 08F0 01DE
          adiw   XL, 0x1C     ; 08F1 965C
          lsl    ZL           ; 08F2 0FEE
          rol    ZH           ; 08F3 1FFF
          add    XL, ZL       ; 08F4 0FAE
          adc    XH, ZH       ; 08F5 1FBF
          call   avr262E      ; 08F6 940E 262E
          movw   XL ZL        ; 08F8 01DF
          call   avr2171      ; 08F9 940E 2171
          ldi    ZL, 0x0D     ; 08FB E0ED
          st     -Y, ZL       ; 08FC 93EA
          lds    XL, 0x051D   ; 08FD 91A0 051D
          call   avr211D      ; 08FF 940E 211D
          lds    XL, 0x0529   ; 0901 91A0 0529
          cpi    XL, 0x04     ; 0903 30A4
           breq  avr090D      ; 0904 F041
          cpi    XL, 0x06     ; 0905 30A6
           breq  avr090D      ; 0906 F031
          cpi    XL, 0x07     ; 0907 30A7
           breq  avr090D      ; 0908 F021
          cpi    XL, 0x09     ; 0909 30A9
           breq  avr090D      ; 090A F011
          cpi    XL, 0x0B     ; 090B 30AB
           brne  avr091A      ; 090C F469
avr090D:  lds    ZL, 0x0529   ; 090D 91E0 0529
          ldi    ZH, 0x00     ; 090F E0F0
          movw   XL YL        ; 0910 01DE
          adiw   XL, 0x04     ; 0911 9614
          lsl    ZL           ; 0912 0FEE
          rol    ZH           ; 0913 1FFF
          add    XL, ZL       ; 0914 0FAE
          adc    XH, ZH       ; 0915 1FBF
          call   avr262E      ; 0916 940E 262E
          sbiw   ZL, 0x00     ; 0918 9730
           breq  avr091B      ; 0919 F009
avr091A:  rjmp   avr0920      ; 091A C005
avr091B:  ldi    XL, 0xEE     ; 091B EEAE
          ldi    XH, 0x03     ; 091C E0B3
          call   avr2171      ; 091D 940E 2171
          rjmp   avr0975      ; 091F C055
avr0920:  lds    XL, 0x0529   ; 0920 91A0 0529
          cpi    XL, 0x02     ; 0922 30A2
           brne  avr0931      ; 0923 F469
          lds    ZL, 0x0529   ; 0924 91E0 0529
          ldi    ZH, 0x00     ; 0926 E0F0
          movw   XL YL        ; 0927 01DE
          adiw   XL, 0x04     ; 0928 9614
          lsl    ZL           ; 0929 0FEE
          rol    ZH           ; 092A 1FFF
          add    XL, ZL       ; 092B 0FAE
          adc    XH, ZH       ; 092C 1FBF
          call   avr262E      ; 092D 940E 262E
          sbiw   ZL, 0x00     ; 092F 9730
           breq  avr0932      ; 0930 F009
avr0931:  rjmp   avr0937      ; 0931 C005
avr0932:  ldi    XL, 0xF2     ; 0932 EFA2
          ldi    XH, 0x03     ; 0933 E0B3
          call   avr2171      ; 0934 940E 2171
          rjmp   avr0975      ; 0936 C03E
avr0937:  lds    XL, 0x0529   ; 0937 91A0 0529
          cpi    XL, 0x0B     ; 0939 30AB
           brne  avr0948      ; 093A F469
          lds    ZL, 0x0529   ; 093B 91E0 0529
          ldi    ZH, 0x00     ; 093D E0F0
          movw   XL YL        ; 093E 01DE
          adiw   XL, 0x04     ; 093F 9614
          lsl    ZL           ; 0940 0FEE
          rol    ZH           ; 0941 1FFF
          add    XL, ZL       ; 0942 0FAE
          adc    XH, ZH       ; 0943 1FBF
          call   avr262E      ; 0944 940E 262E
          sbiw   ZL, 0x00     ; 0946 9730
           brne  avr0949      ; 0947 F409
avr0948:  rjmp   avr094E      ; 0948 C005
avr0949:  ldi    XL, 0xF6     ; 0949 EFA6
          ldi    XH, 0x03     ; 094A E0B3
          call   avr2171      ; 094B 940E 2171
          rjmp   avr0975      ; 094D C027
avr094E:  lds    XL, 0x0529   ; 094E 91A0 0529
          cpi    XL, 0x02     ; 0950 30A2
           brne  avr0956      ; 0951 F421
          ldi    XL, 0xFA     ; 0952 EFAA
          ldi    XH, 0x03     ; 0953 E0B3
          call   avr2171      ; 0954 940E 2171
avr0956:  ldi    ZL, 0x42     ; 0956 E4E2
          ldi    ZH, 0x05     ; 0957 E0F5
          st     -Y, ZH       ; 0958 93FA
          st     -Y, ZL       ; 0959 93EA
          ldi    ZL, 0xCB     ; 095A ECEB
          ldi    ZH, 0x02     ; 095B E0F2
          st     -Y, ZH       ; 095C 93FA
          st     -Y, ZL       ; 095D 93EA
          lds    ZL, 0x0529   ; 095E 91E0 0529
          ldi    ZH, 0x00     ; 0960 E0F0
          movw   XL YL        ; 0961 01DE
          adiw   XL, 0x08     ; 0962 9618
          lsl    ZL           ; 0963 0FEE
          rol    ZH           ; 0964 1FFF
          add    XL, ZL       ; 0965 0FAE
          adc    XH, ZH       ; 0966 1FBF
          call   avr262E      ; 0967 940E 262E
          clr    r22          ; 0969 2766
          clr    r23          ; 096A 2777
          call   avr2636      ; 096B 940E 2636
          ldi    r24, 0x04    ; 096D E084
          call   avr230C      ; 096E 940E 230C
          adiw   YL, 0x08     ; 0970 9628
          ldi    XL, 0x42     ; 0971 E4A2
          ldi    XH, 0x05     ; 0972 E0B5
          call   avr2162      ; 0973 940E 2162
avr0975:  lds    ZL, 0x051D   ; 0975 91E0 051D
          subi   ZL, 0xFF     ; 0977 5FEF
          sts    0x051D, ZL   ; 0978 93E0 051D
          rjmp   avr08DA      ; 097A CF5F
avr097B:  sbis   ?0x06?, 5    ; 097B 9B35
          rjmp   avr097F      ; 097C C002
          sbic   ?0x06?, 3    ; 097D 9933
          rjmp   avr0CE9      ; 097E C36A
avr097F:  ldi    ZL, 0x0D     ; 097F E0ED
          st     -Y, ZL       ; 0980 93EA
          lds    XL, 0x0521   ; 0981 91A0 0521
          call   avr211D      ; 0983 940E 211D
          sbic   ?0x06?, 5    ; 0985 9935
          rjmp   avr0989      ; 0986 C002
          ldi    ZL, 0xFF     ; 0987 EFEF
          rjmp   avr098A      ; 0988 C001
avr0989:  ldi    ZL, 0x01     ; 0989 E0E1
avr098A:  mov    r17, ZL      ; 098A 2F1E
          lds    ZL, 0x0520   ; 098B 91E0 0520
          cpi    ZL, 0x00     ; 098D 30E0
           brne  avr09C8      ; 098E F5C9
          mov    ZL, r17      ; 098F 2FE1
          ldi    ZH, 0x00     ; 0990 E0F0
          sbrc   ZL, 7        ; 0991 FDE7
          ldi    ZH, 0xFF     ; 0992 EFFF
          add    r6, ZL       ; 0993 0E6E
          adc    r7, ZH       ; 0994 1E7F
          ldi    ZL, 0x23     ; 0995 E2E3
          ldi    ZH, 0x00     ; 0996 E0F0
          cp     r6, ZL       ; 0997 166E
          cpc    r7, ZH       ; 0998 067F
           brlo  avr099F      ; 0999 F028
          ldi    ZL, 0xE7     ; 099A EEE7
          ldi    ZH, 0x03     ; 099B E0F3
          cp     ZL, r6       ; 099C 15E6
          cpc    ZH, r7       ; 099D 05F7
           brsh  avr09A7      ; 099E F440
avr099F:  mov    ZL, r17      ; 099F 2FE1
          movw   XL r6        ; 09A0 01D3
          ldi    ZH, 0x00     ; 09A1 E0F0
          sbrc   ZL, 7        ; 09A2 FDE7
          ldi    ZH, 0xFF     ; 09A3 EFFF
          sub    XL, ZL       ; 09A4 1BAE
          sbc    XH, ZH       ; 09A5 0BBF
          movw   r6 XL        ; 09A6 013D
avr09A7:  ldi    ZL, 0x42     ; 09A7 E4E2
          ldi    ZH, 0x05     ; 09A8 E0F5
          st     -Y, ZH       ; 09A9 93FA
          st     -Y, ZL       ; 09AA 93EA
          ldi    ZL, 0xCB     ; 09AB ECEB
          ldi    ZH, 0x02     ; 09AC E0F2
          st     -Y, ZH       ; 09AD 93FA
          st     -Y, ZL       ; 09AE 93EA
          movw   ZL r6        ; 09AF 01F3
          clr    r22          ; 09B0 2766
          clr    r23          ; 09B1 2777
          call   avr2636      ; 09B2 940E 2636
          ldi    r24, 0x04    ; 09B4 E084
          call   avr230C      ; 09B5 940E 230C
          adiw   YL, 0x08     ; 09B7 9628
          ldi    XL, 0x42     ; 09B8 E4A2
          ldi    XH, 0x05     ; 09B9 E0B5
          call   avr2162      ; 09BA 940E 2162
          ldi    ZL, 0x64     ; 09BC E6E4
          ldi    ZH, 0x00     ; 09BD E0F0
          cp     r6, ZL       ; 09BE 166E
          cpc    r7, ZH       ; 09BF 067F
           brsh  avr09C5      ; 09C0 F420
          ldi    XL, 0xDD     ; 09C1 EDAD
          ldi    XH, 0x02     ; 09C2 E0B2
          call   avr2171      ; 09C3 940E 2171
avr09C5:  std    Y+4, r6      ; 09C5 826C
          std    Y+5, r7      ; 09C6 827D
          rjmp   avr0CE9      ; 09C7 C321
avr09C8:  cpi    ZL, 0x01     ; 09C8 30E1
           brne  avr0A00      ; 09C9 F5B1
          ldi    XL, 0x05     ; 09CA E0A5
          muls   r17, XL      ; 09CB 021A
          movw   ZL r0        ; 09CC 01F0
          ldi    ZH, 0x00     ; 09CD E0F0
          sbrc   ZL, 7        ; 09CE FDE7
          ldi    ZH, 0xFF     ; 09CF EFFF
          add    r10, ZL      ; 09D0 0EAE
          adc    r11, ZH      ; 09D1 1EBF
          ldi    ZL, 0x64     ; 09D2 E6E4
          ldi    ZH, 0x00     ; 09D3 E0F0
          cp     r10, ZL      ; 09D4 16AE
          cpc    r11, ZH      ; 09D5 06BF
           brlo  avr09DC      ; 09D6 F028
          ldi    ZL, 0xF4     ; 09D7 EFE4
          ldi    ZH, 0x01     ; 09D8 E0F1
          cp     ZL, r10      ; 09D9 15EA
          cpc    ZH, r11      ; 09DA 05FB
           brsh  avr09E6      ; 09DB F450
avr09DC:  ldi    XL, 0x05     ; 09DC E0A5
          muls   r17, XL      ; 09DD 021A
          movw   ZL r0        ; 09DE 01F0
          movw   XL r10       ; 09DF 01D5
          ldi    ZH, 0x00     ; 09E0 E0F0
          sbrc   ZL, 7        ; 09E1 FDE7
          ldi    ZH, 0xFF     ; 09E2 EFFF
          sub    XL, ZL       ; 09E3 1BAE
          sbc    XH, ZH       ; 09E4 0BBF
          movw   r10 XL       ; 09E5 015D
avr09E6:  ldi    ZL, 0x42     ; 09E6 E4E2
          ldi    ZH, 0x05     ; 09E7 E0F5
          st     -Y, ZH       ; 09E8 93FA
          st     -Y, ZL       ; 09E9 93EA
          ldi    ZL, 0xCB     ; 09EA ECEB
          ldi    ZH, 0x02     ; 09EB E0F2
          st     -Y, ZH       ; 09EC 93FA
          st     -Y, ZL       ; 09ED 93EA
          movw   ZL r10       ; 09EE 01F5
          clr    r22          ; 09EF 2766
          clr    r23          ; 09F0 2777
          call   avr2636      ; 09F1 940E 2636
          ldi    r24, 0x04    ; 09F3 E084
          call   avr230C      ; 09F4 940E 230C
          adiw   YL, 0x08     ; 09F6 9628
          ldi    XL, 0x42     ; 09F7 E4A2
          ldi    XH, 0x05     ; 09F8 E0B5
          call   avr2162      ; 09F9 940E 2162
          movw   ZL YL        ; 09FB 01FE
          adiw   ZL, 0x06     ; 09FC 9636
          st     Z, r10       ; 09FD 82A0
          std    Z+1, r11     ; 09FE 82B1
          rjmp   avr0CE9      ; 09FF C2E9
avr0A00:  cpi    ZL, 0x02     ; 0A00 30E2
           breq  avr0A03      ; 0A01 F009
          rjmp   avr0A4A      ; 0A02 C047
avr0A03:  mov    ZL, r17      ; 0A03 2FE1
          lsl    ZL           ; 0A04 0FEE
          lds    XL, 0x0540   ; 0A05 91A0 0540
          add    ZL, XL       ; 0A07 0FEA
          sts    0x0540, ZL   ; 0A08 93E0 0540
          lds    XL, 0x0540   ; 0A0A 91A0 0540
          cpi    XL, 0x00     ; 0A0C 30A0
           brlt  avr0A16      ; 0A0D F044
          cpi    XL, 0x63     ; 0A0E 36A3
           brge  avr0A16      ; 0A0F F434
          ldi    ZL, 0x6E     ; 0A10 E6EE
          sub    ZL, XL       ; 0A11 1BEA
          lds    XL, 0x0554   ; 0A12 91A0 0554
          cp     ZL, XL       ; 0A14 17EA
           brge  avr0A1D      ; 0A15 F43C
avr0A16:  mov    ZL, r17      ; 0A16 2FE1
          lsl    ZL           ; 0A17 0FEE
          lds    XL, 0x0540   ; 0A18 91A0 0540
          sub    XL, ZL       ; 0A1A 1BAE
          sts    0x0540, XL   ; 0A1B 93A0 0540
avr0A1D:  lds    ZL, 0x0540   ; 0A1D 91E0 0540
          cpi    ZL, 0x00     ; 0A1F 30E0
           brne  avr0A24      ; 0A20 F419
          ldi    XL, 0xF2     ; 0A21 EFA2
          ldi    XH, 0x03     ; 0A22 E0B3
          rjmp   avr0A40      ; 0A23 C01C
avr0A24:  ldi    ZL, 0x42     ; 0A24 E4E2
          ldi    ZH, 0x05     ; 0A25 E0F5
          st     -Y, ZH       ; 0A26 93FA
          st     -Y, ZL       ; 0A27 93EA
          ldi    ZL, 0xFC     ; 0A28 EFEC
          ldi    ZH, 0x03     ; 0A29 E0F3
          st     -Y, ZH       ; 0A2A 93FA
          st     -Y, ZL       ; 0A2B 93EA
          lds    ZL, 0x0540   ; 0A2C 91E0 0540
          call   avr25DA      ; 0A2E 940E 25DA
          call   avr2636      ; 0A30 940E 2636
          ldi    r24, 0x04    ; 0A32 E084
          call   avr230C      ; 0A33 940E 230C
          adiw   YL, 0x08     ; 0A35 9628
          ldi    XL, 0x42     ; 0A36 E4A2
          ldi    XH, 0x05     ; 0A37 E0B5
          call   avr2162      ; 0A38 940E 2162
          lds    XL, 0x0540   ; 0A3A 91A0 0540
          cpi    XL, 0x0A     ; 0A3C 30AA
           brge  avr0A42      ; 0A3D F424
          ldi    XL, 0xDD     ; 0A3E EDAD
          ldi    XH, 0x02     ; 0A3F E0B2
avr0A40:  call   avr2171      ; 0A40 940E 2171
avr0A42:  lds    ZL, 0x0540   ; 0A42 91E0 0540
          ldi    ZH, 0x00     ; 0A44 E0F0
          sbrc   ZL, 7        ; 0A45 FDE7
          ldi    ZH, 0xFF     ; 0A46 EFFF
          std    Y+8, ZL      ; 0A47 87E8
          std    Y+9, ZH      ; 0A48 87F9
          rjmp   avr0CE9      ; 0A49 C29F
avr0A4A:  cpi    ZL, 0x03     ; 0A4A 30E3
           brne  avr0A86      ; 0A4B F5D1
          mov    ZL, r17      ; 0A4C 2FE1
          lsl    ZL           ; 0A4D 0FEE
          lds    XL, 0x0554   ; 0A4E 91A0 0554
          add    ZL, XL       ; 0A50 0FEA
          sts    0x0554, ZL   ; 0A51 93E0 0554
          lds    XL, 0x0554   ; 0A53 91A0 0554
          cpi    XL, 0x0A     ; 0A55 30AA
           brlt  avr0A61      ; 0A56 F054
          cpi    XL, 0x63     ; 0A57 36A3
           brge  avr0A61      ; 0A58 F444
          lds    XL, 0x0540   ; 0A59 91A0 0540
          ldi    ZL, 0x6E     ; 0A5B E6EE
          sub    ZL, XL       ; 0A5C 1BEA
          lds    XL, 0x0554   ; 0A5D 91A0 0554
          cp     ZL, XL       ; 0A5F 17EA
           brge  avr0A68      ; 0A60 F43C
avr0A61:  mov    ZL, r17      ; 0A61 2FE1
          lsl    ZL           ; 0A62 0FEE
          lds    XL, 0x0554   ; 0A63 91A0 0554
          sub    XL, ZL       ; 0A65 1BAE
          sts    0x0554, XL   ; 0A66 93A0 0554
avr0A68:  ldi    ZL, 0x42     ; 0A68 E4E2
          ldi    ZH, 0x05     ; 0A69 E0F5
          st     -Y, ZH       ; 0A6A 93FA
          st     -Y, ZL       ; 0A6B 93EA
          ldi    ZL, 0xCB     ; 0A6C ECEB
          ldi    ZH, 0x02     ; 0A6D E0F2
          st     -Y, ZH       ; 0A6E 93FA
          st     -Y, ZL       ; 0A6F 93EA
          lds    ZL, 0x0554   ; 0A70 91E0 0554
          call   avr25DA      ; 0A72 940E 25DA
          call   avr2636      ; 0A74 940E 2636
          ldi    r24, 0x04    ; 0A76 E084
          call   avr230C      ; 0A77 940E 230C
          adiw   YL, 0x08     ; 0A79 9628
          ldi    XL, 0x42     ; 0A7A E4A2
          ldi    XH, 0x05     ; 0A7B E0B5
          call   avr2162      ; 0A7C 940E 2162
          lds    ZL, 0x0554   ; 0A7E 91E0 0554
          ldi    ZH, 0x00     ; 0A80 E0F0
          sbrc   ZL, 7        ; 0A81 FDE7
          ldi    ZH, 0xFF     ; 0A82 EFFF
          std    Y+10, ZL     ; 0A83 87EA
          std    Y+11, ZH     ; 0A84 87FB
          rjmp   avr0CE9      ; 0A85 C263
avr0A86:  cpi    ZL, 0x04     ; 0A86 30E4
           breq  avr0A89      ; 0A87 F009
          rjmp   avr0AC7      ; 0A88 C03E
avr0A89:  mov    ZL, r17      ; 0A89 2FE1
          lds    XL, 0x0555   ; 0A8A 91A0 0555
          add    ZL, XL       ; 0A8C 0FEA
          sts    0x0555, ZL   ; 0A8D 93E0 0555
          lds    XL, 0x0555   ; 0A8F 91A0 0555
          cpi    XL, 0x00     ; 0A91 30A0
           brlt  avr0A95      ; 0A92 F014
          cpi    XL, 0x0B     ; 0A93 30AB
           brlt  avr0A9A      ; 0A94 F02C
avr0A95:  lds    ZL, 0x0555   ; 0A95 91E0 0555
          sub    ZL, r17      ; 0A97 1BE1
          sts    0x0555, ZL   ; 0A98 93E0 0555
avr0A9A:  lds    ZL, 0x0555   ; 0A9A 91E0 0555
          cpi    ZL, 0x00     ; 0A9C 30E0
           brne  avr0AA1      ; 0A9D F419
          ldi    XL, 0xEE     ; 0A9E EEAE
          ldi    XH, 0x03     ; 0A9F E0B3
          rjmp   avr0ABD      ; 0AA0 C01C
avr0AA1:  ldi    ZL, 0x42     ; 0AA1 E4E2
          ldi    ZH, 0x05     ; 0AA2 E0F5
          st     -Y, ZH       ; 0AA3 93FA
          st     -Y, ZL       ; 0AA4 93EA
          ldi    ZL, 0x00     ; 0AA5 E0E0
          ldi    ZH, 0x04     ; 0AA6 E0F4
          st     -Y, ZH       ; 0AA7 93FA
          st     -Y, ZL       ; 0AA8 93EA
          lds    ZL, 0x0555   ; 0AA9 91E0 0555
          call   avr25DA      ; 0AAB 940E 25DA
          call   avr2636      ; 0AAD 940E 2636
          ldi    r24, 0x04    ; 0AAF E084
          call   avr230C      ; 0AB0 940E 230C
          adiw   YL, 0x08     ; 0AB2 9628
          ldi    XL, 0x42     ; 0AB3 E4A2
          ldi    XH, 0x05     ; 0AB4 E0B5
          call   avr2162      ; 0AB5 940E 2162
          lds    XL, 0x0555   ; 0AB7 91A0 0555
          cpi    XL, 0x0A     ; 0AB9 30AA
           brge  avr0ABF      ; 0ABA F424
          ldi    XL, 0xDD     ; 0ABB EDAD
          ldi    XH, 0x02     ; 0ABC E0B2
avr0ABD:  call   avr2171      ; 0ABD 940E 2171
avr0ABF:  lds    ZL, 0x0555   ; 0ABF 91E0 0555
          ldi    ZH, 0x00     ; 0AC1 E0F0
          sbrc   ZL, 7        ; 0AC2 FDE7
          ldi    ZH, 0xFF     ; 0AC3 EFFF
          std    Y+12, ZL     ; 0AC4 87EC
          std    Y+13, ZH     ; 0AC5 87FD
          rjmp   avr0CE9      ; 0AC6 C222
avr0AC7:  cpi    ZL, 0x05     ; 0AC7 30E5
           brne  avr0B00      ; 0AC8 F5B9
          mov    ZL, r17      ; 0AC9 2FE1
          lds    XL, 0x0556   ; 0ACA 91A0 0556
          add    ZL, XL       ; 0ACC 0FEA
          sts    0x0556, ZL   ; 0ACD 93E0 0556
          lds    XL, 0x0556   ; 0ACF 91A0 0556
          cpi    XL, 0x01     ; 0AD1 30A1
           brlt  avr0AD5      ; 0AD2 F014
          cpi    XL, 0x0B     ; 0AD3 30AB
           brlt  avr0ADA      ; 0AD4 F02C
avr0AD5:  lds    ZL, 0x0556   ; 0AD5 91E0 0556
          sub    ZL, r17      ; 0AD7 1BE1
          sts    0x0556, ZL   ; 0AD8 93E0 0556
avr0ADA:  ldi    ZL, 0x42     ; 0ADA E4E2
          ldi    ZH, 0x05     ; 0ADB E0F5
          st     -Y, ZH       ; 0ADC 93FA
          st     -Y, ZL       ; 0ADD 93EA
          ldi    ZL, 0xCB     ; 0ADE ECEB
          ldi    ZH, 0x02     ; 0ADF E0F2
          st     -Y, ZH       ; 0AE0 93FA
          st     -Y, ZL       ; 0AE1 93EA
          lds    ZL, 0x0556   ; 0AE2 91E0 0556
          call   avr25DA      ; 0AE4 940E 25DA
          call   avr2636      ; 0AE6 940E 2636
          ldi    r24, 0x04    ; 0AE8 E084
          call   avr230C      ; 0AE9 940E 230C
          adiw   YL, 0x08     ; 0AEB 9628
          ldi    XL, 0x42     ; 0AEC E4A2
          ldi    XH, 0x05     ; 0AED E0B5
          call   avr2162      ; 0AEE 940E 2162
          lds    XL, 0x0556   ; 0AF0 91A0 0556
          cpi    XL, 0x0A     ; 0AF2 30AA
           brge  avr0AF8      ; 0AF3 F424
          ldi    XL, 0xDD     ; 0AF4 EDAD
          ldi    XH, 0x02     ; 0AF5 E0B2
          call   avr2171      ; 0AF6 940E 2171
avr0AF8:  lds    ZL, 0x0556   ; 0AF8 91E0 0556
          ldi    ZH, 0x00     ; 0AFA E0F0
          sbrc   ZL, 7        ; 0AFB FDE7
          ldi    ZH, 0xFF     ; 0AFC EFFF
          std    Y+14, ZL     ; 0AFD 87EE
          std    Y+15, ZH     ; 0AFE 87FF
          rjmp   avr0CE9      ; 0AFF C1E9
avr0B00:  cpi    ZL, 0x06     ; 0B00 30E6
           breq  avr0B03      ; 0B01 F009
          rjmp   avr0B41      ; 0B02 C03E
avr0B03:  mov    ZL, r17      ; 0B03 2FE1
          lds    XL, 0x0541   ; 0B04 91A0 0541
          add    ZL, XL       ; 0B06 0FEA
          sts    0x0541, ZL   ; 0B07 93E0 0541
          lds    XL, 0x0541   ; 0B09 91A0 0541
          cpi    XL, 0x00     ; 0B0B 30A0
           brlt  avr0B0F      ; 0B0C F014
          cpi    XL, 0x1F     ; 0B0D 31AF
           brlt  avr0B14      ; 0B0E F02C
avr0B0F:  lds    ZL, 0x0541   ; 0B0F 91E0 0541
          sub    ZL, r17      ; 0B11 1BE1
          sts    0x0541, ZL   ; 0B12 93E0 0541
avr0B14:  lds    ZL, 0x0541   ; 0B14 91E0 0541
          cpi    ZL, 0x00     ; 0B16 30E0
           brne  avr0B1B      ; 0B17 F419
          ldi    XL, 0xEE     ; 0B18 EEAE
          ldi    XH, 0x03     ; 0B19 E0B3
          rjmp   avr0B37      ; 0B1A C01C
avr0B1B:  ldi    ZL, 0x42     ; 0B1B E4E2
          ldi    ZH, 0x05     ; 0B1C E0F5
          st     -Y, ZH       ; 0B1D 93FA
          st     -Y, ZL       ; 0B1E 93EA
          ldi    ZL, 0x00     ; 0B1F E0E0
          ldi    ZH, 0x04     ; 0B20 E0F4
          st     -Y, ZH       ; 0B21 93FA
          st     -Y, ZL       ; 0B22 93EA
          lds    ZL, 0x0541   ; 0B23 91E0 0541
          call   avr25DA      ; 0B25 940E 25DA
          call   avr2636      ; 0B27 940E 2636
          ldi    r24, 0x04    ; 0B29 E084
          call   avr230C      ; 0B2A 940E 230C
          adiw   YL, 0x08     ; 0B2C 9628
          ldi    XL, 0x42     ; 0B2D E4A2
          ldi    XH, 0x05     ; 0B2E E0B5
          call   avr2162      ; 0B2F 940E 2162
          lds    XL, 0x0541   ; 0B31 91A0 0541
          cpi    XL, 0x0A     ; 0B33 30AA
           brge  avr0B39      ; 0B34 F424
          ldi    XL, 0xDD     ; 0B35 EDAD
          ldi    XH, 0x02     ; 0B36 E0B2
avr0B37:  call   avr2171      ; 0B37 940E 2171
avr0B39:  lds    ZL, 0x0541   ; 0B39 91E0 0541
          ldi    ZH, 0x00     ; 0B3B E0F0
          sbrc   ZL, 7        ; 0B3C FDE7
          ldi    ZH, 0xFF     ; 0B3D EFFF
          std    Y+16, ZL     ; 0B3E 8BE8
          std    Y+17, ZH     ; 0B3F 8BF9
          rjmp   avr0CE9      ; 0B40 C1A8
avr0B41:  cpi    ZL, 0x07     ; 0B41 30E7
           breq  avr0B44      ; 0B42 F009
          rjmp   avr0B8F      ; 0B43 C04B
avr0B44:  mov    ZL, r17      ; 0B44 2FE1
          lds    XL, 0x053D   ; 0B45 91A0 053D
          add    ZL, XL       ; 0B47 0FEA
          sts    0x053D, ZL   ; 0B48 93E0 053D
          lds    XL, 0x053D   ; 0B4A 91A0 053D
          cpi    XL, 0x00     ; 0B4C 30A0
           brlt  avr0B50      ; 0B4D F014
          cpi    XL, 0x0B     ; 0B4E 30AB
           brlt  avr0B55      ; 0B4F F02C
avr0B50:  lds    ZL, 0x053D   ; 0B50 91E0 053D
          sub    ZL, r17      ; 0B52 1BE1
          sts    0x053D, ZL   ; 0B53 93E0 053D
avr0B55:  lds    XL, 0x053D   ; 0B55 91A0 053D
          cpi    XL, 0x01     ; 0B57 30A1
           brlt  avr0B60      ; 0B58 F03C
          lds    ZL, 0x053D   ; 0B59 91E0 053D
          ldi    XL, 0x0E     ; 0B5B E0AE
          muls   ZL, XL       ; 0B5C 02EA
          movw   ZL r0        ; 0B5D 01F0
          subi   ZL, 0x8E     ; 0B5E 58EE
          rjmp   avr0B61      ; 0B5F C001
avr0B60:  ldi    ZL, 0x00     ; 0B60 E0E0
avr0B61:  out    ?0x27?, ZL   ; 0B61 BDE7
          lds    ZL, 0x053D   ; 0B62 91E0 053D
          cpi    ZL, 0x00     ; 0B64 30E0
           brne  avr0B69      ; 0B65 F419
          ldi    XL, 0xEE     ; 0B66 EEAE
          ldi    XH, 0x03     ; 0B67 E0B3
          rjmp   avr0B85      ; 0B68 C01C
avr0B69:  ldi    ZL, 0x42     ; 0B69 E4E2
          ldi    ZH, 0x05     ; 0B6A E0F5
          st     -Y, ZH       ; 0B6B 93FA
          st     -Y, ZL       ; 0B6C 93EA
          ldi    ZL, 0x00     ; 0B6D E0E0
          ldi    ZH, 0x04     ; 0B6E E0F4
          st     -Y, ZH       ; 0B6F 93FA
          st     -Y, ZL       ; 0B70 93EA
          lds    ZL, 0x053D   ; 0B71 91E0 053D
          call   avr25DA      ; 0B73 940E 25DA
          call   avr2636      ; 0B75 940E 2636
          ldi    r24, 0x04    ; 0B77 E084
          call   avr230C      ; 0B78 940E 230C
          adiw   YL, 0x08     ; 0B7A 9628
          ldi    XL, 0x42     ; 0B7B E4A2
          ldi    XH, 0x05     ; 0B7C E0B5
          call   avr2162      ; 0B7D 940E 2162
          lds    XL, 0x053D   ; 0B7F 91A0 053D
          cpi    XL, 0x0A     ; 0B81 30AA
           brge  avr0B87      ; 0B82 F424
          ldi    XL, 0xDD     ; 0B83 EDAD
          ldi    XH, 0x02     ; 0B84 E0B2
avr0B85:  call   avr2171      ; 0B85 940E 2171
avr0B87:  lds    ZL, 0x053D   ; 0B87 91E0 053D
          ldi    ZH, 0x00     ; 0B89 E0F0
          sbrc   ZL, 7        ; 0B8A FDE7
          ldi    ZH, 0xFF     ; 0B8B EFFF
          std    Y+18, ZL     ; 0B8C 8BEA
          std    Y+19, ZH     ; 0B8D 8BFB
          rjmp   avr0CE9      ; 0B8E C15A
avr0B8F:  cpi    ZL, 0x08     ; 0B8F 30E8
           brne  avr0BC4      ; 0B90 F599
          mov    ZL, r17      ; 0B91 2FE1
          lds    XL, 0x053F   ; 0B92 91A0 053F
          add    ZL, XL       ; 0B94 0FEA
          sts    0x053F, ZL   ; 0B95 93E0 053F
          lds    XL, 0x053F   ; 0B97 91A0 053F
          cpi    XL, 0x00     ; 0B99 30A0
           brlt  avr0B9D      ; 0B9A F014
          cpi    XL, 0x33     ; 0B9B 33A3
           brlt  avr0BA2      ; 0B9C F02C
avr0B9D:  lds    ZL, 0x053F   ; 0B9D 91E0 053F
          sub    ZL, r17      ; 0B9F 1BE1
          sts    0x053F, ZL   ; 0BA0 93E0 053F
avr0BA2:  lds    ZL, 0x053F   ; 0BA2 91E0 053F
          lsl    ZL           ; 0BA4 0FEE
          out    OCR1BL, ZL   ; 0BA5 BDE8
          ldi    ZL, 0x42     ; 0BA6 E4E2
          ldi    ZH, 0x05     ; 0BA7 E0F5
          st     -Y, ZH       ; 0BA8 93FA
          st     -Y, ZL       ; 0BA9 93EA
          ldi    ZL, 0x00     ; 0BAA E0E0
          ldi    ZH, 0x04     ; 0BAB E0F4
          st     -Y, ZH       ; 0BAC 93FA
          st     -Y, ZL       ; 0BAD 93EA
          lds    ZL, 0x053F   ; 0BAE 91E0 053F
          call   avr25DA      ; 0BB0 940E 25DA
          call   avr2636      ; 0BB2 940E 2636
          ldi    r24, 0x04    ; 0BB4 E084
          call   avr230C      ; 0BB5 940E 230C
          adiw   YL, 0x08     ; 0BB7 9628
          ldi    XL, 0x42     ; 0BB8 E4A2
          ldi    XH, 0x05     ; 0BB9 E0B5
          call   avr2162      ; 0BBA 940E 2162
          lds    ZL, 0x053F   ; 0BBC 91E0 053F
          ldi    ZH, 0x00     ; 0BBE E0F0
          sbrc   ZL, 7        ; 0BBF FDE7
          ldi    ZH, 0xFF     ; 0BC0 EFFF
          std    Y+20, ZL     ; 0BC1 8BEC
          std    Y+21, ZH     ; 0BC2 8BFD
          rjmp   avr0CE9      ; 0BC3 C125
avr0BC4:  cpi    ZL, 0x09     ; 0BC4 30E9
           breq  avr0BC7      ; 0BC5 F009
          rjmp   avr0C05      ; 0BC6 C03E
avr0BC7:  mov    ZL, r17      ; 0BC7 2FE1
          lds    XL, 0x053E   ; 0BC8 91A0 053E
          add    ZL, XL       ; 0BCA 0FEA
          sts    0x053E, ZL   ; 0BCB 93E0 053E
          lds    XL, 0x053E   ; 0BCD 91A0 053E
          cpi    XL, 0x00     ; 0BCF 30A0
           brlt  avr0BD3      ; 0BD0 F014
          cpi    XL, 0x0B     ; 0BD1 30AB
           brlt  avr0BD8      ; 0BD2 F02C
avr0BD3:  lds    ZL, 0x053E   ; 0BD3 91E0 053E
          sub    ZL, r17      ; 0BD5 1BE1
          sts    0x053E, ZL   ; 0BD6 93E0 053E
avr0BD8:  lds    ZL, 0x053E   ; 0BD8 91E0 053E
          cpi    ZL, 0x00     ; 0BDA 30E0
           brne  avr0BDF      ; 0BDB F419
          ldi    XL, 0xEE     ; 0BDC EEAE
          ldi    XH, 0x03     ; 0BDD E0B3
          rjmp   avr0BFB      ; 0BDE C01C
avr0BDF:  ldi    ZL, 0x42     ; 0BDF E4E2
          ldi    ZH, 0x05     ; 0BE0 E0F5
          st     -Y, ZH       ; 0BE1 93FA
          st     -Y, ZL       ; 0BE2 93EA
          ldi    ZL, 0x00     ; 0BE3 E0E0
          ldi    ZH, 0x04     ; 0BE4 E0F4
          st     -Y, ZH       ; 0BE5 93FA
          st     -Y, ZL       ; 0BE6 93EA
          lds    ZL, 0x053E   ; 0BE7 91E0 053E
          call   avr25DA      ; 0BE9 940E 25DA
          call   avr2636      ; 0BEB 940E 2636
          ldi    r24, 0x04    ; 0BED E084
          call   avr230C      ; 0BEE 940E 230C
          adiw   YL, 0x08     ; 0BF0 9628
          ldi    XL, 0x42     ; 0BF1 E4A2
          ldi    XH, 0x05     ; 0BF2 E0B5
          call   avr2162      ; 0BF3 940E 2162
          lds    XL, 0x053E   ; 0BF5 91A0 053E
          cpi    XL, 0x0A     ; 0BF7 30AA
           brge  avr0BFD      ; 0BF8 F424
          ldi    XL, 0xDD     ; 0BF9 EDAD
          ldi    XH, 0x02     ; 0BFA E0B2
avr0BFB:  call   avr2171      ; 0BFB 940E 2171
avr0BFD:  lds    ZL, 0x053E   ; 0BFD 91E0 053E
          ldi    ZH, 0x00     ; 0BFF E0F0
          sbrc   ZL, 7        ; 0C00 FDE7
          ldi    ZH, 0xFF     ; 0C01 EFFF
          std    Y+22, ZL     ; 0C02 8BEE
          std    Y+23, ZH     ; 0C03 8BFF
          rjmp   avr0CE9      ; 0C04 C0E4
avr0C05:  cpi    ZL, 0x0A     ; 0C05 30EA
           brne  avr0C36      ; 0C06 F579
          mov    ZL, r17      ; 0C07 2FE1
          lds    XL, 0x0553   ; 0C08 91A0 0553
          add    ZL, XL       ; 0C0A 0FEA
          sts    0x0553, ZL   ; 0C0B 93E0 0553
          lds    XL, 0x0553   ; 0C0D 91A0 0553
          cpi    XL, 0x01     ; 0C0F 30A1
           brlt  avr0C13      ; 0C10 F014
          cpi    XL, 0x09     ; 0C11 30A9
           brlt  avr0C18      ; 0C12 F02C
avr0C13:  lds    ZL, 0x0553   ; 0C13 91E0 0553
          sub    ZL, r17      ; 0C15 1BE1
          sts    0x0553, ZL   ; 0C16 93E0 0553
avr0C18:  ldi    ZL, 0x42     ; 0C18 E4E2
          ldi    ZH, 0x05     ; 0C19 E0F5
          st     -Y, ZH       ; 0C1A 93FA
          st     -Y, ZL       ; 0C1B 93EA
          ldi    ZL, 0xCB     ; 0C1C ECEB
          ldi    ZH, 0x02     ; 0C1D E0F2
          st     -Y, ZH       ; 0C1E 93FA
          st     -Y, ZL       ; 0C1F 93EA
          lds    ZL, 0x0553   ; 0C20 91E0 0553
          call   avr25DA      ; 0C22 940E 25DA
          call   avr2636      ; 0C24 940E 2636
          ldi    r24, 0x04    ; 0C26 E084
          call   avr230C      ; 0C27 940E 230C
          adiw   YL, 0x08     ; 0C29 9628
          ldi    XL, 0x42     ; 0C2A E4A2
          ldi    XH, 0x05     ; 0C2B E0B5
          call   avr2162      ; 0C2C 940E 2162
          lds    ZL, 0x0553   ; 0C2E 91E0 0553
          ldi    ZH, 0x00     ; 0C30 E0F0
          sbrc   ZL, 7        ; 0C31 FDE7
          ldi    ZH, 0xFF     ; 0C32 EFFF
          std    Y+24, ZL     ; 0C33 8FE8
          std    Y+25, ZH     ; 0C34 8FF9
          rjmp   avr0CE9      ; 0C35 C0B3
avr0C36:  cpi    ZL, 0x0B     ; 0C36 30EB
           breq  avr0C39      ; 0C37 F009
          rjmp   avr0CE9      ; 0C38 C0B0
avr0C39:  ldd    ZL, Y+26     ; 0C39 8DEA
          ldd    ZH, Y+27     ; 0C3A 8DFB
          sbiw   ZL, 0x00     ; 0C3B 9730
           breq  avr0C53      ; 0C3C F0B1
          call   avr212E      ; 0C3D 940E 212E
          ldi    XL, 0x04     ; 0C3F E0A4
          ldi    XH, 0x04     ; 0C40 E0B4
          call   avr2171      ; 0C41 940E 2171
          rcall  avr0702      ; 0C43 DABE
          rcall  avr0773      ; 0C44 DB2E
          cpi    ZL, 0x00     ; 0C45 30E0
           brne  avr0C53      ; 0C46 F461
avr0C47:  ldi    r16, 0x01    ; 0C47 E001
          call   avr212E      ; 0C48 940E 212E
          ldi    XL, 0x14     ; 0C4A E1A4
          ldi    XH, 0x04     ; 0C4B E0B4
          call   avr2171      ; 0C4C 940E 2171
          ldi    XL, 0xDC     ; 0C4E EDAC
          ldi    XH, 0x05     ; 0C4F E0B5
          call   avr23F2      ; 0C50 940E 23F2
          rjmp   avr0895      ; 0C52 CC42
avr0C53:  call   avr212E      ; 0C53 940E 212E
          ldi    XL, 0x25     ; 0C55 E2A5
          ldi    XH, 0x04     ; 0C56 E0B4
          call   avr2171      ; 0C57 940E 2171
          rcall  avr0702      ; 0C59 DAA8
          ldi    ZL, 0x00     ; 0C5A E0E0
          sts    0x051D, ZL   ; 0C5B 93E0 051D
avr0C5D:  lds    XL, 0x051D   ; 0C5D 91A0 051D
          cpi    XL, 0x10     ; 0C5F 31A0
           brsh  avr0C79      ; 0C60 F4C0
          lds    ZL, 0x051D   ; 0C61 91E0 051D
          ldi    XL, 0x6F     ; 0C63 E6AF
          ldi    XH, 0x03     ; 0C64 E0B3
          ldi    ZH, 0x00     ; 0C65 E0F0
          lsl    ZL           ; 0C66 0FEE
          rol    ZH           ; 0C67 1FFF
          add    XL, ZL       ; 0C68 0FAE
          adc    XH, ZH       ; 0C69 1FBF
          lds    ZL, 0x051D   ; 0C6A 91E0 051D
          ldi    ZH, 0x00     ; 0C6C E0F0
          subi   ZL, 0xD3     ; 0C6D 5DE3
          sbci   ZH, 0xFA     ; 0C6E 4FFA
          ld     ZL, Z        ; 0C6F 81E0
          ldi    ZH, 0x00     ; 0C70 E0F0
          st     X+, ZL       ; 0C71 93ED
          st     X, ZH        ; 0C72 93FC
          lds    ZL, 0x051D   ; 0C73 91E0 051D
          subi   ZL, 0xFF     ; 0C75 5FEF
          sts    0x051D, ZL   ; 0C76 93E0 051D
          rjmp   avr0C5D      ; 0C78 CFE4
avr0C79:  call   avr212E      ; 0C79 940E 212E
          ldi    XL, 0x35     ; 0C7B E3A5
          ldi    XH, 0x04     ; 0C7C E0B4
          call   avr2171      ; 0C7D 940E 2171
          rcall  avr0702      ; 0C7F DA82
          ldi    ZL, 0x00     ; 0C80 E0E0
          sts    0x051D, ZL   ; 0C81 93E0 051D
avr0C83:  lds    XL, 0x051D   ; 0C83 91A0 051D
          cpi    XL, 0x10     ; 0C85 31A0
           brsh  avr0CA3      ; 0C86 F4E0
          lds    ZL, 0x051D   ; 0C87 91E0 051D
          ldi    ZH, 0x00     ; 0C89 E0F0
          subi   ZL, 0xD3     ; 0C8A 5DE3
          sbci   ZH, 0xFA     ; 0C8B 4FFA
          ld     r0, Z        ; 0C8C 8000
          lds    ZL, 0x051D   ; 0C8D 91E0 051D
          ldi    XL, 0x6F     ; 0C8F E6AF
          ldi    XH, 0x03     ; 0C90 E0B3
          ldi    ZH, 0x00     ; 0C91 E0F0
          lsl    ZL           ; 0C92 0FEE
          rol    ZH           ; 0C93 1FFF
          add    XL, ZL       ; 0C94 0FAE
          adc    XH, ZH       ; 0C95 1FBF
          call   avr262E      ; 0C96 940E 262E
          mov    XL, r0       ; 0C98 2DA0
          ldi    XH, 0x00     ; 0C99 E0B0
          cp     ZL, XL       ; 0C9A 17EA
          cpc    ZH, XH       ; 0C9B 07FB
           brne  avr0CA3      ; 0C9C F431
          lds    ZL, 0x051D   ; 0C9D 91E0 051D
          subi   ZL, 0xFF     ; 0C9F 5FEF
          sts    0x051D, ZL   ; 0CA0 93E0 051D
          rjmp   avr0C83      ; 0CA2 CFE0
avr0CA3:  lds    XL, 0x051D   ; 0CA3 91A0 051D
          cpi    XL, 0x10     ; 0CA5 31A0
           breq  avr0CA8      ; 0CA6 F009
          rjmp   avr0C47      ; 0CA7 CF9F
avr0CA8:  ldi    ZL, 0x00     ; 0CA8 E0E0
          sts    0x051D, ZL   ; 0CA9 93E0 051D
avr0CAB:  lds    XL, 0x051D   ; 0CAB 91A0 051D
          cpi    XL, 0x10     ; 0CAD 31A0
           brsh  avr0CD0      ; 0CAE F508
          ldi    XH, 0x00     ; 0CAF E0B0
          subi   XL, 0xF0     ; 0CB0 5FA0
          sbci   XH, 0xFF     ; 0CB1 4FBF
          call   avr2651      ; 0CB2 940E 2651
          mov    XL, ZL       ; 0CB4 2FAE
          lds    ZL, 0x051D   ; 0CB5 91E0 051D
          ldi    ZH, 0x00     ; 0CB7 E0F0
          subi   ZL, 0xD3     ; 0CB8 5DE3
          sbci   ZH, 0xFA     ; 0CB9 4FFA
          ld     ZL, Z        ; 0CBA 81E0
          cp     ZL, XL       ; 0CBB 17EA
           breq  avr0CCA      ; 0CBC F069
          lds    XL, 0x051D   ; 0CBD 91A0 051D
          ldi    XH, 0x00     ; 0CBF E0B0
          subi   XL, 0xF0     ; 0CC0 5FA0
          sbci   XH, 0xFF     ; 0CC1 4FBF
          lds    ZL, 0x051D   ; 0CC2 91E0 051D
          ldi    ZH, 0x00     ; 0CC4 E0F0
          subi   ZL, 0xD3     ; 0CC5 5DE3
          sbci   ZH, 0xFA     ; 0CC6 4FFA
          ld     ZL, Z        ; 0CC7 81E0
          call   avr2665      ; 0CC8 940E 2665
avr0CCA:  lds    ZL, 0x051D   ; 0CCA 91E0 051D
          subi   ZL, 0xFF     ; 0CCC 5FEF
          sts    0x051D, ZL   ; 0CCD 93E0 051D
          rjmp   avr0CAB      ; 0CCF CFDB
avr0CD0:  call   avr212E      ; 0CD0 940E 212E
          ldi    XL, 0x46     ; 0CD2 E4A6
          ldi    XH, 0x04     ; 0CD3 E0B4
          call   avr2171      ; 0CD4 940E 2171
          ldi    XL, 0x10     ; 0CD6 E1A0
          ldi    XH, 0x00     ; 0CD7 E0B0
          call   avr2651      ; 0CD8 940E 2651
          cpi    ZL, 0x00     ; 0CDA 30E0
           breq  avr0CDF      ; 0CDB F019
          ldi    ZL, 0x01     ; 0CDC E0E1
          ldi    ZH, 0x00     ; 0CDD E0F0
          rjmp   avr0CE1      ; 0CDE C002
avr0CDF:  ldi    ZL, 0x00     ; 0CDF E0E0
          ldi    ZH, 0x00     ; 0CE0 E0F0
avr0CE1:  std    Y+26, ZL     ; 0CE1 8FEA
          std    Y+27, ZH     ; 0CE2 8FFB
          ldi    XL, 0xDC     ; 0CE3 EDAC
          ldi    XH, 0x05     ; 0CE4 E0B5
          call   avr23F2      ; 0CE5 940E 23F2
          ldi    r16, 0x01    ; 0CE7 E001
          rjmp   avr0895      ; 0CE8 CBAC
avr0CE9:  sbis   ?0x06?, 5    ; 0CE9 9B35
          rjmp   avr0CED      ; 0CEA C002
          sbic   ?0x06?, 3    ; 0CEB 9933
          rjmp   avr0CEF      ; 0CEC C002
avr0CED:  ldi    ZL, 0x01     ; 0CED E0E1
          rjmp   avr0CF0      ; 0CEE C001
avr0CEF:  ldi    ZL, 0x00     ; 0CEF E0E0
avr0CF0:  mov    r19, ZL      ; 0CF0 2F3E
          cpi    r16, 0x00    ; 0CF1 3000
           breq  avr0CF6      ; 0CF2 F019
          ldi    XL, 0x2C     ; 0CF3 E2AC
          ldi    XH, 0x01     ; 0CF4 E0B1
          rjmp   avr0D14      ; 0CF5 C01E
avr0CF6:  sbis   ?0x06?, 2    ; 0CF6 9B32
          rjmp   avr0CFA      ; 0CF7 C002
          sbic   ?0x06?, 4    ; 0CF8 9934
          rjmp   avr0CFC      ; 0CF9 C002
avr0CFA:  ldi    XL, 0xE1     ; 0CFA EEA1
          rjmp   avr0D13      ; 0CFB C017
avr0CFC:  lds    XL, 0x0520   ; 0CFC 91A0 0520
          cpi    XL, 0x00     ; 0CFE 30A0
           brne  avr0D04      ; 0CFF F421
          cpi    r19, 0x00    ; 0D00 3030
           breq  avr0D04      ; 0D01 F011
          cpi    r18, 0x00    ; 0D02 3020
           brne  avr0D05      ; 0D03 F409
avr0D04:  rjmp   avr0D07      ; 0D04 C002
avr0D05:  ldi    XL, 0x0C     ; 0D05 E0AC
          rjmp   avr0D13      ; 0D06 C00C
avr0D07:  lds    XL, 0x0520   ; 0D07 91A0 0520
          cpi    XL, 0x01     ; 0D09 30A1
           brne  avr0D0F      ; 0D0A F421
          cpi    r19, 0x00    ; 0D0B 3030
           breq  avr0D0F      ; 0D0C F011
          cpi    r18, 0x00    ; 0D0D 3020
           brne  avr0D10      ; 0D0E F409
avr0D0F:  rjmp   avr0D12      ; 0D0F C002
avr0D10:  ldi    XL, 0x64     ; 0D10 E6A4
          rjmp   avr0D13      ; 0D11 C001
avr0D12:  ldi    XL, 0x96     ; 0D12 E9A6
avr0D13:  ldi    XH, 0x00     ; 0D13 E0B0
avr0D14:  call   avr23F2      ; 0D14 940E 23F2
          cpi    r19, 0x00    ; 0D16 3030
           breq  avr0D1D      ; 0D17 F029
          sbis   ?0x06?, 5    ; 0D18 9B35
          rjmp   avr0D1C      ; 0D19 C002
          sbic   ?0x06?, 3    ; 0D1A 9933
          rjmp   avr0D1D      ; 0D1B C001
avr0D1C:  rjmp   avr0D1E      ; 0D1C C001
avr0D1D:  rjmp   avr0D20      ; 0D1D C002
avr0D1E:  ldi    ZL, 0x01     ; 0D1E E0E1
          rjmp   avr0D21      ; 0D1F C001
avr0D20:  ldi    ZL, 0x00     ; 0D20 E0E0
avr0D21:  mov    r18, ZL      ; 0D21 2F2E
          ldi    r16, 0x00    ; 0D22 E000
          sbic   ?0x03?, 5    ; 0D23 991D
          rjmp   avr0EBC      ; 0D24 C197
          movw   ZL r10       ; 0D25 01F5
          clr    r22          ; 0D26 2766
          clr    r23          ; 0D27 2777
          call   avr2479      ; 0D28 940E 2479
          movw   XL ZL        ; 0D2A 01DF
          movw   r24 r22      ; 0D2B 01CB
          call   avr2348      ; 0D2C 940E 2348
          ldi    XL, 0x81     ; 0D2E E8A1
          ldi    XH, 0x04     ; 0D2F E0B4
          ldi    r24, 0xB5    ; 0D30 EB85
          ldi    r25, 0x3F    ; 0D31 E39F
          call   avr2503      ; 0D32 940E 2503
          push   r23          ; 0D34 937F
          push   r22          ; 0D35 936F
          push   ZH           ; 0D36 93FF
          push   ZL           ; 0D37 93EF
          movw   ZL r6        ; 0D38 01F3
          clr    r22          ; 0D39 2766
          clr    r23          ; 0D3A 2777
          call   avr2479      ; 0D3B 940E 2479
          movw   XL ZL        ; 0D3D 01DF
          movw   r24 r22      ; 0D3E 01CB
          call   avr2348      ; 0D3F 940E 2348
          pop    XL           ; 0D41 91AF
          pop    XH           ; 0D42 91BF
          pop    r24          ; 0D43 918F
          pop    r25          ; 0D44 919F
          call   avr24B3      ; 0D45 940E 24B3
          movw   XL ZL        ; 0D47 01DF
          movw   r24 r22      ; 0D48 01CB
          ldi    ZL, 0x00     ; 0D49 E0E0
          ldi    ZH, 0x00     ; 0D4A E0F0
          ldi    r22, 0x68    ; 0D4B E668
          ldi    r23, 0x41    ; 0D4C E471
          call   avr2596      ; 0D4D 940E 2596
           breq  avr0D51      ; 0D4F F009
           brsh  avr0D52      ; 0D50 F408
avr0D51:  rjmp   avr0D5E      ; 0D51 C00C
avr0D52:  call   avr212E      ; 0D52 940E 212E
          ldi    XL, 0x57     ; 0D54 E5A7
          ldi    XH, 0x04     ; 0D55 E0B4
          call   avr2171      ; 0D56 940E 2171
          ldi    XL, 0xDC     ; 0D58 EDAC
          ldi    XH, 0x05     ; 0D59 E0B5
          call   avr23F2      ; 0D5A 940E 23F2
          ldi    r16, 0x01    ; 0D5C E001
          rjmp   avr0895      ; 0D5D CB37
avr0D5E:  ldi    XL, 0x06     ; 0D5E E0A6
          ldi    XH, 0x00     ; 0D5F E0B0
          call   avr2651      ; 0D60 940E 2651
          mov    XL, ZL       ; 0D62 2FAE
          lds    ZL, 0x053D   ; 0D63 91E0 053D
          cp     ZL, XL       ; 0D65 17EA
           breq  avr0D6B      ; 0D66 F021
          ldi    XL, 0x06     ; 0D67 E0A6
          ldi    XH, 0x00     ; 0D68 E0B0
          call   avr2665      ; 0D69 940E 2665
avr0D6B:  ldi    XL, 0x08     ; 0D6B E0A8
          ldi    XH, 0x00     ; 0D6C E0B0
          call   avr2651      ; 0D6D 940E 2651
          mov    XL, ZL       ; 0D6F 2FAE
          lds    ZL, 0x053F   ; 0D70 91E0 053F
          cp     ZL, XL       ; 0D72 17EA
           breq  avr0D78      ; 0D73 F021
          ldi    XL, 0x08     ; 0D74 E0A8
          ldi    XH, 0x00     ; 0D75 E0B0
          call   avr2665      ; 0D76 940E 2665
avr0D78:  ldi    XL, 0x07     ; 0D78 E0A7
          ldi    XH, 0x00     ; 0D79 E0B0
          call   avr2651      ; 0D7A 940E 2651
          mov    XL, ZL       ; 0D7C 2FAE
          lds    ZL, 0x053E   ; 0D7D 91E0 053E
          cp     ZL, XL       ; 0D7F 17EA
           breq  avr0D8D      ; 0D80 F061
          ldi    XL, 0x07     ; 0D81 E0A7
          ldi    XH, 0x00     ; 0D82 E0B0
          call   avr2665      ; 0D83 940E 2665
          cpi    ZL, 0x00     ; 0D85 30E0
           breq  avr0D8D      ; 0D86 F031
          subi   ZL, 0x01     ; 0D87 50E1
          ldi    XL, 0x05     ; 0D88 E0A5
          muls   ZL, XL       ; 0D89 02EA
          movw   ZL r0        ; 0D8A 01F0
          sts    0x0523, ZL   ; 0D8B 93E0 0523
avr0D8D:  ldi    XL, 0x0A     ; 0D8D E0AA
          ldi    XH, 0x00     ; 0D8E E0B0
          call   avr2651      ; 0D8F 940E 2651
          mov    XL, ZL       ; 0D91 2FAE
          lds    ZL, 0x0553   ; 0D92 91E0 0553
          cp     ZL, XL       ; 0D94 17EA
           breq  avr0D9A      ; 0D95 F021
          ldi    XL, 0x0A     ; 0D96 E0AA
          ldi    XH, 0x00     ; 0D97 E0B0
          call   avr2665      ; 0D98 940E 2665
avr0D9A:  ldi    XL, 0x0F     ; 0D9A E0AF
          ldi    XH, 0x00     ; 0D9B E0B0
          call   avr2651      ; 0D9C 940E 2651
          mov    XL, ZL       ; 0D9E 2FAE
          lds    ZL, 0x0525   ; 0D9F 91E0 0525
          cp     ZL, XL       ; 0DA1 17EA
           breq  avr0DA7      ; 0DA2 F021
          ldi    XL, 0x0F     ; 0DA3 E0AF
          ldi    XH, 0x00     ; 0DA4 E0B0
          call   avr2665      ; 0DA5 940E 2665
avr0DA7:  ldi    XL, 0x0D     ; 0DA7 E0AD
          ldi    XH, 0x00     ; 0DA8 E0B0
          call   avr2651      ; 0DA9 940E 2651
          mov    XL, ZL       ; 0DAB 2FAE
          lds    ZL, 0x0556   ; 0DAC 91E0 0556
          cp     ZL, XL       ; 0DAE 17EA
           breq  avr0DB4      ; 0DAF F021
          ldi    XL, 0x0D     ; 0DB0 E0AD
          ldi    XH, 0x00     ; 0DB1 E0B0
          call   avr2665      ; 0DB2 940E 2665
avr0DB4:  ldi    XL, 0x0E     ; 0DB4 E0AE
          ldi    XH, 0x00     ; 0DB5 E0B0
          call   avr2651      ; 0DB6 940E 2651
          mov    XL, ZL       ; 0DB8 2FAE
          lds    ZL, 0x0541   ; 0DB9 91E0 0541
          cp     ZL, XL       ; 0DBB 17EA
           breq  avr0DC1      ; 0DBC F021
          ldi    XL, 0x0E     ; 0DBD E0AE
          ldi    XH, 0x00     ; 0DBE E0B0
          call   avr2665      ; 0DBF 940E 2665
avr0DC1:  ldi    XL, 0x0C     ; 0DC1 E0AC
          ldi    XH, 0x00     ; 0DC2 E0B0
          call   avr2651      ; 0DC3 940E 2651
          mov    XL, ZL       ; 0DC5 2FAE
          lds    ZL, 0x0555   ; 0DC6 91E0 0555
          cp     ZL, XL       ; 0DC8 17EA
           breq  avr0DEE      ; 0DC9 F121
          ldi    XL, 0x0C     ; 0DCA E0AC
          ldi    XH, 0x00     ; 0DCB E0B0
          call   avr2665      ; 0DCC 940E 2665
          ldi    ZL, 0x06     ; 0DCE E0E6
          sts    0x051D, ZL   ; 0DCF 93E0 051D
avr0DD1:  lds    XL, 0x051D   ; 0DD1 91A0 051D
          cpi    XL, 0x65     ; 0DD3 36A5
           brsh  avr0DE8      ; 0DD4 F498
          lds    ZL, 0x051D   ; 0DD5 91E0 051D
          ldi    XL, 0x4F     ; 0DD7 E4AF
          ldi    XH, 0x04     ; 0DD8 E0B4
          ldi    ZH, 0x00     ; 0DD9 E0F0
          lsl    ZL           ; 0DDA 0FEE
          rol    ZH           ; 0DDB 1FFF
          add    XL, ZL       ; 0DDC 0FAE
          adc    XH, ZH       ; 0DDD 1FBF
          ldi    ZL, 0x00     ; 0DDE E0E0
          ldi    ZH, 0x00     ; 0DDF E0F0
          st     X+, ZL       ; 0DE0 93ED
          st     X, ZH        ; 0DE1 93FC
          lds    ZL, 0x051D   ; 0DE2 91E0 051D
          subi   ZL, 0xFF     ; 0DE4 5FEF
          sts    0x051D, ZL   ; 0DE5 93E0 051D
          rjmp   avr0DD1      ; 0DE7 CFE9
avr0DE8:  ldi    ZL, 0x05     ; 0DE8 E0E5
          sts    0x0528, ZL   ; 0DE9 93E0 0528
          ldi    ZL, 0x00     ; 0DEB E0E0
          sts    0x0522, ZL   ; 0DEC 93E0 0522
avr0DEE:  ldi    XL, 0x00     ; 0DEE E0A0
          ldi    XH, 0x00     ; 0DEF E0B0
          call   avr264D      ; 0DF0 940E 264D
          cp     r6, ZL       ; 0DF2 166E
          cpc    r7, ZH       ; 0DF3 067F
           brne  avr0E0F      ; 0DF4 F4D1
          ldi    XL, 0x02     ; 0DF5 E0A2
          ldi    XH, 0x00     ; 0DF6 E0B0
          call   avr264D      ; 0DF7 940E 264D
          cp     r10, ZL      ; 0DF9 16AE
          cpc    r11, ZH      ; 0DFA 06BF
           brne  avr0E0F      ; 0DFB F499
          ldi    XL, 0x09     ; 0DFC E0A9
          ldi    XH, 0x00     ; 0DFD E0B0
          call   avr2651      ; 0DFE 940E 2651
          mov    XL, ZL       ; 0E00 2FAE
          lds    ZL, 0x0540   ; 0E01 91E0 0540
          cp     ZL, XL       ; 0E03 17EA
           brne  avr0E0F      ; 0E04 F451
          ldi    XL, 0x0B     ; 0E05 E0AB
          ldi    XH, 0x00     ; 0E06 E0B0
          call   avr2651      ; 0E07 940E 2651
          mov    XL, ZL       ; 0E09 2FAE
          lds    ZL, 0x0554   ; 0E0A 91E0 0554
          cp     ZL, XL       ; 0E0C 17EA
           brne  avr0E0F      ; 0E0D F409
          rjmp   avr0EA9      ; 0E0E C09A
avr0E0F:  ldi    XL, 0x09     ; 0E0F E0A9
          ldi    XH, 0x00     ; 0E10 E0B0
          call   avr2651      ; 0E11 940E 2651
          mov    XL, ZL       ; 0E13 2FAE
          lds    ZL, 0x0540   ; 0E14 91E0 0540
          cp     ZL, XL       ; 0E16 17EA
           brne  avr0E21      ; 0E17 F449
          ldi    XL, 0x0B     ; 0E18 E0AB
          ldi    XH, 0x00     ; 0E19 E0B0
          call   avr2651      ; 0E1A 940E 2651
          mov    XL, ZL       ; 0E1C 2FAE
          lds    ZL, 0x0554   ; 0E1D 91E0 0554
          cp     ZL, XL       ; 0E1F 17EA
           breq  avr0E5A      ; 0E20 F1C9
avr0E21:  lds    ZL, 0x0540   ; 0E21 91E0 0540
          call   avr25DA      ; 0E23 940E 25DA
          call   avr2479      ; 0E25 940E 2479
          ldi    XL, 0x00     ; 0E27 E0A0
          ldi    XH, 0x00     ; 0E28 E0B0
          ldi    r24, 0x20    ; 0E29 E280
          ldi    r25, 0x3F    ; 0E2A E39F
          call   avr2503      ; 0E2B 940E 2503
          ldi    XL, 0x00     ; 0E2D E0A0
          ldi    XH, 0x00     ; 0E2E E0B0
          ldi    r24, 0x00    ; 0E2F E080
          ldi    r25, 0x3F    ; 0E30 E39F
          call   avr24B3      ; 0E31 940E 24B3
          ldi    XL, 0x2B     ; 0E33 E2AB
          ldi    XH, 0x05     ; 0E34 E0B5
          call   avr2440      ; 0E35 940E 2440
          st     X, ZL        ; 0E37 93EC
          lds    ZL, 0x0554   ; 0E38 91E0 0554
          call   avr25DA      ; 0E3A 940E 25DA
          call   avr2479      ; 0E3C 940E 2479
          ldi    XL, 0x00     ; 0E3E E0A0
          ldi    XH, 0x00     ; 0E3F E0B0
          ldi    r24, 0x20    ; 0E40 E280
          ldi    r25, 0x3F    ; 0E41 E39F
          call   avr2503      ; 0E42 940E 2503
          ldi    XL, 0x00     ; 0E44 E0A0
          ldi    XH, 0x00     ; 0E45 E0B0
          ldi    r24, 0x00    ; 0E46 E080
          ldi    r25, 0x3F    ; 0E47 E39F
          call   avr24B3      ; 0E48 940E 24B3
          movw   XL ZL        ; 0E4A 01DF
          movw   r24 r22      ; 0E4B 01CB
          lds    ZL, 0x052B   ; 0E4C 91E0 052B
          clr    ZH           ; 0E4E 27FF
          clr    r22          ; 0E4F 2766
          clr    r23          ; 0E50 2777
          call   avr2479      ; 0E51 940E 2479
          call   avr24B3      ; 0E53 940E 24B3
          ldi    XL, 0x2C     ; 0E55 E2AC
          ldi    XH, 0x05     ; 0E56 E0B5
          call   avr2440      ; 0E57 940E 2440
          st     X, ZL        ; 0E59 93EC
avr0E5A:  ldi    XL, 0x09     ; 0E5A E0A9
          ldi    XH, 0x00     ; 0E5B E0B0
          call   avr2651      ; 0E5C 940E 2651
          mov    XL, ZL       ; 0E5E 2FAE
          lds    ZL, 0x0540   ; 0E5F 91E0 0540
          cp     ZL, XL       ; 0E61 17EA
           breq  avr0E67      ; 0E62 F021
          ldi    XL, 0x09     ; 0E63 E0A9
          ldi    XH, 0x00     ; 0E64 E0B0
          call   avr2665      ; 0E65 940E 2665
avr0E67:  ldi    XL, 0x0B     ; 0E67 E0AB
          ldi    XH, 0x00     ; 0E68 E0B0
          call   avr2651      ; 0E69 940E 2651
          mov    XL, ZL       ; 0E6B 2FAE
          lds    ZL, 0x0554   ; 0E6C 91E0 0554
          cp     ZL, XL       ; 0E6E 17EA
           breq  avr0E74      ; 0E6F F021
          ldi    XL, 0x0B     ; 0E70 E0AB
          ldi    XH, 0x00     ; 0E71 E0B0
          call   avr2665      ; 0E72 940E 2665
avr0E74:  ldi    XL, 0x00     ; 0E74 E0A0
          ldi    XH, 0x00     ; 0E75 E0B0
          call   avr264D      ; 0E76 940E 264D
          cp     r6, ZL       ; 0E78 166E
          cpc    r7, ZH       ; 0E79 067F
           breq  avr0E93      ; 0E7A F0C1
          movw   ZL r6        ; 0E7B 01F3
          ldi    XL, 0x00     ; 0E7C E0A0
          ldi    XH, 0x00     ; 0E7D E0B0
          call   avr265D      ; 0E7E 940E 265D
          clr    r22          ; 0E80 2766
          clr    r23          ; 0E81 2777
          call   avr2479      ; 0E82 940E 2479
          ldi    XL, 0x00     ; 0E84 E0A0
          ldi    XH, 0x24     ; 0E85 E2B4
          ldi    r24, 0x74    ; 0E86 E784
          ldi    r25, 0x49    ; 0E87 E499
          call   avr2551      ; 0E88 940E 2551
          ldi    XL, 0x00     ; 0E8A E0A0
          ldi    XH, 0x00     ; 0E8B E0B0
          ldi    r24, 0x00    ; 0E8C E080
          ldi    r25, 0x3F    ; 0E8D E39F
          call   avr24B3      ; 0E8E 940E 24B3
          call   avr2440      ; 0E90 940E 2440
          movw   r8 ZL        ; 0E92 014F
avr0E93:  ldi    XL, 0x02     ; 0E93 E0A2
          ldi    XH, 0x00     ; 0E94 E0B0
          call   avr264D      ; 0E95 940E 264D
          cp     r10, ZL      ; 0E97 16AE
          cpc    r11, ZH      ; 0E98 06BF
           breq  avr0E9F      ; 0E99 F029
          movw   ZL r10       ; 0E9A 01F5
          ldi    XL, 0x02     ; 0E9B E0A2
          ldi    XH, 0x00     ; 0E9C E0B0
          call   avr265D      ; 0E9D 940E 265D
avr0E9F:  ldi    ZL, 0xA8     ; 0E9F EAE8
          ldi    ZH, 0x00     ; 0EA0 E0F0
          st     -Y, ZH       ; 0EA1 93FA
          st     -Y, ZL       ; 0EA2 93EA
          ldi    XL, 0x00     ; 0EA3 E0A0
          ldi    XH, 0x00     ; 0EA4 E0B0
          rcall  avr0796      ; 0EA5 D8F0
          call   avr0437      ; 0EA6 940E 0437
          rjmp   avr0EBB      ; 0EA8 C012
avr0EA9:  ldi    ZL, 0x00     ; 0EA9 E0E0
          sts    0x052A, ZL   ; 0EAA 93E0 052A
          ldi    XL, 0xC8     ; 0EAC ECA8
          ldi    XH, 0x00     ; 0EAD E0B0
          call   avr23F2      ; 0EAE 940E 23F2
          call   avr212E      ; 0EB0 940E 212E
          ldi    ZL, 0xA8     ; 0EB2 EAE8
          ldi    ZH, 0x00     ; 0EB3 E0F0
          st     -Y, ZH       ; 0EB4 93FA
          st     -Y, ZL       ; 0EB5 93EA
          ldi    XL, 0x00     ; 0EB6 E0A0
          ldi    XH, 0x00     ; 0EB7 E0B0
          rcall  avr0796      ; 0EB8 D8DD
          call   avr03D2      ; 0EB9 940E 03D2
avr0EBB:  rjmp   avr0EBD      ; 0EBB C001
avr0EBC:  rjmp   avr0895      ; 0EBC C9D8
avr0EBD:  call   avr2685      ; 0EBD 940E 2685
          adiw   YL, 0x34     ; 0EBF 96E4
          ret                 ; 0EC0 9508
avr0EC1:  ldi    ZL, 0x03     ; 0EC1 E0E3
          sts    0x051D, ZL   ; 0EC2 93E0 051D
          lds    ZL, 0x053E   ; 0EC4 91E0 053E
          cpi    ZL, 0x00     ; 0EC6 30E0
           breq  avr0EEC      ; 0EC7 F121
          lds    ZL, 0x0523   ; 0EC8 91E0 0523
          sts    0x00B3, ZL   ; 0ECA 93E0 00B3
avr0ECC:  lds    ZL, 0x051D   ; 0ECC 91E0 051D
          subi   ZL, 0x01     ; 0ECE 50E1
          sts    0x051D, ZL   ; 0ECF 93E0 051D
          subi   ZL, 0xFF     ; 0ED1 5FEF
           breq  avr0EEB      ; 0ED2 F0C1
          ldi    ZL, 0x83     ; 0ED3 E8E3
          sts    0x00B0, ZL   ; 0ED4 93E0 00B0
          ldi    ZL, 0x06     ; 0ED6 E0E6
          sts    0x00B1, ZL   ; 0ED7 93E0 00B1
          ldi    XL, 0x4B     ; 0ED9 E4AB
          ldi    XH, 0x00     ; 0EDA E0B0
          call   avr23F2      ; 0EDB 940E 23F2
          ldi    ZL, 0x00     ; 0EDD E0E0
          sts    0x00B0, ZL   ; 0EDE 93E0 00B0
          sts    0x00B1, ZL   ; 0EE0 93E0 00B1
          lds    ZL, 0x051D   ; 0EE2 91E0 051D
          cpi    ZL, 0x00     ; 0EE4 30E0
           breq  avr0EEA      ; 0EE5 F021
          ldi    XL, 0x4B     ; 0EE6 E4AB
          ldi    XH, 0x00     ; 0EE7 E0B0
          call   avr23F2      ; 0EE8 940E 23F2
avr0EEA:  rjmp   avr0ECC      ; 0EEA CFE1
avr0EEB:  rjmp   avr0F0F      ; 0EEB C023
avr0EEC:  lds    ZL, 0x053D   ; 0EEC 91E0 053D
          cpi    ZL, 0x00     ; 0EEE 30E0
           breq  avr0F0F      ; 0EEF F0F9
avr0EF0:  lds    ZL, 0x051D   ; 0EF0 91E0 051D
          subi   ZL, 0x01     ; 0EF2 50E1
          sts    0x051D, ZL   ; 0EF3 93E0 051D
          subi   ZL, 0xFF     ; 0EF5 5FEF
           breq  avr0F08      ; 0EF6 F089
          ldi    ZL, 0x7F     ; 0EF7 E7EF
          out    ?0x27?, ZL   ; 0EF8 BDE7
          ldi    XL, 0x4B     ; 0EF9 E4AB
          ldi    XH, 0x00     ; 0EFA E0B0
          call   avr23F2      ; 0EFB 940E 23F2
          ldi    ZL, 0xA9     ; 0EFD EAE9
          out    ?0x27?, ZL   ; 0EFE BDE7
          lds    ZL, 0x051D   ; 0EFF 91E0 051D
          cpi    ZL, 0x00     ; 0F01 30E0
           breq  avr0F07      ; 0F02 F021
          ldi    XL, 0x4B     ; 0F03 E4AB
          ldi    XH, 0x00     ; 0F04 E0B0
          call   avr23F2      ; 0F05 940E 23F2
avr0F07:  rjmp   avr0EF0      ; 0F07 CFE8
avr0F08:  lds    ZL, 0x053D   ; 0F08 91E0 053D
          ldi    XL, 0x0E     ; 0F0A E0AE
          muls   ZL, XL       ; 0F0B 02EA
          movw   ZL r0        ; 0F0C 01F0
          subi   ZL, 0x8E     ; 0F0D 58EE
          out    ?0x27?, ZL   ; 0F0E BDE7
avr0F0F:  ldi    ZL, 0x00     ; 0F0F E0E0
          sts    0x051B, ZL   ; 0F10 93E0 051B
          sts    0x051C, ZL   ; 0F12 93E0 051C
          ret                 ; 0F14 9508
avr0F15:  sbiw   YL, 0x3F     ; 0F15 97EF
          sbiw   YL, 0x24     ; 0F16 97A4
          subi   YH, 0x01     ; 0F17 50D1
          ldi    r24, 0x62    ; 0F18 E682
          ldi    r25, 0x01    ; 0F19 E091
          ldi    XL, 0x01     ; 0F1A E0A1
          ldi    XH, 0x00     ; 0F1B E0B0
          ldi    ZL, 0x5C     ; 0F1C E5EC
          ldi    ZH, 0x01     ; 0F1D E0F1
          call   avr268B      ; 0F1E 940E 268B
          ldi    r19, 0x00    ; 0F20 E030
          ldi    r18, 0x00    ; 0F21 E020
          ldi    r21, 0x00    ; 0F22 E050
          ldi    r20, 0x00    ; 0F23 E040
          sbi    ?0x04?, 2    ; 0F24 9A22
          sbi    ?0x05?, 2    ; 0F25 9A2A
          ldi    XL, 0x04     ; 0F26 E0A4
          ldi    XH, 0x00     ; 0F27 E0B0
          call   avr264D      ; 0F28 940E 264D
          sbiw   ZL, 0x00     ; 0F2A 9730
           breq  avr0F30      ; 0F2B F021
          cpi    ZL, 0xFF     ; 0F2C 3FEF
          ldi    XL, 0xFF     ; 0F2D EFAF
          cpc    ZH, XL       ; 0F2E 07FA
           brne  avr0F3F      ; 0F2F F479
avr0F30:  ldi    XL, 0x00     ; 0F30 E0A0
          ldi    XH, 0x00     ; 0F31 E0B0
          call   avr264D      ; 0F32 940E 264D
          sbiw   ZL, 0x23     ; 0F34 97B3
           brlo  avr0F3E      ; 0F35 F040
          ldi    XL, 0x00     ; 0F36 E0A0
          ldi    XH, 0x00     ; 0F37 E0B0
          call   avr264D      ; 0F38 940E 264D
          cpi    ZL, 0xE8     ; 0F3A 3EE8
          ldi    XL, 0x03     ; 0F3B E0A3
          cpc    ZH, XL       ; 0F3C 07FA
           brlo  avr0F3F      ; 0F3D F008
avr0F3E:  rjmp   avr0F40      ; 0F3E C001
avr0F3F:  rjmp   avr0F46      ; 0F3F C006
avr0F40:  ldi    XL, 0x04     ; 0F40 E0A4
          ldi    XH, 0x00     ; 0F41 E0B0
          ldi    ZL, 0xDF     ; 0F42 EDEF
          ldi    ZH, 0x07     ; 0F43 E0F7
          call   avr265D      ; 0F44 940E 265D
avr0F46:  ldi    XL, 0x04     ; 0F46 E0A4
          ldi    XH, 0x00     ; 0F47 E0B0
          call   avr264D      ; 0F48 940E 264D
          sts    0x044B, ZL   ; 0F4A 93E0 044B
          sts    0x044C, ZH   ; 0F4C 93F0 044C
          ldi    XL, 0x00     ; 0F4E E0A0
          ldi    XH, 0x00     ; 0F4F E0B0
          call   avr264D      ; 0F50 940E 264D
          movw   XL ZL        ; 0F52 01DF
          sbiw   ZL, 0x23     ; 0F53 97B3
           brlo  avr0F5A      ; 0F54 F028
          movw   ZL XL        ; 0F55 01FD
          cpi    ZL, 0xE8     ; 0F56 3EE8
          ldi    XL, 0x03     ; 0F57 E0A3
          cpc    ZH, XL       ; 0F58 07FA
           brlo  avr0F5B      ; 0F59 F008
avr0F5A:  rjmp   avr100E      ; 0F5A C0B3
avr0F5B:  ldi    XL, 0x00     ; 0F5B E0A0
          ldi    XH, 0x00     ; 0F5C E0B0
          call   avr264D      ; 0F5D 940E 264D
          movw   r6 ZL        ; 0F5F 013F
          ldi    XL, 0x02     ; 0F60 E0A2
          ldi    XH, 0x00     ; 0F61 E0B0
          call   avr264D      ; 0F62 940E 264D
          cpi    ZL, 0x64     ; 0F64 36E4
          ldi    XL, 0x00     ; 0F65 E0A0
          cpc    ZH, XL       ; 0F66 07FA
           brlo  avr0F6C      ; 0F67 F020
          cpi    ZL, 0xF5     ; 0F68 3FE5
          ldi    XL, 0x01     ; 0F69 E0A1
          cpc    ZH, XL       ; 0F6A 07FA
           brlo  avr0F6D      ; 0F6B F008
avr0F6C:  rjmp   avr0F72      ; 0F6C C005
avr0F6D:  ldi    XL, 0x02     ; 0F6D E0A2
          ldi    XH, 0x00     ; 0F6E E0B0
          call   avr264D      ; 0F6F 940E 264D
          movw   r10 ZL       ; 0F71 015F
avr0F72:  ldi    XL, 0x06     ; 0F72 E0A6
          ldi    XH, 0x00     ; 0F73 E0B0
          call   avr2651      ; 0F74 940E 2651
          cpi    ZL, 0x00     ; 0F76 30E0
           brlt  avr0F7A      ; 0F77 F014
          cpi    ZL, 0x0B     ; 0F78 30EB
           brlt  avr0F7B      ; 0F79 F00C
avr0F7A:  rjmp   avr0F81      ; 0F7A C006
avr0F7B:  ldi    XL, 0x06     ; 0F7B E0A6
          ldi    XH, 0x00     ; 0F7C E0B0
          call   avr2651      ; 0F7D 940E 2651
          sts    0x053D, ZL   ; 0F7F 93E0 053D
avr0F81:  ldi    XL, 0x07     ; 0F81 E0A7
          ldi    XH, 0x00     ; 0F82 E0B0
          call   avr2651      ; 0F83 940E 2651
          cpi    ZL, 0x00     ; 0F85 30E0
           brlt  avr0F89      ; 0F86 F014
          cpi    ZL, 0x0B     ; 0F87 30EB
           brlt  avr0F8A      ; 0F88 F00C
avr0F89:  rjmp   avr0F90      ; 0F89 C006
avr0F8A:  ldi    XL, 0x07     ; 0F8A E0A7
          ldi    XH, 0x00     ; 0F8B E0B0
          call   avr2651      ; 0F8C 940E 2651
          sts    0x053E, ZL   ; 0F8E 93E0 053E
avr0F90:  ldi    XL, 0x0F     ; 0F90 E0AF
          ldi    XH, 0x00     ; 0F91 E0B0
          call   avr2651      ; 0F92 940E 2651
          cpi    ZL, 0x01     ; 0F94 30E1
           brlo  avr0F98      ; 0F95 F010
          cpi    ZL, 0x15     ; 0F96 31E5
           brlo  avr0F99      ; 0F97 F008
avr0F98:  rjmp   avr0F9F      ; 0F98 C006
avr0F99:  ldi    XL, 0x0F     ; 0F99 E0AF
          ldi    XH, 0x00     ; 0F9A E0B0
          call   avr2651      ; 0F9B 940E 2651
          sts    0x0525, ZL   ; 0F9D 93E0 0525
avr0F9F:  ldi    XL, 0x09     ; 0F9F E0A9
          ldi    XH, 0x00     ; 0FA0 E0B0
          call   avr2651      ; 0FA1 940E 2651
          mov    r1, ZL       ; 0FA3 2E1E
          cpi    ZL, 0x00     ; 0FA4 30E0
           brlt  avr0FB1      ; 0FA5 F05C
          cpi    ZL, 0x63     ; 0FA6 36E3
           brge  avr0FB1      ; 0FA7 F44C
          ldi    XL, 0x0B     ; 0FA8 E0AB
          ldi    XH, 0x00     ; 0FA9 E0B0
          call   avr2651      ; 0FAA 940E 2651
          mov    r0, ZL       ; 0FAC 2E0E
          ldi    ZL, 0x70     ; 0FAD E7E0
          sub    ZL, r1       ; 0FAE 19E1
          cp     r0, ZL       ; 0FAF 160E
           brlt  avr0FB2      ; 0FB0 F00C
avr0FB1:  rjmp   avr0FB8      ; 0FB1 C006
avr0FB2:  ldi    XL, 0x09     ; 0FB2 E0A9
          ldi    XH, 0x00     ; 0FB3 E0B0
          call   avr2651      ; 0FB4 940E 2651
          sts    0x0540, ZL   ; 0FB6 93E0 0540
avr0FB8:  ldi    XL, 0x0A     ; 0FB8 E0AA
          ldi    XH, 0x00     ; 0FB9 E0B0
          call   avr2651      ; 0FBA 940E 2651
          cpi    ZL, 0x01     ; 0FBC 30E1
           brlt  avr0FC0      ; 0FBD F014
          cpi    ZL, 0x09     ; 0FBE 30E9
           brlt  avr0FC1      ; 0FBF F00C
avr0FC0:  rjmp   avr0FC7      ; 0FC0 C006
avr0FC1:  ldi    XL, 0x0A     ; 0FC1 E0AA
          ldi    XH, 0x00     ; 0FC2 E0B0
          call   avr2651      ; 0FC3 940E 2651
          sts    0x0553, ZL   ; 0FC5 93E0 0553
avr0FC7:  ldi    XL, 0x0B     ; 0FC7 E0AB
          ldi    XH, 0x00     ; 0FC8 E0B0
          call   avr2651      ; 0FC9 940E 2651
          cpi    ZL, 0x0A     ; 0FCB 30EA
           brlt  avr0FDA      ; 0FCC F06C
          cpi    ZL, 0x63     ; 0FCD 36E3
           brge  avr0FDA      ; 0FCE F45C
          mov    r0, ZL       ; 0FCF 2E0E
          ldi    XL, 0x09     ; 0FD0 E0A9
          ldi    XH, 0x00     ; 0FD1 E0B0
          call   avr2651      ; 0FD2 940E 2651
          ldi    XL, 0x70     ; 0FD4 E7A0
          call   avr2649      ; 0FD5 940E 2649
          sub    ZL, XL       ; 0FD7 1BEA
          cp     r0, ZL       ; 0FD8 160E
           brlt  avr0FDB      ; 0FD9 F00C
avr0FDA:  rjmp   avr0FE1      ; 0FDA C006
avr0FDB:  ldi    XL, 0x0B     ; 0FDB E0AB
          ldi    XH, 0x00     ; 0FDC E0B0
          call   avr2651      ; 0FDD 940E 2651
          sts    0x0554, ZL   ; 0FDF 93E0 0554
avr0FE1:  ldi    XL, 0x0C     ; 0FE1 E0AC
          ldi    XH, 0x00     ; 0FE2 E0B0
          call   avr2651      ; 0FE3 940E 2651
          cpi    ZL, 0x00     ; 0FE5 30E0
           brlt  avr0FE9      ; 0FE6 F014
          cpi    ZL, 0x0B     ; 0FE7 30EB
           brlt  avr0FEA      ; 0FE8 F00C
avr0FE9:  rjmp   avr0FF0      ; 0FE9 C006
avr0FEA:  ldi    XL, 0x0C     ; 0FEA E0AC
          ldi    XH, 0x00     ; 0FEB E0B0
          call   avr2651      ; 0FEC 940E 2651
          sts    0x0555, ZL   ; 0FEE 93E0 0555
avr0FF0:  ldi    XL, 0x0D     ; 0FF0 E0AD
          ldi    XH, 0x00     ; 0FF1 E0B0
          call   avr2651      ; 0FF2 940E 2651
          cpi    ZL, 0x01     ; 0FF4 30E1
           brlt  avr0FF8      ; 0FF5 F014
          cpi    ZL, 0x0B     ; 0FF6 30EB
           brlt  avr0FF9      ; 0FF7 F00C
avr0FF8:  rjmp   avr0FFF      ; 0FF8 C006
avr0FF9:  ldi    XL, 0x0D     ; 0FF9 E0AD
          ldi    XH, 0x00     ; 0FFA E0B0
          call   avr2651      ; 0FFB 940E 2651
          sts    0x0556, ZL   ; 0FFD 93E0 0556
avr0FFF:  ldi    XL, 0x0E     ; 0FFF E0AE
          ldi    XH, 0x00     ; 1000 E0B0
          call   avr2651      ; 1001 940E 2651
          cpi    ZL, 0x00     ; 1003 30E0
           brlt  avr1007      ; 1004 F014
          cpi    ZL, 0x1F     ; 1005 31EF
           brlt  avr1008      ; 1006 F00C
avr1007:  rjmp   avr100E      ; 1007 C006
avr1008:  ldi    XL, 0x0E     ; 1008 E0AE
          ldi    XH, 0x00     ; 1009 E0B0
          call   avr2651      ; 100A 940E 2651
          sts    0x0541, ZL   ; 100C 93E0 0541
avr100E:  lds    r4, 0x044B   ; 100E 9040 044B
          lds    r5, 0x044C   ; 1010 9050 044C
          lds    ZL, 0x0525   ; 1012 91E0 0525
          ldi    ZH, 0x00     ; 1014 E0F0
          subi   ZL, 0x50     ; 1015 55E0
          sbci   ZH, 0xFF     ; 1016 4FFF
          lpm    r17, Z       ; 1017 9114
          lds    XL, 0x0525   ; 1018 91A0 0525
          cpi    XL, 0x02     ; 101A 30A2
           brlo  avr1026      ; 101B F050
          lds    ZL, 0x0525   ; 101C 91E0 0525
          subi   ZL, 0x01     ; 101E 50E1
          ldi    ZH, 0x00     ; 101F E0F0
          subi   ZL, 0x50     ; 1020 55E0
          sbci   ZH, 0xFF     ; 1021 4FFF
          lpm    ZL, Z        ; 1022 91E4
          sub    ZL, r17      ; 1023 1BE1
          lsl    ZL           ; 1024 0FEE
          rjmp   avr1027      ; 1025 C001
avr1026:  ldi    ZL, 0x3C     ; 1026 E3EC
avr1027:  mov    r16, ZL      ; 1027 2F0E
          movw   ZL r6        ; 1028 01F3
          clr    r22          ; 1029 2766
          clr    r23          ; 102A 2777
          call   avr2479      ; 102B 940E 2479
          ldi    XL, 0x00     ; 102D E0A0
          ldi    XH, 0x24     ; 102E E2B4
          ldi    r24, 0x74    ; 102F E784
          ldi    r25, 0x49    ; 1030 E499
          call   avr2551      ; 1031 940E 2551
          ldi    XL, 0x00     ; 1033 E0A0
          ldi    XH, 0x00     ; 1034 E0B0
          ldi    r24, 0x00    ; 1035 E080
          ldi    r25, 0x3F    ; 1036 E39F
          call   avr24B3      ; 1037 940E 24B3
          call   avr2440      ; 1039 940E 2440
          movw   r8 ZL        ; 103B 014F
          lds    ZL, 0x0540   ; 103C 91E0 0540
          call   avr25DA      ; 103E 940E 25DA
          call   avr2479      ; 1040 940E 2479
          ldi    XL, 0x00     ; 1042 E0A0
          ldi    XH, 0x00     ; 1043 E0B0
          ldi    r24, 0x20    ; 1044 E280
          ldi    r25, 0x3F    ; 1045 E39F
          call   avr2503      ; 1046 940E 2503
          ldi    XL, 0x00     ; 1048 E0A0
          ldi    XH, 0x00     ; 1049 E0B0
          ldi    r24, 0x00    ; 104A E080
          ldi    r25, 0x3F    ; 104B E39F
          call   avr24B3      ; 104C 940E 24B3
          ldi    XL, 0x2B     ; 104E E2AB
          ldi    XH, 0x05     ; 104F E0B5
          call   avr2440      ; 1050 940E 2440
          st     X, ZL        ; 1052 93EC
          lds    ZL, 0x0554   ; 1053 91E0 0554
          call   avr25DA      ; 1055 940E 25DA
          call   avr2479      ; 1057 940E 2479
          ldi    XL, 0x00     ; 1059 E0A0
          ldi    XH, 0x00     ; 105A E0B0
          ldi    r24, 0x20    ; 105B E280
          ldi    r25, 0x3F    ; 105C E39F
          call   avr2503      ; 105D 940E 2503
          ldi    XL, 0x00     ; 105F E0A0
          ldi    XH, 0x00     ; 1060 E0B0
          ldi    r24, 0x00    ; 1061 E080
          ldi    r25, 0x3F    ; 1062 E39F
          call   avr24B3      ; 1063 940E 24B3
          movw   XL ZL        ; 1065 01DF
          movw   r24 r22      ; 1066 01CB
          lds    ZL, 0x052B   ; 1067 91E0 052B
          clr    ZH           ; 1069 27FF
          clr    r22          ; 106A 2766
          clr    r23          ; 106B 2777
          call   avr2479      ; 106C 940E 2479
          call   avr24B3      ; 106E 940E 24B3
          ldi    XL, 0x2C     ; 1070 E2AC
          ldi    XH, 0x05     ; 1071 E0B5
          call   avr2440      ; 1072 940E 2440
          st     X, ZL        ; 1074 93EC
          ldi    ZL, 0x00     ; 1075 E0E0
          sts    0x007E, ZL   ; 1076 93E0 007E
          ldi    ZL, 0x40     ; 1078 E4E0
          sts    0x007C, ZL   ; 1079 93E0 007C
          ldi    ZL, 0x85     ; 107B E8E5
          sts    0x007A, ZL   ; 107C 93E0 007A
          ldi    ZL, 0x00     ; 107E E0E0
          sts    0x007B, ZL   ; 107F 93E0 007B
          sts    0x0519, r4   ; 1081 9240 0519
          sts    0x051A, r5   ; 1083 9250 051A
          cbi    USR, 6       ; 1085 985E
          sbi    UCR, 6       ; 1086 9A56
          cbi    USR, 5       ; 1087 985D
          sbi    UCR, 5       ; 1088 9A55
          cbi    ?0x05?, 3    ; 1089 982B
          sbi    ?0x04?, 3    ; 108A 9A23
          sbi    ?0x05?, 5    ; 108B 9A2D
          cbi    ?0x04?, 5    ; 108C 9825
          sbi    ACSR, 5      ; 108D 9A45
          cbi    ?0x07?, 5    ; 108E 983D
          sbi    ACSR, 3      ; 108F 9A43
          cbi    ?0x07?, 3    ; 1090 983B
          sbi    ACSR, 2      ; 1091 9A42
          cbi    ?0x07?, 2    ; 1092 983A
          sbi    ACSR, 4      ; 1093 9A44
          cbi    ?0x07?, 4    ; 1094 983C
          ldi    XL, 0x10     ; 1095 E1A0
          call   avr2184      ; 1096 940E 2184
          call   avr212E      ; 1098 940E 212E
          ldi    ZL, 0xA8     ; 109A EAE8
          ldi    ZH, 0x00     ; 109B E0F0
          st     -Y, ZH       ; 109C 93FA
          st     -Y, ZL       ; 109D 93EA
          ldi    XL, 0x00     ; 109E E0A0
          ldi    XH, 0x00     ; 109F E0B0
          call   avr0796      ; 10A0 940E 0796
          ldi    ZL, 0x70     ; 10A2 E7E0
          ldi    ZH, 0x00     ; 10A3 E0F0
          st     -Y, ZH       ; 10A4 93FA
          st     -Y, ZL       ; 10A5 93EA
          ldi    XL, 0x01     ; 10A6 E0A1
          ldi    XH, 0x00     ; 10A7 E0B0
          call   avr0796      ; 10A8 940E 0796
          ldi    ZL, 0x78     ; 10AA E7E8
          ldi    ZH, 0x00     ; 10AB E0F0
          st     -Y, ZH       ; 10AC 93FA
          st     -Y, ZL       ; 10AD 93EA
          ldi    XL, 0x02     ; 10AE E0A2
          ldi    XH, 0x00     ; 10AF E0B0
          call   avr0796      ; 10B0 940E 0796
          ldi    ZL, 0x80     ; 10B2 E8E0
          ldi    ZH, 0x00     ; 10B3 E0F0
          st     -Y, ZH       ; 10B4 93FA
          st     -Y, ZL       ; 10B5 93EA
          ldi    XL, 0x03     ; 10B6 E0A3
          ldi    XH, 0x00     ; 10B7 E0B0
          call   avr0796      ; 10B8 940E 0796
          ldi    ZL, 0x88     ; 10BA E8E8
          ldi    ZH, 0x00     ; 10BB E0F0
          st     -Y, ZH       ; 10BC 93FA
          st     -Y, ZL       ; 10BD 93EA
          ldi    XL, 0x04     ; 10BE E0A4
          ldi    XH, 0x00     ; 10BF E0B0
          call   avr0796      ; 10C0 940E 0796
          ldi    ZL, 0x90     ; 10C2 E9E0
          ldi    ZH, 0x00     ; 10C3 E0F0
          st     -Y, ZH       ; 10C4 93FA
          st     -Y, ZL       ; 10C5 93EA
          ldi    XL, 0x05     ; 10C6 E0A5
          ldi    XH, 0x00     ; 10C7 E0B0
          call   avr0796      ; 10C8 940E 0796
          ldi    ZL, 0x98     ; 10CA E9E8
          ldi    ZH, 0x00     ; 10CB E0F0
          st     -Y, ZH       ; 10CC 93FA
          st     -Y, ZL       ; 10CD 93EA
          ldi    XL, 0x06     ; 10CE E0A6
          ldi    XH, 0x00     ; 10CF E0B0
          call   avr0796      ; 10D0 940E 0796
          ldi    ZL, 0xA0     ; 10D2 EAE0
          ldi    ZH, 0x00     ; 10D3 E0F0
          st     -Y, ZH       ; 10D4 93FA
          st     -Y, ZL       ; 10D5 93EA
          ldi    XL, 0x07     ; 10D6 E0A7
          ldi    XH, 0x00     ; 10D7 E0B0
          call   avr0796      ; 10D8 940E 0796
          ldi    ZL, 0xA3     ; 10DA EAE3
          out    ICR1L, ZL    ; 10DB BDE4
          ldi    ZL, 0x02     ; 10DC E0E2
          out    ICR1H, ZL    ; 10DD BDE5
          lds    XL, 0x053D   ; 10DE 91A0 053D
          cpi    XL, 0x01     ; 10E0 30A1
           brlt  avr10E9      ; 10E1 F03C
          lds    ZL, 0x053D   ; 10E2 91E0 053D
          ldi    XL, 0x0E     ; 10E4 E0AE
          muls   ZL, XL       ; 10E5 02EA
          movw   ZL r0        ; 10E6 01F0
          subi   ZL, 0x8E     ; 10E7 58EE
          rjmp   avr10EA      ; 10E8 C001
avr10E9:  ldi    ZL, 0x00     ; 10E9 E0E0
avr10EA:  out    ?0x27?, ZL   ; 10EA BDE7
          ldi    ZL, 0x00     ; 10EB E0E0
          sts    0x00B6, ZL   ; 10EC 93E0 00B6
          lds    ZL, 0x053E   ; 10EE 91E0 053E
          cpi    ZL, 0x00     ; 10F0 30E0
           breq  avr1109      ; 10F1 F0B9
          subi   ZL, 0x01     ; 10F2 50E1
          ldi    XL, 0x05     ; 10F3 E0A5
          muls   ZL, XL       ; 10F4 02EA
          movw   ZL r0        ; 10F5 01F0
          sts    0x0523, ZL   ; 10F6 93E0 0523
          sts    0x00B3, ZL   ; 10F8 93E0 00B3
          ldi    ZL, 0x83     ; 10FA E8E3
          sts    0x00B0, ZL   ; 10FB 93E0 00B0
          ldi    ZL, 0x05     ; 10FD E0E5
          sts    0x00B1, ZL   ; 10FE 93E0 00B1
          ldi    XL, 0x28     ; 1100 E2A8
          ldi    XH, 0x00     ; 1101 E0B0
          call   avr23F2      ; 1102 940E 23F2
          ldi    ZL, 0x00     ; 1104 E0E0
          sts    0x00B0, ZL   ; 1105 93E0 00B0
          sts    0x00B1, ZL   ; 1107 93E0 00B1
avr1109:  ldi    XL, 0x08     ; 1109 E0A8
          ldi    XH, 0x00     ; 110A E0B0
          call   avr2651      ; 110B 940E 2651
          cpi    ZL, 0x00     ; 110D 30E0
           brlt  avr1111      ; 110E F014
          cpi    ZL, 0x33     ; 110F 33E3
           brlt  avr1112      ; 1110 F00C
avr1111:  rjmp   avr1119      ; 1111 C007
avr1112:  ldi    XL, 0x08     ; 1112 E0A8
          ldi    XH, 0x00     ; 1113 E0B0
          call   avr2651      ; 1114 940E 2651
          sts    0x053F, ZL   ; 1116 93E0 053F
          rjmp   avr1163      ; 1118 C04A
avr1119:  call   avr212E      ; 1119 940E 212E
          ldi    XL, 0x66     ; 111B E6A6
          ldi    XH, 0x04     ; 111C E0B4
          call   avr2171      ; 111D 940E 2171
          ldi    ZL, 0x00     ; 111F E0E0
          sts    0x051D, ZL   ; 1120 93E0 051D
avr1122:  lds    XL, 0x051D   ; 1122 91A0 051D
          cpi    XL, 0x65     ; 1124 36A5
           brsh  avr115D      ; 1125 F5B8
          lds    ZL, 0x051D   ; 1126 91E0 051D
          out    OCR1BL, ZL   ; 1128 BDE8
          lsr    ZL           ; 1129 95E6
          sts    0x053F, ZL   ; 112A 93E0 053F
          ldi    ZL, 0x42     ; 112C E4E2
          ldi    ZH, 0x05     ; 112D E0F5
          st     -Y, ZH       ; 112E 93FA
          st     -Y, ZL       ; 112F 93EA
          ldi    ZL, 0x00     ; 1130 E0E0
          ldi    ZH, 0x04     ; 1131 E0F4
          st     -Y, ZH       ; 1132 93FA
          st     -Y, ZL       ; 1133 93EA
          lds    ZL, 0x053F   ; 1134 91E0 053F
          call   avr25DA      ; 1136 940E 25DA
          call   avr2636      ; 1138 940E 2636
          ldi    r24, 0x04    ; 113A E084
          call   avr230C      ; 113B 940E 230C
          adiw   YL, 0x08     ; 113D 9628
          ldi    ZL, 0x07     ; 113E E0E7
          st     -Y, ZL       ; 113F 93EA
          ldi    XL, 0x01     ; 1140 E0A1
          call   avr211D      ; 1141 940E 211D
          ldi    XL, 0x42     ; 1143 E4A2
          ldi    XH, 0x05     ; 1144 E0B5
          call   avr2162      ; 1145 940E 2162
          ldi    XL, 0xFA     ; 1147 EFAA
          ldi    XH, 0x00     ; 1148 E0B0
          call   avr23F2      ; 1149 940E 23F2
          lds    XL, 0x051D   ; 114B 91A0 051D
          cpi    XL, 0x64     ; 114D 36A4
           brne  avr1152      ; 114E F419
          ldi    ZL, 0x00     ; 114F E0E0
          sts    0x051D, ZL   ; 1150 93E0 051D
avr1152:  sbic   ?0x03?, 5    ; 1152 991D
          rjmp   avr1157      ; 1153 C003
          ldi    ZL, 0x65     ; 1154 E6E5
          sts    0x051D, ZL   ; 1155 93E0 051D
avr1157:  lds    ZL, 0x051D   ; 1157 91E0 051D
          subi   ZL, 0xFE     ; 1159 5FEE
          sts    0x051D, ZL   ; 115A 93E0 051D
          rjmp   avr1122      ; 115C CFC5
avr115D:  lds    ZL, 0x053F   ; 115D 91E0 053F
          ldi    XL, 0x08     ; 115F E0A8
          ldi    XH, 0x00     ; 1160 E0B0
          call   avr2665      ; 1161 940E 2665
avr1163:  lds    ZL, 0x053F   ; 1163 91E0 053F
          lsl    ZL           ; 1165 0FEE
          out    OCR1BL, ZL   ; 1166 BDE8
          lds    XL, 0x044D   ; 1167 91A0 044D
          lds    XH, 0x044E   ; 1169 91B0 044E
          cpi    XL, 0x72     ; 116B 37A2
          ldi    ZL, 0x75     ; 116C E7E5
          cpc    XH, ZL       ; 116D 07BE
           brlo  avr1173      ; 116E F020
          lds    XL, 0x0527   ; 116F 91A0 0527
          cpi    XL, 0x2E     ; 1171 32AE
           brsh  avr1175      ; 1172 F410
avr1173:  jmp    avr20DF      ; 1173 940C 20DF
avr1175:  call   avr212E      ; 1175 940E 212E
          clr    r4           ; 1177 2444
          clr    r5           ; 1178 2455
          ldi    ZL, 0x01     ; 1179 E0E1
          sts    0x051D, ZL   ; 117A 93E0 051D
avr117C:  lds    XL, 0x051D   ; 117C 91A0 051D
          cpi    XL, 0x11     ; 117E 31A1
           brsh  avr119B      ; 117F F4D8
          lds    ZL, 0x051D   ; 1180 91E0 051D
          ldi    ZH, 0x00     ; 1182 E0F0
          movw   r0 ZL        ; 1183 010F
          subi   ZL, 0xA9     ; 1184 5AE9
          sbci   ZH, 0xFA     ; 1185 4FFA
          ld     XL, Z        ; 1186 81A0
          ldi    XH, 0x00     ; 1187 E0B0
          sbrc   XL, 7        ; 1188 FDA7
          ldi    XH, 0xFF     ; 1189 EFBF
          movw   ZL r0        ; 118A 01F0
          subi   ZL, 0x98     ; 118B 59E8
          sbci   ZH, 0xFA     ; 118C 4FFA
          ld     ZL, Z        ; 118D 81E0
          ldi    ZH, 0x00     ; 118E E0F0
          sbrc   ZL, 7        ; 118F FDE7
          ldi    ZH, 0xFF     ; 1190 EFFF
          add    ZL, XL       ; 1191 0FEA
          adc    ZH, XH       ; 1192 1FFB
          add    r4, ZL       ; 1193 0E4E
          adc    r5, ZH       ; 1194 1E5F
          lds    ZL, 0x051D   ; 1195 91E0 051D
          subi   ZL, 0xFF     ; 1197 5FEF
          sts    0x051D, ZL   ; 1198 93E0 051D
          rjmp   avr117C      ; 119A CFE1
avr119B:  movw   ZL r4        ; 119B 01F2
          lsl    ZL           ; 119C 0FEE
          rol    ZH           ; 119D 1FFF
          cpi    ZL, 0xF0     ; 119E 3FE0
          ldi    XL, 0x0E     ; 119F E0AE
          cpc    ZH, XL       ; 11A0 07FA
           breq  avr11A3      ; 11A1 F009
avr11A2:  rjmp   $            ; 11A2 CFFF
avr11A3:  ldi    XL, 0x04     ; 11A3 E0A4
          ldi    XH, 0x00     ; 11A4 E0B0
          call   avr264D      ; 11A5 940E 264D
          adiw   ZL, 0x01     ; 11A7 9631
          call   avr265D      ; 11A8 940E 265D
          ldi    XL, 0x04     ; 11AA E0A4
          ldi    XH, 0x00     ; 11AB E0B0
          call   avr264D      ; 11AC 940E 264D
          movw   r22 ZL       ; 11AE 01BF
          movw   r0 ZL        ; 11AF 010F
          adiw   ZL, 0x31     ; 11B0 96F1
          cpi    ZL, 0x11     ; 11B1 31E1
          ldi    XL, 0x08     ; 11B2 E0A8
          cpc    ZH, XL       ; 11B3 07FA
           brlo  avr11C5      ; 11B4 F080
          movw   ZL r0        ; 11B5 01F0
          subi   ZL, 0xBB     ; 11B6 5BEB
          sbci   ZH, 0x07     ; 11B7 40F7
          cpi    ZL, 0x51     ; 11B8 35E1
          ldi    XL, 0x01     ; 11B9 E0A1
          cpc    ZH, XL       ; 11BA 07FA
           brsh  avr11C5      ; 11BB F448
          movw   XL r22       ; 11BC 01DB
          sbiw   XL, 0x01     ; 11BD 9711
          lds    ZL, 0x0519   ; 11BE 91E0 0519
          lds    ZH, 0x051A   ; 11C0 91F0 051A
          cp     ZL, XL       ; 11C2 17EA
          cpc    ZH, XH       ; 11C3 07FB
           breq  avr11D8      ; 11C4 F099
avr11C5:  ldi    XL, 0xEE     ; 11C5 EEAE
          ldi    XH, 0x01     ; 11C6 E0B1
          call   avr0357      ; 11C7 940E 0357
          ldi    XL, 0x74     ; 11C9 E7A4
          ldi    XH, 0x04     ; 11CA E0B4
          call   avr2171      ; 11CB 940E 2171
          ldi    XL, 0xE8     ; 11CD EEA8
          ldi    XH, 0x01     ; 11CE E0B1
          call   avr0357      ; 11CF 940E 0357
          ldi    XL, 0x04     ; 11D1 E0A4
          ldi    XH, 0x00     ; 11D2 E0B0
          ldi    ZL, 0x22     ; 11D3 E2E2
          ldi    ZH, 0xC8     ; 11D4 ECF8
          call   avr265D      ; 11D5 940E 265D
avr11D7:  rjmp   $            ; 11D7 CFFF
avr11D8:  lds    XL, 0x044D   ; 11D8 91A0 044D
          lds    XH, 0x044E   ; 11DA 91B0 044E
          cpi    XL, 0x30     ; 11DC 33A0
          ldi    ZL, 0x75     ; 11DD E7E5
          cpc    XH, ZL       ; 11DE 07BE
           brlo  avr11E4      ; 11DF F020
          lds    XL, 0x0527   ; 11E0 91A0 0527
          cpi    XL, 0x2D     ; 11E2 32AD
           brsh  avr11E5      ; 11E3 F408
avr11E4:  rjmp   $            ; 11E4 CFFF
avr11E5:  lds    XL, 0x056B   ; 11E5 91A0 056B
          lds    ZL, 0x056C   ; 11E7 91E0 056C
          add    XL, ZL       ; 11E9 0FAE
          cpi    XL, 0x89     ; 11EA 38A9
           brne  avr1201      ; 11EB F4A9
          lds    XL, 0x056D   ; 11EC 91A0 056D
          lds    ZL, 0x056E   ; 11EE 91E0 056E
          add    XL, ZL       ; 11F0 0FAE
          cpi    XL, 0x9C     ; 11F1 39AC
           brne  avr1201      ; 11F2 F471
          lds    XL, 0x0559   ; 11F3 91A0 0559
          lds    ZL, 0x055E   ; 11F5 91E0 055E
          add    XL, ZL       ; 11F7 0FAE
          cpi    XL, 0x90     ; 11F8 39A0
           brne  avr1201      ; 11F9 F439
          lds    XL, 0x055F   ; 11FA 91A0 055F
          lds    ZL, 0x0560   ; 11FC 91E0 0560
          add    XL, ZL       ; 11FE 0FAE
          cpi    XL, 0xDE     ; 11FF 3DAE
           breq  avr1203      ; 1200 F011
avr1201:  jmp    avr20DF      ; 1201 940C 20DF
avr1203:  lds    XL, 0x044B   ; 1203 91A0 044B
          lds    XH, 0x044C   ; 1205 91B0 044C
          cpi    XL, 0xD0     ; 1207 3DA0
          ldi    ZL, 0x07     ; 1208 E0E7
          cpc    XH, ZL       ; 1209 07BE
           brlo  avr120F      ; 120A F020
          cpi    XL, 0x11     ; 120B 31A1
          ldi    ZL, 0x09     ; 120C E0E9
          cpc    XH, ZL       ; 120D 07BE
           brlo  avr1211      ; 120E F010
avr120F:  jmp    avr20DF      ; 120F 940C 20DF
avr1211:  ldi    XL, 0x10     ; 1211 E1A0
          ldi    XH, 0x00     ; 1212 E0B0
          call   avr2651      ; 1213 940E 2651
          cpi    ZL, 0x01     ; 1215 30E1
           brlo  avr1219      ; 1216 F010
          cpi    ZL, 0x05     ; 1217 30E5
           brlo  avr121A      ; 1218 F008
avr1219:  rjmp   avr1226      ; 1219 C00C
avr121A:  call   avr212E      ; 121A 940E 212E
          ldi    XL, 0x81     ; 121C E8A1
          ldi    XH, 0x04     ; 121D E0B4
          call   avr2171      ; 121E 940E 2171
          call   avr0702      ; 1220 940E 0702
          call   avr0773      ; 1222 940E 0773
          cpi    ZL, 0x00     ; 1224 30E0
           breq  avr121A      ; 1225 F3A1
avr1226:  call   avr212E      ; 1226 940E 212E
          ldi    XL, 0x57     ; 1228 E5A7
          ldi    XH, 0x05     ; 1229 E0B5
          call   avr2162      ; 122A 940E 2162
          ldi    XL, 0x25     ; 122C E2A5
          ldi    XH, 0x00     ; 122D E0B0
          call   avr23F2      ; 122E 940E 23F2
          ldi    XL, 0x68     ; 1230 E6A8
          ldi    XH, 0x05     ; 1231 E0B5
          call   avr2162      ; 1232 940E 2162
          ldi    XL, 0xE4     ; 1234 EEA4
          ldi    XH, 0x03     ; 1235 E0B3
          call   avr23F2      ; 1236 940E 23F2
          ldi    ZL, 0x00     ; 1238 E0E0
          sts    0x051D, ZL   ; 1239 93E0 051D
avr123B:  lds    ZL, 0x0527   ; 123B 91E0 0527
          lds    XL, 0x051D   ; 123D 91A0 051D
          cp     XL, ZL       ; 123F 17AE
           brsh  avr124D      ; 1240 F460
          lds    XL, 0x044D   ; 1241 91A0 044D
          lds    XH, 0x044E   ; 1243 91B0 044E
          call   avr0357      ; 1245 940E 0357
          lds    ZL, 0x051D   ; 1247 91E0 051D
          subi   ZL, 0xFF     ; 1249 5FEF
          sts    0x051D, ZL   ; 124A 93E0 051D
          rjmp   avr123B      ; 124C CFEE
avr124D:  call   avr212E      ; 124D 940E 212E
          ldi    XL, 0x8A     ; 124F E8AA
          ldi    XH, 0x04     ; 1250 E0B4
          call   avr2171      ; 1251 940E 2171
          lds    ZL, 0x0519   ; 1253 91E0 0519
          lds    ZH, 0x051A   ; 1255 91F0 051A
          subi   ZL, 0xD5     ; 1257 5DE5
          sbci   ZH, 0x07     ; 1258 40F7
          movw   r4 ZL        ; 1259 012F
          ldi    ZL, 0x36     ; 125A E3E6
          ldi    ZH, 0x01     ; 125B E0F1
          sub    ZL, r4       ; 125C 19E4
          sbc    ZH, r5       ; 125D 09F5
          movw   r4 ZL        ; 125E 012F
          lsl    ZL           ; 125F 0FEE
          rol    ZH           ; 1260 1FFF
          sbiw   ZL, 0x02     ; 1261 9732
           brlo  avr126A      ; 1262 F038
          movw   ZL r4        ; 1263 01F2
          call   avr25D0      ; 1264 940E 25D0
          cpi    ZL, 0xB1     ; 1266 3BE1
          ldi    XL, 0x04     ; 1267 E0A4
          cpc    ZH, XL       ; 1268 07FA
           brlo  avr126B      ; 1269 F008
avr126A:  rjmp   $            ; 126A CFFF
avr126B:  ldi    ZL, 0x42     ; 126B E4E2
          ldi    ZH, 0x05     ; 126C E0F5
          st     -Y, ZH       ; 126D 93FA
          st     -Y, ZL       ; 126E 93EA
          ldi    ZL, 0xCB     ; 126F ECEB
          ldi    ZH, 0x02     ; 1270 E0F2
          st     -Y, ZH       ; 1271 93FA
          st     -Y, ZL       ; 1272 93EA
          movw   ZL r4        ; 1273 01F2
          clr    r22          ; 1274 2766
          clr    r23          ; 1275 2777
          call   avr2636      ; 1276 940E 2636
          ldi    r24, 0x04    ; 1278 E084
          call   avr230C      ; 1279 940E 230C
          adiw   YL, 0x08     ; 127B 9628
          ldi    ZL, 0x07     ; 127C E0E7
          st     -Y, ZL       ; 127D 93EA
          ldi    XL, 0x01     ; 127E E0A1
          call   avr211D      ; 127F 940E 211D
          ldi    XL, 0x42     ; 1281 E4A2
          ldi    XH, 0x05     ; 1282 E0B5
          call   avr2162      ; 1283 940E 2162
          ldi    XL, 0xDF     ; 1285 EDAF
          ldi    XH, 0x03     ; 1286 E0B3
          call   avr23F2      ; 1287 940E 23F2
          ldi    ZL, 0x00     ; 1289 E0E0
          sts    0x051D, ZL   ; 128A 93E0 051D
avr128C:  lds    ZL, 0x0527   ; 128C 91E0 0527
          lds    XL, 0x051D   ; 128E 91A0 051D
          cp     XL, ZL       ; 1290 17AE
           brsh  avr129E      ; 1291 F460
          lds    XL, 0x044D   ; 1292 91A0 044D
          lds    XH, 0x044E   ; 1294 91B0 044E
          call   avr0357      ; 1296 940E 0357
          lds    ZL, 0x051D   ; 1298 91E0 051D
          subi   ZL, 0xFF     ; 129A 5FEF
          sts    0x051D, ZL   ; 129B 93E0 051D
          rjmp   avr128C      ; 129D CFEE
avr129E:  cli                 ; 129E 94F8
          call   avr0437      ; 129F 940E 0437
avr12A1:  lds    ZL, 0x0526   ; 12A1 91E0 0526
          cpi    ZL, 0x00     ; 12A3 30E0
           breq  avr12A7      ; 12A4 F011
          jmp    avr1FDD      ; 12A5 940C 1FDD
avr12A7:  ldi    ZL, 0x00     ; 12A7 E0E0
          sts    0x051D, ZL   ; 12A8 93E0 051D
avr12AA:  lds    XL, 0x051D   ; 12AA 91A0 051D
          cpi    XL, 0x0E     ; 12AC 30AE
           brlo  avr12AF      ; 12AD F008
          rjmp   avr13BB      ; 12AE C10C
avr12AF:  lds    ZL, 0x051D   ; 12AF 91E0 051D
          lds    XL, 0x051E   ; 12B1 91A0 051E
          add    ZL, XL       ; 12B3 0FEA
          sts    0x051F, ZL   ; 12B4 93E0 051F
          ldi    ZL, 0xFF     ; 12B6 EFEF
          ldi    ZH, 0x01     ; 12B7 E0F1
          sub    ZL, r10      ; 12B8 19EA
          sbc    ZH, r11      ; 12B9 09FB
          sts    0x0445, ZL   ; 12BA 93E0 0445
          sts    0x0446, ZH   ; 12BC 93F0 0446
          lds    ZL, 0x007A   ; 12BE 91E0 007A
          ori    ZL, 0x40     ; 12C0 64E0
          sts    0x007A, ZL   ; 12C1 93E0 007A
avr12C3:  lds    ZL, 0x007A   ; 12C3 91E0 007A
          andi   ZL, 0x40     ; 12C5 74E0
           brne  avr12C3      ; 12C6 F7E1
          lds    XL, 0x0445   ; 12C7 91A0 0445
          lds    XH, 0x0446   ; 12C9 91B0 0446
          call   avr0357      ; 12CB 940E 0357
          cbi    ?0x05?, 2    ; 12CD 982A
          movw   XL r10       ; 12CE 01D5
          call   avr0357      ; 12CF 940E 0357
          sbi    ?0x05?, 2    ; 12D1 9A2A
          nop                 ; 12D2 0000
          ldi    r24, 0x05    ; 12D3 E085
          ldi    r25, 0x00    ; 12D4 E090
avr12D5:  sbiw   r24, 0x01    ; 12D5 9701
           brne  avr12D5      ; 12D6 F7F1
avr12D7:  lds    ZL, 0x051F   ; 12D7 91E0 051F
          subi   ZL, 0x01     ; 12D9 50E1
          sts    0x051F, ZL   ; 12DA 93E0 051F
          cpi    ZL, 0x00     ; 12DC 30E0
           breq  avr12E5      ; 12DD F039
          nop                 ; 12DE 0000
          nop                 ; 12DF 0000
          ldi    r24, 0x05    ; 12E0 E085
          ldi    r25, 0x00    ; 12E1 E090
avr12E2:  sbiw   r24, 0x01    ; 12E2 9701
           brne  avr12E2      ; 12E3 F7F1
          rjmp   avr12D7      ; 12E4 CFF2
avr12E5:  ldi    ZL, 0x00     ; 12E5 E0E0
          out    ICR1L, ZL    ; 12E6 BDE4
          out    ICR1H, ZL    ; 12E7 BDE5
          lds    ZL, 0x007A   ; 12E8 91E0 007A
          ori    ZL, 0x40     ; 12EA 64E0
          sts    0x007A, ZL   ; 12EB 93E0 007A
avr12ED:  lds    ZL, 0x007A   ; 12ED 91E0 007A
          andi   ZL, 0x40     ; 12EF 74E0
           brne  avr12ED      ; 12F0 F7E1
          lds    ZL, 0x0078   ; 12F1 91E0 0078
          lds    ZH, 0x0079   ; 12F3 91F0 0079
          sts    0x0437, ZL   ; 12F5 93E0 0437
          sts    0x0438, ZH   ; 12F7 93F0 0438
          lds    ZL, 0x007A   ; 12F9 91E0 007A
          ori    ZL, 0x40     ; 12FB 64E0
          sts    0x007A, ZL   ; 12FC 93E0 007A
avr12FE:  lds    ZL, 0x007A   ; 12FE 91E0 007A
          andi   ZL, 0x40     ; 1300 74E0
           brne  avr12FE      ; 1301 F7E1
          lds    ZL, 0x0078   ; 1302 91E0 0078
          lds    ZH, 0x0079   ; 1304 91F0 0079
          sts    0x0439, ZL   ; 1306 93E0 0439
          sts    0x043A, ZH   ; 1308 93F0 043A
          lds    ZL, 0x007A   ; 130A 91E0 007A
          ori    ZL, 0x40     ; 130C 64E0
          sts    0x007A, ZL   ; 130D 93E0 007A
avr130F:  lds    ZL, 0x007A   ; 130F 91E0 007A
          andi   ZL, 0x40     ; 1311 74E0
           brne  avr130F      ; 1312 F7E1
          lds    ZL, 0x0078   ; 1313 91E0 0078
          lds    ZH, 0x0079   ; 1315 91F0 0079
          sts    0x043B, ZL   ; 1317 93E0 043B
          sts    0x043C, ZH   ; 1319 93F0 043C
          lds    ZL, 0x007A   ; 131B 91E0 007A
          ori    ZL, 0x40     ; 131D 64E0
          sts    0x007A, ZL   ; 131E 93E0 007A
avr1320:  lds    ZL, 0x007A   ; 1320 91E0 007A
          andi   ZL, 0x40     ; 1322 74E0
           brne  avr1320      ; 1323 F7E1
          lds    ZL, 0x0078   ; 1324 91E0 0078
          lds    ZH, 0x0079   ; 1326 91F0 0079
          sts    0x043D, ZL   ; 1328 93E0 043D
          sts    0x043E, ZH   ; 132A 93F0 043E
          lds    ZL, 0x007A   ; 132C 91E0 007A
          ori    ZL, 0x40     ; 132E 64E0
          sts    0x007A, ZL   ; 132F 93E0 007A
avr1331:  lds    ZL, 0x007A   ; 1331 91E0 007A
          andi   ZL, 0x40     ; 1333 74E0
           brne  avr1331      ; 1334 F7E1
          lds    ZL, 0x0078   ; 1335 91E0 0078
          lds    ZH, 0x0079   ; 1337 91F0 0079
          sts    0x043F, ZL   ; 1339 93E0 043F
          sts    0x0440, ZH   ; 133B 93F0 0440
          ldi    ZL, 0xA3     ; 133D EAE3
          out    ICR1L, ZL    ; 133E BDE4
          ldi    ZL, 0x02     ; 133F E0E2
          out    ICR1H, ZL    ; 1340 BDE5
          lds    ZL, 0x051D   ; 1341 91E0 051D
          ldi    XL, 0x6F     ; 1343 E6AF
          ldi    XH, 0x03     ; 1344 E0B3
          ldi    ZH, 0x00     ; 1345 E0F0
          lsl    ZL           ; 1346 0FEE
          rol    ZH           ; 1347 1FFF
          add    ZL, XL       ; 1348 0FEA
          adc    ZH, XH       ; 1349 1FFB
          lds    XL, 0x0437   ; 134A 91A0 0437
          lds    XH, 0x0438   ; 134C 91B0 0438
          st     Z, XL        ; 134E 83A0
          std    Z+1, XH      ; 134F 83B1
          lds    ZL, 0x051D   ; 1350 91E0 051D
          subi   ZL, 0xF2     ; 1352 5FE2
          ldi    XL, 0x6F     ; 1353 E6AF
          ldi    XH, 0x03     ; 1354 E0B3
          ldi    ZH, 0x00     ; 1355 E0F0
          lsl    ZL           ; 1356 0FEE
          rol    ZH           ; 1357 1FFF
          add    ZL, XL       ; 1358 0FEA
          adc    ZH, XH       ; 1359 1FFB
          lds    XL, 0x0439   ; 135A 91A0 0439
          lds    XH, 0x043A   ; 135C 91B0 043A
          st     Z, XL        ; 135E 83A0
          std    Z+1, XH      ; 135F 83B1
          lds    ZL, 0x051D   ; 1360 91E0 051D
          subi   ZL, 0xE4     ; 1362 5EE4
          ldi    XL, 0x6F     ; 1363 E6AF
          ldi    XH, 0x03     ; 1364 E0B3
          ldi    ZH, 0x00     ; 1365 E0F0
          lsl    ZL           ; 1366 0FEE
          rol    ZH           ; 1367 1FFF
          add    ZL, XL       ; 1368 0FEA
          adc    ZH, XH       ; 1369 1FFB
          lds    XL, 0x043B   ; 136A 91A0 043B
          lds    XH, 0x043C   ; 136C 91B0 043C
          st     Z, XL        ; 136E 83A0
          std    Z+1, XH      ; 136F 83B1
          lds    ZL, 0x051D   ; 1370 91E0 051D
          subi   ZL, 0xD6     ; 1372 5DE6
          ldi    XL, 0x6F     ; 1373 E6AF
          ldi    XH, 0x03     ; 1374 E0B3
          ldi    ZH, 0x00     ; 1375 E0F0
          lsl    ZL           ; 1376 0FEE
          rol    ZH           ; 1377 1FFF
          add    ZL, XL       ; 1378 0FEA
          adc    ZH, XH       ; 1379 1FFB
          lds    XL, 0x043D   ; 137A 91A0 043D
          lds    XH, 0x043E   ; 137C 91B0 043E
          st     Z, XL        ; 137E 83A0
          std    Z+1, XH      ; 137F 83B1
          lds    ZL, 0x051D   ; 1380 91E0 051D
          subi   ZL, 0xC8     ; 1382 5CE8
          ldi    XL, 0x6F     ; 1383 E6AF
          ldi    XH, 0x03     ; 1384 E0B3
          ldi    ZH, 0x00     ; 1385 E0F0
          lsl    ZL           ; 1386 0FEE
          rol    ZH           ; 1387 1FFF
          add    ZL, XL       ; 1388 0FEA
          adc    ZH, XH       ; 1389 1FFB
          lds    XL, 0x043F   ; 138A 91A0 043F
          lds    XH, 0x0440   ; 138C 91B0 0440
          st     Z, XL        ; 138E 83A0
          std    Z+1, XH      ; 138F 83B1
          lds    XL, 0x051D   ; 1390 91A0 051D
          cpi    XL, 0x0D     ; 1392 30AD
           brsh  avr13B5      ; 1393 F508
          lds    XL, 0x051E   ; 1394 91A0 051E
          ldi    ZL, 0x73     ; 1396 E7E3
          sub    ZL, XL       ; 1397 1BEA
          lds    XL, 0x051D   ; 1398 91A0 051D
          sub    ZL, XL       ; 139A 1BEA
          sts    0x051F, ZL   ; 139B 93E0 051F
          nop                 ; 139D 0000
          ldi    r24, 0x05    ; 139E E085
          ldi    r25, 0x00    ; 139F E090
avr13A0:  sbiw   r24, 0x01    ; 13A0 9701
           brne  avr13A0      ; 13A1 F7F1
avr13A2:  lds    ZL, 0x051F   ; 13A2 91E0 051F
          subi   ZL, 0x01     ; 13A4 50E1
          sts    0x051F, ZL   ; 13A5 93E0 051F
          cpi    ZL, 0x00     ; 13A7 30E0
           breq  avr13B0      ; 13A8 F039
          nop                 ; 13A9 0000
          nop                 ; 13AA 0000
          ldi    r24, 0x05    ; 13AB E085
          ldi    r25, 0x00    ; 13AC E090
avr13AD:  sbiw   r24, 0x01    ; 13AD 9701
           brne  avr13AD      ; 13AE F7F1
          rjmp   avr13A2      ; 13AF CFF2
avr13B0:  movw   XL r8        ; 13B0 01D4
          subi   XL, 0x44     ; 13B1 54A4
          sbci   XH, 0x03     ; 13B2 40B3
          call   avr0357      ; 13B3 940E 0357
avr13B5:  lds    ZL, 0x051D   ; 13B5 91E0 051D
          subi   ZL, 0xFF     ; 13B7 5FEF
          sts    0x051D, ZL   ; 13B8 93E0 051D
          rjmp   avr12AA      ; 13BA CEEF
avr13BB:  ldi    ZL, 0xBD     ; 13BB EBED
          ldi    ZH, 0x0C     ; 13BC E0FC
          sts    0x0437, ZL   ; 13BD 93E0 0437
          sts    0x0438, ZH   ; 13BF 93F0 0438
          movw   ZL YL        ; 13C1 01FE
          subi   ZL, 0x9E     ; 13C2 59EE
          sbci   ZH, 0xFE     ; 13C3 4FFE
          ld     ZL, Z        ; 13C4 81E0
          cpi    ZL, 0x00     ; 13C5 30E0
           breq  avr13D1      ; 13C6 F051
          lds    ZL, 0x0437   ; 13C7 91E0 0437
          lds    ZH, 0x0438   ; 13C9 91F0 0438
          subi   ZL, 0x50     ; 13CB 55E0
          sbci   ZH, 0xFB     ; 13CC 4FFB
          sts    0x0437, ZL   ; 13CD 93E0 0437
          sts    0x0438, ZH   ; 13CF 93F0 0438
avr13D1:  lds    XL, 0x0524   ; 13D1 91A0 0524
          cpi    XL, 0x01     ; 13D3 30A1
           brne  avr13DF      ; 13D4 F451
          lds    ZL, 0x0437   ; 13D5 91E0 0437
          lds    ZH, 0x0438   ; 13D7 91F0 0438
          subi   ZL, 0xA8     ; 13D9 5AE8
          sbci   ZH, 0xFD     ; 13DA 4FFD
          sts    0x0437, ZL   ; 13DB 93E0 0437
          sts    0x0438, ZH   ; 13DD 93F0 0438
avr13DF:  lds    XL, 0x0524   ; 13DF 91A0 0524
          cpi    XL, 0x02     ; 13E1 30A2
           brne  avr13ED      ; 13E2 F451
          lds    ZL, 0x0437   ; 13E3 91E0 0437
          lds    ZH, 0x0438   ; 13E5 91F0 0438
          subi   ZL, 0xEC     ; 13E7 5EEC
          sbci   ZH, 0xFA     ; 13E8 4FFA
          sts    0x0437, ZL   ; 13E9 93E0 0437
          sts    0x0438, ZH   ; 13EB 93F0 0438
avr13ED:  lds    ZL, 0x0437   ; 13ED 91E0 0437
          lds    ZH, 0x0438   ; 13EF 91F0 0438
          cp     ZL, r8       ; 13F1 15E8
          cpc    ZH, r9       ; 13F2 05F9
           brsh  avr13FF      ; 13F3 F458
          lds    XL, 0x0437   ; 13F4 91A0 0437
          lds    XH, 0x0438   ; 13F6 91B0 0438
          movw   ZL r8        ; 13F8 01F4
          sub    ZL, XL       ; 13F9 1BEA
          sbc    ZH, XH       ; 13FA 0BFB
          adiw   ZL, 0x06     ; 13FB 9636
          movw   XL ZL        ; 13FC 01DF
          call   avr0357      ; 13FD 940E 0357
avr13FF:  ldi    ZL, 0x41     ; 13FF E4E1
          sts    0x007C, ZL   ; 1400 93E0 007C
          clr    r4           ; 1402 2444
          clr    r5           ; 1403 2455
          lds    ZL, 0x052B   ; 1404 91E0 052B
          sts    0x051D, ZL   ; 1406 93E0 051D
avr1408:  lds    ZL, 0x052C   ; 1408 91E0 052C
          lds    XL, 0x051D   ; 140A 91A0 051D
          cp     XL, ZL       ; 140C 17AE
           brsh  avr1421      ; 140D F498
          lds    ZL, 0x051D   ; 140E 91E0 051D
          ldi    XL, 0x6F     ; 1410 E6AF
          ldi    XH, 0x03     ; 1411 E0B3
          ldi    ZH, 0x00     ; 1412 E0F0
          lsl    ZL           ; 1413 0FEE
          rol    ZH           ; 1414 1FFF
          add    XL, ZL       ; 1415 0FAE
          adc    XH, ZH       ; 1416 1FBF
          call   avr262E      ; 1417 940E 262E
          add    r4, ZL       ; 1419 0E4E
          adc    r5, ZH       ; 141A 1E5F
          lds    ZL, 0x051D   ; 141B 91E0 051D
          subi   ZL, 0xFF     ; 141D 5FEF
          sts    0x051D, ZL   ; 141E 93E0 051D
          rjmp   avr1408      ; 1420 CFE7
avr1421:  std    Y+25, r4     ; 1421 8E49
          std    Y+26, r5     ; 1422 8E5A
          mov    r0, r12      ; 1423 2C0C
          or     r0, r13      ; 1424 280D
           breq  avr1435      ; 1425 F079
          ldd    XL, Y+25     ; 1426 8DA9
          ldd    XH, Y+26     ; 1427 8DBA
          clr    r24          ; 1428 2788
          clr    r25          ; 1429 2799
          ldd    ZL, Y+27     ; 142A 8DEB
          ldd    ZH, Y+28     ; 142B 8DFC
          clr    r22          ; 142C 2766
          clr    r23          ; 142D 2777
          call   avr25BF      ; 142E 940E 25BF
          movw   ZL XL        ; 1430 01FD
          movw   r22 r24      ; 1431 01BC
          call   avr25D5      ; 1432 940E 25D5
          movw   r4 ZL        ; 1434 012F
avr1435:  ldd    ZL, Y+25     ; 1435 8DE9
          ldd    ZH, Y+26     ; 1436 8DFA
          std    Y+27, ZL     ; 1437 8FEB
          std    Y+28, ZH     ; 1438 8FFC
          ldi    ZL, 0x00     ; 1439 E0E0
          sts    0x0441, ZL   ; 143A 93E0 0441
          sts    0x0442, ZL   ; 143C 93E0 0442
          mov    r0, r12      ; 143E 2C0C
          or     r0, r13      ; 143F 280D
           breq  avr1442      ; 1440 F009
          rjmp   avr14E8      ; 1441 C0A6
avr1442:  lds    ZL, 0x0451   ; 1442 91E0 0451
          lds    ZH, 0x0452   ; 1444 91F0 0452
          sbiw   ZL, 0x00     ; 1446 9730
           brne  avr147F      ; 1447 F5B9
          ldi    ZL, 0x00     ; 1448 E0E0
          sts    0x051D, ZL   ; 1449 93E0 051D
avr144B:  lds    XL, 0x051D   ; 144B 91A0 051D
          cpi    XL, 0x1E     ; 144D 31AE
           brsh  avr147E      ; 144E F578
          lds    ZL, 0x051D   ; 144F 91E0 051D
          ldi    ZH, 0x00     ; 1451 E0F0
          movw   XL YL        ; 1452 01DE
          subi   XL, 0x5F     ; 1453 55AF
          sbci   XH, 0xFF     ; 1454 4FBF
          lsl    ZL           ; 1455 0FEE
          rol    ZH           ; 1456 1FFF
          add    XL, ZL       ; 1457 0FAE
          adc    XH, ZH       ; 1458 1FBF
          ldi    ZL, 0x00     ; 1459 E0E0
          ldi    ZH, 0x00     ; 145A E0F0
          st     X+, ZL       ; 145B 93ED
          st     X, ZH        ; 145C 93FC
          lds    ZL, 0x051D   ; 145D 91E0 051D
          ldi    ZH, 0x00     ; 145F E0F0
          movw   XL YL        ; 1460 01DE
          subi   XL, 0x9B     ; 1461 59AB
          sbci   XH, 0xFF     ; 1462 4FBF
          lsl    ZL           ; 1463 0FEE
          rol    ZH           ; 1464 1FFF
          add    XL, ZL       ; 1465 0FAE
          adc    XH, ZH       ; 1466 1FBF
          ldi    ZL, 0x00     ; 1467 E0E0
          ldi    ZH, 0x00     ; 1468 E0F0
          st     X+, ZL       ; 1469 93ED
          st     X, ZH        ; 146A 93FC
          lds    ZL, 0x051D   ; 146B 91E0 051D
          ldi    ZH, 0x00     ; 146D E0F0
          movw   XL YL        ; 146E 01DE
          adiw   XL, 0x29     ; 146F 9699
          lsl    ZL           ; 1470 0FEE
          rol    ZH           ; 1471 1FFF
          add    XL, ZL       ; 1472 0FAE
          adc    XH, ZH       ; 1473 1FBF
          ldi    ZL, 0x00     ; 1474 E0E0
          ldi    ZH, 0x00     ; 1475 E0F0
          st     X+, ZL       ; 1476 93ED
          st     X, ZH        ; 1477 93FC
          lds    ZL, 0x051D   ; 1478 91E0 051D
          subi   ZL, 0xFF     ; 147A 5FEF
          sts    0x051D, ZL   ; 147B 93E0 051D
          rjmp   avr144B      ; 147D CFCD
avr147E:  ldi    r21, 0x00    ; 147E E050
avr147F:  ldi    ZL, 0x01     ; 147F E0E1
          sts    0x051D, ZL   ; 1480 93E0 051D
avr1482:  lds    XL, 0x051D   ; 1482 91A0 051D
          cpi    XL, 0x06     ; 1484 30A6
           brsh  avr14A7      ; 1485 F508
          lds    ZL, 0x051D   ; 1486 91E0 051D
          ldi    XL, 0x4F     ; 1488 E4AF
          ldi    XH, 0x04     ; 1489 E0B4
          ldi    ZH, 0x00     ; 148A E0F0
          lsl    ZL           ; 148B 0FEE
          rol    ZH           ; 148C 1FFF
          add    XL, ZL       ; 148D 0FAE
          adc    XH, ZH       ; 148E 1FBF
          call   avr262E      ; 148F 940E 262E
          sbiw   ZL, 0x00     ; 1491 9730
           brne  avr14A1      ; 1492 F471
          lds    ZL, 0x051D   ; 1493 91E0 051D
          ldi    XL, 0x4F     ; 1495 E4AF
          ldi    XH, 0x04     ; 1496 E0B4
          ldi    ZH, 0x00     ; 1497 E0F0
          lsl    ZL           ; 1498 0FEE
          rol    ZH           ; 1499 1FFF
          add    ZL, XL       ; 149A 0FEA
          adc    ZH, XH       ; 149B 1FFB
          st     Z, r4        ; 149C 8240
          std    Z+1, r5      ; 149D 8251
          ldi    ZL, 0x06     ; 149E E0E6
          sts    0x051D, ZL   ; 149F 93E0 051D
avr14A1:  lds    ZL, 0x051D   ; 14A1 91E0 051D
          subi   ZL, 0xFF     ; 14A3 5FEF
          sts    0x051D, ZL   ; 14A4 93E0 051D
          rjmp   avr1482      ; 14A6 CFDB
avr14A7:  lds    ZL, 0x0459   ; 14A7 91E0 0459
          lds    ZH, 0x045A   ; 14A9 91F0 045A
          sbiw   ZL, 0x00     ; 14AB 9730
           breq  avr14DB      ; 14AC F171
          lds    XL, 0x0451   ; 14AD 91A0 0451
          lds    XH, 0x0452   ; 14AF 91B0 0452
          clr    r24          ; 14B1 2788
          clr    r25          ; 14B2 2799
          lds    ZL, 0x0453   ; 14B3 91E0 0453
          lds    ZH, 0x0454   ; 14B5 91F0 0454
          clr    r22          ; 14B7 2766
          clr    r23          ; 14B8 2777
          call   avr25BF      ; 14B9 940E 25BF
          lds    ZL, 0x0455   ; 14BB 91E0 0455
          lds    ZH, 0x0456   ; 14BD 91F0 0456
          clr    r22          ; 14BF 2766
          clr    r23          ; 14C0 2777
          call   avr25BF      ; 14C1 940E 25BF
          lds    ZL, 0x0457   ; 14C3 91E0 0457
          lds    ZH, 0x0458   ; 14C5 91F0 0458
          clr    r22          ; 14C7 2766
          clr    r23          ; 14C8 2777
          call   avr25BF      ; 14C9 940E 25BF
          lds    ZL, 0x0459   ; 14CB 91E0 0459
          lds    ZH, 0x045A   ; 14CD 91F0 045A
          clr    r22          ; 14CF 2766
          clr    r23          ; 14D0 2777
          call   avr25BF      ; 14D1 940E 25BF
          ldi    ZL, 0x05     ; 14D3 E0E5
          ldi    ZH, 0x00     ; 14D4 E0F0
          ldi    r22, 0x00    ; 14D5 E060
          ldi    r23, 0x00    ; 14D6 E070
          call   avr2606      ; 14D7 940E 2606
          sbiw   ZL, 0x01     ; 14D9 9731
          movw   r12 ZL       ; 14DA 016F
avr14DB:  ldi    ZL, 0x04     ; 14DB E0E4
          sts    0x0528, ZL   ; 14DC 93E0 0528
          ldi    ZL, 0x00     ; 14DE E0E0
          st     -Y, ZL       ; 14DF 93EA
          ldi    XL, 0x01     ; 14E0 E0A1
          call   avr211D      ; 14E1 940E 211D
          ldi    XL, 0x9A     ; 14E3 E9AA
          ldi    XH, 0x04     ; 14E4 E0B4
          call   avr2171      ; 14E5 940E 2171
          rjmp   avr1BCA      ; 14E7 C6E2
avr14E8:  cp     r4, r12      ; 14E8 144C
          cpc    r5, r13      ; 14E9 045D
           brsh  avr14F3      ; 14EA F440
          movw   XL r12       ; 14EB 01D6
          sub    XL, r4       ; 14EC 19A4
          sbc    XH, r5       ; 14ED 09B5
          mov    ZL, r17      ; 14EE 2FE1
          ldi    ZH, 0x00     ; 14EF E0F0
          call   avr25F3      ; 14F0 940E 25F3
          rjmp   avr14F5      ; 14F2 C002
avr14F3:  ldi    ZL, 0x00     ; 14F3 E0E0
          ldi    ZH, 0x00     ; 14F4 E0F0
avr14F5:  sts    0x0449, ZL   ; 14F5 93E0 0449
          sts    0x044A, ZH   ; 14F7 93F0 044A
          lds    XL, 0x0556   ; 14F9 91A0 0556
          ldi    ZL, 0x0B     ; 14FB E0EB
          sub    ZL, XL       ; 14FC 1BEA
          lds    XL, 0x052A   ; 14FD 91A0 052A
          ldi    XH, 0x00     ; 14FF E0B0
          ldi    ZH, 0x00     ; 1500 E0F0
          sbrc   ZL, 7        ; 1501 FDE7
          ldi    ZH, 0xFF     ; 1502 EFFF
          cp     XL, ZL       ; 1503 17AE
          cpc    XH, ZH       ; 1504 07BF
           brge  avr1516      ; 1505 F484
          lds    ZL, 0x052A   ; 1506 91E0 052A
          cpi    ZL, 0x00     ; 1508 30E0
           breq  avr1515      ; 1509 F059
          movw   XL r4        ; 150A 01D2
          subi   XL, 0xB0     ; 150B 5BA0
          sbci   XH, 0xFF     ; 150C 4FBF
          ldi    ZL, 0x03     ; 150D E0E3
          mul    ZL, r17      ; 150E 9FE1
          movw   ZL r0        ; 150F 01F0
          add    XL, ZL       ; 1510 0FAE
          adc    XH, ZH       ; 1511 1FBF
          cp     XL, r12      ; 1512 15AC
          cpc    XH, r13      ; 1513 05BD
           brlo  avr1516      ; 1514 F008
avr1515:  rjmp   avr151E      ; 1515 C008
avr1516:  lds    ZL, 0x0449   ; 1516 91E0 0449
          lds    ZH, 0x044A   ; 1518 91F0 044A
          sts    0x0441, ZL   ; 151A 93E0 0441
          sts    0x0442, ZH   ; 151C 93F0 0442
avr151E:  lds    ZL, 0x0449   ; 151E 91E0 0449
          lds    ZH, 0x044A   ; 1520 91F0 044A
          sbiw   ZL, 0x00     ; 1522 9730
           breq  avr1528      ; 1523 F021
          lds    ZL, 0x052A   ; 1524 91E0 052A
          subi   ZL, 0xFF     ; 1526 5FEF
          rjmp   avr1529      ; 1527 C001
avr1528:  ldi    ZL, 0x00     ; 1528 E0E0
avr1529:  sts    0x052A, ZL   ; 1529 93E0 052A
          lds    XL, 0x052A   ; 152B 91A0 052A
          cpi    XL, 0x0B     ; 152D 30AB
           brlo  avr1532      ; 152E F018
          ldi    ZL, 0x0A     ; 152F E0EA
          sts    0x052A, ZL   ; 1530 93E0 052A
avr1532:  movw   XL r4        ; 1532 01D2
          adiw   XL, 0x14     ; 1533 9654
          cp     XL, r12      ; 1534 15AC
          cpc    XH, r13      ; 1535 05BD
           brsh  avr153B      ; 1536 F420
          lds    ZL, 0x052A   ; 1537 91E0 052A
          cpi    ZL, 0x00     ; 1539 30E0
           brne  avr153C      ; 153A F409
avr153B:  rjmp   avr189E      ; 153B C362
avr153C:  ldi    ZL, 0x00     ; 153C E0E0
          sts    0x0437, ZL   ; 153D 93E0 0437
          sts    0x0438, ZL   ; 153F 93E0 0438
          sts    0x0439, ZL   ; 1541 93E0 0439
          sts    0x043A, ZL   ; 1543 93E0 043A
          sts    0x043B, ZL   ; 1545 93E0 043B
          sts    0x043C, ZL   ; 1547 93E0 043C
          sts    0x0443, ZL   ; 1549 93E0 0443
          sts    0x0444, ZL   ; 154B 93E0 0444
          sts    0x0445, ZL   ; 154D 93E0 0445
          sts    0x0446, ZL   ; 154F 93E0 0446
          sts    0x0447, ZL   ; 1551 93E0 0447
          sts    0x0448, ZL   ; 1553 93E0 0448
          sts    0x051D, ZL   ; 1555 93E0 051D
avr1557:  lds    XL, 0x051D   ; 1557 91A0 051D
          cpi    XL, 0x0C     ; 1559 30AC
           brlo  avr155C      ; 155A F008
          rjmp   avr159D      ; 155B C041
avr155C:  lds    ZL, 0x051D   ; 155C 91E0 051D
          ldi    XL, 0x6F     ; 155E E6AF
          ldi    XH, 0x03     ; 155F E0B3
          ldi    ZH, 0x00     ; 1560 E0F0
          lsl    ZL           ; 1561 0FEE
          rol    ZH           ; 1562 1FFF
          add    XL, ZL       ; 1563 0FAE
          adc    XH, ZH       ; 1564 1FBF
          call   avr262E      ; 1565 940E 262E
          lds    XL, 0x0443   ; 1567 91A0 0443
          lds    XH, 0x0444   ; 1569 91B0 0444
          add    ZL, XL       ; 156B 0FEA
          adc    ZH, XH       ; 156C 1FFB
          sts    0x0443, ZL   ; 156D 93E0 0443
          sts    0x0444, ZH   ; 156F 93F0 0444
          lds    XL, 0x051D   ; 1571 91A0 051D
          ldi    XH, 0x00     ; 1573 E0B0
          lsl    XL           ; 1574 0FAA
          rol    XH           ; 1575 1FBB
          subi   XL, 0x6D     ; 1576 56AD
          sbci   XH, 0xFC     ; 1577 4FBC
          call   avr262E      ; 1578 940E 262E
          lds    XL, 0x0445   ; 157A 91A0 0445
          lds    XH, 0x0446   ; 157C 91B0 0446
          add    ZL, XL       ; 157E 0FEA
          adc    ZH, XH       ; 157F 1FFB
          sts    0x0445, ZL   ; 1580 93E0 0445
          sts    0x0446, ZH   ; 1582 93F0 0446
          lds    XL, 0x051D   ; 1584 91A0 051D
          ldi    XH, 0x00     ; 1586 E0B0
          lsl    XL           ; 1587 0FAA
          rol    XH           ; 1588 1FBB
          subi   XL, 0x49     ; 1589 54A9
          sbci   XH, 0xFC     ; 158A 4FBC
          call   avr262E      ; 158B 940E 262E
          lds    XL, 0x0447   ; 158D 91A0 0447
          lds    XH, 0x0448   ; 158F 91B0 0448
          add    ZL, XL       ; 1591 0FEA
          adc    ZH, XH       ; 1592 1FFB
          sts    0x0447, ZL   ; 1593 93E0 0447
          sts    0x0448, ZH   ; 1595 93F0 0448
          lds    ZL, 0x051D   ; 1597 91E0 051D
          subi   ZL, 0xFF     ; 1599 5FEF
          sts    0x051D, ZL   ; 159A 93E0 051D
          rjmp   avr1557      ; 159C CFBA
avr159D:  lds    ZL, 0x0443   ; 159D 91E0 0443
          lds    ZH, 0x0444   ; 159F 91F0 0444
          ldd    XL, Y+33     ; 15A1 A1A9
          ldd    XH, Y+34     ; 15A2 A1BA
          cp     ZL, XL       ; 15A3 17EA
          cpc    ZH, XH       ; 15A4 07FB
           brsh  avr15B2      ; 15A5 F460
          lds    XL, 0x0443   ; 15A6 91A0 0443
          lds    XH, 0x0444   ; 15A8 91B0 0444
          ldd    ZL, Y+33     ; 15AA A1E9
          ldd    ZH, Y+34     ; 15AB A1FA
          sub    ZL, XL       ; 15AC 1BEA
          sbc    ZH, XH       ; 15AD 0BFB
          sts    0x0437, ZL   ; 15AE 93E0 0437
          sts    0x0438, ZH   ; 15B0 93F0 0438
avr15B2:  lds    ZL, 0x0445   ; 15B2 91E0 0445
          lds    ZH, 0x0446   ; 15B4 91F0 0446
          ldd    XL, Y+31     ; 15B6 8DAF
          ldd    XH, Y+32     ; 15B7 A1B8
          cp     ZL, XL       ; 15B8 17EA
          cpc    ZH, XH       ; 15B9 07FB
           brsh  avr15C7      ; 15BA F460
          lds    XL, 0x0445   ; 15BB 91A0 0445
          lds    XH, 0x0446   ; 15BD 91B0 0446
          ldd    ZL, Y+31     ; 15BF 8DEF
          ldd    ZH, Y+32     ; 15C0 A1F8
          sub    ZL, XL       ; 15C1 1BEA
          sbc    ZH, XH       ; 15C2 0BFB
          sts    0x0439, ZL   ; 15C3 93E0 0439
          sts    0x043A, ZH   ; 15C5 93F0 043A
avr15C7:  lds    ZL, 0x0447   ; 15C7 91E0 0447
          lds    ZH, 0x0448   ; 15C9 91F0 0448
          ldd    XL, Y+29     ; 15CB 8DAD
          ldd    XH, Y+30     ; 15CC 8DBE
          cp     ZL, XL       ; 15CD 17EA
          cpc    ZH, XH       ; 15CE 07FB
           brsh  avr15DC      ; 15CF F460
          lds    XL, 0x0447   ; 15D0 91A0 0447
          lds    XH, 0x0448   ; 15D2 91B0 0448
          ldd    ZL, Y+29     ; 15D4 8DED
          ldd    ZH, Y+30     ; 15D5 8DFE
          sub    ZL, XL       ; 15D6 1BEA
          sbc    ZH, XH       ; 15D7 0BFB
          sts    0x043B, ZL   ; 15D8 93E0 043B
          sts    0x043C, ZH   ; 15DA 93F0 043C
avr15DC:  lds    ZL, 0x0437   ; 15DC 91E0 0437
          lds    ZH, 0x0438   ; 15DE 91F0 0438
          sbiw   ZL, 0x00     ; 15E0 9730
           breq  avr15F6      ; 15E1 F0A1
          lds    XL, 0x0437   ; 15E2 91A0 0437
          lds    XH, 0x0438   ; 15E4 91B0 0438
          cpi    XL, 0xDC     ; 15E6 3DAC
          ldi    ZL, 0x05     ; 15E7 E0E5
          cpc    XH, ZL       ; 15E8 07BE
           brsh  avr15F6      ; 15E9 F460
          lds    ZL, 0x0439   ; 15EA 91E0 0439
          lds    ZH, 0x043A   ; 15EC 91F0 043A
          sbiw   ZL, 0x00     ; 15EE 9730
           breq  avr15F6      ; 15EF F031
          lds    ZL, 0x043B   ; 15F0 91E0 043B
          lds    ZH, 0x043C   ; 15F2 91F0 043C
          sbiw   ZL, 0x00     ; 15F4 9730
           brne  avr15F7      ; 15F5 F409
avr15F6:  rjmp   avr16CC      ; 15F6 C0D5
avr15F7:  mov    ZL, r18      ; 15F7 2FE2
          ldi    ZH, 0x00     ; 15F8 E0F0
          movw   XL YL        ; 15F9 01DE
          subi   XL, 0xD3     ; 15FA 5DA3
          sbci   XH, 0xFE     ; 15FB 4FBE
          lsl    ZL           ; 15FC 0FEE
          rol    ZH           ; 15FD 1FFF
          add    ZL, XL       ; 15FE 0FEA
          adc    ZH, XH       ; 15FF 1FFB
          lds    XL, 0x0437   ; 1600 91A0 0437
          lds    XH, 0x0438   ; 1602 91B0 0438
          st     Z, XL        ; 1604 83A0
          std    Z+1, XH      ; 1605 83B1
          mov    ZL, r18      ; 1606 2FE2
          ldi    ZH, 0x00     ; 1607 E0F0
          movw   XL YL        ; 1608 01DE
          subi   XL, 0xFB     ; 1609 5FAB
          sbci   XH, 0xFE     ; 160A 4FBE
          lsl    ZL           ; 160B 0FEE
          rol    ZH           ; 160C 1FFF
          add    ZL, XL       ; 160D 0FEA
          adc    ZH, XH       ; 160E 1FFB
          lds    XL, 0x0439   ; 160F 91A0 0439
          lds    XH, 0x043A   ; 1611 91B0 043A
          st     Z, XL        ; 1613 83A0
          std    Z+1, XH      ; 1614 83B1
          mov    ZL, r18      ; 1615 2FE2
          ldi    ZH, 0x00     ; 1616 E0F0
          movw   XL YL        ; 1617 01DE
          subi   XL, 0x23     ; 1618 52A3
          sbci   XH, 0xFF     ; 1619 4FBF
          lsl    ZL           ; 161A 0FEE
          rol    ZH           ; 161B 1FFF
          add    ZL, XL       ; 161C 0FEA
          adc    ZH, XH       ; 161D 1FFB
          lds    XL, 0x043B   ; 161E 91A0 043B
          lds    XH, 0x043C   ; 1620 91B0 043C
          st     Z, XL        ; 1622 83A0
          std    Z+1, XH      ; 1623 83B1
          ldi    ZL, 0x00     ; 1624 E0E0
          std    Y+17, ZL     ; 1625 8BE9
          std    Y+18, ZL     ; 1626 8BEA
          std    Y+19, ZL     ; 1627 8BEB
          std    Y+20, ZL     ; 1628 8BEC
          std    Y+13, ZL     ; 1629 87ED
          std    Y+14, ZL     ; 162A 87EE
          std    Y+15, ZL     ; 162B 87EF
          std    Y+16, ZL     ; 162C 8BE8
          std    Y+9, ZL      ; 162D 87E9
          std    Y+10, ZL     ; 162E 87EA
          std    Y+11, ZL     ; 162F 87EB
          std    Y+12, ZL     ; 1630 87EC
          sts    0x051D, ZL   ; 1631 93E0 051D
avr1633:  lds    XL, 0x051D   ; 1633 91A0 051D
          cpi    XL, 0x14     ; 1635 31A4
           brlo  avr1638      ; 1636 F008
          rjmp   avr1691      ; 1637 C059
avr1638:  lds    ZL, 0x051D   ; 1638 91E0 051D
          ldi    ZH, 0x00     ; 163A E0F0
          movw   XL YL        ; 163B 01DE
          subi   XL, 0xD3     ; 163C 5DA3
          sbci   XH, 0xFE     ; 163D 4FBE
          lsl    ZL           ; 163E 0FEE
          rol    ZH           ; 163F 1FFF
          add    XL, ZL       ; 1640 0FAE
          adc    XH, ZH       ; 1641 1FBF
          call   avr262E      ; 1642 940E 262E
          sts    0x0437, ZL   ; 1644 93E0 0437
          sts    0x0438, ZH   ; 1646 93F0 0438
          sbiw   ZL, 0x00     ; 1648 9730
           brne  avr164B      ; 1649 F409
          rjmp   avr1691      ; 164A C046
avr164B:  lds    ZL, 0x0437   ; 164B 91E0 0437
          lds    ZH, 0x0438   ; 164D 91F0 0438
          ldd    XL, Y+17     ; 164F 89A9
          ldd    XH, Y+18     ; 1650 89BA
          ldd    r24, Y+19    ; 1651 898B
          ldd    r25, Y+20    ; 1652 899C
          clr    r22          ; 1653 2766
          clr    r23          ; 1654 2777
          call   avr25BA      ; 1655 940E 25BA
          std    Y+17, ZL     ; 1657 8BE9
          std    Y+18, ZH     ; 1658 8BFA
          std    Y+19, r22    ; 1659 8B6B
          std    Y+20, r23    ; 165A 8B7C
          lds    ZL, 0x051D   ; 165B 91E0 051D
          ldi    ZH, 0x00     ; 165D E0F0
          movw   XL YL        ; 165E 01DE
          subi   XL, 0xFB     ; 165F 5FAB
          sbci   XH, 0xFE     ; 1660 4FBE
          lsl    ZL           ; 1661 0FEE
          rol    ZH           ; 1662 1FFF
          add    XL, ZL       ; 1663 0FAE
          adc    XH, ZH       ; 1664 1FBF
          call   avr262E      ; 1665 940E 262E
          ldd    XL, Y+13     ; 1667 85AD
          ldd    XH, Y+14     ; 1668 85BE
          ldd    r24, Y+15    ; 1669 858F
          ldd    r25, Y+16    ; 166A 8998
          clr    r22          ; 166B 2766
          clr    r23          ; 166C 2777
          call   avr25BA      ; 166D 940E 25BA
          std    Y+13, ZL     ; 166F 87ED
          std    Y+14, ZH     ; 1670 87FE
          std    Y+15, r22    ; 1671 876F
          std    Y+16, r23    ; 1672 8B78
          lds    ZL, 0x051D   ; 1673 91E0 051D
          ldi    ZH, 0x00     ; 1675 E0F0
          movw   XL YL        ; 1676 01DE
          subi   XL, 0x23     ; 1677 52A3
          sbci   XH, 0xFF     ; 1678 4FBF
          lsl    ZL           ; 1679 0FEE
          rol    ZH           ; 167A 1FFF
          add    XL, ZL       ; 167B 0FAE
          adc    XH, ZH       ; 167C 1FBF
          call   avr262E      ; 167D 940E 262E
          ldd    XL, Y+9      ; 167F 85A9
          ldd    XH, Y+10     ; 1680 85BA
          ldd    r24, Y+11    ; 1681 858B
          ldd    r25, Y+12    ; 1682 859C
          clr    r22          ; 1683 2766
          clr    r23          ; 1684 2777
          call   avr25BA      ; 1685 940E 25BA
          std    Y+9, ZL      ; 1687 87E9
          std    Y+10, ZH     ; 1688 87FA
          std    Y+11, r22    ; 1689 876B
          std    Y+12, r23    ; 168A 877C
          lds    ZL, 0x051D   ; 168B 91E0 051D
          subi   ZL, 0xFF     ; 168D 5FEF
          sts    0x051D, ZL   ; 168E 93E0 051D
          rjmp   avr1633      ; 1690 CFA2
avr1691:  lds    ZL, 0x051D   ; 1691 91E0 051D
          movw   XL YL        ; 1693 01DE
          subi   XL, 0x9F     ; 1694 59AF
          sbci   XH, 0xFE     ; 1695 4FBE
          st     X, ZL        ; 1696 93EC
          ldd    XL, Y+17     ; 1697 89A9
          ldd    XH, Y+18     ; 1698 89BA
          ldd    r24, Y+19    ; 1699 898B
          ldd    r25, Y+20    ; 169A 899C
          clr    ZH           ; 169B 27FF
          clr    r22          ; 169C 2766
          clr    r23          ; 169D 2777
          call   avr2606      ; 169E 940E 2606
          movw   XL YL        ; 16A0 01DE
          subi   XL, 0xA7     ; 16A1 5AA7
          sbci   XH, 0xFE     ; 16A2 4FBE
          st     X+, ZL       ; 16A3 93ED
          st     X, ZH        ; 16A4 93FC
          lds    ZL, 0x051D   ; 16A5 91E0 051D
          ldd    XL, Y+13     ; 16A7 85AD
          ldd    XH, Y+14     ; 16A8 85BE
          ldd    r24, Y+15    ; 16A9 858F
          ldd    r25, Y+16    ; 16AA 8998
          clr    ZH           ; 16AB 27FF
          clr    r22          ; 16AC 2766
          clr    r23          ; 16AD 2777
          call   avr2606      ; 16AE 940E 2606
          movw   XL YL        ; 16B0 01DE
          subi   XL, 0xA9     ; 16B1 5AA9
          sbci   XH, 0xFE     ; 16B2 4FBE
          st     X+, ZL       ; 16B3 93ED
          st     X, ZH        ; 16B4 93FC
          lds    ZL, 0x051D   ; 16B5 91E0 051D
          ldd    XL, Y+9      ; 16B7 85A9
          ldd    XH, Y+10     ; 16B8 85BA
          ldd    r24, Y+11    ; 16B9 858B
          ldd    r25, Y+12    ; 16BA 859C
          clr    ZH           ; 16BB 27FF
          clr    r22          ; 16BC 2766
          clr    r23          ; 16BD 2777
          call   avr2606      ; 16BE 940E 2606
          movw   XL YL        ; 16C0 01DE
          subi   XL, 0xAB     ; 16C1 5AAB
          sbci   XH, 0xFE     ; 16C2 4FBE
          st     X+, ZL       ; 16C3 93ED
          st     X, ZH        ; 16C4 93FC
          cpi    r18, 0x13    ; 16C5 3123
           brsh  avr16CA      ; 16C6 F418
          mov    ZL, r18      ; 16C7 2FE2
          subi   ZL, 0xFF     ; 16C8 5FEF
          rjmp   avr16CB      ; 16C9 C001
avr16CA:  ldi    ZL, 0x00     ; 16CA E0E0
avr16CB:  mov    r18, ZL      ; 16CB 2F2E
avr16CC:  movw   XL YL        ; 16CC 01DE
          subi   XL, 0x9F     ; 16CD 59AF
          sbci   XH, 0xFE     ; 16CE 4FBE
          ld     XL, X        ; 16CF 91AC
          cpi    XL, 0x03     ; 16D0 30A3
           brlo  avr16EA      ; 16D1 F0C0
          movw   XL YL        ; 16D2 01DE
          subi   XL, 0xA7     ; 16D3 5AA7
          sbci   XH, 0xFE     ; 16D4 4FBE
          ld     r0, X+       ; 16D5 900D
          ld     XH, X        ; 16D6 91BC
          mov    XL, r0       ; 16D7 2DA0
          sbiw   XL, 0x0C     ; 16D8 971C
           brlo  avr16EA      ; 16D9 F080
          movw   XL YL        ; 16DA 01DE
          subi   XL, 0xA9     ; 16DB 5AA9
          sbci   XH, 0xFE     ; 16DC 4FBE
          ld     r0, X+       ; 16DD 900D
          ld     XH, X        ; 16DE 91BC
          mov    XL, r0       ; 16DF 2DA0
          sbiw   XL, 0x0C     ; 16E0 971C
           brlo  avr16EA      ; 16E1 F040
          movw   XL YL        ; 16E2 01DE
          subi   XL, 0xAB     ; 16E3 5AAB
          sbci   XH, 0xFE     ; 16E4 4FBE
          ld     r0, X+       ; 16E5 900D
          ld     XH, X        ; 16E6 91BC
          mov    XL, r0       ; 16E7 2DA0
          sbiw   XL, 0x0C     ; 16E8 971C
           brsh  avr16EB      ; 16E9 F408
avr16EA:  rjmp   avr1892      ; 16EA C1A7
avr16EB:  lds    ZL, 0x0441   ; 16EB 91E0 0441
          lds    ZH, 0x0442   ; 16ED 91F0 0442
          sbiw   ZL, 0x00     ; 16EF 9730
           breq  avr16FB      ; 16F0 F051
          movw   XL YL        ; 16F1 01DE
          subi   XL, 0xA7     ; 16F2 5AA7
          sbci   XH, 0xFE     ; 16F3 4FBE
          ld     r0, X+       ; 16F4 900D
          ld     XH, X        ; 16F5 91BC
          mov    XL, r0       ; 16F6 2DA0
          cpi    XL, 0xDC     ; 16F7 3DAC
          ldi    ZL, 0x05     ; 16F8 E0E5
          cpc    XH, ZL       ; 16F9 07BE
           brlo  avr16FC      ; 16FA F008
avr16FB:  rjmp   avr1891      ; 16FB C195
avr16FC:  movw   ZL YL        ; 16FC 01FE
          subi   ZL, 0xAB     ; 16FD 5AEB
          sbci   ZH, 0xFE     ; 16FE 4FFE
          ld     r0, Z+       ; 16FF 9001
          ld     ZH, Z        ; 1700 81F0
          mov    ZL, r0       ; 1701 2DE0
          clr    r22          ; 1702 2766
          clr    r23          ; 1703 2777
          call   avr2479      ; 1704 940E 2479
          movw   XL ZL        ; 1706 01DF
          movw   r24 r22      ; 1707 01CB
          movw   ZL YL        ; 1708 01FE
          subi   ZL, 0xA9     ; 1709 5AE9
          sbci   ZH, 0xFE     ; 170A 4FFE
          ld     r0, Z+       ; 170B 9001
          ld     ZH, Z        ; 170C 81F0
          mov    ZL, r0       ; 170D 2DE0
          clr    r22          ; 170E 2766
          clr    r23          ; 170F 2777
          call   avr2479      ; 1710 940E 2479
          call   avr2551      ; 1712 940E 2551
          std    Y+21, ZL     ; 1714 8BED
          std    Y+22, ZH     ; 1715 8BFE
          std    Y+23, r22    ; 1716 8B6F
          std    Y+24, r23    ; 1717 8F78
          ldd    XL, Y+21     ; 1718 89AD
          ldd    XH, Y+22     ; 1719 89BE
          ldd    r24, Y+23    ; 171A 898F
          ldd    r25, Y+24    ; 171B 8D98
          ldi    ZL, 0x00     ; 171C E0E0
          ldi    ZH, 0x00     ; 171D E0F0
          ldi    r22, 0xC8    ; 171E EC68
          ldi    r23, 0x42    ; 171F E472
          call   avr2503      ; 1720 940E 2503
          ldi    XL, 0x45     ; 1722 E4A5
          ldi    XH, 0x04     ; 1723 E0B4
          call   avr2440      ; 1724 940E 2440
          st     X+, ZL       ; 1726 93ED
          st     X, ZH        ; 1727 93FC
          lds    XL, 0x0445   ; 1728 91A0 0445
          lds    XH, 0x0446   ; 172A 91B0 0446
          cpi    XL, 0x64     ; 172C 36A4
          ldi    ZL, 0x00     ; 172D E0E0
          cpc    XH, ZL       ; 172E 07BE
           brlo  avr1736      ; 172F F030
          ldi    ZL, 0x63     ; 1730 E6E3
          ldi    ZH, 0x00     ; 1731 E0F0
          sts    0x0445, ZL   ; 1732 93E0 0445
          sts    0x0446, ZH   ; 1734 93F0 0446
avr1736:  lds    ZL, 0x0524   ; 1736 91E0 0524
          cpi    ZL, 0x00     ; 1738 30E0
           breq  avr173B      ; 1739 F009
          rjmp   avr177B      ; 173A C040
avr173B:  ldi    ZL, 0x01     ; 173B E0E1
          movw   XL YL        ; 173C 01DE
          subi   XL, 0x9E     ; 173D 59AE
          sbci   XH, 0xFE     ; 173E 4FBE
          st     X, ZL        ; 173F 93EC
          movw   ZL YL        ; 1740 01FE
          subi   ZL, 0xA2     ; 1741 5AE2
          sbci   ZH, 0xFE     ; 1742 4FFE
          ld     ZL, Z        ; 1743 81E0
          cpi    ZL, 0x00     ; 1744 30E0
           brne  avr1754      ; 1745 F471
          ldi    ZL, 0x01     ; 1746 E0E1
          movw   XL YL        ; 1747 01DE
          subi   XL, 0xA2     ; 1748 5AA2
          sbci   XH, 0xFE     ; 1749 4FBE
          st     X, ZL        ; 174A 93EC
          ldi    ZL, 0x00     ; 174B E0E0
          st     -Y, ZL       ; 174C 93EA
          ldi    XL, 0x00     ; 174D E0A0
          call   avr211D      ; 174E 940E 211D
          ldi    XL, 0x04     ; 1750 E0A4
          ldi    XH, 0x03     ; 1751 E0B3
          call   avr2162      ; 1752 940E 2162
avr1754:  ldi    ZL, 0x42     ; 1754 E4E2
          ldi    ZH, 0x05     ; 1755 E0F5
          st     -Y, ZH       ; 1756 93FA
          st     -Y, ZL       ; 1757 93EA
          ldi    ZL, 0x00     ; 1758 E0E0
          ldi    ZH, 0x04     ; 1759 E0F4
          st     -Y, ZH       ; 175A 93FA
          st     -Y, ZL       ; 175B 93EA
          lds    ZL, 0x0445   ; 175C 91E0 0445
          lds    ZH, 0x0446   ; 175E 91F0 0446
          clr    r22          ; 1760 2766
          clr    r23          ; 1761 2777
          call   avr2636      ; 1762 940E 2636
          ldi    r24, 0x04    ; 1764 E084
          call   avr230C      ; 1765 940E 230C
          adiw   YL, 0x08     ; 1767 9628
          ldi    ZL, 0x03     ; 1768 E0E3
          st     -Y, ZL       ; 1769 93EA
          ldi    XL, 0x00     ; 176A E0A0
          call   avr211D      ; 176B 940E 211D
          ldi    XL, 0x42     ; 176D E4A2
          ldi    XH, 0x05     ; 176E E0B5
          call   avr2162      ; 176F 940E 2162
          lds    XL, 0x0445   ; 1771 91A0 0445
          lds    XH, 0x0446   ; 1773 91B0 0446
          sbiw   XL, 0x0A     ; 1775 971A
           brsh  avr177B      ; 1776 F420
          ldi    XL, 0x15     ; 1777 E1A5
          ldi    XH, 0x03     ; 1778 E0B3
          call   avr2162      ; 1779 940E 2162
avr177B:  lds    ZL, 0x0541   ; 177B 91E0 0541
          cpi    ZL, 0x00     ; 177D 30E0
           breq  avr1780      ; 177E F009
          rjmp   avr1781      ; 177F C001
avr1780:  ldi    ZL, 0x00     ; 1780 E0E0
avr1781:  sts    0x0529, ZL   ; 1781 93E0 0529
          movw   ZL YL        ; 1783 01FE
          subi   ZL, 0xA9     ; 1784 5AE9
          sbci   ZH, 0xFE     ; 1785 4FFE
          ld     r0, Z+       ; 1786 9001
          ld     ZH, Z        ; 1787 81F0
          mov    ZL, r0       ; 1788 2DE0
          clr    r22          ; 1789 2766
          clr    r23          ; 178A 2777
          call   avr2479      ; 178B 940E 2479
          movw   XL ZL        ; 178D 01DF
          movw   r24 r22      ; 178E 01CB
          movw   ZL YL        ; 178F 01FE
          subi   ZL, 0xA7     ; 1790 5AE7
          sbci   ZH, 0xFE     ; 1791 4FFE
          ld     r0, Z+       ; 1792 9001
          ld     ZH, Z        ; 1793 81F0
          mov    ZL, r0       ; 1794 2DE0
          clr    r22          ; 1795 2766
          clr    r23          ; 1796 2777
          call   avr2479      ; 1797 940E 2479
          call   avr2551      ; 1799 940E 2551
          movw   XL ZL        ; 179B 01DF
          movw   r24 r22      ; 179C 01CB
          call   avr2348      ; 179D 940E 2348
          push   r23          ; 179F 937F
          push   r22          ; 17A0 936F
          push   ZH           ; 17A1 93FF
          push   ZL           ; 17A2 93EF
          ldd    XL, Y+21     ; 17A3 89AD
          ldd    XH, Y+22     ; 17A4 89BE
          ldd    r24, Y+23    ; 17A5 898F
          ldd    r25, Y+24    ; 17A6 8D98
          call   avr2348      ; 17A7 940E 2348
          ldi    XL, 0x2F     ; 17A9 E2AF
          ldi    XH, 0xDD     ; 17AA EDBD
          ldi    r24, 0x44    ; 17AB E484
          ldi    r25, 0x3F    ; 17AC E39F
          call   avr2503      ; 17AD 940E 2503
          pop    XL           ; 17AF 91AF
          pop    XH           ; 17B0 91BF
          pop    r24          ; 17B1 918F
          pop    r25          ; 17B2 919F
          call   avr2640      ; 17B3 940E 2640
          call   avr24AC      ; 17B5 940E 24AC
          push   r23          ; 17B7 937F
          push   r22          ; 17B8 936F
          push   ZH           ; 17B9 93FF
          push   ZL           ; 17BA 93EF
          ldd    ZL, Y+31     ; 17BB 8DEF
          ldd    ZH, Y+32     ; 17BC A1F8
          clr    r22          ; 17BD 2766
          clr    r23          ; 17BE 2777
          call   avr2479      ; 17BF 940E 2479
          movw   XL ZL        ; 17C1 01DF
          movw   r24 r22      ; 17C2 01CB
          ldd    ZL, Y+33     ; 17C3 A1E9
          ldd    ZH, Y+34     ; 17C4 A1FA
          clr    r22          ; 17C5 2766
          clr    r23          ; 17C6 2777
          call   avr2479      ; 17C7 940E 2479
          call   avr2551      ; 17C9 940E 2551
          movw   XL ZL        ; 17CB 01DF
          movw   r24 r22      ; 17CC 01CB
          call   avr2348      ; 17CD 940E 2348
          pop    XL           ; 17CF 91AF
          pop    XH           ; 17D0 91BF
          pop    r24          ; 17D1 918F
          pop    r25          ; 17D2 919F
          call   avr2640      ; 17D3 940E 2640
          call   avr24AC      ; 17D5 940E 24AC
          ldi    XL, 0x66     ; 17D7 E6A6
          ldi    XH, 0x66     ; 17D8 E6B6
          ldi    r24, 0x26    ; 17D9 E286
          ldi    r25, 0x3F    ; 17DA E39F
          call   avr24B3      ; 17DB 940E 24B3
          push   r23          ; 17DD 937F
          push   r22          ; 17DE 936F
          push   ZH           ; 17DF 93FF
          push   ZL           ; 17E0 93EF
          lds    ZL, 0x0529   ; 17E1 91E0 0529
          clr    ZH           ; 17E3 27FF
          clr    r22          ; 17E4 2766
          clr    r23          ; 17E5 2777
          call   avr2479      ; 17E6 940E 2479
          ldi    XL, 0x8F     ; 17E8 E8AF
          ldi    XH, 0xC2     ; 17E9 ECB2
          ldi    r24, 0xF5    ; 17EA EF85
          ldi    r25, 0x3C    ; 17EB E39C
          call   avr2503      ; 17EC 940E 2503
          pop    XL           ; 17EE 91AF
          pop    XH           ; 17EF 91BF
          pop    r24          ; 17F0 918F
          pop    r25          ; 17F1 919F
          call   avr2640      ; 17F2 940E 2640
          call   avr24AC      ; 17F4 940E 24AC
          std    Y+21, ZL     ; 17F6 8BED
          std    Y+22, ZH     ; 17F7 8BFE
          std    Y+23, r22    ; 17F8 8B6F
          std    Y+24, r23    ; 17F9 8F78
          ldd    XL, Y+24     ; 17FA 8DA8
          tst    XL           ; 17FB 23AA
           brpl  avr180B      ; 17FC F472
          ldi    r19, 0x01    ; 17FD E031
          ldi    ZL, 0x2D     ; 17FE E2ED
          st     Y, ZL        ; 17FF 83E8
          ldd    ZL, Y+21     ; 1800 89ED
          ldd    ZH, Y+22     ; 1801 89FE
          ldd    r22, Y+23    ; 1802 896F
          ldd    r23, Y+24    ; 1803 8D78
          call   avr240D      ; 1804 940E 240D
          std    Y+21, ZL     ; 1806 8BED
          std    Y+22, ZH     ; 1807 8BFE
          std    Y+23, r22    ; 1808 8B6F
          std    Y+24, r23    ; 1809 8F78
          rjmp   avr180E      ; 180A C003
avr180B:  ldi    r19, 0x00    ; 180B E030
          ldi    ZL, 0x2B     ; 180C E2EB
          st     Y, ZL        ; 180D 83E8
avr180E:  lds    ZL, 0x0541   ; 180E 91E0 0541
          cpi    ZL, 0x00     ; 1810 30E0
           breq  avr1822      ; 1811 F081
          lds    XL, 0x0445   ; 1812 91A0 0445
          lds    XH, 0x0446   ; 1814 91B0 0446
          sbiw   XL, 0x19     ; 1816 9759
           brlo  avr1822      ; 1817 F050
          lds    XL, 0x0445   ; 1818 91A0 0445
          lds    XH, 0x0446   ; 181A 91B0 0446
          cpi    XL, 0x4A     ; 181C 34AA
          ldi    ZL, 0x00     ; 181D E0E0
          cpc    XH, ZL       ; 181E 07BE
           brsh  avr1822      ; 181F F410
          cpi    r19, 0x00    ; 1820 3030
           brne  avr1823      ; 1821 F409
avr1822:  rjmp   avr1825      ; 1822 C002
avr1823:  ldi    ZL, 0x01     ; 1823 E0E1
          rjmp   avr1826      ; 1824 C001
avr1825:  ldi    ZL, 0x00     ; 1825 E0E0
avr1826:  mov    r19, ZL      ; 1826 2F3E
          lds    ZL, 0x0524   ; 1827 91E0 0524
          cpi    ZL, 0x00     ; 1829 30E0
           breq  avr182C      ; 182A F009
          rjmp   avr1891      ; 182B C065
avr182C:  ldd    XL, Y+21     ; 182C 89AD
          ldd    XH, Y+22     ; 182D 89BE
          ldd    r24, Y+23    ; 182E 898F
          ldd    r25, Y+24    ; 182F 8D98
          ldi    ZL, 0x00     ; 1830 E0E0
          ldi    ZH, 0x00     ; 1831 E0F0
          ldi    r22, 0xC8    ; 1832 EC68
          ldi    r23, 0x42    ; 1833 E472
          call   avr2503      ; 1834 940E 2503
          ldi    XL, 0x45     ; 1836 E4A5
          ldi    XH, 0x04     ; 1837 E0B4
          call   avr2440      ; 1838 940E 2440
          st     X+, ZL       ; 183A 93ED
          st     X, ZH        ; 183B 93FC
          lds    XL, 0x0445   ; 183C 91A0 0445
          lds    XH, 0x0446   ; 183E 91B0 0446
          cpi    XL, 0x64     ; 1840 36A4
          ldi    ZL, 0x00     ; 1841 E0E0
          cpc    XH, ZL       ; 1842 07BE
           brlo  avr184A      ; 1843 F030
          ldi    ZL, 0x63     ; 1844 E6E3
          ldi    ZH, 0x00     ; 1845 E0F0
          sts    0x0445, ZL   ; 1846 93E0 0445
          sts    0x0446, ZH   ; 1848 93F0 0446
avr184A:  lds    ZL, 0x0541   ; 184A 91E0 0541
          cpi    ZL, 0x00     ; 184C 30E0
           breq  avr1858      ; 184D F051
          cpi    r19, 0x00    ; 184E 3030
           breq  avr1853      ; 184F F019
          ldi    XL, 0x17     ; 1850 E1A7
          ldi    XH, 0x03     ; 1851 E0B3
          rjmp   avr1855      ; 1852 C002
avr1853:  ldi    XL, 0x1F     ; 1853 E1AF
          ldi    XH, 0x03     ; 1854 E0B3
avr1855:  call   avr2162      ; 1855 940E 2162
          rjmp   avr186A      ; 1857 C012
avr1858:  lds    XL, 0x0445   ; 1858 91A0 0445
          lds    XH, 0x0446   ; 185A 91B0 0446
          ldi    ZL, 0x63     ; 185C E6E3
          ldi    ZH, 0x00     ; 185D E0F0
          sub    ZL, XL       ; 185E 1BEA
          sbc    ZH, XH       ; 185F 0BFB
          sts    0x0445, ZL   ; 1860 93E0 0445
          sts    0x0446, ZH   ; 1862 93F0 0446
          ldi    ZL, 0x20     ; 1864 E2E0
          st     Y, ZL        ; 1865 83E8
          ldi    XL, 0x27     ; 1866 E2A7
          ldi    XH, 0x03     ; 1867 E0B3
          call   avr2162      ; 1868 940E 2162
avr186A:  ldi    ZL, 0x42     ; 186A E4E2
          ldi    ZH, 0x05     ; 186B E0F5
          st     -Y, ZH       ; 186C 93FA
          st     -Y, ZL       ; 186D 93EA
          ldi    ZL, 0xCF     ; 186E ECEF
          ldi    ZH, 0x04     ; 186F E0F4
          st     -Y, ZH       ; 1870 93FA
          st     -Y, ZL       ; 1871 93EA
          ldd    ZL, Y+4      ; 1872 81EC
          call   avr25DA      ; 1873 940E 25DA
          call   avr2636      ; 1875 940E 2636
          lds    ZL, 0x0445   ; 1877 91E0 0445
          lds    ZH, 0x0446   ; 1879 91F0 0446
          clr    r22          ; 187B 2766
          clr    r23          ; 187C 2777
          call   avr2636      ; 187D 940E 2636
          ldi    r24, 0x08    ; 187F E088
          call   avr230C      ; 1880 940E 230C
          adiw   YL, 0x0C     ; 1882 962C
          ldi    XL, 0x42     ; 1883 E4A2
          ldi    XH, 0x05     ; 1884 E0B5
          call   avr2162      ; 1885 940E 2162
          lds    XL, 0x0445   ; 1887 91A0 0445
          lds    XH, 0x0446   ; 1889 91B0 0446
          sbiw   XL, 0x0A     ; 188B 971A
           brsh  avr1891      ; 188C F420
          ldi    XL, 0x2F     ; 188D E2AF
          ldi    XH, 0x03     ; 188E E0B3
          call   avr2162      ; 188F 940E 2162
avr1891:  rjmp   avr1898      ; 1891 C006
avr1892:  ldi    r19, 0x00    ; 1892 E030
          ldi    ZL, 0x00     ; 1893 E0E0
          movw   XL YL        ; 1894 01DE
          subi   XL, 0x9E     ; 1895 59AE
          sbci   XH, 0xFE     ; 1896 4FBE
          st     X, ZL        ; 1897 93EC
avr1898:  ldi    ZL, 0x00     ; 1898 E0E0
          movw   XL YL        ; 1899 01DE
          subi   XL, 0xA3     ; 189A 5AA3
          sbci   XH, 0xFE     ; 189B 4FBE
          st     X, ZL        ; 189C 93EC
          rjmp   avr1916      ; 189D C078
avr189E:  movw   ZL YL        ; 189E 01FE
          subi   ZL, 0xA2     ; 189F 5AE2
          sbci   ZH, 0xFE     ; 18A0 4FFE
          ld     ZL, Z        ; 18A1 81E0
          cpi    ZL, 0x00     ; 18A2 30E0
           breq  avr18A8      ; 18A3 F021
          lds    ZL, 0x0524   ; 18A4 91E0 0524
          cpi    ZL, 0x00     ; 18A6 30E0
           breq  avr18A9      ; 18A7 F009
avr18A8:  rjmp   avr18C5      ; 18A8 C01C
avr18A9:  movw   XL YL        ; 18A9 01DE
          subi   XL, 0xA3     ; 18AA 5AA3
          sbci   XH, 0xFE     ; 18AB 4FBE
          ld     ZL, X        ; 18AC 91EC
          subi   ZL, 0xFF     ; 18AD 5FEF
          st     X, ZL        ; 18AE 93EC
          mov    r22, ZL      ; 18AF 2F6E
          movw   XL r6        ; 18B0 01D3
          ldi    ZL, 0x05     ; 18B1 E0E5
          ldi    ZH, 0x00     ; 18B2 E0F0
          call   avr25F3      ; 18B3 940E 25F3
          mov    XL, r22      ; 18B5 2FA6
          ldi    XH, 0x00     ; 18B6 E0B0
          cp     ZL, XL       ; 18B7 17EA
          cpc    ZH, XH       ; 18B8 07FB
           brsh  avr18C5      ; 18B9 F458
          ldi    ZL, 0x00     ; 18BA E0E0
          movw   XL YL        ; 18BB 01DE
          subi   XL, 0xA3     ; 18BC 5AA3
          sbci   XH, 0xFE     ; 18BD 4FBE
          st     X, ZL        ; 18BE 93EC
          movw   XL YL        ; 18BF 01DE
          subi   XL, 0xA2     ; 18C0 5AA2
          sbci   XH, 0xFE     ; 18C1 4FBE
          st     X, ZL        ; 18C2 93EC
          call   avr03D2      ; 18C3 940E 03D2
avr18C5:  ldi    ZL, 0x00     ; 18C5 E0E0
          sts    0x051D, ZL   ; 18C6 93E0 051D
avr18C8:  lds    XL, 0x051D   ; 18C8 91A0 051D
          cpi    XL, 0x14     ; 18CA 31A4
           brsh  avr18FC      ; 18CB F580
          lds    ZL, 0x051D   ; 18CC 91E0 051D
          ldi    ZH, 0x00     ; 18CE E0F0
          movw   XL YL        ; 18CF 01DE
          subi   XL, 0xD3     ; 18D0 5DA3
          sbci   XH, 0xFE     ; 18D1 4FBE
          lsl    ZL           ; 18D2 0FEE
          rol    ZH           ; 18D3 1FFF
          add    XL, ZL       ; 18D4 0FAE
          adc    XH, ZH       ; 18D5 1FBF
          ldi    ZL, 0x00     ; 18D6 E0E0
          ldi    ZH, 0x00     ; 18D7 E0F0
          st     X+, ZL       ; 18D8 93ED
          st     X, ZH        ; 18D9 93FC
          lds    ZL, 0x051D   ; 18DA 91E0 051D
          ldi    ZH, 0x00     ; 18DC E0F0
          movw   XL YL        ; 18DD 01DE
          subi   XL, 0xFB     ; 18DE 5FAB
          sbci   XH, 0xFE     ; 18DF 4FBE
          lsl    ZL           ; 18E0 0FEE
          rol    ZH           ; 18E1 1FFF
          add    XL, ZL       ; 18E2 0FAE
          adc    XH, ZH       ; 18E3 1FBF
          ldi    ZL, 0x00     ; 18E4 E0E0
          ldi    ZH, 0x00     ; 18E5 E0F0
          st     X+, ZL       ; 18E6 93ED
          st     X, ZH        ; 18E7 93FC
          lds    ZL, 0x051D   ; 18E8 91E0 051D
          ldi    ZH, 0x00     ; 18EA E0F0
          movw   XL YL        ; 18EB 01DE
          subi   XL, 0x23     ; 18EC 52A3
          sbci   XH, 0xFF     ; 18ED 4FBF
          lsl    ZL           ; 18EE 0FEE
          rol    ZH           ; 18EF 1FFF
          add    XL, ZL       ; 18F0 0FAE
          adc    XH, ZH       ; 18F1 1FBF
          ldi    ZL, 0x00     ; 18F2 E0E0
          ldi    ZH, 0x00     ; 18F3 E0F0
          st     X+, ZL       ; 18F4 93ED
          st     X, ZH        ; 18F5 93FC
          lds    ZL, 0x051D   ; 18F6 91E0 051D
          subi   ZL, 0xFF     ; 18F8 5FEF
          sts    0x051D, ZL   ; 18F9 93E0 051D
          rjmp   avr18C8      ; 18FB CFCC
avr18FC:  ldi    r19, 0x00    ; 18FC E030
          ldi    r18, 0x00    ; 18FD E020
          ldi    ZL, 0x00     ; 18FE E0E0
          movw   XL YL        ; 18FF 01DE
          subi   XL, 0x9F     ; 1900 59AF
          sbci   XH, 0xFE     ; 1901 4FBE
          st     X, ZL        ; 1902 93EC
          movw   XL YL        ; 1903 01DE
          subi   XL, 0xA7     ; 1904 5AA7
          sbci   XH, 0xFE     ; 1905 4FBE
          st     X+, ZL       ; 1906 93ED
          st     X, ZL        ; 1907 93EC
          movw   XL YL        ; 1908 01DE
          subi   XL, 0xA9     ; 1909 5AA9
          sbci   XH, 0xFE     ; 190A 4FBE
          st     X+, ZL       ; 190B 93ED
          st     X, ZL        ; 190C 93EC
          movw   XL YL        ; 190D 01DE
          subi   XL, 0xAB     ; 190E 5AAB
          sbci   XH, 0xFE     ; 190F 4FBE
          st     X+, ZL       ; 1910 93ED
          st     X, ZL        ; 1911 93EC
          movw   XL YL        ; 1912 01DE
          subi   XL, 0x9E     ; 1913 59AE
          sbci   XH, 0xFE     ; 1914 4FBE
          st     X, ZL        ; 1915 93EC
avr1916:  lds    ZL, 0x0441   ; 1916 91E0 0441
          lds    ZH, 0x0442   ; 1918 91F0 0442
          sbiw   ZL, 0x00     ; 191A 9730
           breq  avr192C      ; 191B F081
          lds    ZL, 0x053E   ; 191C 91E0 053E
          cpi    ZL, 0x00     ; 191E 30E0
           breq  avr192C      ; 191F F061
          movw   XL YL        ; 1920 01DE
          subi   XL, 0xA5     ; 1921 5AA5
          sbci   XH, 0xFE     ; 1922 4FBE
          ld     r0, X+       ; 1923 900D
          ld     XH, X        ; 1924 91BC
          mov    XL, r0       ; 1925 2DA0
          cpi    XL, 0x91     ; 1926 39A1
          ldi    ZL, 0x00     ; 1927 E0E0
          cpc    XH, ZL       ; 1928 07BE
           brlo  avr192C      ; 1929 F010
          cpi    r19, 0x00    ; 192A 3030
           breq  avr192D      ; 192B F009
avr192C:  rjmp   avr19A8      ; 192C C07B
avr192D:  lds    XL, 0x0441   ; 192D 91A0 0441
          lds    XH, 0x0442   ; 192F 91B0 0442
          sbiw   XL, 0x11     ; 1931 9751
           brsh  avr1939      ; 1932 F430
          lds    ZL, 0x0441   ; 1933 91E0 0441
          lds    ZH, 0x0442   ; 1935 91F0 0442
          sbiw   ZL, 0x01     ; 1937 9731
          rjmp   avr193A      ; 1938 C001
avr1939:  ldi    ZL, 0x0F     ; 1939 E0EF
avr193A:  sts    0x0529, ZL   ; 193A 93E0 0529
          lds    ZL, 0x0523   ; 193C 91E0 0523
          lds    XL, 0x0529   ; 193E 91A0 0529
          add    ZL, XL       ; 1940 0FEA
          sts    0x0529, ZL   ; 1941 93E0 0529
          lds    XL, 0x0529   ; 1943 91A0 0529
          cpi    XL, 0x2E     ; 1945 32AE
           brsh  avr1948      ; 1946 F408
          rjmp   avr1949      ; 1947 C001
avr1948:  ldi    ZL, 0x2D     ; 1948 E2ED
avr1949:  sts    0x00B3, ZL   ; 1949 93E0 00B3
          ldi    ZL, 0x83     ; 194B E8E3
          sts    0x00B0, ZL   ; 194C 93E0 00B0
          lds    ZL, 0x0553   ; 194E 91E0 0553
          cpi    ZL, 0x08     ; 1950 30E8
           brne  avr1968      ; 1951 F4B1
          lds    XL, 0x0441   ; 1952 91A0 0441
          lds    XH, 0x0442   ; 1954 91B0 0442
          cpi    XL, 0x51     ; 1956 35A1
          ldi    ZL, 0x00     ; 1957 E0E0
          cpc    XH, ZL       ; 1958 07BE
           brlo  avr195C      ; 1959 F010
          ldi    ZL, 0x06     ; 195A E0E6
          rjmp   avr1965      ; 195B C009
avr195C:  lds    XL, 0x0441   ; 195C 91A0 0441
          lds    XH, 0x0442   ; 195E 91B0 0442
          sbiw   XL, 0x11     ; 1960 9751
           brlo  avr1964      ; 1961 F010
          ldi    ZL, 0x05     ; 1962 E0E5
          rjmp   avr1965      ; 1963 C001
avr1964:  ldi    ZL, 0x04     ; 1964 E0E4
avr1965:  sts    0x00B1, ZL   ; 1965 93E0 00B1
          rjmp   avr19A7      ; 1967 C03F
avr1968:  cpi    ZL, 0x01     ; 1968 30E1
           breq  avr19A4      ; 1969 F1D1
          cpi    ZL, 0x02     ; 196A 30E2
           brne  avr196E      ; 196B F411
          ldi    ZL, 0x05     ; 196C E0E5
          rjmp   avr19A5      ; 196D C037
avr196E:  cpi    ZL, 0x03     ; 196E 30E3
           brne  avr1972      ; 196F F411
          ldi    ZL, 0x06     ; 1970 E0E6
          rjmp   avr19A5      ; 1971 C033
avr1972:  cpi    ZL, 0x04     ; 1972 30E4
           brne  avr197E      ; 1973 F451
          lds    XL, 0x00B1   ; 1974 91A0 00B1
          cpi    XL, 0x04     ; 1976 30A4
           brne  avr197A      ; 1977 F411
          ldi    ZL, 0x05     ; 1978 E0E5
          rjmp   avr197B      ; 1979 C001
avr197A:  ldi    ZL, 0x04     ; 197A E0E4
avr197B:  sts    0x00B1, ZL   ; 197B 93E0 00B1
          rjmp   avr19A7      ; 197D C029
avr197E:  cpi    ZL, 0x05     ; 197E 30E5
           brne  avr198A      ; 197F F451
          lds    XL, 0x00B1   ; 1980 91A0 00B1
          cpi    XL, 0x05     ; 1982 30A5
           brne  avr1986      ; 1983 F411
          ldi    ZL, 0x06     ; 1984 E0E6
          rjmp   avr1987      ; 1985 C001
avr1986:  ldi    ZL, 0x05     ; 1986 E0E5
avr1987:  sts    0x00B1, ZL   ; 1987 93E0 00B1
          rjmp   avr19A7      ; 1989 C01D
avr198A:  cpi    ZL, 0x06     ; 198A 30E6
           brne  avr1996      ; 198B F451
          lds    XL, 0x00B1   ; 198C 91A0 00B1
          cpi    XL, 0x04     ; 198E 30A4
           brne  avr1992      ; 198F F411
          ldi    ZL, 0x06     ; 1990 E0E6
          rjmp   avr1993      ; 1991 C001
avr1992:  ldi    ZL, 0x04     ; 1992 E0E4
avr1993:  sts    0x00B1, ZL   ; 1993 93E0 00B1
          rjmp   avr19A7      ; 1995 C011
avr1996:  cpi    ZL, 0x07     ; 1996 30E7
           brne  avr19A7      ; 1997 F479
          lds    XL, 0x00B1   ; 1998 91A0 00B1
          cpi    XL, 0x04     ; 199A 30A4
           brne  avr199E      ; 199B F411
          ldi    ZL, 0x05     ; 199C E0E5
          rjmp   avr19A5      ; 199D C007
avr199E:  lds    XL, 0x00B1   ; 199E 91A0 00B1
          cpi    XL, 0x05     ; 19A0 30A5
           brne  avr19A4      ; 19A1 F411
          ldi    ZL, 0x06     ; 19A2 E0E6
          rjmp   avr19A5      ; 19A3 C001
avr19A4:  ldi    ZL, 0x04     ; 19A4 E0E4
avr19A5:  sts    0x00B1, ZL   ; 19A5 93E0 00B1
avr19A7:  rjmp   avr19AD      ; 19A7 C005
avr19A8:  ldi    ZL, 0x00     ; 19A8 E0E0
          sts    0x00B0, ZL   ; 19A9 93E0 00B0
          sts    0x00B1, ZL   ; 19AB 93E0 00B1
avr19AD:  ldi    ZL, 0x00     ; 19AD E0E0
          st     -Y, ZL       ; 19AE 93EA
          ldi    XL, 0x01     ; 19AF E0A1
          call   avr211D      ; 19B0 940E 211D
          lds    ZL, 0x0441   ; 19B2 91E0 0441
          lds    ZH, 0x0442   ; 19B4 91F0 0442
          sbiw   ZL, 0x00     ; 19B6 9730
           brne  avr19B9      ; 19B7 F409
          rjmp   avr1AE7      ; 19B8 C12E
avr19B9:  lds    ZL, 0x053E   ; 19B9 91E0 053E
          cpi    ZL, 0x00     ; 19BB 30E0
           brne  avr19C1      ; 19BC F421
          lds    ZL, 0x053D   ; 19BD 91E0 053D
          cpi    ZL, 0x00     ; 19BF 30E0
           brne  avr19C2      ; 19C0 F409
avr19C1:  rjmp   avr19F3      ; 19C1 C031
avr19C2:  cpi    r19, 0x00    ; 19C2 3030
           brne  avr19EC      ; 19C3 F541
          movw   XL YL        ; 19C4 01DE
          subi   XL, 0xA0     ; 19C5 5AA0
          sbci   XH, 0xFE     ; 19C6 4FBE
          ld     XL, X        ; 19C7 91AC
          cpi    XL, 0xFA     ; 19C8 3FAA
           brsh  avr19D0      ; 19C9 F430
          movw   ZL YL        ; 19CA 01FE
          subi   ZL, 0xA0     ; 19CB 5AE0
          sbci   ZH, 0xFE     ; 19CC 4FFE
          ld     ZL, Z        ; 19CD 81E0
          subi   ZL, 0xFF     ; 19CE 5FEF
          rjmp   avr19D1      ; 19CF C001
avr19D0:  ldi    ZL, 0x00     ; 19D0 E0E0
avr19D1:  movw   XL YL        ; 19D1 01DE
          subi   XL, 0xA0     ; 19D2 5AA0
          sbci   XH, 0xFE     ; 19D3 4FBE
          st     X, ZL        ; 19D4 93EC
          movw   XL r6        ; 19D5 01D3
          ldi    ZL, 0x2C     ; 19D6 E2EC
          ldi    ZH, 0x01     ; 19D7 E0F1
          call   avr25F3      ; 19D8 940E 25F3
          adiw   ZL, 0x01     ; 19DA 9631
          movw   XL YL        ; 19DB 01DE
          subi   XL, 0xA0     ; 19DC 5AA0
          sbci   XH, 0xFE     ; 19DD 4FBE
          ld     XL, X        ; 19DE 91AC
          ldi    XH, 0x00     ; 19DF E0B0
          call   avr262B      ; 19E0 940E 262B
          sbiw   ZL, 0x00     ; 19E2 9730
           brne  avr19EB      ; 19E3 F439
          in     ZL, ?0x27?   ; 19E4 B5E7
          cpi    ZL, 0x7F     ; 19E5 37EF
           breq  avr19E9      ; 19E6 F011
          ldi    ZL, 0x7F     ; 19E7 E7EF
          rjmp   avr19EA      ; 19E8 C001
avr19E9:  ldi    ZL, 0xA9     ; 19E9 EAE9
avr19EA:  out    ?0x27?, ZL   ; 19EA BDE7
avr19EB:  rjmp   avr19F3      ; 19EB C007
avr19EC:  lds    ZL, 0x053D   ; 19EC 91E0 053D
          ldi    XL, 0x0E     ; 19EE E0AE
          muls   ZL, XL       ; 19EF 02EA
          movw   ZL r0        ; 19F0 01F0
          subi   ZL, 0x8E     ; 19F1 58EE
          out    ?0x27?, ZL   ; 19F2 BDE7
avr19F3:  movw   ZL r12       ; 19F3 01F6
          sub    ZL, r4       ; 19F4 19E4
          sbc    ZH, r5       ; 19F5 09F5
          sts    0x0439, ZL   ; 19F6 93E0 0439
          sts    0x043A, ZH   ; 19F8 93F0 043A
          mov    ZL, r17      ; 19FA 2FE1
          lds    XL, 0x0439   ; 19FB 91A0 0439
          lds    XH, 0x043A   ; 19FD 91B0 043A
          ldi    ZH, 0x00     ; 19FF E0F0
          sub    XL, ZL       ; 1A00 1BAE
          sbc    XH, ZH       ; 1A01 0BBF
          ldi    ZL, 0x0A     ; 1A02 E0EA
          ldi    ZH, 0x00     ; 1A03 E0F0
          call   avr25F3      ; 1A04 940E 25F3
          adiw   ZL, 0x01     ; 1A06 9631
          clr    r22          ; 1A07 2766
          clr    r23          ; 1A08 2777
          call   avr2479      ; 1A09 940E 2479
          movw   XL ZL        ; 1A0B 01DF
          movw   r24 r22      ; 1A0C 01CB
          call   avr2348      ; 1A0D 940E 2348
          ldi    XL, 0x00     ; 1A0F E0A0
          ldi    XH, 0x00     ; 1A10 E0B0
          ldi    r24, 0xC0    ; 1A11 EC80
          ldi    r25, 0x3F    ; 1A12 E39F
          call   avr24B3      ; 1A13 940E 24B3
          ldi    XL, 0x29     ; 1A15 E2A9
          ldi    XH, 0x05     ; 1A16 E0B5
          call   avr2440      ; 1A17 940E 2440
          st     X, ZL        ; 1A19 93EC
          ldi    ZL, 0x01     ; 1A1A E0E1
          sts    0x051D, ZL   ; 1A1B 93E0 051D
avr1A1D:  lds    ZL, 0x0529   ; 1A1D 91E0 0529
          lds    XL, 0x051D   ; 1A1F 91A0 051D
          cp     ZL, XL       ; 1A21 17EA
           brlo  avr1A25      ; 1A22 F010
          cpi    XL, 0x08     ; 1A23 30A8
           brlo  avr1A26      ; 1A24 F008
avr1A25:  rjmp   avr1A30      ; 1A25 C00A
avr1A26:  lds    XL, 0x051D   ; 1A26 91A0 051D
          call   avr2142      ; 1A28 940E 2142
          lds    ZL, 0x051D   ; 1A2A 91E0 051D
          subi   ZL, 0xFF     ; 1A2C 5FEF
          sts    0x051D, ZL   ; 1A2D 93E0 051D
          rjmp   avr1A1D      ; 1A2F CFED
avr1A30:  lds    XL, 0x0529   ; 1A30 91A0 0529
          cpi    XL, 0x08     ; 1A32 30A8
           brlo  avr1A38      ; 1A33 F020
          ldi    XL, 0x31     ; 1A34 E3A1
          ldi    XH, 0x03     ; 1A35 E0B3
          call   avr2162      ; 1A36 940E 2162
avr1A38:  lds    XL, 0x051D   ; 1A38 91A0 051D
          ldi    ZL, 0x09     ; 1A3A E0E9
          sub    ZL, XL       ; 1A3B 1BEA
          sts    0x051D, ZL   ; 1A3C 93E0 051D
avr1A3E:  lds    ZL, 0x051D   ; 1A3E 91E0 051D
          subi   ZL, 0x01     ; 1A40 50E1
          sts    0x051D, ZL   ; 1A41 93E0 051D
          subi   ZL, 0xFF     ; 1A43 5FEF
           breq  avr1A4A      ; 1A44 F029
          ldi    XL, 0x33     ; 1A45 E3A3
          ldi    XH, 0x03     ; 1A46 E0B3
          call   avr2162      ; 1A47 940E 2162
          rjmp   avr1A3E      ; 1A49 CFF4
avr1A4A:  lds    XL, 0x0439   ; 1A4A 91A0 0439
          lds    XH, 0x043A   ; 1A4C 91B0 043A
          ldi    ZL, 0x03     ; 1A4E E0E3
          ldi    ZH, 0x00     ; 1A4F E0F0
          call   avr25F3      ; 1A50 940E 25F3
          sts    0x0439, ZL   ; 1A52 93E0 0439
          sts    0x043A, ZH   ; 1A54 93F0 043A
          lds    XL, 0x0439   ; 1A56 91A0 0439
          lds    XH, 0x043A   ; 1A58 91B0 043A
          cpi    XL, 0xE8     ; 1A5A 3EA8
          ldi    ZL, 0x03     ; 1A5B E0E3
          cpc    XH, ZL       ; 1A5C 07BE
           brlo  avr1A64      ; 1A5D F030
          ldi    ZL, 0xE7     ; 1A5E EEE7
          ldi    ZH, 0x03     ; 1A5F E0F3
          sts    0x0439, ZL   ; 1A60 93E0 0439
          sts    0x043A, ZH   ; 1A62 93F0 043A
avr1A64:  mov    ZL, r20      ; 1A64 2FE4
          ldi    ZH, 0x00     ; 1A65 E0F0
          movw   XL YL        ; 1A66 01DE
          adiw   XL, 0x23     ; 1A67 9693
          lsl    ZL           ; 1A68 0FEE
          rol    ZH           ; 1A69 1FFF
          add    ZL, XL       ; 1A6A 0FEA
          adc    ZH, XH       ; 1A6B 1FFB
          lds    XL, 0x0439   ; 1A6C 91A0 0439
          lds    XH, 0x043A   ; 1A6E 91B0 043A
          st     Z, XL        ; 1A70 83A0
          std    Z+1, XH      ; 1A71 83B1
          ldi    ZL, 0x00     ; 1A72 E0E0
          sts    0x0439, ZL   ; 1A73 93E0 0439
          sts    0x043A, ZL   ; 1A75 93E0 043A
          sts    0x051D, ZL   ; 1A77 93E0 051D
avr1A79:  lds    XL, 0x051D   ; 1A79 91A0 051D
          cpi    XL, 0x03     ; 1A7B 30A3
           brsh  avr1AA0      ; 1A7C F518
          lds    ZL, 0x051D   ; 1A7D 91E0 051D
          ldi    ZH, 0x00     ; 1A7F E0F0
          movw   XL YL        ; 1A80 01DE
          adiw   XL, 0x23     ; 1A81 9693
          lsl    ZL           ; 1A82 0FEE
          rol    ZH           ; 1A83 1FFF
          add    XL, ZL       ; 1A84 0FAE
          adc    XH, ZH       ; 1A85 1FBF
          call   avr262E      ; 1A86 940E 262E
          sts    0x0437, ZL   ; 1A88 93E0 0437
          sts    0x0438, ZH   ; 1A8A 93F0 0438
          sbiw   ZL, 0x00     ; 1A8C 9730
           breq  avr1A99      ; 1A8D F059
          lds    XL, 0x0439   ; 1A8E 91A0 0439
          lds    XH, 0x043A   ; 1A90 91B0 043A
          add    ZL, XL       ; 1A92 0FEA
          adc    ZH, XH       ; 1A93 1FFB
          sts    0x0439, ZL   ; 1A94 93E0 0439
          sts    0x043A, ZH   ; 1A96 93F0 043A
          rjmp   avr1A9A      ; 1A98 C001
avr1A99:  rjmp   avr1AA0      ; 1A99 C006
avr1A9A:  lds    ZL, 0x051D   ; 1A9A 91E0 051D
          subi   ZL, 0xFF     ; 1A9C 5FEF
          sts    0x051D, ZL   ; 1A9D 93E0 051D
          rjmp   avr1A79      ; 1A9F CFD9
avr1AA0:  lds    ZL, 0x051D   ; 1AA0 91E0 051D
          lds    XL, 0x0439   ; 1AA2 91A0 0439
          lds    XH, 0x043A   ; 1AA4 91B0 043A
          ldi    ZH, 0x00     ; 1AA6 E0F0
          call   avr25F3      ; 1AA7 940E 25F3
          sts    0x0439, ZL   ; 1AA9 93E0 0439
          sts    0x043A, ZH   ; 1AAB 93F0 043A
          cpi    r20, 0x02    ; 1AAD 3042
           brsh  avr1AB2      ; 1AAE F418
          mov    ZL, r20      ; 1AAF 2FE4
          subi   ZL, 0xFF     ; 1AB0 5FEF
          rjmp   avr1AB3      ; 1AB1 C001
avr1AB2:  ldi    ZL, 0x00     ; 1AB2 E0E0
avr1AB3:  mov    r20, ZL      ; 1AB3 2F4E
          ldi    ZL, 0x42     ; 1AB4 E4E2
          ldi    ZH, 0x05     ; 1AB5 E0F5
          st     -Y, ZH       ; 1AB6 93FA
          st     -Y, ZL       ; 1AB7 93EA
          ldi    ZL, 0xCB     ; 1AB8 ECEB
          ldi    ZH, 0x02     ; 1AB9 E0F2
          st     -Y, ZH       ; 1ABA 93FA
          st     -Y, ZL       ; 1ABB 93EA
          lds    ZL, 0x0439   ; 1ABC 91E0 0439
          lds    ZH, 0x043A   ; 1ABE 91F0 043A
          clr    r22          ; 1AC0 2766
          clr    r23          ; 1AC1 2777
          call   avr2636      ; 1AC2 940E 2636
          ldi    r24, 0x04    ; 1AC4 E084
          call   avr230C      ; 1AC5 940E 230C
          adiw   YL, 0x08     ; 1AC7 9628
          ldi    ZL, 0x08     ; 1AC8 E0E8
          st     -Y, ZL       ; 1AC9 93EA
          ldi    XL, 0x01     ; 1ACA E0A1
          call   avr211D      ; 1ACB 940E 211D
          ldi    XL, 0x42     ; 1ACD E4A2
          ldi    XH, 0x05     ; 1ACE E0B5
          call   avr2162      ; 1ACF 940E 2162
          lds    XL, 0x0439   ; 1AD1 91A0 0439
          lds    XH, 0x043A   ; 1AD3 91B0 043A
          sbiw   XL, 0x0A     ; 1AD5 971A
           brsh  avr1ADA      ; 1AD6 F418
          ldi    XL, 0x35     ; 1AD7 E3A5
          ldi    XH, 0x03     ; 1AD8 E0B3
          rjmp   avr1AE4      ; 1AD9 C00A
avr1ADA:  lds    XL, 0x0439   ; 1ADA 91A0 0439
          lds    XH, 0x043A   ; 1ADC 91B0 043A
          cpi    XL, 0x64     ; 1ADE 36A4
          ldi    ZL, 0x00     ; 1ADF E0E0
          cpc    XH, ZL       ; 1AE0 07BE
           brsh  avr1AE6      ; 1AE1 F420
          ldi    XL, 0x38     ; 1AE2 E3A8
          ldi    XH, 0x03     ; 1AE3 E0B3
avr1AE4:  call   avr2162      ; 1AE4 940E 2162
avr1AE6:  rjmp   avr1BCA      ; 1AE6 C0E3
avr1AE7:  lds    ZL, 0x053E   ; 1AE7 91E0 053E
          cpi    ZL, 0x00     ; 1AE9 30E0
           brne  avr1AEF      ; 1AEA F421
          lds    ZL, 0x053D   ; 1AEB 91E0 053D
          cpi    ZL, 0x00     ; 1AED 30E0
           brne  avr1AF0      ; 1AEE F409
avr1AEF:  rjmp   avr1AF7      ; 1AEF C007
avr1AF0:  lds    ZL, 0x053D   ; 1AF0 91E0 053D
          ldi    XL, 0x0E     ; 1AF2 E0AE
          muls   ZL, XL       ; 1AF3 02EA
          movw   ZL r0        ; 1AF4 01F0
          subi   ZL, 0x8E     ; 1AF5 58EE
          out    ?0x27?, ZL   ; 1AF6 BDE7
avr1AF7:  ldi    ZL, 0x00     ; 1AF7 E0E0
          sts    0x051D, ZL   ; 1AF8 93E0 051D
avr1AFA:  lds    XL, 0x051D   ; 1AFA 91A0 051D
          cpi    XL, 0x03     ; 1AFC 30A3
           brsh  avr1B11      ; 1AFD F498
          lds    ZL, 0x051D   ; 1AFE 91E0 051D
          ldi    ZH, 0x00     ; 1B00 E0F0
          movw   XL YL        ; 1B01 01DE
          adiw   XL, 0x23     ; 1B02 9693
          lsl    ZL           ; 1B03 0FEE
          rol    ZH           ; 1B04 1FFF
          add    XL, ZL       ; 1B05 0FAE
          adc    XH, ZH       ; 1B06 1FBF
          ldi    ZL, 0x00     ; 1B07 E0E0
          ldi    ZH, 0x00     ; 1B08 E0F0
          st     X+, ZL       ; 1B09 93ED
          st     X, ZH        ; 1B0A 93FC
          lds    ZL, 0x051D   ; 1B0B 91E0 051D
          subi   ZL, 0xFF     ; 1B0D 5FEF
          sts    0x051D, ZL   ; 1B0E 93E0 051D
          rjmp   avr1AFA      ; 1B10 CFE9
avr1B11:  ldi    r20, 0x00    ; 1B11 E040
          ldi    ZL, 0x00     ; 1B12 E0E0
          movw   XL YL        ; 1B13 01DE
          subi   XL, 0xA0     ; 1B14 5AA0
          sbci   XH, 0xFE     ; 1B15 4FBE
          st     X, ZL        ; 1B16 93EC
          mov    ZL, r16      ; 1B17 2FE0
          ldi    ZH, 0x00     ; 1B18 E0F0
          add    ZL, r12      ; 1B19 0DEC
          adc    ZH, r13      ; 1B1A 1DFD
          cp     r4, ZL       ; 1B1B 164E
          cpc    r5, ZH       ; 1B1C 065F
           brsh  avr1B37      ; 1B1D F4C8
          ldi    XL, 0x3A     ; 1B1E E3AA
          ldi    XH, 0x03     ; 1B1F E0B3
          call   avr2162      ; 1B20 940E 2162
          movw   XL YL        ; 1B22 01DE
          subi   XL, 0xA5     ; 1B23 5AA5
          sbci   XH, 0xFE     ; 1B24 4FBE
          ld     r0, X+       ; 1B25 900D
          ld     XH, X        ; 1B26 91BC
          mov    XL, r0       ; 1B27 2DA0
          cpi    XL, 0x91     ; 1B28 39A1
          ldi    ZL, 0x00     ; 1B29 E0E0
          cpc    XH, ZL       ; 1B2A 07BE
           brlo  avr1B31      ; 1B2B F028
          ldi    ZL, 0x00     ; 1B2C E0E0
          sts    0x051B, ZL   ; 1B2D 93E0 051B
          sts    0x051C, ZL   ; 1B2F 93E0 051C
avr1B31:  ldi    ZL, 0x00     ; 1B31 E0E0
          movw   XL YL        ; 1B32 01DE
          subi   XL, 0xA1     ; 1B33 5AA1
          sbci   XH, 0xFE     ; 1B34 4FBE
          st     X, ZL        ; 1B35 93EC
          rjmp   avr1BC2      ; 1B36 C08B
avr1B37:  mov    ZL, r17      ; 1B37 2FE1
          ldi    ZH, 0x00     ; 1B38 E0F0
          add    ZL, r12      ; 1B39 0DEC
          adc    ZH, r13      ; 1B3A 1DFD
          cp     r4, ZL       ; 1B3B 164E
          cpc    r5, ZH       ; 1B3C 065F
           brsh  avr1B3F      ; 1B3D F408
          rjmp   avr1BB7      ; 1B3E C078
avr1B3F:  ldi    XL, 0x1B     ; 1B3F E1AB
          ldi    XH, 0x05     ; 1B40 E0B5
          ld     ZL, X+       ; 1B41 91ED
          ld     ZH, X+       ; 1B42 91FD
          adiw   ZL, 0x01     ; 1B43 9631
          st     -X, ZH       ; 1B44 93FE
          st     -X, ZL       ; 1B45 93EE
          movw   XL YL        ; 1B46 01DE
          subi   XL, 0xA1     ; 1B47 5AA1
          sbci   XH, 0xFE     ; 1B48 4FBE
          ld     XL, X        ; 1B49 91AC
          cpi    XL, 0x0D     ; 1B4A 30AD
           brsh  avr1B52      ; 1B4B F430
          movw   ZL YL        ; 1B4C 01FE
          subi   ZL, 0xA1     ; 1B4D 5AE1
          sbci   ZH, 0xFE     ; 1B4E 4FFE
          ld     ZL, Z        ; 1B4F 81E0
          subi   ZL, 0xFF     ; 1B50 5FEF
          rjmp   avr1B53      ; 1B51 C001
avr1B52:  ldi    ZL, 0x0D     ; 1B52 E0ED
avr1B53:  movw   XL YL        ; 1B53 01DE
          subi   XL, 0xA1     ; 1B54 5AA1
          sbci   XH, 0xFE     ; 1B55 4FBE
          st     X, ZL        ; 1B56 93EC
          lds    XL, 0x0556   ; 1B57 91A0 0556
          ldi    ZL, 0x0D     ; 1B59 E0ED
          sub    ZL, XL       ; 1B5A 1BEA
          movw   XL YL        ; 1B5B 01DE
          subi   XL, 0xA1     ; 1B5C 5AA1
          sbci   XH, 0xFE     ; 1B5D 4FBE
          ld     XL, X        ; 1B5E 91AC
          ldi    XH, 0x00     ; 1B5F E0B0
          ldi    ZH, 0x00     ; 1B60 E0F0
          sbrc   ZL, 7        ; 1B61 FDE7
          ldi    ZH, 0xFF     ; 1B62 EFFF
          cp     XL, ZL       ; 1B63 17AE
          cpc    XH, ZH       ; 1B64 07BF
           brge  avr1B67      ; 1B65 F40C
          rjmp   avr1BAE      ; 1B66 C047
avr1B67:  movw   XL r4        ; 1B67 01D2
          sub    XL, r12      ; 1B68 19AC
          sbc    XH, r13      ; 1B69 09BD
          ldi    ZL, 0x03     ; 1B6A E0E3
          ldi    ZH, 0x00     ; 1B6B E0F0
          call   avr25F3      ; 1B6C 940E 25F3
          sts    0x0449, ZL   ; 1B6E 93E0 0449
          sts    0x044A, ZH   ; 1B70 93F0 044A
          lds    XL, 0x0449   ; 1B72 91A0 0449
          lds    XH, 0x044A   ; 1B74 91B0 044A
          cpi    XL, 0xE8     ; 1B76 3EA8
          ldi    ZL, 0x03     ; 1B77 E0E3
          cpc    XH, ZL       ; 1B78 07BE
           brlo  avr1B80      ; 1B79 F030
          ldi    ZL, 0xE7     ; 1B7A EEE7
          ldi    ZH, 0x03     ; 1B7B E0F3
          sts    0x0449, ZL   ; 1B7C 93E0 0449
          sts    0x044A, ZH   ; 1B7E 93F0 044A
avr1B80:  ldi    ZL, 0x42     ; 1B80 E4E2
          ldi    ZH, 0x05     ; 1B81 E0F5
          st     -Y, ZH       ; 1B82 93FA
          st     -Y, ZL       ; 1B83 93EA
          ldi    ZL, 0xE2     ; 1B84 EEE2
          ldi    ZH, 0x04     ; 1B85 E0F4
          st     -Y, ZH       ; 1B86 93FA
          st     -Y, ZL       ; 1B87 93EA
          lds    ZL, 0x0449   ; 1B88 91E0 0449
          lds    ZH, 0x044A   ; 1B8A 91F0 044A
          clr    r22          ; 1B8C 2766
          clr    r23          ; 1B8D 2777
          call   avr2636      ; 1B8E 940E 2636
          ldi    r24, 0x04    ; 1B90 E084
          call   avr230C      ; 1B91 940E 230C
          adiw   YL, 0x08     ; 1B93 9628
          ldi    XL, 0x42     ; 1B94 E4A2
          ldi    XH, 0x05     ; 1B95 E0B5
          call   avr2162      ; 1B96 940E 2162
          lds    XL, 0x0449   ; 1B98 91A0 0449
          lds    XH, 0x044A   ; 1B9A 91B0 044A
          sbiw   XL, 0x0A     ; 1B9C 971A
           brsh  avr1BA1      ; 1B9D F418
          ldi    XL, 0x46     ; 1B9E E4A6
          ldi    XH, 0x03     ; 1B9F E0B3
          rjmp   avr1BAB      ; 1BA0 C00A
avr1BA1:  lds    XL, 0x0449   ; 1BA1 91A0 0449
          lds    XH, 0x044A   ; 1BA3 91B0 044A
          cpi    XL, 0x64     ; 1BA5 36A4
          ldi    ZL, 0x00     ; 1BA6 E0E0
          cpc    XH, ZL       ; 1BA7 07BE
           brsh  avr1BAD      ; 1BA8 F420
          ldi    XL, 0x49     ; 1BA9 E4A9
          ldi    XH, 0x03     ; 1BAA E0B3
avr1BAB:  call   avr2162      ; 1BAB 940E 2162
avr1BAD:  rjmp   avr1BB6      ; 1BAD C008
avr1BAE:  ldi    XL, 0x4B     ; 1BAE E4AB
          ldi    XH, 0x03     ; 1BAF E0B3
          call   avr2162      ; 1BB0 940E 2162
          ldi    r24, 0xF4    ; 1BB2 EF84
          ldi    r25, 0x01    ; 1BB3 E091
avr1BB4:  sbiw   r24, 0x01    ; 1BB4 9701
           brne  avr1BB4      ; 1BB5 F7F1
avr1BB6:  rjmp   avr1BC6      ; 1BB6 C00F
avr1BB7:  ldi    XL, 0x57     ; 1BB7 E5A7
          ldi    XH, 0x03     ; 1BB8 E0B3
          call   avr2162      ; 1BB9 940E 2162
          ldi    XL, 0x1B     ; 1BBB E1AB
          ldi    XH, 0x05     ; 1BBC E0B5
          ld     ZL, X+       ; 1BBD 91ED
          ld     ZH, X+       ; 1BBE 91FD
          adiw   ZL, 0x01     ; 1BBF 9631
          st     -X, ZH       ; 1BC0 93FE
          st     -X, ZL       ; 1BC1 93EE
avr1BC2:  ldi    r24, 0xF4    ; 1BC2 EF84
          ldi    r25, 0x01    ; 1BC3 E091
avr1BC4:  sbiw   r24, 0x01    ; 1BC4 9701
           brne  avr1BC4      ; 1BC5 F7F1
avr1BC6:  ldi    r24, 0xE8    ; 1BC6 EE88
          ldi    r25, 0x03    ; 1BC7 E093
avr1BC8:  sbiw   r24, 0x01    ; 1BC8 9701
           brne  avr1BC8      ; 1BC9 F7F1
avr1BCA:  lds    ZL, 0x0524   ; 1BCA 91E0 0524
          cpi    ZL, 0x00     ; 1BCC 30E0
           brne  avr1BCF      ; 1BCD F409
          rjmp   avr1CBD      ; 1BCE C0EE
avr1BCF:  lds    XL, 0x0524   ; 1BCF 91A0 0524
          cpi    XL, 0x01     ; 1BD1 30A1
           brne  avr1C09      ; 1BD2 F5B1
          ldi    ZL, 0x02     ; 1BD3 E0E2
          st     -Y, ZL       ; 1BD4 93EA
          ldi    XL, 0x00     ; 1BD5 E0A0
          call   avr211D      ; 1BD6 940E 211D
          ldi    ZL, 0x42     ; 1BD8 E4E2
          ldi    ZH, 0x05     ; 1BD9 E0F5
          st     -Y, ZH       ; 1BDA 93FA
          st     -Y, ZL       ; 1BDB 93EA
          ldi    ZL, 0xCB     ; 1BDC ECEB
          ldi    ZH, 0x02     ; 1BDD E0F2
          st     -Y, ZH       ; 1BDE 93FA
          st     -Y, ZL       ; 1BDF 93EA
          movw   ZL r4        ; 1BE0 01F2
          clr    r22          ; 1BE1 2766
          clr    r23          ; 1BE2 2777
          call   avr2636      ; 1BE3 940E 2636
          ldi    r24, 0x04    ; 1BE5 E084
          call   avr230C      ; 1BE6 940E 230C
          adiw   YL, 0x08     ; 1BE8 9628
          ldi    XL, 0x42     ; 1BE9 E4A2
          ldi    XH, 0x05     ; 1BEA E0B5
          call   avr2162      ; 1BEB 940E 2162
          ldi    ZL, 0x10     ; 1BED E1E0
          ldi    ZH, 0x27     ; 1BEE E2F7
          cp     r4, ZL       ; 1BEF 164E
          cpc    r5, ZH       ; 1BF0 065F
           brsh  avr1BF6      ; 1BF1 F420
          ldi    XL, 0x63     ; 1BF2 E6A3
          ldi    XH, 0x03     ; 1BF3 E0B3
          call   avr2162      ; 1BF4 940E 2162
avr1BF6:  ldi    ZL, 0xE8     ; 1BF6 EEE8
          ldi    ZH, 0x03     ; 1BF7 E0F3
          cp     r4, ZL       ; 1BF8 164E
          cpc    r5, ZH       ; 1BF9 065F
           brsh  avr1BFF      ; 1BFA F420
          ldi    XL, 0x65     ; 1BFB E6A5
          ldi    XH, 0x03     ; 1BFC E0B3
          call   avr2162      ; 1BFD 940E 2162
avr1BFF:  ldi    ZL, 0x64     ; 1BFF E6E4
          ldi    ZH, 0x00     ; 1C00 E0F0
          cp     r4, ZL       ; 1C01 164E
          cpc    r5, ZH       ; 1C02 065F
           brsh  avr1C08      ; 1C03 F420
          ldi    XL, 0x67     ; 1C04 E6A7
          ldi    XH, 0x03     ; 1C05 E0B3
          call   avr2162      ; 1C06 940E 2162
avr1C08:  rjmp   avr1CBD      ; 1C08 C0B4
avr1C09:  movw   XL YL        ; 1C09 01DE
          subi   XL, 0xA7     ; 1C0A 5AA7
          sbci   XH, 0xFE     ; 1C0B 4FBE
          ld     r0, X+       ; 1C0C 900D
          ld     XH, X        ; 1C0D 91BC
          mov    XL, r0       ; 1C0E 2DA0
          ldd    ZL, Y+33     ; 1C0F A1E9
          ldd    ZH, Y+34     ; 1C10 A1FA
          sub    ZL, XL       ; 1C11 1BEA
          sbc    ZH, XH       ; 1C12 0BFB
          movw   XL ZL        ; 1C13 01DF
          ldi    ZL, 0x0D     ; 1C14 E0ED
          ldi    ZH, 0x00     ; 1C15 E0F0
          call   avr25F3      ; 1C16 940E 25F3
          sts    0x0445, ZL   ; 1C18 93E0 0445
          sts    0x0446, ZH   ; 1C1A 93F0 0446
          ldi    ZL, 0x42     ; 1C1C E4E2
          ldi    ZH, 0x05     ; 1C1D E0F5
          st     -Y, ZH       ; 1C1E 93FA
          st     -Y, ZL       ; 1C1F 93EA
          ldi    ZL, 0xCB     ; 1C20 ECEB
          ldi    ZH, 0x02     ; 1C21 E0F2
          st     -Y, ZH       ; 1C22 93FA
          st     -Y, ZL       ; 1C23 93EA
          lds    ZL, 0x0445   ; 1C24 91E0 0445
          lds    ZH, 0x0446   ; 1C26 91F0 0446
          clr    r22          ; 1C28 2766
          clr    r23          ; 1C29 2777
          call   avr2636      ; 1C2A 940E 2636
          ldi    r24, 0x04    ; 1C2C E084
          call   avr230C      ; 1C2D 940E 230C
          adiw   YL, 0x08     ; 1C2F 9628
          ldi    ZL, 0x02     ; 1C30 E0E2
          st     -Y, ZL       ; 1C31 93EA
          ldi    XL, 0x00     ; 1C32 E0A0
          call   avr211D      ; 1C33 940E 211D
          ldi    XL, 0x42     ; 1C35 E4A2
          ldi    XH, 0x05     ; 1C36 E0B5
          call   avr2162      ; 1C37 940E 2162
          lds    XL, 0x0445   ; 1C39 91A0 0445
          lds    XH, 0x0446   ; 1C3B 91B0 0446
          cpi    XL, 0x64     ; 1C3D 36A4
          ldi    ZL, 0x00     ; 1C3E E0E0
          cpc    XH, ZL       ; 1C3F 07BE
           brsh  avr1C45      ; 1C40 F420
          ldi    XL, 0x69     ; 1C41 E6A9
          ldi    XH, 0x03     ; 1C42 E0B3
          call   avr2162      ; 1C43 940E 2162
avr1C45:  movw   XL YL        ; 1C45 01DE
          subi   XL, 0xA9     ; 1C46 5AA9
          sbci   XH, 0xFE     ; 1C47 4FBE
          ld     r0, X+       ; 1C48 900D
          ld     XH, X        ; 1C49 91BC
          mov    XL, r0       ; 1C4A 2DA0
          ldd    ZL, Y+31     ; 1C4B 8DEF
          ldd    ZH, Y+32     ; 1C4C A1F8
          sub    ZL, XL       ; 1C4D 1BEA
          sbc    ZH, XH       ; 1C4E 0BFB
          movw   XL ZL        ; 1C4F 01DF
          ldi    ZL, 0x0D     ; 1C50 E0ED
          ldi    ZH, 0x00     ; 1C51 E0F0
          call   avr25F3      ; 1C52 940E 25F3
          sts    0x0445, ZL   ; 1C54 93E0 0445
          sts    0x0446, ZH   ; 1C56 93F0 0446
          ldi    ZL, 0x42     ; 1C58 E4E2
          ldi    ZH, 0x05     ; 1C59 E0F5
          st     -Y, ZH       ; 1C5A 93FA
          st     -Y, ZL       ; 1C5B 93EA
          ldi    ZL, 0xCB     ; 1C5C ECEB
          ldi    ZH, 0x02     ; 1C5D E0F2
          st     -Y, ZH       ; 1C5E 93FA
          st     -Y, ZL       ; 1C5F 93EA
          lds    ZL, 0x0445   ; 1C60 91E0 0445
          lds    ZH, 0x0446   ; 1C62 91F0 0446
          clr    r22          ; 1C64 2766
          clr    r23          ; 1C65 2777
          call   avr2636      ; 1C66 940E 2636
          ldi    r24, 0x04    ; 1C68 E084
          call   avr230C      ; 1C69 940E 230C
          adiw   YL, 0x08     ; 1C6B 9628
          ldi    ZL, 0x07     ; 1C6C E0E7
          st     -Y, ZL       ; 1C6D 93EA
          ldi    XL, 0x00     ; 1C6E E0A0
          call   avr211D      ; 1C6F 940E 211D
          ldi    XL, 0x42     ; 1C71 E4A2
          ldi    XH, 0x05     ; 1C72 E0B5
          call   avr2162      ; 1C73 940E 2162
          lds    XL, 0x0445   ; 1C75 91A0 0445
          lds    XH, 0x0446   ; 1C77 91B0 0446
          cpi    XL, 0x64     ; 1C79 36A4
          ldi    ZL, 0x00     ; 1C7A E0E0
          cpc    XH, ZL       ; 1C7B 07BE
           brsh  avr1C81      ; 1C7C F420
          ldi    XL, 0x6B     ; 1C7D E6AB
          ldi    XH, 0x03     ; 1C7E E0B3
          call   avr2162      ; 1C7F 940E 2162
avr1C81:  movw   XL YL        ; 1C81 01DE
          subi   XL, 0xAB     ; 1C82 5AAB
          sbci   XH, 0xFE     ; 1C83 4FBE
          ld     r0, X+       ; 1C84 900D
          ld     XH, X        ; 1C85 91BC
          mov    XL, r0       ; 1C86 2DA0
          ldd    ZL, Y+29     ; 1C87 8DED
          ldd    ZH, Y+30     ; 1C88 8DFE
          sub    ZL, XL       ; 1C89 1BEA
          sbc    ZH, XH       ; 1C8A 0BFB
          movw   XL ZL        ; 1C8B 01DF
          ldi    ZL, 0x0D     ; 1C8C E0ED
          ldi    ZH, 0x00     ; 1C8D E0F0
          call   avr25F3      ; 1C8E 940E 25F3
          sts    0x0445, ZL   ; 1C90 93E0 0445
          sts    0x0446, ZH   ; 1C92 93F0 0446
          ldi    ZL, 0x42     ; 1C94 E4E2
          ldi    ZH, 0x05     ; 1C95 E0F5
          st     -Y, ZH       ; 1C96 93FA
          st     -Y, ZL       ; 1C97 93EA
          ldi    ZL, 0xCB     ; 1C98 ECEB
          ldi    ZH, 0x02     ; 1C99 E0F2
          st     -Y, ZH       ; 1C9A 93FA
          st     -Y, ZL       ; 1C9B 93EA
          lds    ZL, 0x0445   ; 1C9C 91E0 0445
          lds    ZH, 0x0446   ; 1C9E 91F0 0446
          clr    r22          ; 1CA0 2766
          clr    r23          ; 1CA1 2777
          call   avr2636      ; 1CA2 940E 2636
          ldi    r24, 0x04    ; 1CA4 E084
          call   avr230C      ; 1CA5 940E 230C
          adiw   YL, 0x08     ; 1CA7 9628
          ldi    ZL, 0x0C     ; 1CA8 E0EC
          st     -Y, ZL       ; 1CA9 93EA
          ldi    XL, 0x00     ; 1CAA E0A0
          call   avr211D      ; 1CAB 940E 211D
          ldi    XL, 0x42     ; 1CAD E4A2
          ldi    XH, 0x05     ; 1CAE E0B5
          call   avr2162      ; 1CAF 940E 2162
          lds    XL, 0x0445   ; 1CB1 91A0 0445
          lds    XH, 0x0446   ; 1CB3 91B0 0446
          cpi    XL, 0x64     ; 1CB5 36A4
          ldi    ZL, 0x00     ; 1CB6 E0E0
          cpc    XH, ZL       ; 1CB7 07BE
           brsh  avr1CBD      ; 1CB8 F420
          ldi    XL, 0x6D     ; 1CB9 E6AD
          ldi    XH, 0x03     ; 1CBA E0B3
          call   avr2162      ; 1CBB 940E 2162
avr1CBD:  lds    ZL, 0x0555   ; 1CBD 91E0 0555
          cpi    ZL, 0x00     ; 1CBF 30E0
           breq  avr1CCE      ; 1CC0 F069
          lds    ZL, 0x052A   ; 1CC1 91E0 052A
          cpi    ZL, 0x00     ; 1CC3 30E0
           breq  avr1CCB      ; 1CC4 F031
          lds    ZL, 0x0463   ; 1CC5 91E0 0463
          lds    ZH, 0x0464   ; 1CC7 91F0 0464
          sbiw   ZL, 0x00     ; 1CC9 9730
           brne  avr1CCE      ; 1CCA F419
avr1CCB:  mov    r0, r12      ; 1CCB 2C0C
          or     r0, r13      ; 1CCC 280D
           brne  avr1CCF      ; 1CCD F409
avr1CCE:  rjmp   avr1D59      ; 1CCE C08A
avr1CCF:  mov    ZL, r17      ; 1CCF 2FE1
          ldi    ZH, 0x00     ; 1CD0 E0F0
          add    ZL, r12      ; 1CD1 0DEC
          adc    ZH, r13      ; 1CD2 1DFD
          cp     r4, ZL       ; 1CD3 164E
          cpc    r5, ZH       ; 1CD4 065F
           brlo  avr1CDB      ; 1CD5 F028
          lds    XL, 0x0522   ; 1CD6 91A0 0522
          cpi    XL, 0x04     ; 1CD8 30A4
           breq  avr1CDB      ; 1CD9 F009
          rjmp   avr1D3E      ; 1CDA C063
avr1CDB:  lds    ZL, 0x0555   ; 1CDB 91E0 0555
          ldi    XL, 0x0A     ; 1CDD E0AA
          muls   ZL, XL       ; 1CDE 02EA
          movw   ZL r0        ; 1CDF 01F0
          sts    0x0529, ZL   ; 1CE0 93E0 0529
          lds    XL, 0x0528   ; 1CE2 91A0 0528
          cp     XL, ZL       ; 1CE4 17AE
           brsh  avr1CEA      ; 1CE5 F420
          lds    ZL, 0x0528   ; 1CE6 91E0 0528
          subi   ZL, 0xFF     ; 1CE8 5FEF
          rjmp   avr1CEB      ; 1CE9 C001
avr1CEA:  ldi    ZL, 0x01     ; 1CEA E0E1
avr1CEB:  sts    0x0528, ZL   ; 1CEB 93E0 0528
          ldi    XL, 0x4F     ; 1CED E4AF
          ldi    XH, 0x04     ; 1CEE E0B4
          ldi    ZH, 0x00     ; 1CEF E0F0
          lsl    ZL           ; 1CF0 0FEE
          rol    ZH           ; 1CF1 1FFF
          add    ZL, XL       ; 1CF2 0FEA
          adc    ZH, XH       ; 1CF3 1FFB
          st     Z, r4        ; 1CF4 8240
          std    Z+1, r5      ; 1CF5 8251
          ldi    ZL, 0x00     ; 1CF6 E0E0
          std    Y+5, ZL      ; 1CF7 83ED
          std    Y+6, ZL      ; 1CF8 83EE
          std    Y+7, ZL      ; 1CF9 83EF
          std    Y+8, ZL      ; 1CFA 87E8
          ldi    ZL, 0x01     ; 1CFB E0E1
          sts    0x051D, ZL   ; 1CFC 93E0 051D
avr1CFE:  lds    ZL, 0x0529   ; 1CFE 91E0 0529
          lds    XL, 0x051D   ; 1D00 91A0 051D
          cp     ZL, XL       ; 1D02 17EA
           brlo  avr1D29      ; 1D03 F128
          lds    ZL, 0x051D   ; 1D04 91E0 051D
          ldi    XL, 0x4F     ; 1D06 E4AF
          ldi    XH, 0x04     ; 1D07 E0B4
          ldi    ZH, 0x00     ; 1D08 E0F0
          lsl    ZL           ; 1D09 0FEE
          rol    ZH           ; 1D0A 1FFF
          add    XL, ZL       ; 1D0B 0FAE
          adc    XH, ZH       ; 1D0C 1FBF
          call   avr262E      ; 1D0D 940E 262E
          sts    0x0437, ZL   ; 1D0F 93E0 0437
          sts    0x0438, ZH   ; 1D11 93F0 0438
          sbiw   ZL, 0x00     ; 1D13 9730
           breq  avr1D22      ; 1D14 F069
          ldd    XL, Y+5      ; 1D15 81AD
          ldd    XH, Y+6      ; 1D16 81BE
          ldd    r24, Y+7     ; 1D17 818F
          ldd    r25, Y+8     ; 1D18 8598
          clr    r22          ; 1D19 2766
          clr    r23          ; 1D1A 2777
          call   avr25BA      ; 1D1B 940E 25BA
          std    Y+5, ZL      ; 1D1D 83ED
          std    Y+6, ZH      ; 1D1E 83FE
          std    Y+7, r22     ; 1D1F 836F
          std    Y+8, r23     ; 1D20 8778
          rjmp   avr1D23      ; 1D21 C001
avr1D22:  rjmp   avr1D29      ; 1D22 C006
avr1D23:  lds    ZL, 0x051D   ; 1D23 91E0 051D
          subi   ZL, 0xFF     ; 1D25 5FEF
          sts    0x051D, ZL   ; 1D26 93E0 051D
          rjmp   avr1CFE      ; 1D28 CFD5
avr1D29:  lds    XL, 0x051D   ; 1D29 91A0 051D
          cpi    XL, 0x06     ; 1D2B 30A6
           brlo  avr1D3A      ; 1D2C F068
          lds    ZL, 0x051D   ; 1D2D 91E0 051D
          subi   ZL, 0x01     ; 1D2F 50E1
          ldd    XL, Y+5      ; 1D30 81AD
          ldd    XH, Y+6      ; 1D31 81BE
          ldd    r24, Y+7     ; 1D32 818F
          ldd    r25, Y+8     ; 1D33 8598
          clr    ZH           ; 1D34 27FF
          clr    r22          ; 1D35 2766
          clr    r23          ; 1D36 2777
          call   avr2606      ; 1D37 940E 2606
          movw   r12 ZL       ; 1D39 016F
avr1D3A:  ldi    ZL, 0x00     ; 1D3A E0E0
          sts    0x0522, ZL   ; 1D3B 93E0 0522
          rjmp   avr1D58      ; 1D3D C01A
avr1D3E:  lds    XL, 0x0522   ; 1D3E 91A0 0522
          cpi    XL, 0x04     ; 1D40 30A4
           brsh  avr1D46      ; 1D41 F420
          lds    ZL, 0x0522   ; 1D42 91E0 0522
          subi   ZL, 0xFF     ; 1D44 5FEF
          rjmp   avr1D47      ; 1D45 C001
avr1D46:  ldi    ZL, 0x04     ; 1D46 E0E4
avr1D47:  sts    0x0522, ZL   ; 1D47 93E0 0522
          movw   ZL YL        ; 1D49 01FE
          subi   ZL, 0x9E     ; 1D4A 59EE
          sbci   ZH, 0xFE     ; 1D4B 4FFE
          ld     ZL, Z        ; 1D4C 81E0
          cpi    ZL, 0x00     ; 1D4D 30E0
           brne  avr1D58      ; 1D4E F449
          lds    XL, 0x0555   ; 1D4F 91A0 0555
          ldi    ZL, 0x26     ; 1D51 E2E6
          mul    ZL, XL       ; 1D52 9FEA
          movw   ZL r0        ; 1D53 01F0
          adiw   ZL, 0x25     ; 1D54 96B5
          movw   XL ZL        ; 1D55 01DF
          call   avr0357      ; 1D56 940E 0357
avr1D58:  rjmp   avr1D68      ; 1D58 C00F
avr1D59:  movw   ZL YL        ; 1D59 01FE
          subi   ZL, 0x9E     ; 1D5A 59EE
          sbci   ZH, 0xFE     ; 1D5B 4FFE
          ld     ZL, Z        ; 1D5C 81E0
          cpi    ZL, 0x00     ; 1D5D 30E0
           brne  avr1D68      ; 1D5E F449
          lds    XL, 0x0555   ; 1D5F 91A0 0555
          ldi    ZL, 0x26     ; 1D61 E2E6
          mul    ZL, XL       ; 1D62 9FEA
          movw   ZL r0        ; 1D63 01F0
          adiw   ZL, 0x26     ; 1D64 96B6
          movw   XL ZL        ; 1D65 01DF
          call   avr0357      ; 1D66 940E 0357
avr1D68:  lds    ZL, 0x052A   ; 1D68 91E0 052A
          cpi    ZL, 0x00     ; 1D6A 30E0
           brne  avr1D70      ; 1D6B F421
          lds    ZL, 0x0522   ; 1D6C 91E0 0522
          cpi    ZL, 0x00     ; 1D6E 30E0
           breq  avr1D71      ; 1D6F F009
avr1D70:  rjmp   avr1E8F      ; 1D70 C11E
avr1D71:  ldi    ZL, 0x00     ; 1D71 E0E0
          sts    0x0437, ZL   ; 1D72 93E0 0437
          sts    0x0438, ZL   ; 1D74 93E0 0438
          sts    0x0439, ZL   ; 1D76 93E0 0439
          sts    0x043A, ZL   ; 1D78 93E0 043A
          sts    0x043B, ZL   ; 1D7A 93E0 043B
          sts    0x043C, ZL   ; 1D7C 93E0 043C
          std    Y+17, ZL     ; 1D7E 8BE9
          std    Y+18, ZL     ; 1D7F 8BEA
          std    Y+19, ZL     ; 1D80 8BEB
          std    Y+20, ZL     ; 1D81 8BEC
          std    Y+13, ZL     ; 1D82 87ED
          std    Y+14, ZL     ; 1D83 87EE
          std    Y+15, ZL     ; 1D84 87EF
          std    Y+16, ZL     ; 1D85 8BE8
          std    Y+9, ZL      ; 1D86 87E9
          std    Y+10, ZL     ; 1D87 87EA
          std    Y+11, ZL     ; 1D88 87EB
          std    Y+12, ZL     ; 1D89 87EC
          sts    0x051D, ZL   ; 1D8A 93E0 051D
avr1D8C:  lds    XL, 0x051D   ; 1D8C 91A0 051D
          cpi    XL, 0x0C     ; 1D8E 30AC
           brlo  avr1D91      ; 1D8F F008
          rjmp   avr1DD2      ; 1D90 C041
avr1D91:  lds    ZL, 0x051D   ; 1D91 91E0 051D
          ldi    XL, 0x6F     ; 1D93 E6AF
          ldi    XH, 0x03     ; 1D94 E0B3
          ldi    ZH, 0x00     ; 1D95 E0F0
          lsl    ZL           ; 1D96 0FEE
          rol    ZH           ; 1D97 1FFF
          add    XL, ZL       ; 1D98 0FAE
          adc    XH, ZH       ; 1D99 1FBF
          call   avr262E      ; 1D9A 940E 262E
          lds    XL, 0x0437   ; 1D9C 91A0 0437
          lds    XH, 0x0438   ; 1D9E 91B0 0438
          add    ZL, XL       ; 1DA0 0FEA
          adc    ZH, XH       ; 1DA1 1FFB
          sts    0x0437, ZL   ; 1DA2 93E0 0437
          sts    0x0438, ZH   ; 1DA4 93F0 0438
          lds    XL, 0x051D   ; 1DA6 91A0 051D
          ldi    XH, 0x00     ; 1DA8 E0B0
          lsl    XL           ; 1DA9 0FAA
          rol    XH           ; 1DAA 1FBB
          subi   XL, 0x6D     ; 1DAB 56AD
          sbci   XH, 0xFC     ; 1DAC 4FBC
          call   avr262E      ; 1DAD 940E 262E
          lds    XL, 0x0439   ; 1DAF 91A0 0439
          lds    XH, 0x043A   ; 1DB1 91B0 043A
          add    ZL, XL       ; 1DB3 0FEA
          adc    ZH, XH       ; 1DB4 1FFB
          sts    0x0439, ZL   ; 1DB5 93E0 0439
          sts    0x043A, ZH   ; 1DB7 93F0 043A
          lds    XL, 0x051D   ; 1DB9 91A0 051D
          ldi    XH, 0x00     ; 1DBB E0B0
          lsl    XL           ; 1DBC 0FAA
          rol    XH           ; 1DBD 1FBB
          subi   XL, 0x49     ; 1DBE 54A9
          sbci   XH, 0xFC     ; 1DBF 4FBC
          call   avr262E      ; 1DC0 940E 262E
          lds    XL, 0x043B   ; 1DC2 91A0 043B
          lds    XH, 0x043C   ; 1DC4 91B0 043C
          add    ZL, XL       ; 1DC6 0FEA
          adc    ZH, XH       ; 1DC7 1FFB
          sts    0x043B, ZL   ; 1DC8 93E0 043B
          sts    0x043C, ZH   ; 1DCA 93F0 043C
          lds    ZL, 0x051D   ; 1DCC 91E0 051D
          subi   ZL, 0xFF     ; 1DCE 5FEF
          sts    0x051D, ZL   ; 1DCF 93E0 051D
          rjmp   avr1D8C      ; 1DD1 CFBA
avr1DD2:  mov    ZL, r21      ; 1DD2 2FE5
          ldi    ZH, 0x00     ; 1DD3 E0F0
          movw   XL YL        ; 1DD4 01DE
          subi   XL, 0x5F     ; 1DD5 55AF
          sbci   XH, 0xFF     ; 1DD6 4FBF
          lsl    ZL           ; 1DD7 0FEE
          rol    ZH           ; 1DD8 1FFF
          add    ZL, XL       ; 1DD9 0FEA
          adc    ZH, XH       ; 1DDA 1FFB
          lds    XL, 0x0437   ; 1DDB 91A0 0437
          lds    XH, 0x0438   ; 1DDD 91B0 0438
          st     Z, XL        ; 1DDF 83A0
          std    Z+1, XH      ; 1DE0 83B1
          mov    ZL, r21      ; 1DE1 2FE5
          ldi    ZH, 0x00     ; 1DE2 E0F0
          movw   XL YL        ; 1DE3 01DE
          subi   XL, 0x9B     ; 1DE4 59AB
          sbci   XH, 0xFF     ; 1DE5 4FBF
          lsl    ZL           ; 1DE6 0FEE
          rol    ZH           ; 1DE7 1FFF
          add    ZL, XL       ; 1DE8 0FEA
          adc    ZH, XH       ; 1DE9 1FFB
          lds    XL, 0x0439   ; 1DEA 91A0 0439
          lds    XH, 0x043A   ; 1DEC 91B0 043A
          st     Z, XL        ; 1DEE 83A0
          std    Z+1, XH      ; 1DEF 83B1
          mov    ZL, r21      ; 1DF0 2FE5
          ldi    ZH, 0x00     ; 1DF1 E0F0
          movw   XL YL        ; 1DF2 01DE
          adiw   XL, 0x29     ; 1DF3 9699
          lsl    ZL           ; 1DF4 0FEE
          rol    ZH           ; 1DF5 1FFF
          add    ZL, XL       ; 1DF6 0FEA
          adc    ZH, XH       ; 1DF7 1FFB
          lds    XL, 0x043B   ; 1DF8 91A0 043B
          lds    XH, 0x043C   ; 1DFA 91B0 043C
          st     Z, XL        ; 1DFC 83A0
          std    Z+1, XH      ; 1DFD 83B1
          ldi    ZL, 0x00     ; 1DFE E0E0
          sts    0x051D, ZL   ; 1DFF 93E0 051D
avr1E01:  lds    XL, 0x051D   ; 1E01 91A0 051D
          cpi    XL, 0x1E     ; 1E03 31AE
           brlo  avr1E06      ; 1E04 F008
          rjmp   avr1E5E      ; 1E05 C058
avr1E06:  lds    ZL, 0x051D   ; 1E06 91E0 051D
          ldi    ZH, 0x00     ; 1E08 E0F0
          movw   XL YL        ; 1E09 01DE
          subi   XL, 0x5F     ; 1E0A 55AF
          sbci   XH, 0xFF     ; 1E0B 4FBF
          lsl    ZL           ; 1E0C 0FEE
          rol    ZH           ; 1E0D 1FFF
          add    XL, ZL       ; 1E0E 0FAE
          adc    XH, ZH       ; 1E0F 1FBF
          call   avr262E      ; 1E10 940E 262E
          sts    0x0437, ZL   ; 1E12 93E0 0437
          sts    0x0438, ZH   ; 1E14 93F0 0438
          sbiw   ZL, 0x00     ; 1E16 9730
           brne  avr1E19      ; 1E17 F409
          rjmp   avr1E5E      ; 1E18 C045
avr1E19:  lds    ZL, 0x0437   ; 1E19 91E0 0437
          lds    ZH, 0x0438   ; 1E1B 91F0 0438
          ldd    XL, Y+17     ; 1E1D 89A9
          ldd    XH, Y+18     ; 1E1E 89BA
          ldd    r24, Y+19    ; 1E1F 898B
          ldd    r25, Y+20    ; 1E20 899C
          clr    r22          ; 1E21 2766
          clr    r23          ; 1E22 2777
          call   avr25BA      ; 1E23 940E 25BA
          std    Y+17, ZL     ; 1E25 8BE9
          std    Y+18, ZH     ; 1E26 8BFA
          std    Y+19, r22    ; 1E27 8B6B
          std    Y+20, r23    ; 1E28 8B7C
          lds    ZL, 0x051D   ; 1E29 91E0 051D
          ldi    ZH, 0x00     ; 1E2B E0F0
          movw   XL YL        ; 1E2C 01DE
          subi   XL, 0x9B     ; 1E2D 59AB
          sbci   XH, 0xFF     ; 1E2E 4FBF
          lsl    ZL           ; 1E2F 0FEE
          rol    ZH           ; 1E30 1FFF
          add    XL, ZL       ; 1E31 0FAE
          adc    XH, ZH       ; 1E32 1FBF
          call   avr262E      ; 1E33 940E 262E
          ldd    XL, Y+13     ; 1E35 85AD
          ldd    XH, Y+14     ; 1E36 85BE
          ldd    r24, Y+15    ; 1E37 858F
          ldd    r25, Y+16    ; 1E38 8998
          clr    r22          ; 1E39 2766
          clr    r23          ; 1E3A 2777
          call   avr25BA      ; 1E3B 940E 25BA
          std    Y+13, ZL     ; 1E3D 87ED
          std    Y+14, ZH     ; 1E3E 87FE
          std    Y+15, r22    ; 1E3F 876F
          std    Y+16, r23    ; 1E40 8B78
          lds    ZL, 0x051D   ; 1E41 91E0 051D
          ldi    ZH, 0x00     ; 1E43 E0F0
          movw   XL YL        ; 1E44 01DE
          adiw   XL, 0x29     ; 1E45 9699
          lsl    ZL           ; 1E46 0FEE
          rol    ZH           ; 1E47 1FFF
          add    XL, ZL       ; 1E48 0FAE
          adc    XH, ZH       ; 1E49 1FBF
          call   avr262E      ; 1E4A 940E 262E
          ldd    XL, Y+9      ; 1E4C 85A9
          ldd    XH, Y+10     ; 1E4D 85BA
          ldd    r24, Y+11    ; 1E4E 858B
          ldd    r25, Y+12    ; 1E4F 859C
          clr    r22          ; 1E50 2766
          clr    r23          ; 1E51 2777
          call   avr25BA      ; 1E52 940E 25BA
          std    Y+9, ZL      ; 1E54 87E9
          std    Y+10, ZH     ; 1E55 87FA
          std    Y+11, r22    ; 1E56 876B
          std    Y+12, r23    ; 1E57 877C
          lds    ZL, 0x051D   ; 1E58 91E0 051D
          subi   ZL, 0xFF     ; 1E5A 5FEF
          sts    0x051D, ZL   ; 1E5B 93E0 051D
          rjmp   avr1E01      ; 1E5D CFA3
avr1E5E:  lds    ZL, 0x051D   ; 1E5E 91E0 051D
          cpi    ZL, 0x00     ; 1E60 30E0
           breq  avr1E8E      ; 1E61 F161
          ldd    XL, Y+17     ; 1E62 89A9
          ldd    XH, Y+18     ; 1E63 89BA
          ldd    r24, Y+19    ; 1E64 898B
          ldd    r25, Y+20    ; 1E65 899C
          clr    ZH           ; 1E66 27FF
          clr    r22          ; 1E67 2766
          clr    r23          ; 1E68 2777
          call   avr2606      ; 1E69 940E 2606
          std    Y+33, ZL     ; 1E6B A3E9
          std    Y+34, ZH     ; 1E6C A3FA
          lds    ZL, 0x051D   ; 1E6D 91E0 051D
          ldd    XL, Y+13     ; 1E6F 85AD
          ldd    XH, Y+14     ; 1E70 85BE
          ldd    r24, Y+15    ; 1E71 858F
          ldd    r25, Y+16    ; 1E72 8998
          clr    ZH           ; 1E73 27FF
          clr    r22          ; 1E74 2766
          clr    r23          ; 1E75 2777
          call   avr2606      ; 1E76 940E 2606
          std    Y+31, ZL     ; 1E78 8FEF
          std    Y+32, ZH     ; 1E79 A3F8
          lds    ZL, 0x051D   ; 1E7A 91E0 051D
          ldd    XL, Y+9      ; 1E7C 85A9
          ldd    XH, Y+10     ; 1E7D 85BA
          ldd    r24, Y+11    ; 1E7E 858B
          ldd    r25, Y+12    ; 1E7F 859C
          clr    ZH           ; 1E80 27FF
          clr    r22          ; 1E81 2766
          clr    r23          ; 1E82 2777
          call   avr2606      ; 1E83 940E 2606
          std    Y+29, ZL     ; 1E85 8FED
          std    Y+30, ZH     ; 1E86 8FFE
          cpi    r21, 0x1D    ; 1E87 315D
           brsh  avr1E8C      ; 1E88 F418
          mov    ZL, r21      ; 1E89 2FE5
          subi   ZL, 0xFF     ; 1E8A 5FEF
          rjmp   avr1E8D      ; 1E8B C001
avr1E8C:  ldi    ZL, 0x00     ; 1E8C E0E0
avr1E8D:  mov    r21, ZL      ; 1E8D 2F5E
avr1E8E:  rjmp   avr1E99      ; 1E8E C00A
avr1E8F:  movw   ZL YL        ; 1E8F 01FE
          subi   ZL, 0x9E     ; 1E90 59EE
          sbci   ZH, 0xFE     ; 1E91 4FFE
          ld     ZL, Z        ; 1E92 81E0
          cpi    ZL, 0x00     ; 1E93 30E0
           brne  avr1E99      ; 1E94 F421
          ldi    r24, 0xED    ; 1E95 EE8D
          ldi    r25, 0x08    ; 1E96 E098
avr1E97:  sbiw   r24, 0x01    ; 1E97 9701
           brne  avr1E97      ; 1E98 F7F1
avr1E99:  sbis   ?0x06?, 3    ; 1E99 9B33
          rjmp   avr1E9D      ; 1E9A C002
          sbic   ?0x06?, 5    ; 1E9B 9935
          rjmp   avr1F9A      ; 1E9C C0FD
avr1E9D:  sbic   ?0x06?, 3    ; 1E9D 9933
          rjmp   avr1EA1      ; 1E9E C002
          ldi    ZL, 0x01     ; 1E9F E0E1
          rjmp   avr1EA4      ; 1EA0 C003
avr1EA1:  sbic   ?0x06?, 5    ; 1EA1 9935
          rjmp   avr1EA6      ; 1EA2 C003
          ldi    ZL, 0x02     ; 1EA3 E0E2
avr1EA4:  sts    0x0529, ZL   ; 1EA4 93E0 0529
avr1EA6:  lds    ZL, 0x053E   ; 1EA6 91E0 053E
          cpi    ZL, 0x00     ; 1EA8 30E0
           breq  avr1EB0      ; 1EA9 F031
          ldi    ZL, 0x00     ; 1EAA E0E0
          sts    0x00B0, ZL   ; 1EAB 93E0 00B0
          sts    0x00B1, ZL   ; 1EAD 93E0 00B1
          rjmp   avr1EB9      ; 1EAF C009
avr1EB0:  lds    ZL, 0x053D   ; 1EB0 91E0 053D
          cpi    ZL, 0x00     ; 1EB2 30E0
           breq  avr1EB9      ; 1EB3 F029
          ldi    XL, 0x0E     ; 1EB4 E0AE
          muls   ZL, XL       ; 1EB5 02EA
          movw   ZL r0        ; 1EB6 01F0
          subi   ZL, 0x8E     ; 1EB7 58EE
          out    ?0x27?, ZL   ; 1EB8 BDE7
avr1EB9:  call   avr212E      ; 1EB9 940E 212E
          ldi    XL, 0xF9     ; 1EBB EFA9
          ldi    XH, 0x04     ; 1EBC E0B4
          call   avr2171      ; 1EBD 940E 2171
          lds    XL, 0x0519   ; 1EBF 91A0 0519
          lds    XH, 0x051A   ; 1EC1 91B0 051A
          cpi    XL, 0x0D     ; 1EC3 30AD
          ldi    ZL, 0x09     ; 1EC4 E0E9
          cpc    XH, ZL       ; 1EC5 07BE
           brsh  avr1ED9      ; 1EC6 F490
          adiw   XL, 0x31     ; 1EC7 96D1
          cpi    XL, 0x10     ; 1EC8 31A0
          ldi    ZL, 0x08     ; 1EC9 E0E8
          cpc    XH, ZL       ; 1ECA 07BE
           brlo  avr1ED9      ; 1ECB F068
          lds    XL, 0x0519   ; 1ECC 91A0 0519
          lds    XH, 0x051A   ; 1ECE 91B0 051A
          ldi    ZL, 0x02     ; 1ED0 E0E2
          call   avr25ED      ; 1ED1 940E 25ED
          subi   ZL, 0xA0     ; 1ED3 5AE0
          sbci   ZH, 0x0F     ; 1ED4 40FF
          cpi    ZL, 0x77     ; 1ED5 37E7
          ldi    XL, 0x02     ; 1ED6 E0A2
          cpc    ZH, XL       ; 1ED7 07FA
           brlo  avr1EDA      ; 1ED8 F008
avr1ED9:  rjmp   avr20DF      ; 1ED9 C205
avr1EDA:  lds    XL, 0x044D   ; 1EDA 91A0 044D
          lds    XH, 0x044E   ; 1EDC 91B0 044E
          cpi    XL, 0x3A     ; 1EDE 33AA
          ldi    ZL, 0x75     ; 1EDF E7E5
          cpc    XH, ZL       ; 1EE0 07BE
           brlo  avr1EE6      ; 1EE1 F020
          lds    XL, 0x0527   ; 1EE2 91A0 0527
          cpi    XL, 0x2F     ; 1EE4 32AF
           brsh  avr1EE7      ; 1EE5 F408
avr1EE6:  rjmp   avr20DF      ; 1EE6 C1F8
avr1EE7:  ldi    XL, 0x19     ; 1EE7 E1A9
          ldi    XH, 0x00     ; 1EE8 E0B0
          call   avr23F2      ; 1EE9 940E 23F2
          ldi    ZL, 0x00     ; 1EEB E0E0
          sts    0x051D, ZL   ; 1EEC 93E0 051D
avr1EEE:  lds    XL, 0x051D   ; 1EEE 91A0 051D
          cpi    XL, 0x09     ; 1EF0 30A9
           brlo  avr1EF3      ; 1EF1 F008
          rjmp   avr1F42      ; 1EF2 C04F
avr1EF3:  sbis   ?0x06?, 3    ; 1EF3 9B33
          rjmp   avr1EF9      ; 1EF4 C004
          lds    XL, 0x0529   ; 1EF5 91A0 0529
          cpi    XL, 0x01     ; 1EF7 30A1
           brne  avr1EFD      ; 1EF8 F421
avr1EF9:  lds    XL, 0x0525   ; 1EF9 91A0 0525
          cpi    XL, 0x14     ; 1EFB 31A4
           brlo  avr1EFE      ; 1EFC F008
avr1EFD:  rjmp   avr1F06      ; 1EFD C008
avr1EFE:  lds    ZL, 0x0525   ; 1EFE 91E0 0525
          subi   ZL, 0xFF     ; 1F00 5FEF
          sts    0x0525, ZL   ; 1F01 93E0 0525
          ldi    ZL, 0x01     ; 1F03 E0E1
          sts    0x051D, ZL   ; 1F04 93E0 051D
avr1F06:  sbis   ?0x06?, 5    ; 1F06 9B35
          rjmp   avr1F0C      ; 1F07 C004
          lds    XL, 0x0529   ; 1F08 91A0 0529
          cpi    XL, 0x02     ; 1F0A 30A2
           brne  avr1F10      ; 1F0B F421
avr1F0C:  lds    XL, 0x0525   ; 1F0C 91A0 0525
          cpi    XL, 0x02     ; 1F0E 30A2
           brsh  avr1F11      ; 1F0F F408
avr1F10:  rjmp   avr1F19      ; 1F10 C008
avr1F11:  lds    ZL, 0x0525   ; 1F11 91E0 0525
          subi   ZL, 0x01     ; 1F13 50E1
          sts    0x0525, ZL   ; 1F14 93E0 0525
          ldi    ZL, 0x01     ; 1F16 E0E1
          sts    0x051D, ZL   ; 1F17 93E0 051D
avr1F19:  ldi    ZL, 0x42     ; 1F19 E4E2
          ldi    ZH, 0x05     ; 1F1A E0F5
          st     -Y, ZH       ; 1F1B 93FA
          st     -Y, ZL       ; 1F1C 93EA
          ldi    ZL, 0x00     ; 1F1D E0E0
          ldi    ZH, 0x04     ; 1F1E E0F4
          st     -Y, ZH       ; 1F1F 93FA
          st     -Y, ZL       ; 1F20 93EA
          lds    ZL, 0x0525   ; 1F21 91E0 0525
          clr    ZH           ; 1F23 27FF
          clr    r22          ; 1F24 2766
          clr    r23          ; 1F25 2777
          call   avr2636      ; 1F26 940E 2636
          ldi    r24, 0x04    ; 1F28 E084
          call   avr230C      ; 1F29 940E 230C
          adiw   YL, 0x08     ; 1F2B 9628
          ldi    ZL, 0x07     ; 1F2C E0E7
          st     -Y, ZL       ; 1F2D 93EA
          ldi    XL, 0x01     ; 1F2E E0A1
          call   avr211D      ; 1F2F 940E 211D
          ldi    XL, 0x42     ; 1F31 E4A2
          ldi    XH, 0x05     ; 1F32 E0B5
          call   avr2162      ; 1F33 940E 2162
          ldi    XL, 0xAF     ; 1F35 EAAF
          ldi    XH, 0x00     ; 1F36 E0B0
          call   avr23F2      ; 1F37 940E 23F2
          ldi    ZL, 0x00     ; 1F39 E0E0
          sts    0x0529, ZL   ; 1F3A 93E0 0529
          lds    ZL, 0x051D   ; 1F3C 91E0 051D
          subi   ZL, 0xFF     ; 1F3E 5FEF
          sts    0x051D, ZL   ; 1F3F 93E0 051D
          rjmp   avr1EEE      ; 1F41 CFAC
avr1F42:  clr    r4           ; 1F42 2444
          clr    r5           ; 1F43 2455
          ldi    ZL, 0x01     ; 1F44 E0E1
          sts    0x051D, ZL   ; 1F45 93E0 051D
avr1F47:  lds    XL, 0x051D   ; 1F47 91A0 051D
          cpi    XL, 0x11     ; 1F49 31A1
           brsh  avr1F66      ; 1F4A F4D8
          lds    ZL, 0x051D   ; 1F4B 91E0 051D
          ldi    ZH, 0x00     ; 1F4D E0F0
          movw   r0 ZL        ; 1F4E 010F
          subi   ZL, 0xA9     ; 1F4F 5AE9
          sbci   ZH, 0xFA     ; 1F50 4FFA
          ld     XL, Z        ; 1F51 81A0
          ldi    XH, 0x00     ; 1F52 E0B0
          sbrc   XL, 7        ; 1F53 FDA7
          ldi    XH, 0xFF     ; 1F54 EFBF
          movw   ZL r0        ; 1F55 01F0
          subi   ZL, 0x98     ; 1F56 59E8
          sbci   ZH, 0xFA     ; 1F57 4FFA
          ld     ZL, Z        ; 1F58 81E0
          ldi    ZH, 0x00     ; 1F59 E0F0
          sbrc   ZL, 7        ; 1F5A FDE7
          ldi    ZH, 0xFF     ; 1F5B EFFF
          add    ZL, XL       ; 1F5C 0FEA
          adc    ZH, XH       ; 1F5D 1FFB
          add    r4, ZL       ; 1F5E 0E4E
          adc    r5, ZH       ; 1F5F 1E5F
          lds    ZL, 0x051D   ; 1F60 91E0 051D
          subi   ZL, 0xFF     ; 1F62 5FEF
          sts    0x051D, ZL   ; 1F63 93E0 051D
          rjmp   avr1F47      ; 1F65 CFE1
avr1F66:  movw   ZL r4        ; 1F66 01F2
          ldi    XL, 0x03     ; 1F67 E0A3
          ldi    XH, 0x00     ; 1F68 E0B0
          call   avr25E5      ; 1F69 940E 25E5
          cpi    ZL, 0x68     ; 1F6B 36E8
          ldi    XL, 0x16     ; 1F6C E1A6
          cpc    ZH, XL       ; 1F6D 07FA
           breq  avr1F70      ; 1F6E F009
          rjmp   avr20DF      ; 1F6F C16F
avr1F70:  lds    ZL, 0x0525   ; 1F70 91E0 0525
          ldi    ZH, 0x00     ; 1F72 E0F0
          subi   ZL, 0x50     ; 1F73 55E0
          sbci   ZH, 0xFF     ; 1F74 4FFF
          lpm    r17, Z       ; 1F75 9114
          lds    XL, 0x0525   ; 1F76 91A0 0525
          cpi    XL, 0x02     ; 1F78 30A2
           brlo  avr1F84      ; 1F79 F050
          lds    ZL, 0x0525   ; 1F7A 91E0 0525
          subi   ZL, 0x01     ; 1F7C 50E1
          ldi    ZH, 0x00     ; 1F7D E0F0
          subi   ZL, 0x50     ; 1F7E 55E0
          sbci   ZH, 0xFF     ; 1F7F 4FFF
          lpm    ZL, Z        ; 1F80 91E4
          sub    ZL, r17      ; 1F81 1BE1
          lsl    ZL           ; 1F82 0FEE
          rjmp   avr1F85      ; 1F83 C001
avr1F84:  ldi    ZL, 0x3C     ; 1F84 E3EC
avr1F85:  mov    r16, ZL      ; 1F85 2F0E
          ldi    ZL, 0x00     ; 1F86 E0E0
          sts    0x052A, ZL   ; 1F87 93E0 052A
          movw   XL YL        ; 1F89 01DE
          subi   XL, 0xA1     ; 1F8A 5AA1
          sbci   XH, 0xFE     ; 1F8B 4FBE
          st     X, ZL        ; 1F8C 93EC
          sts    0x0522, ZL   ; 1F8D 93E0 0522
          movw   XL YL        ; 1F8F 01DE
          subi   XL, 0x9E     ; 1F90 59AE
          sbci   XH, 0xFE     ; 1F91 4FBE
          st     X, ZL        ; 1F92 93EC
          movw   XL YL        ; 1F93 01DE
          subi   XL, 0xA2     ; 1F94 5AA2
          sbci   XH, 0xFE     ; 1F95 4FBE
          st     X, ZL        ; 1F96 93EC
          rcall  avr212E      ; 1F97 D196
          call   avr03D2      ; 1F98 940E 03D2
avr1F9A:  sbic   ?0x06?, 4    ; 1F9A 9934
          rjmp   avr1FBF      ; 1F9B C023
          ldi    ZL, 0x00     ; 1F9C E0E0
          sts    0x00B0, ZL   ; 1F9D 93E0 00B0
          sts    0x00B1, ZL   ; 1F9F 93E0 00B1
          lds    XL, 0x0524   ; 1FA1 91A0 0524
          cpi    XL, 0x02     ; 1FA3 30A2
           brsh  avr1FA9      ; 1FA4 F420
          lds    ZL, 0x0524   ; 1FA5 91E0 0524
          subi   ZL, 0xFF     ; 1FA7 5FEF
          rjmp   avr1FAA      ; 1FA8 C001
avr1FA9:  ldi    ZL, 0x00     ; 1FA9 E0E0
avr1FAA:  sts    0x0524, ZL   ; 1FAA 93E0 0524
          call   avr03D2      ; 1FAC 940E 03D2
          ldi    ZL, 0x00     ; 1FAE E0E0
          movw   XL YL        ; 1FAF 01DE
          subi   XL, 0xA1     ; 1FB0 5AA1
          sbci   XH, 0xFE     ; 1FB1 4FBE
          st     X, ZL        ; 1FB2 93EC
          movw   XL YL        ; 1FB3 01DE
          subi   XL, 0xA3     ; 1FB4 5AA3
          sbci   XH, 0xFE     ; 1FB5 4FBE
          st     X, ZL        ; 1FB6 93EC
          movw   XL YL        ; 1FB7 01DE
          subi   XL, 0xA2     ; 1FB8 5AA2
          sbci   XH, 0xFE     ; 1FB9 4FBE
          st     X, ZL        ; 1FBA 93EC
          ldi    XL, 0xC8     ; 1FBB ECA8
          ldi    XH, 0x00     ; 1FBC E0B0
          call   avr23F2      ; 1FBD 940E 23F2
avr1FBF:  movw   XL YL        ; 1FBF 01DE
          subi   XL, 0xA5     ; 1FC0 5AA5
          sbci   XH, 0xFE     ; 1FC1 4FBE
          ld     r0, X+       ; 1FC2 900D
          ld     XH, X        ; 1FC3 91BC
          mov    XL, r0       ; 1FC4 2DA0
          cpi    XL, 0x91     ; 1FC5 39A1
          ldi    ZL, 0x00     ; 1FC6 E0E0
          cpc    XH, ZL       ; 1FC7 07BE
           brsh  avr1FD0      ; 1FC8 F438
          ldi    XL, 0x1B     ; 1FC9 E1AB
          ldi    XH, 0x05     ; 1FCA E0B5
          ld     ZL, X+       ; 1FCB 91ED
          ld     ZH, X+       ; 1FCC 91FD
          adiw   ZL, 0x01     ; 1FCD 9631
          st     -X, ZH       ; 1FCE 93FE
          st     -X, ZL       ; 1FCF 93EE
avr1FD0:  lds    XL, 0x051B   ; 1FD0 91A0 051B
          lds    XH, 0x051C   ; 1FD2 91B0 051C
          ldi    ZL, 0x02     ; 1FD4 E0E2
          call   avr25ED      ; 1FD5 940E 25ED
          cp     r6, ZL       ; 1FD7 166E
          cpc    r7, ZH       ; 1FD8 067F
           brsh  avr1FDC      ; 1FD9 F410
          call   avr0EC1      ; 1FDA 940E 0EC1
avr1FDC:  rjmp   avr1FEB      ; 1FDC C00E
avr1FDD:  ldi    ZL, 0x41     ; 1FDD E4E1
          sts    0x007C, ZL   ; 1FDE 93E0 007C
          ldi    XL, 0x96     ; 1FE0 E9A6
          ldi    XH, 0x00     ; 1FE1 E0B0
          call   avr23F2      ; 1FE2 940E 23F2
          ldi    ZL, 0x00     ; 1FE4 E0E0
          st     -Y, ZL       ; 1FE5 93EA
          ldi    XL, 0x01     ; 1FE6 E0A1
          rcall  avr211D      ; 1FE7 D135
          ldi    XL, 0x08     ; 1FE8 E0A8
          ldi    XH, 0x05     ; 1FE9 E0B5
          rcall  avr2171      ; 1FEA D186
avr1FEB:  sbic   ?0x03?, 5    ; 1FEB 991D
          rjmp   avr1FFC      ; 1FEC C00F
          call   avr07B4      ; 1FED 940E 07B4
          ldi    ZL, 0x00     ; 1FEF E0E0
          movw   XL YL        ; 1FF0 01DE
          subi   XL, 0xA2     ; 1FF1 5AA2
          sbci   XH, 0xFE     ; 1FF2 4FBE
          st     X, ZL        ; 1FF3 93EC
          movw   XL YL        ; 1FF4 01DE
          subi   XL, 0xA1     ; 1FF5 5AA1
          sbci   XH, 0xFE     ; 1FF6 4FBE
          st     X, ZL        ; 1FF7 93EC
          movw   XL YL        ; 1FF8 01DE
          subi   XL, 0x9E     ; 1FF9 59AE
          sbci   XH, 0xFE     ; 1FFA 4FBE
          st     X, ZL        ; 1FFB 93EC
avr1FFC:  movw   ZL YL        ; 1FFC 01FE
          subi   ZL, 0x9E     ; 1FFD 59EE
          sbci   ZH, 0xFE     ; 1FFE 4FFE
          ld     ZL, Z        ; 1FFF 81E0
          cpi    ZL, 0x00     ; 2000 30E0
           breq  avr200D      ; 2001 F059
          movw   XL YL        ; 2002 01DE
          subi   XL, 0xA5     ; 2003 5AA5
          sbci   XH, 0xFE     ; 2004 4FBE
          ld     r0, X+       ; 2005 900D
          ld     XH, X        ; 2006 91BC
          mov    XL, r0       ; 2007 2DA0
          cpi    XL, 0x92     ; 2008 39A2
          ldi    ZL, 0x00     ; 2009 E0E0
          cpc    XH, ZL       ; 200A 07BE
           brlo  avr200D      ; 200B F008
          rjmp   avr2087      ; 200C C07A
avr200D:  lds    ZL, 0x007A   ; 200D 91E0 007A
          ori    ZL, 0x40     ; 200F 64E0
          sts    0x007A, ZL   ; 2010 93E0 007A
avr2012:  lds    ZL, 0x007A   ; 2012 91E0 007A
          andi   ZL, 0x40     ; 2014 74E0
           brne  avr2012      ; 2015 F7E1
          lds    ZL, 0x0078   ; 2016 91E0 0078
          lds    ZH, 0x0079   ; 2018 91F0 0079
          movw   XL YL        ; 201A 01DE
          subi   XL, 0xA5     ; 201B 5AA5
          sbci   XH, 0xFE     ; 201C 4FBE
          st     X+, ZL       ; 201D 93ED
          st     X, ZH        ; 201E 93FC
          clr    r22          ; 201F 2766
          clr    r23          ; 2020 2777
          call   avr2479      ; 2021 940E 2479
          ldi    XL, 0xB2     ; 2023 EBA2
          ldi    XH, 0x2E     ; 2024 E2BE
          ldi    r24, 0x8E    ; 2025 E88E
          ldi    r25, 0x3E    ; 2026 E39E
          call   avr2503      ; 2027 940E 2503
          ldi    XL, 0x33     ; 2029 E3A3
          ldi    XH, 0x33     ; 202A E3B3
          ldi    r24, 0x53    ; 202B E583
          ldi    r25, 0x40    ; 202C E490
          call   avr24B3      ; 202D 940E 24B3
          movw   XL YL        ; 202F 01DE
          subi   XL, 0xA5     ; 2030 5AA5
          sbci   XH, 0xFE     ; 2031 4FBE
          call   avr2440      ; 2032 940E 2440
          st     X+, ZL       ; 2034 93ED
          st     X, ZH        ; 2035 93FC
          movw   XL YL        ; 2036 01DE
          subi   XL, 0xA5     ; 2037 5AA5
          sbci   XH, 0xFE     ; 2038 4FBE
          ld     r0, X+       ; 2039 900D
          ld     XH, X        ; 203A 91BC
          mov    XL, r0       ; 203B 2DA0
          cpi    XL, 0x91     ; 203C 39A1
          ldi    ZL, 0x00     ; 203D E0E0
          cpc    XH, ZL       ; 203E 07BE
           brsh  avr204B      ; 203F F458
          ldi    ZL, 0x00     ; 2040 E0E0
          sts    0x00B0, ZL   ; 2041 93E0 00B0
          sts    0x00B1, ZL   ; 2043 93E0 00B1
          st     -Y, ZL       ; 2045 93EA
          ldi    XL, 0x01     ; 2046 E0A1
          rcall  avr211D      ; 2047 D0D5
          ldi    XL, 0x14     ; 2048 E1A4
          ldi    XH, 0x05     ; 2049 E0B5
          rcall  avr2171      ; 204A D126
avr204B:  ldi    ZL, 0x42     ; 204B E4E2
          ldi    ZH, 0x05     ; 204C E0F5
          st     -Y, ZH       ; 204D 93FA
          st     -Y, ZL       ; 204E 93EA
          ldi    ZL, 0x20     ; 204F E2E0
          ldi    ZH, 0x05     ; 2050 E0F5
          st     -Y, ZH       ; 2051 93FA
          st     -Y, ZL       ; 2052 93EA
          movw   XL YL        ; 2053 01DE
          subi   XL, 0xA1     ; 2054 5AA1
          sbci   XH, 0xFE     ; 2055 4FBE
          ld     r0, X+       ; 2056 900D
          ld     XH, X        ; 2057 91BC
          mov    XL, r0       ; 2058 2DA0
          ldi    ZL, 0x0A     ; 2059 E0EA
          ldi    ZH, 0x00     ; 205A E0F0
          call   avr25F3      ; 205B 940E 25F3
          clr    r22          ; 205D 2766
          clr    r23          ; 205E 2777
          call   avr2636      ; 205F 940E 2636
          movw   XL YL        ; 2061 01DE
          subi   XL, 0x9D     ; 2062 59AD
          sbci   XH, 0xFE     ; 2063 4FBE
          ld     r0, X+       ; 2064 900D
          ld     XH, X        ; 2065 91BC
          mov    XL, r0       ; 2066 2DA0
          ldi    ZL, 0x0A     ; 2067 E0EA
          ldi    ZH, 0x00     ; 2068 E0F0
          call   avr262B      ; 2069 940E 262B
          clr    r22          ; 206B 2766
          clr    r23          ; 206C 2777
          call   avr2636      ; 206D 940E 2636
          ldi    r24, 0x08    ; 206F E088
          call   avr230C      ; 2070 940E 230C
          adiw   YL, 0x0C     ; 2072 962C
          ldi    ZL, 0x0C     ; 2073 E0EC
          st     -Y, ZL       ; 2074 93EA
          ldi    XL, 0x01     ; 2075 E0A1
          rcall  avr211D      ; 2076 D0A6
          ldi    XL, 0x42     ; 2077 E4A2
          ldi    XH, 0x05     ; 2078 E0B5
          rcall  avr2162      ; 2079 D0E8
          movw   XL YL        ; 207A 01DE
          subi   XL, 0xA5     ; 207B 5AA5
          sbci   XH, 0xFE     ; 207C 4FBE
          ld     r0, X+       ; 207D 900D
          ld     XH, X        ; 207E 91BC
          mov    XL, r0       ; 207F 2DA0
          cpi    XL, 0x64     ; 2080 36A4
          ldi    ZL, 0x00     ; 2081 E0E0
          cpc    XH, ZL       ; 2082 07BE
           brsh  avr2087      ; 2083 F418
          ldi    XL, 0xDD     ; 2084 EDAD
          ldi    XH, 0x02     ; 2085 E0B2
          rcall  avr2171      ; 2086 D0EA
avr2087:  ldi    ZL, 0x40     ; 2087 E4E0
          sts    0x007C, ZL   ; 2088 93E0 007C
          sbic   ?0x06?, 2    ; 208A 9932
          rjmp   avr209B      ; 208B C00F
          call   avr0437      ; 208C 940E 0437
          ldi    ZL, 0x00     ; 208E E0E0
          movw   XL YL        ; 208F 01DE
          subi   XL, 0xA1     ; 2090 5AA1
          sbci   XH, 0xFE     ; 2091 4FBE
          st     X, ZL        ; 2092 93EC
          movw   XL YL        ; 2093 01DE
          subi   XL, 0xA2     ; 2094 5AA2
          sbci   XH, 0xFE     ; 2095 4FBE
          st     X, ZL        ; 2096 93EC
          movw   XL YL        ; 2097 01DE
          subi   XL, 0x9E     ; 2098 59AE
          sbci   XH, 0xFE     ; 2099 4FBE
          st     X, ZL        ; 209A 93EC
avr209B:  ldd    ZL, Y+1      ; 209B 81E9
          ldd    ZH, Y+2      ; 209C 81FA
          ldd    r22, Y+3     ; 209D 816B
          ldd    r23, Y+4     ; 209E 817C
          subi   ZL, 0xFF     ; 209F 5FEF
          sbci   ZH, 0xFF     ; 20A0 4FFF
          sbci   r22, 0xFF    ; 20A1 4F6F
          sbci   r23, 0xFF    ; 20A2 4F7F
          std    Y+1, ZL      ; 20A3 83E9
          std    Y+2, ZH      ; 20A4 83FA
          std    Y+3, r22     ; 20A5 836B
          std    Y+4, r23     ; 20A6 837C
          lds    ZL, 0x0526   ; 20A7 91E0 0526
          cpi    ZL, 0x00     ; 20A9 30E0
           breq  avr20AE      ; 20AA F019
          ldi    ZL, 0x5D     ; 20AB E5ED
          ldi    ZH, 0x00     ; 20AC E0F0
          rjmp   avr20AF      ; 20AD C001
avr20AE:  movw   ZL r6        ; 20AE 01F3
avr20AF:  sts    0x0437, ZL   ; 20AF 93E0 0437
          sts    0x0438, ZH   ; 20B1 93F0 0438
          ldd    XL, Y+1      ; 20B3 81A9
          ldd    XH, Y+2      ; 20B4 81BA
          ldd    r24, Y+3     ; 20B5 818B
          ldd    r25, Y+4     ; 20B6 819C
          clr    r22          ; 20B7 2766
          clr    r23          ; 20B8 2777
          call   avr2606      ; 20B9 940E 2606
          cpi    ZL, 0x00     ; 20BB 30E0
          ldi    XL, 0x03     ; 20BC E0A3
          cpc    ZH, XL       ; 20BD 07FA
          ldi    XL, 0x00     ; 20BE E0A0
          cpc    r22, XL      ; 20BF 076A
          ldi    XL, 0x00     ; 20C0 E0A0
          cpc    r23, XL      ; 20C1 077A
           brlo  avr20DD      ; 20C2 F0D0
          ldi    XL, 0x04     ; 20C3 E0A4
          ldi    XH, 0x00     ; 20C4 E0B0
          call   avr264D      ; 20C5 940E 264D
          adiw   ZL, 0x01     ; 20C7 9631
          call   avr265D      ; 20C8 940E 265D
          ldi    XL, 0x4B     ; 20CA E4AB
          ldi    XH, 0x04     ; 20CB E0B4
          ld     ZL, X+       ; 20CC 91ED
          ld     ZH, X+       ; 20CD 91FD
          adiw   ZL, 0x01     ; 20CE 9631
          st     -X, ZH       ; 20CF 93FE
          st     -X, ZL       ; 20D0 93EE
          ldi    ZL, 0x00     ; 20D1 E0E0
          std    Y+1, ZL      ; 20D2 83E9
          std    Y+2, ZL      ; 20D3 83EA
          std    Y+3, ZL      ; 20D4 83EB
          std    Y+4, ZL      ; 20D5 83EC
          ldi    XL, 0x19     ; 20D6 E1A9
          ldi    XH, 0x05     ; 20D7 E0B5
          ld     ZL, X+       ; 20D8 91ED
          ld     ZH, X+       ; 20D9 91FD
          adiw   ZL, 0x01     ; 20DA 9631
          st     -X, ZH       ; 20DB 93FE
          st     -X, ZL       ; 20DC 93EE
avr20DD:  jmp    avr12A1      ; 20DD 940C 12A1
avr20DF:  adiw   YL, 0x3F     ; 20DF 96EF
          adiw   YL, 0x24     ; 20E0 96A4
          subi   YH, 0xFF     ; 20E1 5FDF
avr20E2:  rjmp   $            ; 20E2 CFFF
avr20E3:  st     -Y, XL       ; 20E3 93AA
          ld     ZL, Y        ; 20E4 81E8
          andi   ZL, 0x10     ; 20E5 71E0
           breq  avr20E9      ; 20E6 F011
          sbi    USR, 2       ; 20E7 9A5A
          rjmp   avr20EA      ; 20E8 C001
avr20E9:  cbi    USR, 2       ; 20E9 985A
avr20EA:  ld     ZL, Y        ; 20EA 81E8
          andi   ZL, 0x20     ; 20EB 72E0
           breq  avr20EF      ; 20EC F011
          sbi    USR, 3       ; 20ED 9A5B
          rjmp   avr20F0      ; 20EE C001
avr20EF:  cbi    USR, 3       ; 20EF 985B
avr20F0:  ld     ZL, Y        ; 20F0 81E8
          andi   ZL, 0x40     ; 20F1 74E0
           breq  avr20F5      ; 20F2 F011
          sbi    USR, 4       ; 20F3 9A5C
          rjmp   avr20F6      ; 20F4 C001
avr20F5:  cbi    USR, 4       ; 20F5 985C
avr20F6:  ld     ZL, Y        ; 20F6 81E8
          andi   ZL, 0x80     ; 20F7 78E0
           breq  avr20FB      ; 20F8 F011
          sbi    ?0x05?, 0    ; 20F9 9A28
          rjmp   avr20FC      ; 20FA C001
avr20FB:  cbi    ?0x05?, 0    ; 20FB 9828
avr20FC:  ldi    r24, 0x21    ; 20FC E281
avr20FD:  dec    r24          ; 20FD 958A
           brne  avr20FD      ; 20FE F7F1
          sbi    USR, 1       ; 20FF 9A59
          ldi    r24, 0x21    ; 2100 E281
avr2101:  dec    r24          ; 2101 958A
           brne  avr2101      ; 2102 F7F1
          cbi    USR, 1       ; 2103 9859
          ldi    r24, 0x21    ; 2104 E281
avr2105:  dec    r24          ; 2105 958A
           brne  avr2105      ; 2106 F7F1
          rjmp   avr21BE      ; 2107 C0B6
avr2108:  st     -Y, XL       ; 2108 93AA
          ld     XL, Y        ; 2109 81A8
          rcall  avr20E3      ; 210A DFD8
          ld     ZL, Y        ; 210B 81E8
          swap   ZL           ; 210C 95E2
          st     Y, ZL        ; 210D 83E8
          ld     XL, Y        ; 210E 81A8
          rcall  avr20E3      ; 210F DFD3
          ldi    r24, 0xFA    ; 2110 EF8A
          ldi    r25, 0x00    ; 2111 E090
avr2112:  sbiw   r24, 0x01    ; 2112 9701
           brne  avr2112      ; 2113 F7F1
          rjmp   avr21BE      ; 2114 C0A9
avr2115:  st     -Y, XL       ; 2115 93AA
          ldd    XL, Y+1      ; 2116 81A9
          rcall  avr2108      ; 2117 DFF0
          sbi    USR, 0       ; 2118 9A58
          ld     XL, Y        ; 2119 81A8
          rcall  avr2108      ; 211A DFED
          cbi    USR, 0       ; 211B 9858
          rjmp   avr212C      ; 211C C00F
avr211D:  st     -Y, XL       ; 211D 93AA
          ld     ZL, Y        ; 211E 81E8
          ldi    ZH, 0x00     ; 211F E0F0
          subi   ZL, 0x87     ; 2120 58E7
          sbci   ZH, 0xFA     ; 2121 4FFA
          ld     ZL, Z        ; 2122 81E0
          ldd    XL, Y+1      ; 2123 81A9
          add    XL, ZL       ; 2124 0FAE
          rcall  avr2108      ; 2125 DFE2
          ldd    ZL, Y+1      ; 2126 81E9
          sts    0x057D, ZL   ; 2127 93E0 057D
          ld     ZL, Y        ; 2129 81E8
          sts    0x057E, ZL   ; 212A 93E0 057E
avr212C:  adiw   YL, 0x02     ; 212C 9622
          ret                 ; 212D 9508
avr212E:  ldi    XL, 0x02     ; 212E E0A2
          rcall  avr2108      ; 212F DFD8
          ldi    XL, 0x03     ; 2130 E0A3
          ldi    XH, 0x00     ; 2131 E0B0
          call   avr23F2      ; 2132 940E 23F2
          ldi    XL, 0x0C     ; 2134 E0AC
          rcall  avr2108      ; 2135 DFD2
          ldi    XL, 0x01     ; 2136 E0A1
          rcall  avr2108      ; 2137 DFD0
          ldi    XL, 0x03     ; 2138 E0A3
          ldi    XH, 0x00     ; 2139 E0B0
          call   avr23F2      ; 213A 940E 23F2
          ldi    ZL, 0x00     ; 213C E0E0
          sts    0x057E, ZL   ; 213D 93E0 057E
          sts    0x057D, ZL   ; 213F 93E0 057D
          ret                 ; 2141 9508
avr2142:  st     -Y, XL       ; 2142 93AA
          ld     XL, Y        ; 2143 81A8
          cpi    XL, 0x0A     ; 2144 30AA
           breq  avr214C      ; 2145 F031
          lds    ZL, 0x057F   ; 2146 91E0 057F
          lds    XL, 0x057D   ; 2148 91A0 057D
          cp     XL, ZL       ; 214A 17AE
           brlo  avr2158      ; 214B F060
avr214C:  ldi    ZL, 0x00     ; 214C E0E0
          st     -Y, ZL       ; 214D 93EA
          lds    XL, 0x057E   ; 214E 91A0 057E
          subi   XL, 0xFF     ; 2150 5FAF
          sts    0x057E, XL   ; 2151 93A0 057E
          rcall  avr211D      ; 2153 DFC9
          ld     XL, Y        ; 2154 81A8
          cpi    XL, 0x0A     ; 2155 30AA
           brne  avr2158      ; 2156 F409
          rjmp   avr21BE      ; 2157 C066
avr2158:  lds    ZL, 0x057D   ; 2158 91E0 057D
          subi   ZL, 0xFF     ; 215A 5FEF
          sts    0x057D, ZL   ; 215B 93E0 057D
          sbi    USR, 0       ; 215D 9A58
          ld     XL, Y        ; 215E 81A8
          rcall  avr2108      ; 215F DFA8
          cbi    USR, 0       ; 2160 9858
          rjmp   avr21BE      ; 2161 C05C
avr2162:  st     -Y, XH       ; 2162 93BA
          st     -Y, XL       ; 2163 93AA
          st     -Y, r17      ; 2164 931A
avr2165:  ldd    XL, Y+1      ; 2165 81A9
          ldd    XH, Y+2      ; 2166 81BA
          ld     ZL, X+       ; 2167 91ED
          std    Y+1, XL      ; 2168 83A9
          std    Y+2, XH      ; 2169 83BA
          mov    r17, ZL      ; 216A 2F1E
          cpi    ZL, 0x00     ; 216B 30E0
           breq  avr2170      ; 216C F019
          mov    XL, r17      ; 216D 2FA1
          rcall  avr2142      ; 216E DFD3
          rjmp   avr2165      ; 216F CFF5
avr2170:  rjmp   avr2181      ; 2170 C010
avr2171:  st     -Y, XH       ; 2171 93BA
          st     -Y, XL       ; 2172 93AA
          st     -Y, r17      ; 2173 931A
avr2174:  ldd    ZL, Y+1      ; 2174 81E9
          ldd    ZH, Y+2      ; 2175 81FA
          adiw   ZL, 0x01     ; 2176 9631
          std    Y+1, ZL      ; 2177 83E9
          std    Y+2, ZH      ; 2178 83FA
          sbiw   ZL, 0x01     ; 2179 9731
          lpm    ZL, Z        ; 217A 91E4
          mov    r17, ZL      ; 217B 2F1E
          cpi    ZL, 0x00     ; 217C 30E0
           breq  avr2181      ; 217D F019
          mov    XL, r17      ; 217E 2FA1
          rcall  avr2142      ; 217F DFC2
          rjmp   avr2174      ; 2180 CFF3
avr2181:  ld     r17, Y       ; 2181 8118
          adiw   YL, 0x03     ; 2182 9623
          ret                 ; 2183 9508
avr2184:  st     -Y, XL       ; 2184 93AA
          sbi    UCR, 2       ; 2185 9A52
          sbi    UCR, 3       ; 2186 9A53
          sbi    UCR, 4       ; 2187 9A54
          sbi    ?0x04?, 0    ; 2188 9A20
          sbi    UCR, 1       ; 2189 9A51
          sbi    UCR, 0       ; 218A 9A50
          sbi    UCR, 7       ; 218B 9A57
          cbi    USR, 1       ; 218C 9859
          cbi    USR, 0       ; 218D 9858
          cbi    USR, 7       ; 218E 985F
          ld     ZL, Y        ; 218F 81E8
          sts    0x057F, ZL   ; 2190 93E0 057F
          subi   ZL, 0x80     ; 2192 58E0
          sts    0x057B, ZL   ; 2193 93E0 057B
          ld     ZL, Y        ; 2195 81E8
          subi   ZL, 0x40     ; 2196 54E0
          sts    0x057C, ZL   ; 2197 93E0 057C
          ldi    XL, 0x14     ; 2199 E1A4
          ldi    XH, 0x00     ; 219A E0B0
          call   avr23F2      ; 219B 940E 23F2
          ldi    XL, 0x30     ; 219D E3A0
          rcall  avr20E3      ; 219E DF44
          ldi    r24, 0xF4    ; 219F EF84
          ldi    r25, 0x01    ; 21A0 E091
avr21A1:  sbiw   r24, 0x01    ; 21A1 9701
           brne  avr21A1      ; 21A2 F7F1
          ldi    XL, 0x30     ; 21A3 E3A0
          rcall  avr20E3      ; 21A4 DF3E
          ldi    r24, 0xF4    ; 21A5 EF84
          ldi    r25, 0x01    ; 21A6 E091
avr21A7:  sbiw   r24, 0x01    ; 21A7 9701
           brne  avr21A7      ; 21A8 F7F1
          ldi    XL, 0x30     ; 21A9 E3A0
          rcall  avr20E3      ; 21AA DF38
          ldi    r24, 0xF4    ; 21AB EF84
          ldi    r25, 0x01    ; 21AC E091
avr21AD:  sbiw   r24, 0x01    ; 21AD 9701
           brne  avr21AD      ; 21AE F7F1
          ldi    XL, 0x20     ; 21AF E2A0
          rcall  avr20E3      ; 21B0 DF32
          ldi    r24, 0xF4    ; 21B1 EF84
          ldi    r25, 0x01    ; 21B2 E091
avr21B3:  sbiw   r24, 0x01    ; 21B3 9701
           brne  avr21B3      ; 21B4 F7F1
          ldi    XL, 0x28     ; 21B5 E2A8
          rcall  avr2108      ; 21B6 DF51
          ldi    XL, 0x04     ; 21B7 E0A4
          rcall  avr2108      ; 21B8 DF4F
          ldi    XL, 0x85     ; 21B9 E8A5
          rcall  avr2108      ; 21BA DF4D
          ldi    XL, 0x06     ; 21BB E0A6
          rcall  avr2108      ; 21BC DF4B
          rcall  avr212E      ; 21BD DF70
avr21BE:  adiw   YL, 0x01     ; 21BE 9621
          ret                 ; 21BF 9508
          st     -Y, XH       ; 21C0 93BA
          st     -Y, XL       ; 21C1 93AA
          st     -Y, r17      ; 21C2 931A
          st     -Y, r16      ; 21C3 930A
          ldd    XL, Y+2      ; 21C4 81AA
          ldd    XH, Y+3      ; 21C5 81BB
          adiw   XL, 0x02     ; 21C6 9612
          call   avr262E      ; 21C7 940E 262E
          sbiw   ZL, 0x00     ; 21C9 9730
           breq  avr21F6      ; 21CA F159
          ldd    XL, Y+2      ; 21CB 81AA
          ldd    XH, Y+3      ; 21CC 81BB
          adiw   XL, 0x04     ; 21CD 9614
          call   avr262E      ; 21CE 940E 262E
          movw   r16 ZL       ; 21D0 018F
          sbiw   ZL, 0x00     ; 21D1 9730
           breq  avr21DF      ; 21D2 F061
          cpi    r16, 0x02    ; 21D3 3002
          ldi    ZL, 0x00     ; 21D4 E0E0
          cpc    r17, ZL      ; 21D5 071E
           brlo  avr21EA      ; 21D6 F098
          movw   ZL r16       ; 21D7 01F8
          sbiw   ZL, 0x01     ; 21D8 9731
          movw   r16 ZL       ; 21D9 018F
          ldd    XL, Y+2      ; 21DA 81AA
          ldd    XH, Y+3      ; 21DB 81BB
          adiw   XL, 0x04     ; 21DC 9614
          st     X+, ZL       ; 21DD 93ED
          st     X, ZH        ; 21DE 93FC
avr21DF:  ldd    XL, Y+2      ; 21DF 81AA
          ldd    XH, Y+3      ; 21E0 81BB
          adiw   XL, 0x02     ; 21E1 9612
          ld     ZL, X+       ; 21E2 91ED
          ld     ZH, X+       ; 21E3 91FD
          adiw   ZL, 0x01     ; 21E4 9631
          st     -X, ZH       ; 21E5 93FE
          st     -X, ZL       ; 21E6 93EE
          sbiw   ZL, 0x01     ; 21E7 9731
          ldd    XL, Y+4      ; 21E8 81AC
          st     Z, XL        ; 21E9 83A0
avr21EA:  ldd    XL, Y+2      ; 21EA 81AA
          ldd    XH, Y+3      ; 21EB 81BB
          call   avr262E      ; 21EC 940E 262E
          tst    ZH           ; 21EE 23FF
           brmi  avr21F5      ; 21EF F02A
          ld     ZL, X+       ; 21F0 91ED
          ld     ZH, X+       ; 21F1 91FD
          adiw   ZL, 0x01     ; 21F2 9631
          st     -X, ZH       ; 21F3 93FE
          st     -X, ZL       ; 21F4 93EE
avr21F5:  rjmp   avr21FC      ; 21F5 C006
avr21F6:  ldd    XL, Y+2      ; 21F6 81AA
          ldd    XH, Y+3      ; 21F7 81BB
          ldi    ZL, 0xFF     ; 21F8 EFEF
          ldi    ZH, 0xFF     ; 21F9 EFFF
          st     X+, ZL       ; 21FA 93ED
          st     X, ZH        ; 21FB 93FC
avr21FC:  ldd    r17, Y+1     ; 21FC 8119
          ld     r16, Y       ; 21FD 8108
          adiw   YL, 0x05     ; 21FE 9625
          ret                 ; 21FF 9508
avr2200:  st     -Y, XH       ; 2200 93BA
          st     -Y, XL       ; 2201 93AA
          sbiw   YL, 0x04     ; 2202 9724
          call   avr267C      ; 2203 940E 267C
          ldi    r17, 0x00    ; 2205 E010
          ldd    XL, Y+10     ; 2206 85AA
          ldd    XH, Y+11     ; 2207 85BB
          ldi    ZL, 0x00     ; 2208 E0E0
          ldi    ZH, 0x00     ; 2209 E0F0
          st     X+, ZL       ; 220A 93ED
          st     X, ZH        ; 220B 93FC
avr220C:  ldd    ZL, Y+16     ; 220C 89E8
          ldd    ZH, Y+17     ; 220D 89F9
          adiw   ZL, 0x01     ; 220E 9631
          std    Y+16, ZL     ; 220F 8BE8
          std    Y+17, ZH     ; 2210 8BF9
          sbiw   ZL, 0x01     ; 2211 9731
          lpm    ZL, Z        ; 2212 91E4
          mov    r19, ZL      ; 2213 2F3E
          cpi    ZL, 0x00     ; 2214 30E0
           brne  avr2217      ; 2215 F409
          rjmp   avr2304      ; 2216 C0ED
avr2217:  mov    ZL, r17      ; 2217 2FE1
          cpi    ZL, 0x00     ; 2218 30E0
           brne  avr2225      ; 2219 F459
          cpi    r19, 0x25    ; 221A 3235
           brne  avr221E      ; 221B F411
          ldi    r17, 0x01    ; 221C E011
          rjmp   avr2224      ; 221D C006
avr221E:  st     -Y, r19      ; 221E 933A
          ldd    XL, Y+11     ; 221F 85AB
          ldd    XH, Y+12     ; 2220 85BC
          ldd    ZL, Y+13     ; 2221 85ED
          ldd    ZH, Y+14     ; 2222 85FE
          icall               ; 2223 9509
avr2224:  rjmp   avr2303      ; 2224 C0DE
avr2225:  cpi    ZL, 0x01     ; 2225 30E1
           brne  avr223C      ; 2226 F4A9
          cpi    r19, 0x25    ; 2227 3235
           brne  avr2230      ; 2228 F439
          st     -Y, r19      ; 2229 933A
          ldd    XL, Y+11     ; 222A 85AB
          ldd    XH, Y+12     ; 222B 85BC
          ldd    ZL, Y+13     ; 222C 85ED
          ldd    ZH, Y+14     ; 222D 85FE
          icall               ; 222E 9509
          rjmp   avr2302      ; 222F C0D2
avr2230:  ldi    r17, 0x02    ; 2230 E012
          ldi    r18, 0x00    ; 2231 E020
          ldi    r16, 0x00    ; 2232 E000
          cpi    r19, 0x2B    ; 2233 323B
           brne  avr2237      ; 2234 F411
          ldi    r18, 0x2B    ; 2235 E22B
          rjmp   avr2303      ; 2236 C0CC
avr2237:  cpi    r19, 0x20    ; 2237 3230
           brne  avr223B      ; 2238 F411
          ldi    r18, 0x20    ; 2239 E220
          rjmp   avr2303      ; 223A C0C8
avr223B:  rjmp   avr223E      ; 223B C002
avr223C:  cpi    ZL, 0x02     ; 223C 30E2
           brne  avr2244      ; 223D F431
avr223E:  cpi    r19, 0x30    ; 223E 3330
           brne  avr2243      ; 223F F419
          ori    r16, 0x10    ; 2240 6100
          ldi    r17, 0x05    ; 2241 E015
          rjmp   avr2303      ; 2242 C0C0
avr2243:  rjmp   avr2247      ; 2243 C003
avr2244:  cpi    ZL, 0x05     ; 2244 30E5
           breq  avr2247      ; 2245 F009
          rjmp   avr2303      ; 2246 C0BC
avr2247:  mov    ZL, r19      ; 2247 2FE3
          cpi    ZL, 0x63     ; 2248 36E3
           brne  avr2257      ; 2249 F469
          ldd    ZL, Y+14     ; 224A 85EE
          ldd    ZH, Y+15     ; 224B 85FF
          sbiw   ZL, 0x04     ; 224C 9734
          std    Y+14, ZL     ; 224D 87EE
          std    Y+15, ZH     ; 224E 87FF
          ldd    XL, Z+4      ; 224F 81A4
          st     -Y, XL       ; 2250 93AA
          ldd    XL, Y+11     ; 2251 85AB
          ldd    XH, Y+12     ; 2252 85BC
          ldd    ZL, Y+13     ; 2253 85ED
          ldd    ZH, Y+14     ; 2254 85FE
          icall               ; 2255 9509
          rjmp   avr2302      ; 2256 C0AB
avr2257:  cpi    ZL, 0x73     ; 2257 37E3
           brne  avr2275      ; 2258 F4E1
          ldd    ZL, Y+14     ; 2259 85EE
          ldd    ZH, Y+15     ; 225A 85FF
          sbiw   ZL, 0x04     ; 225B 9734
          std    Y+14, ZL     ; 225C 87EE
          std    Y+15, ZH     ; 225D 87FF
          ldd    XL, Y+14     ; 225E 85AE
          ldd    XH, Y+15     ; 225F 85BF
          adiw   XL, 0x04     ; 2260 9614
          call   avr262E      ; 2261 940E 262E
          std    Y+6, ZL      ; 2263 83EE
          std    Y+7, ZH      ; 2264 83FF
avr2265:  ldd    XL, Y+6      ; 2265 81AE
          ldd    XH, Y+7      ; 2266 81BF
          ld     ZL, X+       ; 2267 91ED
          std    Y+6, XL      ; 2268 83AE
          std    Y+7, XH      ; 2269 83BF
          mov    r19, ZL      ; 226A 2F3E
          cpi    ZL, 0x00     ; 226B 30E0
           breq  avr2274      ; 226C F039
          st     -Y, r19      ; 226D 933A
          ldd    XL, Y+11     ; 226E 85AB
          ldd    XH, Y+12     ; 226F 85BC
          ldd    ZL, Y+13     ; 2270 85ED
          ldd    ZH, Y+14     ; 2271 85FE
          icall               ; 2272 9509
          rjmp   avr2265      ; 2273 CFF1
avr2274:  rjmp   avr2302      ; 2274 C08D
avr2275:  cpi    ZL, 0x70     ; 2275 37E0
           brne  avr2295      ; 2276 F4F1
          ldd    ZL, Y+14     ; 2277 85EE
          ldd    ZH, Y+15     ; 2278 85FF
          sbiw   ZL, 0x04     ; 2279 9734
          std    Y+14, ZL     ; 227A 87EE
          std    Y+15, ZH     ; 227B 87FF
          ldd    XL, Y+14     ; 227C 85AE
          ldd    XH, Y+15     ; 227D 85BF
          adiw   XL, 0x04     ; 227E 9614
          call   avr262E      ; 227F 940E 262E
          std    Y+6, ZL      ; 2281 83EE
          std    Y+7, ZH      ; 2282 83FF
avr2283:  ldd    ZL, Y+6      ; 2283 81EE
          ldd    ZH, Y+7      ; 2284 81FF
          adiw   ZL, 0x01     ; 2285 9631
          std    Y+6, ZL      ; 2286 83EE
          std    Y+7, ZH      ; 2287 83FF
          sbiw   ZL, 0x01     ; 2288 9731
          lpm    ZL, Z        ; 2289 91E4
          mov    r19, ZL      ; 228A 2F3E
          cpi    ZL, 0x00     ; 228B 30E0
           breq  avr2294      ; 228C F039
          st     -Y, r19      ; 228D 933A
          ldd    XL, Y+11     ; 228E 85AB
          ldd    XH, Y+12     ; 228F 85BC
          ldd    ZL, Y+13     ; 2290 85ED
          ldd    ZH, Y+14     ; 2291 85FE
          icall               ; 2292 9509
          rjmp   avr2283      ; 2293 CFEF
avr2294:  rjmp   avr2302      ; 2294 C06D
avr2295:  cpi    ZL, 0x64     ; 2295 36E4
           breq  avr2299      ; 2296 F011
          cpi    ZL, 0x69     ; 2297 36E9
           brne  avr229B      ; 2298 F411
avr2299:  ori    r16, 0x01    ; 2299 6001
          rjmp   avr229D      ; 229A C002
avr229B:  cpi    ZL, 0x75     ; 229B 37E5
           brne  avr22A0      ; 229C F419
avr229D:  ldi    ZL, 0xC6     ; 229D ECE6
          ldi    ZH, 0x00     ; 229E E0F0
          rjmp   avr22A9      ; 229F C009
avr22A0:  cpi    ZL, 0x58     ; 22A0 35E8
           brne  avr22A4      ; 22A1 F411
          ori    r16, 0x02    ; 22A2 6002
          rjmp   avr22A7      ; 22A3 C003
avr22A4:  cpi    ZL, 0x78     ; 22A4 37E8
           breq  avr22A7      ; 22A5 F009
          rjmp   avr2302      ; 22A6 C05B
avr22A7:  ldi    ZL, 0xD0     ; 22A7 EDE0
          ldi    ZH, 0x00     ; 22A8 E0F0
avr22A9:  std    Y+6, ZL      ; 22A9 83EE
          std    Y+7, ZH      ; 22AA 83FF
          sbrs   r16, 0       ; 22AB FF00
          rjmp   avr22C7      ; 22AC C01A
          ldd    ZL, Y+14     ; 22AD 85EE
          ldd    ZH, Y+15     ; 22AE 85FF
          sbiw   ZL, 0x04     ; 22AF 9734
          std    Y+14, ZL     ; 22B0 87EE
          std    Y+15, ZH     ; 22B1 87FF
          ldd    XL, Y+14     ; 22B2 85AE
          ldd    XH, Y+15     ; 22B3 85BF
          adiw   XL, 0x04     ; 22B4 9614
          ld     r20, X+      ; 22B5 914D
          ld     r21, X       ; 22B6 915C
          tst    r21          ; 22B7 2355
           brpl  avr22BE      ; 22B8 F42A
          movw   ZL r20       ; 22B9 01FA
          call   avr25C4      ; 22BA 940E 25C4
          movw   r20 ZL       ; 22BC 01AF
          ldi    r18, 0x2D    ; 22BD E22D
avr22BE:  cpi    r18, 0x00    ; 22BE 3020
           breq  avr22C6      ; 22BF F031
          st     -Y, r18      ; 22C0 932A
          ldd    XL, Y+11     ; 22C1 85AB
          ldd    XH, Y+12     ; 22C2 85BC
          ldd    ZL, Y+13     ; 22C3 85ED
          ldd    ZH, Y+14     ; 22C4 85FE
          icall               ; 22C5 9509
avr22C6:  rjmp   avr22D1      ; 22C6 C00A
avr22C7:  ldd    ZL, Y+14     ; 22C7 85EE
          ldd    ZH, Y+15     ; 22C8 85FF
          sbiw   ZL, 0x04     ; 22C9 9734
          std    Y+14, ZL     ; 22CA 87EE
          std    Y+15, ZH     ; 22CB 87FF
          ldd    XL, Y+14     ; 22CC 85AE
          ldd    XH, Y+15     ; 22CD 85BF
          adiw   XL, 0x04     ; 22CE 9614
          ld     r20, X+      ; 22CF 914D
          ld     r21, X       ; 22D0 915C
avr22D1:  ldi    r19, 0x30    ; 22D1 E330
          ldd    ZL, Y+6      ; 22D2 81EE
          ldd    ZH, Y+7      ; 22D3 81FF
          call   avr2632      ; 22D4 940E 2632
          std    Y+8, ZL      ; 22D6 87E8
          std    Y+9, ZH      ; 22D7 87F9
          ldd    ZL, Y+6      ; 22D8 81EE
          ldd    ZH, Y+7      ; 22D9 81FF
          adiw   ZL, 0x02     ; 22DA 9632
          std    Y+6, ZL      ; 22DB 83EE
          std    Y+7, ZH      ; 22DC 83FF
avr22DD:  ldd    ZL, Y+8      ; 22DD 85E8
          ldd    ZH, Y+9      ; 22DE 85F9
          cp     r20, ZL      ; 22DF 174E
          cpc    r21, ZH      ; 22E0 075F
           brlo  avr22E8      ; 22E1 F030
          subi   r19, 0xFF    ; 22E2 5F3F
          ldd    XL, Y+8      ; 22E3 85A8
          ldd    XH, Y+9      ; 22E4 85B9
          sub    r20, XL      ; 22E5 1B4A
          sbc    r21, XH      ; 22E6 0B5B
          rjmp   avr22DD      ; 22E7 CFF5
avr22E8:  sbrc   r16, 4       ; 22E8 FD04
          rjmp   avr22F0      ; 22E9 C006
          cpi    r19, 0x31    ; 22EA 3331
           brsh  avr22F0      ; 22EB F420
          ldd    XL, Y+8      ; 22EC 85A8
          ldd    XH, Y+9      ; 22ED 85B9
          sbiw   XL, 0x01     ; 22EE 9711
           brne  avr22FE      ; 22EF F471
avr22F0:  ori    r16, 0x10    ; 22F0 6100
          cpi    r19, 0x3A    ; 22F1 333A
           brlo  avr22F8      ; 22F2 F028
          sbrs   r16, 1       ; 22F3 FF01
          rjmp   avr22F7      ; 22F4 C002
          subi   r19, 0xF9    ; 22F5 5F39
          rjmp   avr22F8      ; 22F6 C001
avr22F7:  subi   r19, 0xD9    ; 22F7 5D39
avr22F8:  st     -Y, r19      ; 22F8 933A
          ldd    XL, Y+11     ; 22F9 85AB
          ldd    XH, Y+12     ; 22FA 85BC
          ldd    ZL, Y+13     ; 22FB 85ED
          ldd    ZH, Y+14     ; 22FC 85FE
          icall               ; 22FD 9509
avr22FE:  ldd    XL, Y+8      ; 22FE 85A8
          ldd    XH, Y+9      ; 22FF 85B9
          sbiw   XL, 0x02     ; 2300 9712
           brsh  avr22D1      ; 2301 F678
avr2302:  ldi    r17, 0x00    ; 2302 E010
avr2303:  rjmp   avr220C      ; 2303 CF08
avr2304:  ldd    XL, Y+10     ; 2304 85AA
          ldd    XH, Y+11     ; 2305 85BB
          call   avr262E      ; 2306 940E 262E
          call   avr2683      ; 2308 940E 2683
          adiw   YL, 0x12     ; 230A 9662
          ret                 ; 230B 9508
avr230C:  push   r15          ; 230C 92FF
          mov    r15, r24     ; 230D 2EF8
          sbiw   YL, 0x06     ; 230E 9726
          call   avr267E      ; 230F 940E 267E
          movw   XL YL        ; 2311 01DE
          adiw   XL, 0x0C     ; 2312 961C
          call   avr25B6      ; 2313 940E 25B6
          call   avr262E      ; 2315 940E 262E
          sbiw   ZL, 0x00     ; 2317 9730
           brne  avr231C      ; 2318 F419
          ldi    ZL, 0xFF     ; 2319 EFEF
          ldi    ZH, 0xFF     ; 231A EFFF
          rjmp   avr2343      ; 231B C027
avr231C:  movw   XL YL        ; 231C 01DE
          adiw   XL, 0x06     ; 231D 9616
          call   avr25B6      ; 231E 940E 25B6
          movw   r16 XL       ; 2320 018D
          movw   XL YL        ; 2321 01DE
          adiw   XL, 0x0C     ; 2322 961C
          call   avr25B6      ; 2323 940E 25B6
          call   avr262E      ; 2325 940E 262E
          std    Y+6, ZL      ; 2327 83EE
          std    Y+7, ZH      ; 2328 83FF
          ldi    ZL, 0x00     ; 2329 E0E0
          std    Y+8, ZL      ; 232A 87E8
          std    Y+9, ZL      ; 232B 87E9
          movw   XL YL        ; 232C 01DE
          adiw   XL, 0x0A     ; 232D 961A
          call   avr25B6      ; 232E 940E 25B6
          call   avr262E      ; 2330 940E 262E
          st     -Y, ZH       ; 2332 93FA
          st     -Y, ZL       ; 2333 93EA
          st     -Y, r17      ; 2334 931A
          st     -Y, r16      ; 2335 930A
          ldi    ZL, 0xC0     ; 2336 ECE0
          ldi    ZH, 0x21     ; 2337 E2F1
          st     -Y, ZH       ; 2338 93FA
          st     -Y, ZL       ; 2339 93EA
          movw   XL YL        ; 233A 01DE
          adiw   XL, 0x0A     ; 233B 961A
          rcall  avr2200      ; 233C DEC3
          movw   r18 ZL       ; 233D 019F
          ldd    XL, Y+6      ; 233E 81AE
          ldd    XH, Y+7      ; 233F 81BF
          ldi    ZL, 0x00     ; 2340 E0E0
          st     X, ZL        ; 2341 93EC
          movw   ZL r18       ; 2342 01F9
avr2343:  call   avr2685      ; 2343 940E 2685
          adiw   YL, 0x0A     ; 2345 962A
          pop    r15          ; 2346 90FF
          ret                 ; 2347 9508
avr2348:  call   avr263B      ; 2348 940E 263B
          sbiw   YL, 0x04     ; 234A 9724
          st     -Y, r17      ; 234B 931A
          st     -Y, r16      ; 234C 930A
          ldd    XL, Y+6      ; 234D 81AE
          ldd    XH, Y+7      ; 234E 81BF
          ldd    r24, Y+8     ; 234F 8588
          ldd    r25, Y+9     ; 2350 8599
          call   avr2676      ; 2351 940E 2676
           brlt  avr2359      ; 2353 F02C
          ldi    ZL, 0xFF     ; 2354 EFEF
          ldi    ZH, 0xFF     ; 2355 EFFF
          ldi    r22, 0x7F    ; 2356 E76F
          ldi    r23, 0xFF    ; 2357 EF7F
          rjmp   avr23EE      ; 2358 C095
avr2359:  ldd    ZL, Y+6      ; 2359 81EE
          ldd    ZH, Y+7      ; 235A 81FF
          ldd    r22, Y+8     ; 235B 8568
          ldd    r23, Y+9     ; 235C 8579
          call   avr2636      ; 235D 940E 2636
          in     XL, SPL      ; 235F B7AD
          in     XH, SPH      ; 2360 B7BE
          sbiw   XL, 0x01     ; 2361 9711
          push   r17          ; 2362 931F
          push   r16          ; 2363 930F
          call   avr23FC      ; 2364 940E 23FC
          pop    r16          ; 2366 910F
          pop    r17          ; 2367 911F
          std    Y+6, ZL      ; 2368 83EE
          std    Y+7, ZH      ; 2369 83FF
          std    Y+8, r22     ; 236A 8768
          std    Y+9, r23     ; 236B 8779
          ldd    XL, Y+6      ; 236C 81AE
          ldd    XH, Y+7      ; 236D 81BF
          ldd    r24, Y+8     ; 236E 8588
          ldd    r25, Y+9     ; 236F 8599
          ldi    ZL, 0xF3     ; 2370 EFE3
          ldi    ZH, 0x04     ; 2371 E0F4
          ldi    r22, 0x35    ; 2372 E365
          ldi    r23, 0x3F    ; 2373 E37F
          call   avr2596      ; 2374 940E 2596
           brsh  avr2383      ; 2376 F460
          ldd    ZL, Y+6      ; 2377 81EE
          ldd    ZH, Y+7      ; 2378 81FF
          ldd    r22, Y+8     ; 2379 8568
          ldd    r23, Y+9     ; 237A 8579
          call   avr24B3      ; 237B 940E 24B3
          std    Y+6, ZL      ; 237D 83EE
          std    Y+7, ZH      ; 237E 83FF
          std    Y+8, r22     ; 237F 8768
          std    Y+9, r23     ; 2380 8779
          subi   r16, 0x01    ; 2381 5001
          sbci   r17, 0x00    ; 2382 4010
avr2383:  ldd    ZL, Y+6      ; 2383 81EE
          ldd    ZH, Y+7      ; 2384 81FF
          ldd    r22, Y+8     ; 2385 8568
          ldd    r23, Y+9     ; 2386 8579
          ldi    XL, 0x00     ; 2387 E0A0
          ldi    XH, 0x00     ; 2388 E0B0
          ldi    r24, 0x80    ; 2389 E880
          ldi    r25, 0x3F    ; 238A E39F
          call   avr24AC      ; 238B 940E 24AC
          push   r23          ; 238D 937F
          push   r22          ; 238E 936F
          push   ZH           ; 238F 93FF
          push   ZL           ; 2390 93EF
          ldd    ZL, Y+6      ; 2391 81EE
          ldd    ZH, Y+7      ; 2392 81FF
          ldd    r22, Y+8     ; 2393 8568
          ldd    r23, Y+9     ; 2394 8579
          ldi    XL, 0x00     ; 2395 E0A0
          ldi    XH, 0x00     ; 2396 E0B0
          ldi    r24, 0x80    ; 2397 E880
          ldi    r25, 0x3F    ; 2398 E39F
          call   avr24B3      ; 2399 940E 24B3
          pop    XL           ; 239B 91AF
          pop    XH           ; 239C 91BF
          pop    r24          ; 239D 918F
          pop    r25          ; 239E 919F
          call   avr2551      ; 239F 940E 2551
          std    Y+6, ZL      ; 23A1 83EE
          std    Y+7, ZH      ; 23A2 83FF
          std    Y+8, r22     ; 23A3 8768
          std    Y+9, r23     ; 23A4 8779
          ldd    XL, Y+6      ; 23A5 81AE
          ldd    XH, Y+7      ; 23A6 81BF
          ldd    r24, Y+8     ; 23A7 8588
          ldd    r25, Y+9     ; 23A8 8599
          call   avr2503      ; 23A9 940E 2503
          std    Y+2, ZL      ; 23AB 83EA
          std    Y+3, ZH      ; 23AC 83FB
          std    Y+4, r22     ; 23AD 836C
          std    Y+5, r23     ; 23AE 837D
          ldi    XL, 0x26     ; 23AF E2A6
          ldi    XH, 0x42     ; 23B0 E4B2
          ldi    r24, 0x65    ; 23B1 E685
          ldi    r25, 0x3F    ; 23B2 E39F
          call   avr2503      ; 23B3 940E 2503
          movw   XL ZL        ; 23B5 01DF
          movw   r24 r22      ; 23B6 01CB
          ldi    ZL, 0x4E     ; 23B7 E4EE
          ldi    ZH, 0x11     ; 23B8 E1F1
          ldi    r22, 0x54    ; 23B9 E564
          ldi    r23, 0x40    ; 23BA E470
          call   avr2640      ; 23BB 940E 2640
          call   avr24AC      ; 23BD 940E 24AC
          ldd    XL, Y+6      ; 23BF 81AE
          ldd    XH, Y+7      ; 23C0 81BF
          ldd    r24, Y+8     ; 23C1 8588
          ldd    r25, Y+9     ; 23C2 8599
          call   avr2503      ; 23C3 940E 2503
          push   r23          ; 23C5 937F
          push   r22          ; 23C6 936F
          push   ZH           ; 23C7 93FF
          push   ZL           ; 23C8 93EF
          ldd    ZL, Y+2      ; 23C9 81EA
          ldd    ZH, Y+3      ; 23CA 81FB
          ldd    r22, Y+4     ; 23CB 816C
          ldd    r23, Y+5     ; 23CC 817D
          ldi    XL, 0x4D     ; 23CD E4AD
          ldi    XH, 0x11     ; 23CE E1B1
          ldi    r24, 0xD4    ; 23CF ED84
          ldi    r25, 0x3F    ; 23D0 E39F
          call   avr24AC      ; 23D1 940E 24AC
          pop    XL           ; 23D3 91AF
          pop    XH           ; 23D4 91BF
          pop    r24          ; 23D5 918F
          pop    r25          ; 23D6 919F
          call   avr2551      ; 23D7 940E 2551
          push   r23          ; 23D9 937F
          push   r22          ; 23DA 936F
          push   ZH           ; 23DB 93FF
          push   ZL           ; 23DC 93EF
          movw   ZL r16       ; 23DD 01F8
          call   avr25E0      ; 23DE 940E 25E0
          call   avr2479      ; 23E0 940E 2479
          ldi    XL, 0x18     ; 23E2 E1A8
          ldi    XH, 0x72     ; 23E3 E7B2
          ldi    r24, 0x31    ; 23E4 E381
          ldi    r25, 0x3F    ; 23E5 E39F
          call   avr2503      ; 23E6 940E 2503
          pop    XL           ; 23E8 91AF
          pop    XH           ; 23E9 91BF
          pop    r24          ; 23EA 918F
          pop    r25          ; 23EB 919F
          call   avr24B3      ; 23EC 940E 24B3
avr23EE:  ldd    r17, Y+1     ; 23EE 8119
          ld     r16, Y       ; 23EF 8108
          adiw   YL, 0x0A     ; 23F0 962A
          ret                 ; 23F1 9508
avr23F2:  adiw   XL, 0x00     ; 23F2 9610
           breq  avr23FB      ; 23F3 F039
avr23F4:  ldi    r24, 0x88    ; 23F4 E888
          ldi    r25, 0x13    ; 23F5 E193
avr23F6:  sbiw   r24, 0x01    ; 23F6 9701
           brne  avr23F6      ; 23F7 F7F1
          wdr                 ; 23F8 95A8
          sbiw   XL, 0x01     ; 23F9 9711
           brne  avr23F4      ; 23FA F7C9
avr23FB:  ret                 ; 23FB 9508
avr23FC:  ld     ZL, Y+       ; 23FC 91E9
          ld     ZH, Y+       ; 23FD 91F9
          ld     r22, Y+      ; 23FE 9169
          ld     r23, Y+      ; 23FF 9179
          bst    r23, 7       ; 2400 FB77
          lsl    r22          ; 2401 0F66
          rol    r23          ; 2402 1F77
          clr    r24          ; 2403 2788
          subi   r23, 0x7E    ; 2404 577E
          sbc    r24, r24     ; 2405 0B88
          st     X+, r23      ; 2406 937D
          st     X, r24       ; 2407 938C
          ldi    r23, 0x7E    ; 2408 E77E
          lsr    r23          ; 2409 9576
          ror    r22          ; 240A 9567
           brts  avr240D      ; 240B F00E
          ret                 ; 240C 9508
avr240D:  sbiw   ZL, 0x00     ; 240D 9730
          sbci   r22, 0x00    ; 240E 4060
          sbci   r23, 0x00    ; 240F 4070
           breq  avr2412      ; 2410 F009
          subi   r23, 0x80    ; 2411 5870
avr2412:  ret                 ; 2412 9508
avr2413:  tst    r21          ; 2413 2355
           brpl  avr241D      ; 2414 F442
          cpi    r21, 0x80    ; 2415 3850
           brne  avr2419      ; 2416 F411
          sbrs   ZL, 0        ; 2417 FFE0
          rjmp   avr241D      ; 2418 C004
avr2419:  adiw   ZL, 0x01     ; 2419 9631
          adc    r22, r25     ; 241A 1F69
          adc    r23, r25     ; 241B 1F79
           brvs  avr242A      ; 241C F06B
avr241D:  ldi    r21, 0x80    ; 241D E850
          eor    r21, r23     ; 241E 2757
           brne  avr2422      ; 241F F411
          push   r21          ; 2420 935F
          rjmp   avr24F1      ; 2421 C0CF
avr2422:  cpi    r21, 0xFF    ; 2422 3F5F
           breq  avr242A      ; 2423 F031
          lsl    r22          ; 2424 0F66
          lsl    r0           ; 2425 0C00
          ror    r21          ; 2426 9557
          ror    r22          ; 2427 9567
          mov    r23, r21     ; 2428 2F75
          ret                 ; 2429 9508
avr242A:  push   r21          ; 242A 935F
          tst    r0           ; 242B 2000
           brmi  avr242E      ; 242C F00A
          rjmp   avr24FD      ; 242D C0CF
avr242E:  rjmp   avr24F7      ; 242E C0C8
avr242F:  ldi    r21, 0x80    ; 242F E850
          mov    r1, r25      ; 2430 2E19
          and    r1, r21      ; 2431 2215
          lsl    r24          ; 2432 0F88
          rol    r25          ; 2433 1F99
          eor    r25, r21     ; 2434 2795
          lsl    r21          ; 2435 0F55
          ror    r24          ; 2436 9587
avr2437:  ldi    r21, 0x80    ; 2437 E850
          mov    r0, r23      ; 2438 2E07
          and    r0, r21      ; 2439 2205
          lsl    r22          ; 243A 0F66
          rol    r23          ; 243B 1F77
          eor    r23, r21     ; 243C 2775
          lsl    r21          ; 243D 0F55
          ror    r22          ; 243E 9567
          ret                 ; 243F 9508
avr2440:  set                 ; 2440 9468
          rjmp   avr2443      ; 2441 C001
          clt                 ; 2442 94E8
avr2443:  push   r21          ; 2443 935F
          rcall  avr2437      ; 2444 DFF2
          cpi    r23, 0x80    ; 2445 3870
           brlo  avr244A      ; 2446 F018
          cpi    r23, 0xFF    ; 2447 3F7F
           brsh  avr244A      ; 2448 F408
          rjmp   avr24F1      ; 2449 C0A7
avr244A:  ldi    r21, 0x16    ; 244A E156
          sub    r21, r23     ; 244B 1B57
           brpl  avr2462      ; 244C F4AA
          neg    r21          ; 244D 9551
          cpi    r21, 0x08    ; 244E 3058
           brtc  avr2451      ; 244F F40E
          cpi    r21, 0x09    ; 2450 3059
avr2451:   brlo  avr2458      ; 2451 F030
          ldi    ZL, 0xFF     ; 2452 EFEF
          ldi    ZH, 0xFF     ; 2453 EFFF
          ldi    r22, 0xFF    ; 2454 EF6F
          ldi    r23, 0x7F    ; 2455 E77F
          bld    r23, 7       ; 2456 F977
          rjmp   avr2472      ; 2457 C01A
avr2458:  clr    r23          ; 2458 2777
          tst    r21          ; 2459 2355
           breq  avr2472      ; 245A F0B9
avr245B:  lsl    ZL           ; 245B 0FEE
          rol    ZH           ; 245C 1FFF
          rol    r22          ; 245D 1F66
          rol    r23          ; 245E 1F77
          dec    r21          ; 245F 955A
           brne  avr245B      ; 2460 F7D1
          rjmp   avr2472      ; 2461 C010
avr2462:  clr    r23          ; 2462 2777
avr2463:  cpi    r21, 0x08    ; 2463 3058
           brlo  avr246A      ; 2464 F028
          mov    ZL, ZH       ; 2465 2FEF
          mov    ZH, r22      ; 2466 2FF6
          mov    r22, r23     ; 2467 2F67
          subi   r21, 0x08    ; 2468 5058
          rjmp   avr2463      ; 2469 CFF9
avr246A:  tst    r21          ; 246A 2355
           breq  avr2472      ; 246B F031
avr246C:  lsr    r23          ; 246C 9576
          ror    r22          ; 246D 9567
          ror    ZH           ; 246E 95F7
          ror    ZL           ; 246F 95E7
          dec    r21          ; 2470 955A
           brne  avr246C      ; 2471 F7D1
avr2472:  tst    r0           ; 2472 2000
           brpl  avr2475      ; 2473 F40A
          rcall  avr25C8      ; 2474 D153
avr2475:  pop    r21          ; 2475 915F
          ret                 ; 2476 9508
          set                 ; 2477 9468
          rjmp   avr247A      ; 2478 C001
avr2479:  clt                 ; 2479 94E8
avr247A:  sbiw   ZL, 0x00     ; 247A 9730
          sbci   r22, 0x00    ; 247B 4060
          sbci   r23, 0x00    ; 247C 4070
           breq  avr2494      ; 247D F0B1
          clr    r0           ; 247E 2400
           brts  avr2484      ; 247F F026
          tst    r23          ; 2480 2377
           brpl  avr2484      ; 2481 F412
          com    r0           ; 2482 9400
          rcall  avr25C8      ; 2483 D144
avr2484:  mov    r1, r23      ; 2484 2E17
          ldi    r23, 0x1E    ; 2485 E17E
          tst    r1           ; 2486 2011
avr2487:   brmi  avr248E      ; 2487 F032
          dec    r23          ; 2488 957A
          lsl    ZL           ; 2489 0FEE
          rol    ZH           ; 248A 1FFF
          rol    r22          ; 248B 1F66
          rol    r1           ; 248C 1C11
          rjmp   avr2487      ; 248D CFF9
avr248E:  mov    ZL, ZH       ; 248E 2FEF
          mov    ZH, r22      ; 248F 2FF6
          mov    r22, r1      ; 2490 2D61
          push   r21          ; 2491 935F
          rcall  avr241D      ; 2492 DF8A
          pop    r21          ; 2493 915F
avr2494:  ret                 ; 2494 9508
avr2495:  push   r20          ; 2495 934F
          movw   r20 ZL       ; 2496 01AF
          movw   ZL XL        ; 2497 01FD
          movw   XL r20       ; 2498 01DA
          movw   r20 r22      ; 2499 01AB
          movw   r22 r24      ; 249A 01BC
          movw   r24 r20      ; 249B 01CA
          mov    r20, r0      ; 249C 2D40
          mov    r0, r1       ; 249D 2C01
          mov    r1, r20      ; 249E 2E14
          pop    r20          ; 249F 914F
          ret                 ; 24A0 9508
avr24A1:  add    ZL, XL       ; 24A1 0FEA
          adc    ZH, XH       ; 24A2 1FFB
          adc    r22, r24     ; 24A3 1F68
          ret                 ; 24A4 9508
avr24A5:  com    ZL           ; 24A5 95E0
          com    ZH           ; 24A6 95F0
          com    r22          ; 24A7 9560
          subi   ZL, 0xFF     ; 24A8 5FEF
          sbci   ZH, 0xFF     ; 24A9 4FFF
          sbci   r22, 0xFF    ; 24AA 4F6F
          ret                 ; 24AB 9508
avr24AC:  push   r21          ; 24AC 935F
          rcall  avr242F      ; 24AD DF81
          cpi    r25, 0x80    ; 24AE 3890
           breq  avr24DE      ; 24AF F171
          ldi    r21, 0x80    ; 24B0 E850
          eor    r1, r21      ; 24B1 2615
          rjmp   avr24B7      ; 24B2 C004
avr24B3:  push   r21          ; 24B3 935F
          rcall  avr242F      ; 24B4 DF7A
          cpi    r25, 0x80    ; 24B5 3890
           breq  avr24DE      ; 24B6 F139
avr24B7:  cpi    r23, 0x80    ; 24B7 3870
           breq  avr24DD      ; 24B8 F121
avr24B9:  mov    r21, r23     ; 24B9 2F57
          sub    r21, r25     ; 24BA 1B59
           brvs  avr24E1      ; 24BB F12B
           brpl  avr24BF      ; 24BC F412
          rcall  avr2495      ; 24BD DFD7
          rjmp   avr24B9      ; 24BE CFFA
avr24BF:  cpi    r21, 0x18    ; 24BF 3158
           brlo  avr24C4      ; 24C0 F018
          clr    XL           ; 24C1 27AA
          clr    XH           ; 24C2 27BB
          clr    r24          ; 24C3 2788
avr24C4:  cpi    r21, 0x08    ; 24C4 3058
           brlo  avr24CB      ; 24C5 F028
          mov    XL, XH       ; 24C6 2FAB
          mov    XH, r24      ; 24C7 2FB8
          clr    r24          ; 24C8 2788
          subi   r21, 0x08    ; 24C9 5058
          rjmp   avr24C4      ; 24CA CFF9
avr24CB:  tst    r21          ; 24CB 2355
           breq  avr24D2      ; 24CC F029
avr24CD:  lsr    r24          ; 24CD 9586
          ror    XH           ; 24CE 95B7
          ror    XL           ; 24CF 95A7
          dec    r21          ; 24D0 955A
           brne  avr24CD      ; 24D1 F7D9
avr24D2:  mov    r21, r0      ; 24D2 2D50
          eor    r21, r1      ; 24D3 2551
           brmi  avr24E3      ; 24D4 F072
          rcall  avr24A1      ; 24D5 DFCB
           brsh  avr24DE      ; 24D6 F438
          ror    r22          ; 24D7 9567
          ror    ZH           ; 24D8 95F7
          ror    ZL           ; 24D9 95E7
          inc    r23          ; 24DA 9573
           brvc  avr24DE      ; 24DB F413
          rjmp   avr24FD      ; 24DC C020
avr24DD:  rcall  avr2495      ; 24DD DFB7
avr24DE:  rcall  avr241D      ; 24DE DF3E
          pop    r21          ; 24DF 915F
          ret                 ; 24E0 9508
avr24E1:   brsh  avr24DD      ; 24E1 F7D8
          rjmp   avr24DE      ; 24E2 CFFB
avr24E3:  sub    ZL, XL       ; 24E3 1BEA
          sbc    ZH, XH       ; 24E4 0BFB
          sbc    r22, r24     ; 24E5 0B68
           breq  avr24F1      ; 24E6 F051
           brsh  avr24EA      ; 24E7 F410
          com    r0           ; 24E8 9400
          rcall  avr24A5      ; 24E9 DFBB
avr24EA:  tst    r22          ; 24EA 2366
           brmi  avr24DE      ; 24EB F392
          lsl    ZL           ; 24EC 0FEE
          rol    ZH           ; 24ED 1FFF
          rol    r22          ; 24EE 1F66
          dec    r23          ; 24EF 957A
           brvc  avr24EA      ; 24F0 F7CB
avr24F1:  clr    ZL           ; 24F1 27EE
          clr    ZH           ; 24F2 27FF
          clr    r22          ; 24F3 2766
          clr    r23          ; 24F4 2777
          pop    r21          ; 24F5 915F
          ret                 ; 24F6 9508
avr24F7:  ldi    ZL, 0xFF     ; 24F7 EFEF
          ldi    ZH, 0xFF     ; 24F8 EFFF
          ldi    r22, 0x7F    ; 24F9 E76F
          ldi    r23, 0xFF    ; 24FA EF7F
          pop    r21          ; 24FB 915F
          ret                 ; 24FC 9508
avr24FD:  ldi    ZL, 0xFF     ; 24FD EFEF
          ldi    ZH, 0xFF     ; 24FE EFFF
          ldi    r22, 0x7F    ; 24FF E76F
          ldi    r23, 0x7F    ; 2500 E77F
          pop    r21          ; 2501 915F
          ret                 ; 2502 9508
avr2503:  push   r21          ; 2503 935F
          rcall  avr242F      ; 2504 DF2A
          cpi    r23, 0x80    ; 2505 3870
           breq  avr24F1      ; 2506 F351
          cpi    r25, 0x80    ; 2507 3890
           breq  avr24F1      ; 2508 F341
          eor    r0, r1       ; 2509 2401
          sec                 ; 250A 9408
          adc    r23, r25     ; 250B 1F79
           brvc  avr2511      ; 250C F423
           brlt  avr24F1      ; 250D F31C
avr250E:  tst    r0           ; 250E 2000
           brmi  avr24F7      ; 250F F33A
          rjmp   avr24FD      ; 2510 CFEC
avr2511:  push   r0           ; 2511 920F
          push   r17          ; 2512 931F
          push   r18          ; 2513 932F
          push   r19          ; 2514 933F
          push   r20          ; 2515 934F
          clr    r17          ; 2516 2711
          clr    r18          ; 2517 2722
          clr    r25          ; 2518 2799
          mul    r22, r24     ; 2519 9F68
          movw   r20 r0       ; 251A 01A0
          mul    r24, ZH      ; 251B 9F8F
          mov    r19, r0      ; 251C 2D30
          add    r20, r1      ; 251D 0D41
          adc    r21, r25     ; 251E 1F59
          mul    r22, XH      ; 251F 9F6B
          add    r19, r0      ; 2520 0D30
          adc    r20, r1      ; 2521 1D41
          adc    r21, r25     ; 2522 1F59
          mul    r24, ZL      ; 2523 9F8E
          rcall  avr254C      ; 2524 D027
          mul    XH, ZH       ; 2525 9FBF
          rcall  avr254C      ; 2526 D025
          mul    r22, XL      ; 2527 9F6A
          rcall  avr254C      ; 2528 D023
          mul    XH, ZL       ; 2529 9FBE
          rcall  avr2548      ; 252A D01D
          mul    XL, ZH       ; 252B 9FAF
          rcall  avr2548      ; 252C D01B
          mul    XL, ZL       ; 252D 9FAE
          add    r17, r1      ; 252E 0D11
          adc    r18, r25     ; 252F 1F29
          adc    r19, r25     ; 2530 1F39
          adc    r20, r25     ; 2531 1F49
          adc    r21, r25     ; 2532 1F59
          mov    ZL, r19      ; 2533 2FE3
          mov    ZH, r20      ; 2534 2FF4
          mov    r22, r21     ; 2535 2F65
          mov    r21, r18     ; 2536 2F52
          pop    r20          ; 2537 914F
          pop    r19          ; 2538 913F
          pop    r18          ; 2539 912F
          pop    r17          ; 253A 911F
          pop    r0           ; 253B 900F
          tst    r22          ; 253C 2366
           brmi  avr2543      ; 253D F02A
          lsl    r21          ; 253E 0F55
          rol    ZL           ; 253F 1FEE
          rol    ZH           ; 2540 1FFF
          rol    r22          ; 2541 1F66
          rjmp   avr2545      ; 2542 C002
avr2543:  inc    r23          ; 2543 9573
           brvs  avr250E      ; 2544 F24B
avr2545:  rcall  avr2413      ; 2545 DECD
          pop    r21          ; 2546 915F
          ret                 ; 2547 9508
avr2548:  add    r17, r0      ; 2548 0D10
          adc    r18, r1      ; 2549 1D21
          adc    r19, r25     ; 254A 1F39
          rjmp   avr254E      ; 254B C002
avr254C:  add    r18, r0      ; 254C 0D20
          adc    r19, r1      ; 254D 1D31
avr254E:  adc    r20, r25     ; 254E 1F49
          adc    r21, r25     ; 254F 1F59
          ret                 ; 2550 9508
avr2551:  push   r21          ; 2551 935F
          rcall  avr242F      ; 2552 DEDC
          cpi    r23, 0x80    ; 2553 3870
           brne  avr2559      ; 2554 F421
          tst    r1           ; 2555 2011
avr2556:   brpl  avr2558      ; 2556 F40A
          rjmp   avr24F7      ; 2557 CF9F
avr2558:  rjmp   avr24FD      ; 2558 CFA4
avr2559:  cpi    r25, 0x80    ; 2559 3890
           brne  avr255C      ; 255A F409
avr255B:  rjmp   avr24F1      ; 255B CF95
avr255C:  eor    r0, r1       ; 255C 2401
          sec                 ; 255D 9408
          sbc    r25, r23     ; 255E 0B97
           brvc  avr2563      ; 255F F41B
           brlt  avr255B      ; 2560 F3D4
          tst    r0           ; 2561 2000
          rjmp   avr2556      ; 2562 CFF3
avr2563:  mov    r23, r25     ; 2563 2F79
          push   r17          ; 2564 931F
          push   r18          ; 2565 932F
          push   r19          ; 2566 933F
          push   r20          ; 2567 934F
          clr    r1           ; 2568 2411
          clr    r17          ; 2569 2711
          clr    r18          ; 256A 2722
          clr    r19          ; 256B 2733
          clr    r20          ; 256C 2744
          clr    r21          ; 256D 2755
          ldi    r25, 0x20    ; 256E E290
avr256F:  cp     XL, ZL       ; 256F 17AE
          cpc    XH, ZH       ; 2570 07BF
          cpc    r24, r22     ; 2571 0786
          cpc    r20, r17     ; 2572 0741
           brlo  avr257A      ; 2573 F030
          sub    XL, ZL       ; 2574 1BAE
          sbc    XH, ZH       ; 2575 0BBF
          sbc    r24, r22     ; 2576 0B86
          sbc    r20, r17     ; 2577 0B41
          sec                 ; 2578 9408
          rjmp   avr257B      ; 2579 C001
avr257A:  clc                 ; 257A 9488
avr257B:  rol    r21          ; 257B 1F55
          rol    r18          ; 257C 1F22
          rol    r19          ; 257D 1F33
          rol    r1           ; 257E 1C11
          rol    XL           ; 257F 1FAA
          rol    XH           ; 2580 1FBB
          rol    r24          ; 2581 1F88
          rol    r20          ; 2582 1F44
          dec    r25          ; 2583 959A
           brne  avr256F      ; 2584 F751
          movw   ZL r18       ; 2585 01F9
          mov    r22, r1      ; 2586 2D61
          pop    r20          ; 2587 914F
          pop    r19          ; 2588 913F
          pop    r18          ; 2589 912F
          pop    r17          ; 258A 911F
          tst    r22          ; 258B 2366
           brmi  avr2593      ; 258C F032
          lsl    r21          ; 258D 0F55
          rol    ZL           ; 258E 1FEE
          rol    ZH           ; 258F 1FFF
          rol    r22          ; 2590 1F66
          dec    r23          ; 2591 957A
           brvs  avr255B      ; 2592 F243
avr2593:  rcall  avr2413      ; 2593 DE7F
          pop    r21          ; 2594 915F
          ret                 ; 2595 9508
avr2596:  tst    r25          ; 2596 2399
           brmi  avr25AB      ; 2597 F09A
          tst    r23          ; 2598 2377
           brmi  avr25A2      ; 2599 F042
          cp     r25, r23     ; 259A 1797
           brlo  avr25A5      ; 259B F048
           brne  avr25A2      ; 259C F429
          cp     XL, ZL       ; 259D 17AE
          cpc    XH, ZH       ; 259E 07BF
          cpc    r24, r22     ; 259F 0786
           brlo  avr25A5      ; 25A0 F020
           breq  avr25A8      ; 25A1 F031
avr25A2:  clz                 ; 25A2 9498
          clc                 ; 25A3 9488
          ret                 ; 25A4 9508
avr25A5:  clz                 ; 25A5 9498
          sec                 ; 25A6 9408
          ret                 ; 25A7 9508
avr25A8:  sez                 ; 25A8 9418
          clc                 ; 25A9 9488
          ret                 ; 25AA 9508
avr25AB:  tst    r23          ; 25AB 2377
           brpl  avr25A5      ; 25AC F7C2
          cp     r25, r23     ; 25AD 1797
           brlo  avr25A2      ; 25AE F398
           brne  avr25A5      ; 25AF F7A9
          cp     ZL, XL       ; 25B0 17EA
          cpc    ZH, XH       ; 25B1 07FB
          cpc    r22, r24     ; 25B2 0768
           brlo  avr25A5      ; 25B3 F388
           breq  avr25A8      ; 25B4 F399
          rjmp   avr25A2      ; 25B5 CFEC
avr25B6:  clr    r0           ; 25B6 2400
          add    XL, r15      ; 25B7 0DAF
          adc    XH, r0       ; 25B8 1DB0
          ret                 ; 25B9 9508
avr25BA:  add    ZL, XL       ; 25BA 0FEA
          adc    ZH, XH       ; 25BB 1FFB
          adc    r22, r24     ; 25BC 1F68
          adc    r23, r25     ; 25BD 1F79
          ret                 ; 25BE 9508
avr25BF:  add    XL, ZL       ; 25BF 0FAE
          adc    XH, ZH       ; 25C0 1FBF
          adc    r24, r22     ; 25C1 1F86
          adc    r25, r23     ; 25C2 1F97
          ret                 ; 25C3 9508
avr25C4:  neg    ZH           ; 25C4 95F1
          neg    ZL           ; 25C5 95E1
          sbci   ZH, 0x00     ; 25C6 40F0
          ret                 ; 25C7 9508
avr25C8:  com    ZH           ; 25C8 95F0
          com    r22          ; 25C9 9560
          com    r23          ; 25CA 9570
          neg    ZL           ; 25CB 95E1
          sbci   ZH, 0xFF     ; 25CC 4FFF
          sbci   r22, 0xFF    ; 25CD 4F6F
          sbci   r23, 0xFF    ; 25CE 4F7F
          ret                 ; 25CF 9508
avr25D0:  lsl    ZL           ; 25D0 0FEE
          rol    ZH           ; 25D1 1FFF
          lsl    ZL           ; 25D2 0FEE
          rol    ZH           ; 25D3 1FFF
          ret                 ; 25D4 9508
avr25D5:  lsr    r23          ; 25D5 9576
          ror    r22          ; 25D6 9567
          ror    ZH           ; 25D7 95F7
          ror    ZL           ; 25D8 95E7
          ret                 ; 25D9 9508
avr25DA:  mov    ZH, ZL       ; 25DA 2FFE
          lsl    ZH           ; 25DB 0FFF
          sbc    ZH, ZH       ; 25DC 0BFF
          mov    r22, ZH      ; 25DD 2F6F
          mov    r23, ZH      ; 25DE 2F7F
          ret                 ; 25DF 9508
avr25E0:  mov    r22, ZH      ; 25E0 2F6F
          lsl    r22          ; 25E1 0F66
          sbc    r22, r22     ; 25E2 0B66
          mov    r23, r22     ; 25E3 2F76
          ret                 ; 25E4 9508
avr25E5:  mul    ZH, XL       ; 25E5 9FFA
          mov    ZH, r0       ; 25E6 2DF0
          mul    ZL, XH       ; 25E7 9FEB
          add    ZH, r0       ; 25E8 0DF0
          mul    ZL, XL       ; 25E9 9FEA
          mov    ZL, r0       ; 25EA 2DE0
          add    ZH, r1       ; 25EB 0DF1
          ret                 ; 25EC 9508
avr25ED:  mov    r22, ZL      ; 25ED 2F6E
          mul    r22, XL      ; 25EE 9F6A
          movw   ZL r0        ; 25EF 01F0
          mul    r22, XH      ; 25F0 9F6B
          add    ZH, r0       ; 25F1 0DF0
          ret                 ; 25F2 9508
avr25F3:  clr    r0           ; 25F3 2400
          clr    r1           ; 25F4 2411
          ldi    r25, 0x10    ; 25F5 E190
avr25F6:  lsl    XL           ; 25F6 0FAA
          rol    XH           ; 25F7 1FBB
          rol    r0           ; 25F8 1C00
          rol    r1           ; 25F9 1C11
          sub    r0, ZL       ; 25FA 1A0E
          sbc    r1, ZH       ; 25FB 0A1F
           brsh  avr2600      ; 25FC F418
          add    r0, ZL       ; 25FD 0E0E
          adc    r1, ZH       ; 25FE 1E1F
          rjmp   avr2601      ; 25FF C001
avr2600:  ori    XL, 0x01     ; 2600 60A1
avr2601:  dec    r25          ; 2601 959A
           brne  avr25F6      ; 2602 F799
          movw   ZL XL        ; 2603 01FD
          movw   XL r0        ; 2604 01D0
          ret                 ; 2605 9508
avr2606:  push   r19          ; 2606 933F
          push   r20          ; 2607 934F
          push   r21          ; 2608 935F
          clr    r0           ; 2609 2400
          clr    r1           ; 260A 2411
          clr    r20          ; 260B 2744
          clr    r21          ; 260C 2755
          ldi    r19, 0x20    ; 260D E230
avr260E:  lsl    XL           ; 260E 0FAA
          rol    XH           ; 260F 1FBB
          rol    r24          ; 2610 1F88
          rol    r25          ; 2611 1F99
          rol    r0           ; 2612 1C00
          rol    r1           ; 2613 1C11
          rol    r20          ; 2614 1F44
          rol    r21          ; 2615 1F55
          sub    r0, ZL       ; 2616 1A0E
          sbc    r1, ZH       ; 2617 0A1F
          sbc    r20, r22     ; 2618 0B46
          sbc    r21, r23     ; 2619 0B57
           brsh  avr2620      ; 261A F428
          add    r0, ZL       ; 261B 0E0E
          adc    r1, ZH       ; 261C 1E1F
          adc    r20, r22     ; 261D 1F46
          adc    r21, r23     ; 261E 1F57
          rjmp   avr2621      ; 261F C001
avr2620:  ori    XL, 0x01     ; 2620 60A1
avr2621:  dec    r19          ; 2621 953A
           brne  avr260E      ; 2622 F759
          movw   ZL XL        ; 2623 01FD
          movw   r22 r24      ; 2624 01BC
          movw   XL r0        ; 2625 01D0
          movw   r24 r20      ; 2626 01CA
          pop    r21          ; 2627 915F
          pop    r20          ; 2628 914F
          pop    r19          ; 2629 913F
          ret                 ; 262A 9508
avr262B:  rcall  avr25F3      ; 262B DFC7
          movw   ZL XL        ; 262C 01FD
          ret                 ; 262D 9508
avr262E:  ld     ZL, X+       ; 262E 91ED
          ld     ZH, X        ; 262F 91FC
          sbiw   XL, 0x01     ; 2630 9711
          ret                 ; 2631 9508
avr2632:  lpm    r0, Z+       ; 2632 9005
          lpm    ZH, Z        ; 2633 91F4
          mov    ZL, r0       ; 2634 2DE0
          ret                 ; 2635 9508
avr2636:  st     -Y, r23      ; 2636 937A
          st     -Y, r22      ; 2637 936A
          st     -Y, ZH       ; 2638 93FA
          st     -Y, ZL       ; 2639 93EA
          ret                 ; 263A 9508
avr263B:  st     -Y, r25      ; 263B 939A
          st     -Y, r24      ; 263C 938A
          st     -Y, XH       ; 263D 93BA
          st     -Y, XL       ; 263E 93AA
          ret                 ; 263F 9508
avr2640:  mov    r1, r24      ; 2640 2E18
          mov    r24, r22     ; 2641 2F86
          mov    r22, r1      ; 2642 2D61
          mov    r1, r25      ; 2643 2E19
          mov    r25, r23     ; 2644 2F97
          mov    r23, r1      ; 2645 2D71
          mov    r1, XH       ; 2646 2E1B
          mov    XH, ZH       ; 2647 2FBF
          mov    ZH, r1       ; 2648 2DF1
avr2649:  mov    r1, XL       ; 2649 2E1A
          mov    XL, ZL       ; 264A 2FAE
          mov    ZL, r1       ; 264B 2DE1
          ret                 ; 264C 9508
avr264D:  adiw   XL, 0x01     ; 264D 9611
          rcall  avr2651      ; 264E D002
          mov    ZH, ZL       ; 264F 2FFE
          sbiw   XL, 0x01     ; 2650 9711
avr2651:  sbic   EEARH, 1     ; 2651 99F9
          rjmp   avr2651      ; 2652 CFFE
          push   ZH           ; 2653 93FF
          in     ZH, SREG     ; 2654 B7FF
          cli                 ; 2655 94F8
          out    WDTCR, XL    ; 2656 BDA1
          out    ?0x22?, XH   ; 2657 BDB2
          sbi    EEARH, 0     ; 2658 9AF8
          in     ZL, UBRRH    ; 2659 B5E0
          out    SREG, ZH     ; 265A BFFF
          pop    ZH           ; 265B 91FF
          ret                 ; 265C 9508
avr265D:  rcall  avr2665      ; 265D D007
          adiw   XL, 0x01     ; 265E 9611
          push   ZL           ; 265F 93EF
          mov    ZL, ZH       ; 2660 2FEF
          rcall  avr2665      ; 2661 D003
          pop    ZL           ; 2662 91EF
          sbiw   XL, 0x01     ; 2663 9711
          ret                 ; 2664 9508
avr2665:  sbis   EEARH, 1     ; 2665 9BF9
          rjmp   avr2669      ; 2666 C002
          wdr                 ; 2667 95A8
          rjmp   avr2665      ; 2668 CFFC
avr2669:  in     r25, SREG    ; 2669 B79F
          cli                 ; 266A 94F8
          out    WDTCR, XL    ; 266B BDA1
          out    ?0x22?, XH   ; 266C BDB2
          sbi    EEARH, 0     ; 266D 9AF8
          in     r24, UBRRH   ; 266E B580
          cp     ZL, r24      ; 266F 17E8
           breq  avr2674      ; 2670 F019
          out    UBRRH, ZL    ; 2671 BDE0
          sbi    EEARH, 2     ; 2672 9AFA
          sbi    EEARH, 1     ; 2673 9AF9
avr2674:  out    SREG, r25    ; 2674 BF9F
          ret                 ; 2675 9508
avr2676:  clr    r0           ; 2676 2400
          cp     r0, XL       ; 2677 160A
          cpc    r0, XH       ; 2678 060B
          cpc    r0, r24      ; 2679 0608
          cpc    r0, r25      ; 267A 0609
          ret                 ; 267B 9508
avr267C:  st     -Y, r21      ; 267C 935A
          st     -Y, r20      ; 267D 934A
avr267E:  st     -Y, r19      ; 267E 933A
          st     -Y, r18      ; 267F 932A
          st     -Y, r17      ; 2680 931A
          st     -Y, r16      ; 2681 930A
          ret                 ; 2682 9508
avr2683:  ldd    r21, Y+5     ; 2683 815D
          ldd    r20, Y+4     ; 2684 814C
avr2685:  ldd    r19, Y+3     ; 2685 813B
          ldd    r18, Y+2     ; 2686 812A
          ldd    r17, Y+1     ; 2687 8119
          ld     r16, Y       ; 2688 8108
          ret                 ; 2689 9508
avr268A:  clr    r25          ; 268A 2799
avr268B:  add    XL, YL       ; 268B 0FAC
          adc    XH, YH       ; 268C 1FBD
avr268D:  lpm    r0, Z+       ; 268D 9005
          st     X+, r0       ; 268E 920D
          sbiw   r24, 0x01    ; 268F 9701
           brne  avr268D      ; 2690 F7E1
          ret                 ; 2691 9508

         .exit