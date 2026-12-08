	  ; Owoshuma Disassembler v2.01
	  ;
         .cseg               // The first command of an executable is always located at address 0000.To tell the compiler (assembler program) 
         .org	0            //  that our source code starts now and here, a special directive can be placed at the beginning, before the first code in the source is written.
                             //  As the first code word is always at address zero, this location is also called the reset vector. 

                             // Following the reset vector the next positions in the program space, addresses 0x0001, 0x0002 etc., are interrupt vectors. 
                             // These are the positions where the execution jumps to if an external or internal interrupt has been enabled and occurs. 
                             // These positions called vectors are specific for each processor type and depend on the internal hardware available. 
                             // The commands to react to such an interrupt have to be placed to the proper vector location. 
                             // If you use interrupts, the first code, at the reset vector, must be a jump command, to jump over the other vectors. 
                             // Each interrupt vector must hold a jump command to the respective interrupt service routine. 

          jmp    avr0327      ; 0000 940C 0327    //  jmp	__start	; L0327
                                                  // -----------	jump on last line
          add    r0, r8       ; 0002 0C08
          adc    r17, ZL      ; 0003 1F1E       
          add    r1, r14      ; 0004 0C1E
                              ; 0005 0008    // .word	0x0008	; pc=0x0005(0x000A)
          nop                 ; 0006 0000
          nop                 ; 0007 0000
          nop                 ; 0008 0000
          adc    r16, r19     ; 0009 1F03
          nop                 ; 000A 0000
          nop                 ; 000B 0000
          mulsu  r16, r16     ; 000C 0300
          adc    r17, ZH      ; 000D 1F1F      
          nop                 ; 000E 0000
          nop                 ; 000F 0000
          adc    r16, r19     ; 0010 1F03
          adc    r17, ZH      ; 0011 1F1F
          nop                 ; 0012 0000
          mulsu  r16, r16     ; 0013 0300
          adc    r17, ZH      ; 0014 1F1F
          adc    r17, ZH      ; 0015 1F1F
          nop                 ; 0016 0000
          adc    r16, r19     ; 0017 1F03
          adc    r17, ZH      ; 0018 1F1F
          adc    r17, ZH      ; 0019 1F1F
          mulsu  r16, r16     ; 001A 0300   //Multiply Sign. with Unsign.-This instruction performs 8-bit x 8-bit to 16-bit multiplication of signed and unsigned number.
          adc    r17, ZH      ; 001B 1F1F   //Adds two registers and the contents of the C Flag and places the result in the destination register Rd.
          adc    r17, ZH      ; 001C 1F1F   //Adds two registers and the contents of the C Flag and places the result in the destination register Rd.
          adc    r17, ZH      ; 001D 1F1F   //Adds two registers and the contents of the C Flag and places the result in the destination register Rd.
          adc    r16, r19     ; 001E 1F03   //Adds two registers and the contents of the C Flag and places the result in the destination register Rd.
          adc    r17, ZH      ; 001F 1F1F   //Adds two registers and the contents of the C Flag and places the result in the destination register Rd.
          adc    r17, ZH      ; 0020 1F1F   //Adds two registers and the contents of the C Flag and places the result in the destination register Rd.
          adc    r17, ZH      ; 0021 1F1F   //Adds two registers and the contents of the C Flag and places the result in the destination register Rd.
          cpc    r16, r2      ; 0022 0502   //compare between two registers Rd and Rr and also takes into account previous carry. None of the registers are changed.
          cpc    r0, r4       ; 0023 0404   //compare between two registers Rd and Rr and also takes into account previous carry. None of the registers are changed.
          cp     r0, r4       ; 0024 1404   //This instruction performs a compare between two registers Rd and Rr. None of the registers are changed.
                              ; 0025 0008   // .word	0x0008	; pc=0x0025(0x004A) 

          rjmp   avrFD27      ; 0026 CD00   //rjmp .-1536  ;0xfffffa4e Relative Program Addressing-Relative jump to an address within PC - 2K +1 and PC + 2K (words).

          adiw   YL, 0x2F     ; 0027 96AF   //Add Immediate to Word-Adds an immediate value (0 - 63) to a register pair and places the result in the register pair.This instruction
                                                         operates on the upper four register pairs, and is well suited for operations on the pointer registers.

          andi   r24, 0x32    ; 0028 7382
          subi   r22, 0x54    ; 0029 5564
          cpi    r20, 0x86    ; 002A 3846
          eor    r2, r14      ; 002B 242E
          sub    r17, r14     ; 002C 191E
          cpse   r1, r21      ; 002D 1215  //Compare Skip if Equal
          add    r0, r15      ; 002E 0C0F
          cpc    r0, r25      ; 002F 0609  //compare between two registers Rd and Rr and also takes into account the previous carry. 
                                                         None of the registers are changed.
                              ; 0030 0003  // .word	0x0003	; pc=0x0030(0x0060)
          eor    r17, r16     ; 0031 2710  //Exclusive OR-Performs the logical EOR between the contents of reg. Rd and reg. Rr and put the result in the destination register Rd.
          fmulsu r22, r16     ; 0032 03E8  //Fractional Multiply Sign. with Unsign.,performs 8-bit x 8-bit = 16-bit signed multiplication and shifts the result one bit left.
                              ; 0033 0064  // .word	0x0064	; pc=0x0033(0x0066)
                              ; 0034 000A  // .word	0x000A	; pc=0x0034(0x0068)
                              ; 0035 0001  // .word	0x0001	; pc=0x0035(0x006A)
          cpse   r0, r0       ; 0036 1000  //Compare Skip if Equal
          movw   r0 r0        ; 0037 0100  //Copy Register Word,makes a copy of one register pair into another register pair.
                              ; 0038 0010  // .word	0x0010	; pc=0x0038(0x0070)
                              ; 0039 0001  // .word	0x0001	; pc=0x0039(0x0072)
                              ; 003A 00C9  // .word	0x00C9	; pc=0x003A(0x0074)
          nop                 ; 003B 0000
                              ; 003C 00A0  // .word	0x00A0	; pc=0x003C(0x0078)
          andi   r16, 0xA2    ; 003D 7A02
          nop                 ; 003E 0000
          nop                 ; 003F 0000
          nop                 ; 0040 0000
          nop                 ; 0041 0000
          nop                 ; 0042 0000
          nop                 ; 0043 0000
                              ; 0044 0012  // .word	0x0012	; pc=0x0044(0x0088)
                              ; 0045 0001  // .word	0x0001	; pc=0x0045(0x008A)
                              ; 0046 0031  // .word	0x0031	; pc=0x0046(0x008C)
          nop                 ; 0047 0000
          nop                 ; 0048 0000
          nop                 ; 0049 0000
          nop                 ; 004A 0000
          nop                 ; 004B 0000
          nop                 ; 004C 0000
          nop                 ; 004D 0000
          nop                 ; 004E 0000
          nop                 ; 004F 0000
                              ; 0050 0005  // .word	0x0005	; pc=0x0050(0x00A0)
                              ; 0051 0002  // .word	0x0002	; pc=0x0051(0x00A2)
          nop                 ; 0052 0000
          nop                 ; 0053 0000
          nop                 ; 0054 0000
                              ; 0055 0008  // .word	0x0008	; pc=0x0055(0x00AA)
                              ; 0056 002C  // .word	0x002C	; pc=0x0056(0x00AC)
                              ; 0057 0005  // .word	0x0005	; pc=0x0057(0x00AE)
                              ; 0058 0008  // .word	0x0008	; pc=0x0058(0x00B0)
          and    r2, r0       ; 0059 2020      // "20 20" 
          ori    r20, 0x56    ; 005A 6546      // " F e "
          ori    r22, 0x5C    ; 005B 656C      // " l e "
          sbci   r23, 0xAA    ; 005C 4A7A      // " z J "
          ori    r22, 0xFF    ; 005D 6F6F      // " o o "
          and    r2, r0       ; 005E 2020      // "20 20"
          sbci   r21, 0x90    ; 005F 4950      // " P I "
          and    r2, r0       ; 0060 2020      // "20 20"
          nop                 ; 0061 0000
          and    r2, r0       ; 0062 2020      // "20 20"
          sbci   r18, 0x40    ; 0063 4420      // "20 D "
          sbci   r20, 0xD5    ; 0064 4D45      // " E M "
          and    r4, r15      ; 0065 204F      // " O 20"
          cpi    r23, 0x36    ; 0066 3376      // " v 3 "
          cpi    r18, 0x2E    ; 0067 322E      // " . 2 "
          tst    r3           ; 0068 2033      // " 3 20"
          and    r2, r0       ; 0069 2020      // "20 20"
          nop                 ; 006A 0000
                              ; 006B 0083   // .word	0x0083	; pc=0x006B(0x00D6)
                              ; 006C 0004   // .word	0x0004	; pc=0x006C(0x00D8)
                              ; 006D 0005   // .word	0x0005	; pc=0x006D(0x00DA)
                              ; 006E 0006   // .word	0x0006	; pc=0x006E(0x00DC)
                              ; 006F 00A3   // .word	0x00A3	; pc=0x006F(0x00DE)
                              ; 0070 0002   // .word	0x0002	; pc=0x0070(0x00E0)
          mulsu  r16, r20     ; 0071 0304
          mulsu  r17, r20     ; 0072 0314
          mulsu  r18, r20     ; 0073 0324
          mulsu  r19, r20     ; 0074 0334
          mulsu  r20, r20     ; 0075 0344
          mulsu  r21, r20     ; 0076 0354
          mulsu  r22, r20     ; 0077 0364
          mulsu  r23, r20     ; 0078 0374
          fmuls  r16, r20     ; 0079 0384
          fmuls  r17, r20     ; 007A 0394
          fmuls  r18, r20     ; 007B 03A4
          fmuls  r19, r20     ; 007C 03B4
          fmuls  r20, r20     ; 007D 03C4
          sbci   r18, 0x80    ; 007E 4820          // "20 H "
          ori    r22, 0xD1    ; 007F 6D61          // " a m "
          ori    r22, 0x49    ; 0080 6469          // " i d "
          or     r2, r0       ; 0081 2820          // "20 ( "
          sbci   r18, 0x90    ; 0082 4920          // "20 I "
          sbci   r21, 0x12    ; 0083 4152          // " R A "
          and    r4, r14      ; 0084 204E          // " N 20"
          and    r2, r9       ; 0085 2029          // " ) 20"
          tst    r0           ; 0086 2000
          sbci   r18, 0x40    ; 0087 4420          // "20 D "
          andi   r22, 0x35    ; 0088 7365          // " e s "
          ori    r22, 0x79    ; 0089 6769          // " i g "
          ori    r22, 0x5E    ; 008A 656E          // " n e "
          and    r6, r4       ; 008B 2064          // " d 20"
          andi   r20, 0x92    ; 008C 7942          // " B y "
          and    r3, r10      ; 008D 203A          // " : 20"
                              ; 008E 0020  // .word	0x0020	; pc=0x008E(0x011C)
          subi   r18, 0x20    ; 008F 5220          // "20  R"
          ori    r22, 0xD5    ; 0090 6D65          // " e m "
          ori    r22, 0x91    ; 0091 6961          // " a i "
          ori    r22, 0x9E    ; 0092 696E          // " n i "
          ori    r22, 0x7E    ; 0093 676E          // " n g "
          subi   r18, 0x50    ; 0094 5520          // "20 U "
          ori    r23, 0x53    ; 0095 6573          // " s e "
          and    r3, r10      ; 0096 203A          // " : 20"
          nop                 ; 0097 0000
          nop                 ; 0098 0000
          nop                 ; 0099 0000
          nop                 ; 009A 0000
          nop                 ; 009B 0000
          nop                 ; 009C 0000
          nop                 ; 009D 0000
          nop                 ; 009E 0000
          nop                 ; 009F 0000
          nop                 ; 00A0 0000
          nop                 ; 00A1 0000
          nop                 ; 00A2 0000
          nop                 ; 00A3 0000
          nop                 ; 00A4 0000
          nop                 ; 00A5 0000
          nop                 ; 00A6 0000
          nop                 ; 00A7 0000
          nop                 ; 00A8 0000
          nop                 ; 00A9 0000
          nop                 ; 00AA 0000
          nop                 ; 00AB 0000
          nop                 ; 00AC 0000
          nop                 ; 00AD 0000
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
                              ; 0145 0096   // .word	0x0096	; pc=0x0145(0x028A)   
          nop                 ; 0146 0000
          nop                 ; 0147 0000
          nop                 ; 0148 0000
          nop                 ; 0149 0000
          eor    r21, r3      ; 014A 2553
          and    r7, r5       ; 014B 2075
          eor    r20, r4      ; 014C 2544
          and    r7, r5       ; 014D 2075
          eor    r20, r6      ; 014E 2546
          and    r7, r5       ; 014F 2075
          eor    r21, r0      ; 0150 2550
                              ; 0151 0075   // .word	0x0075	; pc=0x0151(0x02A2)  
          eor    r21, r3      ; 0152 2553
          and    r7, r5       ; 0153 2075
          eor    r20, r4      ; 0154 2544
          sbci   r23, 0x65    ; 0155 4675
          andi   r18, 0x55    ; 0156 7525
          subi   r18, 0x00    ; 0157 5020
          andi   r18, 0x55    ; 0158 7525
          tst    r0           ; 0159 2000
          cpi    r16, 0xD0    ; 015A 3D00
          and    r2, r0       ; 015B 2020
          and    r2, r0       ; 015C 2020
          and    r2, r0       ; 015D 2020
          and    r2, r0       ; 015E 2020
          and    r2, r0       ; 015F 2020
          and    r2, r0       ; 0160 2020
          and    r2, r0       ; 0161 2020
          tst    r0           ; 0162 2000
          and    r4, r1       ; 0163 2041
          and    r2, r0       ; 0164 2020
          sbci   r18, 0x20    ; 0165 4220
          and    r2, r0       ; 0166 2020
          and    r2, r0       ; 0167 2020
          and    r4, r3       ; 0168 2043
          and    r2, r0       ; 0169 2020
                              ; 016A 0020    // .word	0x0020	; pc=0x016A(0x02D4)   
          and    r2, r0       ; 016B 2020
          and    r2, r0       ; 016C 2020        "  "
          sbci   r18, 0x40    ; 016D 4420        " D"
          ori    r22, 0xC5    ; 016E 6C65        "el"
          andi   r22, 0x91    ; 016F 7961        "ay"
                              ; 0170 003A   // .word	0x003A	; pc=0x0170(0x02E0)
          and    r2, r0       ; 0171 2020        "  "
          ori    r20, 0xF3    ; 0172 6F43        "Co"
          ori    r22, 0xC9    ; 0173 6C69        "il"
          sbci   r18, 0x50    ; 0174 4520        " E"
          andi   r23, 0x22    ; 0175 7272        "rr"
          andi   r22, 0x2F    ; 0176 726F        "or"
          and    r18, r0      ; 0177 2120        " !"
          eor    r16, r0      ; 0178 2500
          and    r7, r5       ; 0179 2075
          sbci   r18, 0x18    ; 017A 4128        "(A"
          subi   r21, 0x45    ; 017B 5455        "UT"
          or     r20, r15     ; 017C 294F        "O)"  
          eor    r16, r0      ; 017D 2500
          and    r7, r5       ; 017E 2075
          or     r18, r24     ; 017F 2B28
          andi   r18, 0x55    ; 0180 7525
                              ; 0181 0029    // .word	0x0029	; pc=0x0181(0x0302)    
          andi   r20, 0x26    ; 0182 7246        "Fr"
          andi   r22, 0x15    ; 0183 7165        "eq"
          ori    r23, 0x55    ; 0184 6575        "ue"
          ori    r22, 0x3E    ; 0185 636E        "nc"
          and    r7, r9       ; 0186 2079        "y "
          and    r2, r0       ; 0187 2020
          and    r2, r0       ; 0188 2020
                              ; 0189 0020   // .word	0x0020	; pc=0x0189(0x0312)
          andi   r21, 0x50    ; 018A 7550        "Pu"
          andi   r22, 0x3C    ; 018B 736C        "ls"
          and    r6, r5       ; 018C 2065        "e "
          ori    r21, 0x97    ; 018D 6957        "Wi"
          andi   r22, 0x44    ; 018E 7464        "dt"
          and    r6, r8       ; 018F 2068        "h "
          and    r2, r0       ; 0190 2020
                              ; 0191 0020   // .word	0x0020	; pc=0x0191(0x0322)
          ori    r20, 0x54    ; 0192 6544        "De"
          ori    r22, 0x1C    ; 0193 616C        "la"
          and    r7, r9       ; 0194 2079        "y "
          and    r2, r0       ; 0195 2020
          and    r2, r0       ; 0196 2020
          and    r2, r0       ; 0197 2020
          and    r2, r0       ; 0198 2020
                              ; 0199 0020  //  .word	0x0020	; pc=0x0199(0x0332)
          ori    r20, 0xE9    ; 019A 6E49        "In"
          ori    r23, 0x54    ; 019B 6574        "te"
          mov    r6, r23      ; 019C 2E67        "g."
          and    r5, r7       ; 019D 2057        "W "
          and    r2, r0       ; 019E 2020
          and    r2, r0       ; 019F 2020
          and    r2, r0       ; 01A0 2020
                              ; 01A1 0020   //  .word	0x0020	; pc=0x01A1(0x0342)
          andi   r20, 0x27    ; 01A2 7247        "Gr"
          andi   r22, 0x5F    ; 01A3 756F        "ou"
          ori    r22, 0x4E    ; 01A4 646E        "nd"
          and    r2, r0       ; 01A5 2020
          and    r2, r0       ; 01A6 2020
          and    r2, r0       ; 01A7 2020
          and    r2, r0       ; 01A8 2020
                              ; 01A9 0020   // .word	0x0020	; pc=0x01A9(0x0352)
          andi   r21, 0x03    ; 01AA 7053        "Sp"
          ori    r22, 0x55    ; 01AB 6565        "ee"
          and    r6, r4       ; 01AC 2064        "d "
          and    r2, r0       ; 01AD 2020
          and    r2, r0       ; 01AE 2020
          and    r2, r0       ; 01AF 2020
          and    r2, r0       ; 01B0 2020
                              ; 01B1 0020   // .word	0x0020	; pc=0x01B1(0x0362)
          andi   r20, 0x29    ; 01B2 7249        "Ir"
          ori    r22, 0xEF    ; 01B3 6E6F        "on"
          subi   r18, 0x20    ; 01B4 5220        " R"
          ori    r22, 0xA5    ; 01B5 6A65        "ej"
          ori    r22, 0x35    ; 01B6 6365        "ec"
          and    r7, r4       ; 01B7 2074        "t "
          and    r2, r0       ; 01B8 2020
                              ; 01B9 0020   // .word	0x0020	; pc=0x01B9(0x0372)
          ori    r20, 0x12    ; 01BA 6142        "Ba"
          ori    r22, 0xB3    ; 01BB 6B63        "ck"
          ori    r20, 0x9C    ; 01BC 694C        "Li"
          ori    r22, 0x87    ; 01BD 6867        "gh"
          and    r7, r4       ; 01BE 2074        "t "
          and    r2, r0       ; 01BF 2020
          and    r2, r0       ; 01C0 2020
                              ; 01C1 0020   // .word	0x0020	; pc=0x01C1(0x0382)
          ori    r20, 0xF3    ; 01C2 6F43        "Co"
          andi   r22, 0x4E    ; 01C3 746E        "nt"
          ori    r23, 0x12    ; 01C4 6172        "ra"
          andi   r23, 0x43    ; 01C5 7473        "st"
          and    r2, r0       ; 01C6 2020
          and    r2, r0       ; 01C7 2020
          and    r2, r0       ; 01C8 2020
                              ; 01C9 0020   //  .word	0x0020	; pc=0x01C9(0x0392)
          ori    r21, 0xF6    ; 01CA 6F56        "Vo"
          andi   r22, 0x5C    ; 01CB 756C        "lu"
          ori    r22, 0x5D    ; 01CC 656D        "me"
          and    r2, r0       ; 01CD 2020
          and    r2, r0       ; 01CE 2020
          and    r2, r0       ; 01CF 2020
          and    r2, r0       ; 01D0 2020
                              ; 01D1 0020   // .word	0x0020	; pc=0x01D1(0x03A2)
          ori    r21, 0xF4    ; 01D2 6F54        "To"
          ori    r22, 0x5E    ; 01D3 656E        "ne"
          and    r2, r0       ; 01D4 2020
          and    r2, r0       ; 01D5 2020
          and    r2, r0       ; 01D6 2020
          and    r2, r0       ; 01D7 2020
          and    r2, r0       ; 01D8 2020
                              ; 01D9 0020  //  .word	0x0020	; pc=0x01D9(0x03B2)
          ori    r21, 0x10    ; 01DA 6150        "Pa"
          andi   r23, 0x33    ; 01DB 7373        "ss"
          ori    r23, 0xF7    ; 01DC 6F77        "wo"
          ori    r23, 0x42    ; 01DD 6472        "rd"
          and    r2, r0       ; 01DE 2020
          and    r2, r0       ; 01DF 2020
          and    r2, r0       ; 01E0 2020
                              ; 01E1 0020   //  .word	0x0020	; pc=0x01E1(0x03C2)
          ori    r20, 0x21    ; 01E2 6241        "Ab"
          andi   r22, 0x5F    ; 01E3 756F        "ou"
          and    r7, r4       ; 01E4 2074        "t "
          and    r2, r0       ; 01E5 2020
          and    r2, r0       ; 01E6 2020
          and    r2, r0       ; 01E7 2020
          and    r2, r0       ; 01E8 2020
                              ; 01E9 0020   // .word	0x0020	; pc=0x01E9(0x03D2)
          sbci   r20, 0x6F    ; 01EA 464F        "Of"
                              ; 01EB 0046        "f "   // .word	0x0046	; pc=0x01EB(0x03D6)
          subi   r20, 0x51    ; 01EC 5541        "AU"
                              ; 01ED 0054        "T "   // .word	0x0054	; pc=0x01ED(0x03DA)
          sbci   r20, 0xEF    ; 01EE 4E4F        "On"
                              ; 01EF 0020    // .word	0x0020	; pc=0x01EF(0x03DE)
          and    r19, r12     ; 01F0 213C
                              ; 01F1 003E    // .word	0x003E	; pc=0x01F1(0x03E2)
                              ; 01F2 002B    // .word	0x002B	; pc=0x01F2(0x03E4)
          eor    r18, r11     ; 01F3 252B
                              ; 01F4 0075    // .word	0x0075	; pc=0x01F4(0x03E8)
          andi   r18, 0x55    ; 01F5 7525
                              ; 01F6 0020    // .word	0x0020	; pc=0x01F6(0x03EC)
          sbci   r18, 0xF0    ; 01F7 4F20        " O"
          ori    r22, 0x4C    ; 01F8 646C        "ld"
          subi   r18, 0x00    ; 01F9 5020        " P"
          andi   r22, 0x31    ; 01FA 7361        "as"
          andi   r23, 0x73    ; 01FB 7773        "sw"
          andi   r22, 0x2F    ; 01FC 726F        "or"
          and    r6, r4       ; 01FD 2064        "d "
                              ; 01FE 003A        ": "  // .word	0x003A	; pc=0x01FE(0x03FC)
          andi   r21, 0x27    ; 01FF 7257        "Wr"
          ori    r22, 0xEF    ; 0200 6E6F        "on"
          and    r6, r7       ; 0201 2067        "g "
          ori    r21, 0x10    ; 0202 6150        "Pa"
          andi   r23, 0x33    ; 0203 7373        "ss"
          ori    r23, 0xF7    ; 0204 6F77        "wo"
          ori    r23, 0x42    ; 0205 6472        "rd"
          and    r18, r0      ; 0206 2120        " !"
          tst    r0           ; 0207 2000
          ori    r20, 0x5E    ; 0208 654E        "Ne"
          tst    r7           ; 0209 2077        "w "
          ori    r21, 0x10    ; 020A 6150        "Pa"
          andi   r23, 0x33    ; 020B 7373        "ss"
          ori    r23, 0xF7    ; 020C 6F77        "wo"
          ori    r23, 0x42    ; 020D 6472        "rd"
          cpi    r18, 0xA0    ; 020E 3A20        " :"
          sbci   r16, 0x30    ; 020F 4300        " C"
          ori    r22, 0xEF    ; 0210 6E6F        "on"
          ori    r22, 0x96    ; 0211 6966        "fi"
          ori    r23, 0xD2    ; 0212 6D72        "rm"
          subi   r18, 0x00    ; 0213 5020        " P"
          andi   r22, 0x31    ; 0214 7361        "as"
          andi   r23, 0x73    ; 0215 7773        "sw"
          andi   r22, 0x2F    ; 0216 726F        "or"
                              ; 0217 0064        "d "    // .word	0x0064	; pc=0x0217(0x042E)
          ori    r21, 0x10    ; 0218 6150        "Pa"
          andi   r23, 0x33    ; 0219 7373        "ss"
          ori    r23, 0xF7    ; 021A 6F77        "wo"
          ori    r23, 0x42    ; 021B 6472        "rd"
          sbci   r18, 0x30    ; 021C 4320        " C"
          ori    r22, 0x18    ; 021D 6168        "ha"
          ori    r22, 0x7E    ; 021E 676E        "ng"
          ori    r22, 0x45    ; 021F 6465        "ed"
          tst    r0           ; 0220 2000
          and    r2, r0       ; 0221 2020
          and    r2, r0       ; 0222 2020
          and    r2, r0       ; 0223 2020
          and    r2, r0       ; 0224 2020
          and    r2, r0       ; 0225 2020
          and    r2, r0       ; 0226 2020
          and    r2, r0       ; 0227 2020
                              ; 0228 0020    //  .word	0x0020	; pc=0x0228(0x0450)
          and    r2, r0       ; 0229 2020
          ori    r20, 0x98    ; 022A 6948        "Hi"
          ori    r22, 0x87    ; 022B 6867        "gh"
          subi   r18, 0x00    ; 022C 5020        " P"
          andi   r22, 0x7F    ; 022D 776F        "ow"
          andi   r22, 0x25    ; 022E 7265        "er"
          and    r18, r0      ; 022F 2120        " !"
          tst    r0           ; 0230 2000
          and    r2, r0       ; 0231 2020
          andi   r21, 0x20    ; 0232 7250        "Pr"
          andi   r22, 0x35    ; 0233 7365        "es"
          and    r7, r3       ; 0234 2073        "s "
          sbci   r20, 0xBF    ; 0235 4B4F        "OK"
          and    r18, r0      ; 0236 2120        " !"
          tst    r0           ; 0237 2000
          and    r2, r0       ; 0238 2020
          sbci   r18, 0x40    ; 0239 4420        " D"
          sbci   r20, 0xD5    ; 023A 4D45        "EM"
          and    r4, r15      ; 023B 204F        "o "
          and    r18, r1      ; 023C 2121        "!!"
                              ; 023D 0021        "! "    // .word	0x0021	; pc=0x023D(0x047A)
          and    r2, r0       ; 023E 2020
          and    r2, r0       ; 023F 2020
          and    r2, r0       ; 0240 2020
          cpi    r18, 0xF0    ; 0241 3F20        " ?"
          sbci   r16, 0x20    ; 0242 4200        " B"
          ori    r22, 0xC1    ; 0243 6C61        "al"
          ori    r22, 0xE1    ; 0244 6E61        "an"
          ori    r22, 0x93    ; 0245 6963        "ci"
          ori    r22, 0x7E    ; 0246 676E        "ng"
          and    r2, r0       ; 0247 2020
          sbci   r16, 0x90    ; 0248 4900        " I"
          cpi    r20, 0xA4    ; 0249 3A44        "D:"
          and    r2, r0       ; 024A 2020
          and    r2, r0       ; 024B 2020
          and    r2, r0       ; 024C 2020
          and    r2, r0       ; 024D 2020
          and    r2, r0       ; 024E 2020
          and    r2, r0       ; 024F 2020
                              ; 0250 0020  // .word	0x0020	; pc=0x0250(0x04A0)
          and    r2, r0       ; 0251 2020
          and    r2, r0       ; 0252 2020
          sbci   r20, 0x56    ; 0253 4546        "FE" 
                              ; 0254 003A        ": "  // .word	0x003A	; pc=0x0254(0x04A8)
          sbci   r20, 0xFE    ; 0255 4F4E        "NO"
          mov    r20, r14     ; 0256 2D4E        "N-"
          sbci   r20, 0x56    ; 0257 4546        "FE"
                              ; 0258 003A        ": "  // .word	0x003A	; pc=0x0258(0x04B0)
          sbci   r18, 0x60    ; 0259 4620        " F"
          subi   r20, 0x25    ; 025A 5245        "ER"
          sbci   r21, 0xF2    ; 025B 4F52        "RO"
                              ; 025C 003A        ": "  // .word	0x003A	; pc=0x025C(0x04B8)
          ori    r18, 0x35    ; 025D 6325
          andi   r18, 0x55    ; 025E 7525
          sbrs   r16, 0       ; 025F FF00
          subi   r16, 0xF0    ; 0260 5F00
          and    r2, r0       ; 0261 2020        // ; pc=0x261(0x4C2)
          and    r2, r0       ; 0262 2020
          and    r2, r0       ; 0263 2020
          and    r2, r0       ; 0264 2020
          and    r2, r0       ; 0265 2020
          and    r16, r0      ; 0266 2100
          and    r2, r0       ; 0267 2020
          and    r2, r0       ; 0268 2020
          and    r2, r0       ; 0269 2020
          eor    r18, r13     ; 026A 252D
                              ; 026B 0075     //  .word	0x0075	; pc=0x026B(0x04D6)
          and    r2, r1       ; 026C 2021
          and    r2, r0       ; 026D 2020
          and    r2, r0       ; 026E 2020
          and    r2, r0       ; 026F 2020
          and    r2, r0       ; 0270 2020
                              ; 0271 0020    // .word	0x0020	; pc=0x0271(0x04E2)
          and    r2, r0       ; 0272 2020
          ori    r21, 0x53    ; 0273 6553        "Se"
          andi   r22, 0x3E    ; 0274 736E        "ns"
          andi   r22, 0x49    ; 0275 7469        "it"
          andi   r22, 0x69    ; 0276 7669        "iv"
          andi   r22, 0x49    ; 0277 7469        "it"
          cpi    r23, 0xA9    ; 0278 3A79        "y:"
          sbci   r16, 0x30    ; 0279 4300        " C"
          ori    r22, 0x9F    ; 027A 696F        "oi"
          and    r6, r12      ; 027B 206C        "l "
          andi   r20, 0x25    ; 027C 7245        "Er"
          ori    r23, 0xF2    ; 027D 6F72        "ro"
          and    r7, r2       ; 027E 2072        "r "
          sbci   r16, 0xC0    ; 027F 4C00        " L"
          andi   r22, 0x7F    ; 0280 776F        "ow"
          sbci   r18, 0x20    ; 0281 4220        " B"
          andi   r22, 0x41    ; 0282 7461        "at"
          ori    r23, 0x54    ; 0283 6574        "te"
          andi   r23, 0x92    ; 0284 7972        "ry"
          eor    r16, r0      ; 0285 2500
          mov    r7, r21      ; 0286 2E75
          andi   r18, 0x55    ; 0287 7525
          nop                 ; 0288 0000
          rjmp   avr030A      ; 0289 C080
          nop                 ; 028A 0000
          nop                 ; 028B 0000
                              ; 028C 0001    // .word	0x0001	; pc=0x028C(0x0518)
          nop                 ; 028D 0000
          sbci   r18, 0xED    ; 028E 4E2D
          sbci   r20, 0xE1    ; 028F 4E41
          sbci   r16, 0x90    ; 0290 4900
          sbci   r20, 0x6E    ; 0291 464E
          nop                 ; 0292 0000
                              ; 0293 0006   // .word	0x0006	; pc=0x0293(0x0526)
                              ; 0294 0004   // .word	0x0004	; pc=0x0294(0x0528)
                              ; 0295 0074   // .word	0x0074	; pc=0x0295(0x052A)
                              ; 0296 0002   // .word	0x0002	; pc=0x0296(0x052C)
          cpc    r20, r11     ; 0297 054B
                              ; 0298 007A   // .word	0x007A	; pc=0x0298(0x0530)
                              ; 0299 0002   // .word	0x0002	; pc=0x0299(0x0532)
          cpc    r1, r25      ; 029A 0619
                              ; 029B 007C   // .word	0x007C	; pc=0x029B(0x0536)
                              ; 029C 0001   // .word	0x0001	; pc=0x029C(0x0538)
          cpc    r1, ZL       ; 029D 061E
                              ; 029E 007E
                              ; 029F 0001
          cpc    r1, ZH       ; 02A0 061F
                              ; 02A1 0080
                              ; 02A2 0001
          cpc    r2, r16      ; 02A3 0620
                              ; 02A4 0082
                              ; 02A5 0001
          cpc    r2, r17      ; 02A6 0621
                              ; 02A7 0084
                              ; 02A8 0001
          cpc    r2, r18      ; 02A9 0622
                              ; 02AA 0086
                              ; 02AB 0001
          cpc    r2, r19      ; 02AC 0623
                              ; 02AD 0088
                              ; 02AE 0001
          cpc    r2, r20      ; 02AF 0624
                              ; 02B0 008A
                              ; 02B1 0001
          cpc    r2, r21      ; 02B2 0625
                              ; 02B3 008C
                              ; 02B4 0001
          cpc    r2, r23      ; 02B5 0627
                              ; 02B6 008E
                              ; 02B7 0010
          cpc    r2, YL       ; 02B8 062C
                              ; 02B9 0090
                              ; 02BA 0001
          cpc    r3, YL       ; 02BB 063C
                              ; 02BC 00A0
                              ; 02BD 0001
          cpc    r3, YH       ; 02BE 063D
                              ; 02BF 00A2
                              ; 02C0 0001
          cpc    r3, ZL       ; 02C1 063E
                              ; 02C2 00A4
                              ; 02C3 0001
          cpc    r3, ZH       ; 02C4 063F
                              ; 02C5 00A6
                              ; 02C6 0001
          cpc    r4, r16      ; 02C7 0640
                              ; 02C8 00A8
                              ; 02C9 0001
          cpc    r5, r18      ; 02CA 0652
                              ; 02CB 00AA
                              ; 02CC 0001
          cpc    r5, r19      ; 02CD 0653
                              ; 02CE 00AC
                              ; 02CF 0001
          cpc    r5, r20      ; 02D0 0654
                              ; 02D1 00AE
                              ; 02D2 0001
          cpc    r5, r21      ; 02D3 0655
                              ; 02D4 00B0
                              ; 02D5 0011
          cpc    r5, r22      ; 02D6 0656
                              ; 02D7 00B2
                              ; 02D8 0011
          cpc    r6, r23      ; 02D9 0667
                              ; 02DA 00C4
                              ; 02DB 0002
          cpc    r0, r0       ; 02DC 0400
          muls   XH, r19      ; 02DD 02B3
                              ; 02DE 0002
          cpc    r0, r2       ; 02DF 0402
          muls   XH, r19      ; 02E0 02B3
                              ; 02E1 0011
          cpc    r0, r4       ; 02E2 0404
          cpc    r9, r1       ; 02E3 0491
                              ; 02E4 0002
          cpc    r1, r5       ; 02E5 0415
          muls   XH, r19      ; 02E6 02B3
                              ; 02E7 0008
          cpc    r1, r7       ; 02E8 0417
          cpc    r10, r2      ; 02E9 04A2
                              ; 02EA 0008
          cpc    r1, r15      ; 02EB 041F
          cpc    r10, r10     ; 02EC 04AA
                              ; 02ED 0008
          cpc    r2, r7       ; 02EE 0427
          cpc    r11, r2      ; 02EF 04B2
                              ; 02F0 0002
          cpc    r2, r15      ; 02F1 042F
          muls   XH, r19      ; 02F2 02B3
                              ; 02F3 0002
          cpc    r3, r1       ; 02F4 0431
          cpc    r11, r15     ; 02F5 04BF
                              ; 02F6 0002
          cpc    r3, r3       ; 02F7 0433
          muls   XH, r19      ; 02F8 02B3
                              ; 02F9 0003
          cpc    r3, r5       ; 02FA 0435
          muls   YL, r18      ; 02FB 02C2
                              ; 02FC 0002
          cpc    r3, r8       ; 02FD 0438
          muls   XH, r19      ; 02FE 02B3
                              ; 02FF 000C
          cpc    r3, r10      ; 0300 043A
          cpc    r12, r1      ; 0301 04C1
                              ; 0302 0003
          cpc    r4, r6       ; 0303 0446
          muls   YL, r18      ; 0304 02C2
                              ; 0305 0002
          cpc    r4, r9       ; 0306 0449
          muls   XH, r19      ; 0307 02B3
                              ; 0308 000C
          cpc    r4, r11      ; 0309 044B

avr030A:  cpc    r13, r8      ; 030A 04D8
                              ; 030B 000C
          cpc    r5, r7       ; 030C 0457
          cpc    r13, r8      ; 030D 04D8
                              ; 030E 0002
          cpc    r6, r3       ; 030F 0463
          muls   XH, r19      ; 0310 02B3
                              ; 0311 0002
          cpc    r6, r5       ; 0312 0465
          muls   XH, r19      ; 0313 02B3
                              ; 0314 0002
          cpc    r6, r7       ; 0315 0467
          muls   XH, r19      ; 0316 02B3
                              ; 0317 0002
          cpc    r6, r9       ; 0318 0469
          muls   XH, r19      ; 0319 02B3
                              ; 031A 0002
          cpc    r6, r11      ; 031B 046B
          muls   XH, r19      ; 031C 02B3
                              ; 031D 0002
          cpc    r6, r13      ; 031E 046D
          muls   XH, r19      ; 031F 02B3
                              ; 0320 0004
          cpc    r7, r24      ; 0321 0678
          cpc    r17, r2      ; 0322 0512
                              ; 0323 0004
          cpc    r7, ZH       ; 0324 067F
          cpc    r17, r8      ; 0325 0518
          nop                 ; 0326 0000


__start::
; L0327:

avr0327:  cli                 ; 0327 94F8       // Clear Global Interrupt Flag, No interrupt will be executed after the CLI
          clr    ZL           ; 0328 27EE       // Clears a register.
          ********************************************************************************************************************************
          out    EEARH, ZL    ; 0329 BBEF       (out p1F,r30)  ** Set up the address (ZL) to address register
                                                // EEARH-Store Register to I/O Location.EEARH (2 (Bits 0 to 1))) Address high order bits
                                                //EEAR = Address reg. Contains EEPROM address to which data is read/written
          ********************************************************************************************************************************
 
          ldi    ZH, 0x01     ; 032A E0F1       (ldi r31,k01) // Loads an 8 bit constant directly to register 16 to 31
          out    MCUCR, ZH    ; 032B BFF5       // Store Register to I/O Location
          out    MCUCR, ZL    ; 032C BFE5       // Store Register to I/O Location
          ldi    ZH, 0x18     ; 032D E1F8       // Loads an 8 bit constant directly to register 16 to 31
          wdr                 ; 032E 95A8       // Watchdog Reset
          in     XL, MCUCSR   ; 032F B7A4       // Load an I/O Location to Register
          andi   XL, 0xF7     ; 0330 7FA7       // logical AND between the contents of register Rd and a constant
          out    MCUCSR, XL   ; 0331 BFA4       // Store Register to I/O Location
          sts    0x0060, ZH   ; 0332 93F0 0060  // Store Direct to Data Space
          sts    0x0060, ZL   ; 0334 93E0 0060  // Store Direct to Data Space
          ldi    ZL, 0x26     ; 0336 E2E6       // Loads an 8 bit constant directly to register 16 to 31
          ldi    ZH, 0x05     ; 0337 E0F5       // Loads an 8 bit constant directly to register 16 to 31

avr0338:  lpm    r24, Z+      ; 0338 9185       // Loads one byte pointed to by the Z-register into the destination register Rd
          lpm    r25, Z+      ; 0339 9195       // Loads one byte pointed to by the Z-register into the destination register Rd
          sbiw   r24, 0x00    ; 033A 9700       // Subtracts an immediate value (0-63) from a reg. pair and places result in the register pair.
          breq   avr0348      ; 033B F061       // Branch if Equal
	  // breq L0348 branch on last line

          lpm    XL, Z+       ; 033C 91A5       // Loads one byte pointed to by the Z-register into the destination register Rd
          lpm    XH, Z+       ; 033D 91B5       // Loads one byte pointed to by the Z-register into the destination register Rd
          lpm    r0, Z+       ; 033E 9005       // Loads one byte pointed to by the Z-register into the destination register Rd
          lpm    r1, Z+       ; 033F 9015       // Loads one byte pointed to by the Z-register into the destination register Rd
          movw   r22 ZL       ; 0340 01BF       // Copy Register Word, makes a copy of one register pair into another register pair
          movw   ZL r0        ; 0341 01F0       // Copy Register Word, makes a copy of one register pair into another register pair

avr0342:  lpm    r0, Z+       ; 0342 9005       // Loads one byte pointed to by the Z-register into the destination register Rd
          st     X+, r0       ; 0343 920D       // Stores one byte indirect from a register to data space
          sbiw   r24, 0x01    ; 0344 9701       // Subtracts an immediate value (0-63) from a reg. pair and places result in the register pair.
           brne  avr0342      ; 0345 F7E1       // Branch if Not Equal
          movw   ZL r22       ; 0346 01FB       // Copy Register Word, makes a copy of one register pair into another register pair
          rjmp   avr0338      ; 0347 CFF0       // Relative jump to an address within PC - 2K +1 and PC + 2K (words).

avr0348:  ldi    ZL, 0xFF     ; 0348 EFEF       // Loads an 8 bit constant directly to register 16 to 31
          out    SPL, ZL      ; 0349 BFED       // Store Register to I/O Location
          ldi    ZL, 0x08     ; 034A E0E8       // Loads an 8 bit constant directly to register 16 to 31
          out    SPH, ZL      ; 034B BFEE       // Store Register to I/O Location
          ldi    YL, 0x00     ; 034C E0C0       // Loads an 8 bit constant directly to register 16 to 31
          ldi    YH, 0x04     ; 034D E0D4       // Loads an 8 bit constant directly to register 16 to 31
          jmp    avr1011      ; 034E 940C 1011  // Jump to an address within the entire 4M (words) Program memory

avr0350:  st     -Y, XH       ; 0350 93BA       // Stores one byte indirect from a register to data space
          st     -Y, XL       ; 0351 93AA       // Stores one byte indirect from a register to data space
          ld     ZL, Y        ; 0352 81E8
          ldd    ZH, Y+1      ; 0353 81F9
          sbiw   ZL, 0x06     ; 0354 9736
          st     Y, ZL        ; 0355 83E8
          std    Y+1, ZH      ; 0356 83F9
          nop                 ; 0357 0000
          ldi    r24, 0x04    ; 0358 E084
          ldi    r25, 0x00    ; 0359 E090

avr035A:  sbiw   r24, 0x01    ; 035A 9701
           brne  avr035A      ; 035B F7F1
          ld     ZL, Y        ; 035C 81E8
          andi   ZL, 0x01     ; 035D 70E1
           breq  avr0363      ; 035E F021
          ldi    r24, 0x05    ; 035F E085
          ldi    r25, 0x00    ; 0360 E090

avr0361:  sbiw   r24, 0x01    ; 0361 9701
           brne  avr0361      ; 0362 F7F1

avr0363:  ld     ZL, Y        ; 0363 81E8
          andi   ZL, 0x02     ; 0364 70E2
           breq  avr036A      ; 0365 F021
          ldi    r24, 0x0A    ; 0366 E08A
          ldi    r25, 0x00    ; 0367 E090

avr0368:  sbiw   r24, 0x01    ; 0368 9701
           brne  avr0368      ; 0369 F7F1

avr036A:  ld     ZL, Y        ; 036A 81E8
          andi   ZL, 0x04     ; 036B 70E4       //0x04
           breq  avr0371      ; 036C F021
          ldi    r24, 0x14    ; 036D E184
          ldi    r25, 0x00    ; 036E E090

avr036F:  sbiw   r24, 0x01    ; 036F 9701
           brne  avr036F      ; 0370 F7F1

avr0371:  ld     ZL, Y        ; 0371 81E8
          andi   ZL, 0x08     ; 0372 70E8
           breq  avr0378      ; 0373 F021
          ldi    r24, 0x28    ; 0374 E288
          ldi    r25, 0x00    ; 0375 E090

avr0376:  sbiw   r24, 0x01    ; 0376 9701
           brne  avr0376      ; 0377 F7F1

avr0378:  ld     ZL, Y        ; 0378 81E8
          andi   ZL, 0x10     ; 0379 71E0
           breq  avr037F      ; 037A F021
          ldi    r24, 0x50    ; 037B E580
          ldi    r25, 0x00    ; 037C E090

avr037D:  sbiw   r24, 0x01    ; 037D 9701
           brne  avr037D      ; 037E F7F1

avr037F:  ld     ZL, Y        ; 037F 81E8
          andi   ZL, 0x20     ; 0380 72E0
           breq  avr0386      ; 0381 F021
          ldi    r24, 0xA0    ; 0382 EA80
          ldi    r25, 0x00    ; 0383 E090

avr0384:  sbiw   r24, 0x01    ; 0384 9701
           brne  avr0384      ; 0385 F7F1

avr0386:  ld     ZL, Y        ; 0386 81E8
          andi   ZL, 0x40     ; 0387 74E0
           breq  avr038D      ; 0388 F021
          ldi    r24, 0x40    ; 0389 E480
          ldi    r25, 0x01    ; 038A E091

avr038B:  sbiw   r24, 0x01    ; 038B 9701
           brne  avr038B      ; 038C F7F1

avr038D:  ld     ZL, Y        ; 038D 81E8
          andi   ZL, 0x80     ; 038E 78E0
           breq  avr0394      ; 038F F021
          ldi    r24, 0x80    ; 0390 E880
          ldi    r25, 0x02    ; 0391 E092

avr0392:  sbiw   r24, 0x01    ; 0392 9701
           brne  avr0392      ; 0393 F7F1

avr0394:  ldd    ZL, Y+1      ; 0394 81E9
          andi   ZL, 0x01     ; 0395 70E1
           breq  avr039B      ; 0396 F021
          ldi    r24, 0x00    ; 0397 E080
          ldi    r25, 0x05    ; 0398 E095

avr0399:  sbiw   r24, 0x01    ; 0399 9701
           brne  avr0399      ; 039A F7F1

avr039B:  ldd    ZL, Y+1      ; 039B 81E9
          andi   ZL, 0x02     ; 039C 70E2
           breq  avr03A2      ; 039D F021
          ldi    r24, 0x00    ; 039E E080
          ldi    r25, 0x0A    ; 039F E09A
avr03A0:  sbiw   r24, 0x01    ; 03A0 9701
           brne  avr03A0      ; 03A1 F7F1
avr03A2:  ldd    ZL, Y+1      ; 03A2 81E9
          andi   ZL, 0x04     ; 03A3 70E4  // 0x04
           breq  avr03A9      ; 03A4 F021
          ldi    r24, 0x00    ; 03A5 E080
          ldi    r25, 0x14    ; 03A6 E194
avr03A7:  sbiw   r24, 0x01    ; 03A7 9701
           brne  avr03A7      ; 03A8 F7F1
avr03A9:  ldd    ZL, Y+1      ; 03A9 81E9
          andi   ZL, 0x08     ; 03AA 70E8
           breq  avr03B0      ; 03AB F021
          ldi    r24, 0x00    ; 03AC E080
          ldi    r25, 0x28    ; 03AD E298
avr03AE:  sbiw   r24, 0x01    ; 03AE 9701
           brne  avr03AE      ; 03AF F7F1
avr03B0:  ldd    ZL, Y+1      ; 03B0 81E9
          andi   ZL, 0x10     ; 03B1 71E0
           breq  avr03B7      ; 03B2 F021
          ldi    r24, 0x00    ; 03B3 E080
          ldi    r25, 0x50    ; 03B4 E590
avr03B5:  sbiw   r24, 0x01    ; 03B5 9701
           brne  avr03B5      ; 03B6 F7F1
avr03B7:  ldd    ZL, Y+1      ; 03B7 81E9
          andi   ZL, 0x20     ; 03B8 72E0
           breq  avr03BE      ; 03B9 F021
          ldi    r24, 0x00    ; 03BA E080
          ldi    r25, 0xA0    ; 03BB EA90
avr03BC:  sbiw   r24, 0x01    ; 03BC 9701
           brne  avr03BC      ; 03BD F7F1
avr03BE:  ldd    ZL, Y+1      ; 03BE 81E9
          andi   ZL, 0x40     ; 03BF 74E0
           breq  avr03C9      ; 03C0 F041
          ldi    r24, 0x00    ; 03C1 E080
          ldi    r25, 0xA0    ; 03C2 EA90
avr03C3:  sbiw   r24, 0x01    ; 03C3 9701
           brne  avr03C3      ; 03C4 F7F1
          ldi    r24, 0x00    ; 03C5 E080
          ldi    r25, 0xA0    ; 03C6 EA90
avr03C7:  sbiw   r24, 0x01    ; 03C7 9701
           brne  avr03C7      ; 03C8 F7F1
avr03C9:  adiw   YL, 0x02     ; 03C9 9622
          ret                 ; 03CA 9508
************************************************ Return from Subroutine
avr03CB:  ldi    ZL, 0x00     ; 03CB E0E0
          st     -Y, ZL       ; 03CC 93EA
          ldi    XL, 0x00     ; 03CD E0A0
          call   avr229C      ; 03CE 940E 229C
          lds    ZL, 0x0622   ; 03D0 91E0 0622
          cpi    ZL, 0x00     ; 03D2 30E0
           breq  avr03D5      ; 03D3 F009
          rjmp   avr0421      ; 03D4 C04C
avr03D5:  lds    XL, 0x0623   ; 03D5 91A0 0623
          cpi    XL, 0x0A     ; 03D7 30AA
           brlo  avr03E2      ; 03D8 F048
          lds    XL, 0x063F   ; 03D9 91A0 063F
          cpi    XL, 0x0A     ; 03DB 30AA
           brlt  avr03E2      ; 03DC F02C
          ldi    ZL, 0x64     ; 03DD E6E4
          ldi    ZH, 0x00     ; 03DE E0F0
          cp     r4, ZL       ; 03DF 164E
          cpc    r5, ZH       ; 03E0 065F
           brsh  avr03E9      ; 03E1 F438
avr03E2:  ldi    ZL, 0x41     ; 03E2 E4E1
          ldi    ZH, 0x06     ; 03E3 E0F6
          st     -Y, ZH       ; 03E4 93FA
          st     -Y, ZL       ; 03E5 93EA
          ldi    ZL, 0x94     ; 03E6 E9E4
          ldi    ZH, 0x02     ; 03E7 E0F2
          rjmp   avr03EF      ; 03E8 C006
avr03E9:  ldi    ZL, 0x41     ; 03E9 E4E1
          ldi    ZH, 0x06     ; 03EA E0F6
          st     -Y, ZH       ; 03EB 93FA
          st     -Y, ZL       ; 03EC 93EA
          ldi    ZL, 0xA4     ; 03ED EAE4
          ldi    ZH, 0x02     ; 03EE E0F2
avr03EF:  st     -Y, ZH       ; 03EF 93FA
          st     -Y, ZL       ; 03F0 93EA
          lds    ZL, 0x0623   ; 03F1 91E0 0623
          clr    ZH           ; 03F3 27FF
          clr    r22          ; 03F4 2766
          clr    r23          ; 03F5 2777
          call   avr27B5      ; 03F6 940E 27B5
          lds    ZL, 0x063F   ; 03F8 91E0 063F
          call   avr2759      ; 03FA 940E 2759
          call   avr27B5      ; 03FC 940E 27B5
          movw   ZL r4        ; 03FE 01F2
          clr    r22          ; 03FF 2766
          clr    r23          ; 0400 2777
          call   avr27B5      ; 0401 940E 27B5
          movw   ZL r8        ; 0403 01F4
          clr    r22          ; 0404 2766
          clr    r23          ; 0405 2777
          call   avr27B5      ; 0406 940E 27B5
          ldi    r24, 0x10    ; 0408 E180
          call   avr248B      ; 0409 940E 248B
          adiw   YL, 0x14     ; 040B 9664
          ldi    XL, 0x41     ; 040C E4A1
          ldi    XH, 0x06     ; 040D E0B6
          call   avr22E1      ; 040E 940E 22E1
          lds    ZL, 0x064F   ; 0410 91E0 064F
          cpi    ZL, 0x00     ; 0412 30E0
           brne  avr0418      ; 0413 F421
          ldi    XL, 0x00     ; 0414 E0A0
          ldi    XH, 0x04     ; 0415 E0B4  //  0x04
          call   avr22E1      ; 0416 940E 22E1
avr0418:  lds    ZL, 0x0650   ; 0418 91E0 0650
          cpi    ZL, 0x00     ; 041A 30E0
           brne  avr0420      ; 041B F421
          ldi    XL, 0x02     ; 041C E0A2
          ldi    XH, 0x04     ; 041D E0B4  // 0x04
          call   avr22E1      ; 041E 940E 22E1
avr0420:  rjmp   avr042F      ; 0420 C00E
avr0421:  lds    XL, 0x0622   ; 0421 91A0 0622
          cpi    XL, 0x01     ; 0423 30A1
           brne  avr042B      ; 0424 F431
          ldi    XL, 0x00     ; 0425 E0A0
          call   avr22C1      ; 0426 940E 22C1
          ldi    XL, 0xB5     ; 0428 EBA5
          ldi    XH, 0x02     ; 0429 E0B2
          rjmp   avr042D      ; 042A C002
avr042B:  ldi    XL, 0xC5     ; 042B ECA5
          ldi    XH, 0x02     ; 042C E0B2
avr042D:  call   avr22F0      ; 042D 940E 22F0
avr042F:  ret                 ; 042F 9508
************************************************ Return from Subroutine
avr0430:  ldi    ZL, 0x40     ; 0430 E4E0
          sts    0x007C, ZL   ; 0431 93E0 007C
          lds    ZL, 0x063D   ; 0433 91E0 063D
          cpi    ZL, 0x00     ; 0435 30E0
           breq  avr043D      ; 0436 F031
          ldi    ZL, 0x00     ; 0437 E0E0
          sts    0x00B0, ZL   ; 0438 93E0 00B0
          sts    0x00B1, ZL   ; 043A 93E0 00B1
          rjmp   avr0446      ; 043C C009
avr043D:  lds    ZL, 0x063C   ; 043D 91E0 063C
          cpi    ZL, 0x00     ; 043F 30E0
           breq  avr0446      ; 0440 F029
          ldi    XL, 0x0E     ; 0441 E0AE
          muls   ZL, XL       ; 0442 02EA
          movw   ZL r0        ; 0443 01F0
          subi   ZL, 0x8E     ; 0444 58EE
          out    ?0x27?, ZL   ; 0445 BDE7
avr0446:  call   avr22AD      ; 0446 940E 22AD
          ldi    XL, 0xD6     ; 0448 EDA6
          ldi    XH, 0x02     ; 0449 E0B2
          call   avr22F0      ; 044A 940E 22F0
          ldi    ZL, 0x01     ; 044C E0E1
          ldi    ZH, 0x70     ; 044D E7F0
          movw   r2 ZL        ; 044E 011F
avr044F:  ldi    ZL, 0xFD     ; 044F EFED
          ldi    ZH, 0x7F     ; 0450 E7FF
          cp     ZL, r2       ; 0451 15E2
          cpc    ZH, r3       ; 0452 05F3
           brlo  avr045B      ; 0453 F038
          movw   ZL r2        ; 0454 01F1
          lpm    XL, Z        ; 0455 91A4
          cpi    XL, 0xFF     ; 0456 3FAF
           brne  avr045B      ; 0457 F419
          adiw   ZL, 0x01     ; 0458 9631
          movw   r2 ZL        ; 0459 011F
          rjmp   avr044F      ; 045A CFF4
avr045B:  ldi    ZL, 0xFE     ; 045B EFEE
          ldi    ZH, 0x7F     ; 045C E7FF
          cp     r2, ZL       ; 045D 162E
          cpc    r3, ZH       ; 045E 063F
           brsh  avr0466      ; 045F F430
          ldi    ZL, 0x60     ; 0460 E6E0
          ldi    ZH, 0x09     ; 0461 E0F9
          sts    0x0549, ZL   ; 0462 93E0 0549
          sts    0x054A, ZH   ; 0464 93F0 054A
avr0466:  clr    r2           ; 0466 2422
          clr    r3           ; 0467 2433
          ldi    ZL, 0x01     ; 0468 E0E1
          sts    0x061B, ZL   ; 0469 93E0 061B
avr046B:  lds    XL, 0x061B   ; 046B 91A0 061B
          cpi    XL, 0x11     ; 046D 31A1
           brsh  avr048A      ; 046E F4D8
          lds    ZL, 0x061B   ; 046F 91E0 061B
          ldi    ZH, 0x00     ; 0471 E0F0
          movw   r0 ZL        ; 0472 010F
          subi   ZL, 0xAA     ; 0473 5AEA
          sbci   ZH, 0xF9     ; 0474 4FF9
          ld     XL, Z        ; 0475 81A0
          ldi    XH, 0x00     ; 0476 E0B0
          sbrc   XL, 7        ; 0477 FDA7
          ldi    XH, 0xFF     ; 0478 EFBF
          movw   ZL r0        ; 0479 01F0
          subi   ZL, 0x99     ; 047A 59E9
          sbci   ZH, 0xF9     ; 047B 4FF9
          ld     ZL, Z        ; 047C 81E0
          ldi    ZH, 0x00     ; 047D E0F0
          sbrc   ZL, 7        ; 047E FDE7
          ldi    ZH, 0xFF     ; 047F EFFF
          add    ZL, XL       ; 0480 0FEA
          adc    ZH, XH       ; 0481 1FFB
          add    r2, ZL       ; 0482 0E2E
          adc    r3, ZH       ; 0483 1E3F
          lds    ZL, 0x061B   ; 0484 91E0 061B
          subi   ZL, 0xFF     ; 0486 5FEF
          sts    0x061B, ZL   ; 0487 93E0 061B
          rjmp   avr046B      ; 0489 CFE1
avr048A:  movw   ZL r2        ; 048A 01F1
          call   avr274F      ; 048B 940E 274F
          cpi    ZL, 0xE0     ; 048D 3EE0
          ldi    XL, 0x1D     ; 048E E1AD
          cpc    ZH, XL       ; 048F 07FA
           breq  avr0492      ; 0490 F009
          ret                 ; 0491 9508
************************************************ Return from Subroutine
avr0492:  lds    XL, 0x0549   ; 0492 91A0 0549
          lds    XH, 0x054A   ; 0494 91B0 054A
          cpi    XL, 0x0F     ; 0496 30AF
          ldi    ZL, 0x09     ; 0497 E0E9
          cpc    XH, ZL       ; 0498 07BE
           brsh  avr04AC      ; 0499 F490
          adiw   XL, 0x31     ; 049A 96D1
          cpi    XL, 0x10     ; 049B 31A0
          ldi    ZL, 0x08     ; 049C E0E8
          cpc    XH, ZL       ; 049D 07BE
           brlo  avr04AC      ; 049E F068
          lds    XL, 0x0549   ; 049F 91A0 0549
          lds    XH, 0x054A   ; 04A1 91B0 054A
          ldi    ZL, 0x02     ; 04A3 E0E2
          call   avr276C      ; 04A4 940E 276C
          subi   ZL, 0xA0     ; 04A6 5AE0
          sbci   ZH, 0x0F     ; 04A7 40FF
          cpi    ZL, 0x77     ; 04A8 37E7
          ldi    XL, 0x02     ; 04A9 E0A2
          cpc    ZH, XL       ; 04AA 07FA
           brlo  avr04AD      ; 04AB F008
avr04AC:  ret                 ; 04AC 9508
************************************************ Return from Subroutine
avr04AD:  lds    XL, 0x054B   ; 04AD 91A0 054B
          lds    XH, 0x054C   ; 04AF 91B0 054C
          cpi    XL, 0x3B     ; 04B1 33AB
          ldi    ZL, 0x75     ; 04B2 E7E5
          cpc    XH, ZL       ; 04B3 07BE
           brlo  avr04B9      ; 04B4 F020
          lds    XL, 0x0625   ; 04B5 91A0 0625
          cpi    XL, 0x2F     ; 04B7 32AF
           brsh  avr04BA      ; 04B8 F408
avr04B9:  ret                 ; 04B9 9508
************************************************ Return from Subroutine
avr04BA:  ldi    ZL, 0x01     ; 04BA E0E1
          sts    0x061B, ZL   ; 04BB 93E0 061B
avr04BD:  lds    XL, 0x061B   ; 04BD 91A0 061B
          cpi    XL, 0x0F     ; 04BF 30AF
           brlo  avr04C2      ; 04C0 F008
          rjmp   avr060E      ; 04C1 C14C
avr04C2:  ldi    ZL, 0x00     ; 04C2 E0E0
          sts    0x007A, ZL   ; 04C3 93E0 007A
          lds    ZL, 0x061B   ; 04C5 91E0 061B
          sts    0x061D, ZL   ; 04C7 93E0 061D
          ldi    ZL, 0xFF     ; 04C9 EFEF
          ldi    ZH, 0x01     ; 04CA E0F1
          sub    ZL, r8       ; 04CB 19E8
          sbc    ZH, r9       ; 04CC 09F9
          sts    0x0543, ZL   ; 04CD 93E0 0543
          sts    0x0544, ZH   ; 04CF 93F0 0544
          sbis   USR, 6       ; 04D1 9B5E
          rjmp   avr04D5      ; 04D2 C002
          cbi    USR, 6       ; 04D3 985E
          rjmp   avr04D6      ; 04D4 C001
avr04D5:  sbi    USR, 6       ; 04D5 9A5E
avr04D6:  ldi    ZL, 0x85     ; 04D6 E8E5
          sts    0x007A, ZL   ; 04D7 93E0 007A
          lds    ZL, 0x007A   ; 04D9 91E0 007A
          ori    ZL, 0x40     ; 04DB 64E0
          sts    0x007A, ZL   ; 04DC 93E0 007A
avr04DE:  lds    ZL, 0x007A   ; 04DE 91E0 007A
          andi   ZL, 0x40     ; 04E0 74E0
           brne  avr04DE      ; 04E1 F7E1
          lds    XL, 0x0543   ; 04E2 91A0 0543
          lds    XH, 0x0544   ; 04E4 91B0 0544
          rcall  avr0350      ; 04E6 DE69
          cbi    ?0x05?, 2    ; 04E7 982A
          movw   XL r8        ; 04E8 01D4
          call   avr0350      ; 04E9 940E 0350
          sbi    ?0x05?, 2    ; 04EB 9A2A
          nop                 ; 04EC 0000
          ldi    r24, 0x05    ; 04ED E085
          ldi    r25, 0x00    ; 04EE E090
avr04EF:  sbiw   r24, 0x01    ; 04EF 9701
           brne  avr04EF      ; 04F0 F7F1
avr04F1:  lds    ZL, 0x061D   ; 04F1 91E0 061D
          subi   ZL, 0x01     ; 04F3 50E1
          sts    0x061D, ZL   ; 04F4 93E0 061D
          cpi    ZL, 0x00     ; 04F6 30E0
           breq  avr04FF      ; 04F7 F039
          nop                 ; 04F8 0000
          nop                 ; 04F9 0000
          ldi    r24, 0x05    ; 04FA E085
          ldi    r25, 0x00    ; 04FB E090
avr04FC:  sbiw   r24, 0x01    ; 04FC 9701
           brne  avr04FC      ; 04FD F7F1
          rjmp   avr04F1      ; 04FE CFF2
avr04FF:  ldi    ZL, 0x00     ; 04FF E0E0
          out    ICR1L, ZL    ; 0500 BDE4
          out    ICR1H, ZL    ; 0501 BDE5
          lds    ZL, 0x007A   ; 0502 91E0 007A
          ori    ZL, 0x40     ; 0504 64E0
          sts    0x007A, ZL   ; 0505 93E0 007A
avr0507:  lds    ZL, 0x007A   ; 0507 91E0 007A
          andi   ZL, 0x40     ; 0509 74E0
           brne  avr0507      ; 050A F7E1
          lds    r12, 0x0078  ; 050B 90C0 0078
          lds    r13, 0x0079  ; 050D 90D0 0079
          lds    ZL, 0x007A   ; 050F 91E0 007A
          ori    ZL, 0x40     ; 0511 64E0
          sts    0x007A, ZL   ; 0512 93E0 007A
avr0514:  lds    ZL, 0x007A   ; 0514 91E0 007A
          andi   ZL, 0x40     ; 0516 74E0
           brne  avr0514      ; 0517 F7E1
          lds    ZL, 0x0078   ; 0518 91E0 0078
          lds    ZH, 0x0079   ; 051A 91F0 0079
          sts    0x0537, ZL   ; 051C 93E0 0537
          sts    0x0538, ZH   ; 051E 93F0 0538
          lds    ZL, 0x007A   ; 0520 91E0 007A
          ori    ZL, 0x40     ; 0522 64E0
          sts    0x007A, ZL   ; 0523 93E0 007A
avr0525:  lds    ZL, 0x007A   ; 0525 91E0 007A
          andi   ZL, 0x40     ; 0527 74E0
           brne  avr0525      ; 0528 F7E1
          lds    ZL, 0x0078   ; 0529 91E0 0078
          lds    ZH, 0x0079   ; 052B 91F0 0079
          sts    0x0539, ZL   ; 052D 93E0 0539
          sts    0x053A, ZH   ; 052F 93F0 053A
          lds    ZL, 0x007A   ; 0531 91E0 007A
          ori    ZL, 0x40     ; 0533 64E0
          sts    0x007A, ZL   ; 0534 93E0 007A
avr0536:  lds    ZL, 0x007A   ; 0536 91E0 007A
          andi   ZL, 0x40     ; 0538 74E0
           brne  avr0536      ; 0539 F7E1
          lds    ZL, 0x0078   ; 053A 91E0 0078
          lds    ZH, 0x0079   ; 053C 91F0 0079
          sts    0x053B, ZL   ; 053E 93E0 053B
          sts    0x053C, ZH   ; 0540 93F0 053C
          lds    ZL, 0x007A   ; 0542 91E0 007A
          ori    ZL, 0x40     ; 0544 64E0
          sts    0x007A, ZL   ; 0545 93E0 007A
avr0547:  lds    ZL, 0x007A   ; 0547 91E0 007A
          andi   ZL, 0x40     ; 0549 74E0
           brne  avr0547      ; 054A F7E1
          lds    ZL, 0x0078   ; 054B 91E0 0078
          lds    ZH, 0x0079   ; 054D 91F0 0079
          sts    0x053D, ZL   ; 054F 93E0 053D
          sts    0x053E, ZH   ; 0551 93F0 053E
          lds    ZL, 0x007A   ; 0553 91E0 007A
          ori    ZL, 0x40     ; 0555 64E0
          sts    0x007A, ZL   ; 0556 93E0 007A
avr0558:  lds    ZL, 0x007A   ; 0558 91E0 007A
          andi   ZL, 0x40     ; 055A 74E0
           brne  avr0558      ; 055B F7E1
          lds    ZL, 0x0078   ; 055C 91E0 0078
          lds    ZH, 0x0079   ; 055E 91F0 0079
          sts    0x053F, ZL   ; 0560 93E0 053F
          sts    0x0540, ZH   ; 0562 93F0 0540
          lds    ZL, 0x007A   ; 0564 91E0 007A
          ori    ZL, 0x40     ; 0566 64E0
          sts    0x007A, ZL   ; 0567 93E0 007A
avr0569:  lds    ZL, 0x007A   ; 0569 91E0 007A
          andi   ZL, 0x40     ; 056B 74E0
           brne  avr0569      ; 056C F7E1
          lds    ZL, 0x0078   ; 056D 91E0 0078
          lds    ZH, 0x0079   ; 056F 91F0 0079
          sts    0x0541, ZL   ; 0571 93E0 0541
          sts    0x0542, ZH   ; 0573 93F0 0542
          ldi    ZL, 0xA3     ; 0575 EAE3
          out    ICR1L, ZL    ; 0576 BDE4
          ldi    ZL, 0x02     ; 0577 E0E2
          out    ICR1H, ZL    ; 0578 BDE5
          lds    ZL, 0x061B   ; 0579 91E0 061B
          ldi    XL, 0x6F     ; 057B E6AF
          ldi    XH, 0x04     ; 057C E0B4
          ldi    ZH, 0x00     ; 057D E0F0
          lsl    ZL           ; 057E 0FEE
          rol    ZH           ; 057F 1FFF
          add    ZL, XL       ; 0580 0FEA
          adc    ZH, XH       ; 0581 1FFB
          st     Z, r12       ; 0582 82C0
          std    Z+1, r13     ; 0583 82D1
          lds    ZL, 0x061B   ; 0584 91E0 061B
          subi   ZL, 0xF2     ; 0586 5FE2
          ldi    XL, 0x6F     ; 0587 E6AF
          ldi    XH, 0x04     ; 0588 E0B4
          ldi    ZH, 0x00     ; 0589 E0F0
          lsl    ZL           ; 058A 0FEE
          rol    ZH           ; 058B 1FFF
          add    ZL, XL       ; 058C 0FEA
          adc    ZH, XH       ; 058D 1FFB
          lds    XL, 0x0537   ; 058E 91A0 0537
          lds    XH, 0x0538   ; 0590 91B0 0538
          st     Z, XL        ; 0592 83A0
          std    Z+1, XH      ; 0593 83B1
          lds    ZL, 0x061B   ; 0594 91E0 061B
          subi   ZL, 0xE4     ; 0596 5EE4
          ldi    XL, 0x6F     ; 0597 E6AF
          ldi    XH, 0x04     ; 0598 E0B4
          ldi    ZH, 0x00     ; 0599 E0F0
          lsl    ZL           ; 059A 0FEE
          rol    ZH           ; 059B 1FFF
          add    ZL, XL       ; 059C 0FEA
          adc    ZH, XH       ; 059D 1FFB
          lds    XL, 0x0539   ; 059E 91A0 0539
          lds    XH, 0x053A   ; 05A0 91B0 053A
          st     Z, XL        ; 05A2 83A0
          std    Z+1, XH      ; 05A3 83B1
          lds    ZL, 0x061B   ; 05A4 91E0 061B
          subi   ZL, 0xD6     ; 05A6 5DE6
          ldi    XL, 0x6F     ; 05A7 E6AF
          ldi    XH, 0x04     ; 05A8 E0B4
          ldi    ZH, 0x00     ; 05A9 E0F0
          lsl    ZL           ; 05AA 0FEE
          rol    ZH           ; 05AB 1FFF
          add    ZL, XL       ; 05AC 0FEA
          adc    ZH, XH       ; 05AD 1FFB
          lds    XL, 0x053B   ; 05AE 91A0 053B
          lds    XH, 0x053C   ; 05B0 91B0 053C
          st     Z, XL        ; 05B2 83A0
          std    Z+1, XH      ; 05B3 83B1
          lds    ZL, 0x061B   ; 05B4 91E0 061B
          subi   ZL, 0xC8     ; 05B6 5CE8
          ldi    XL, 0x6F     ; 05B7 E6AF
          ldi    XH, 0x04     ; 05B8 E0B4
          ldi    ZH, 0x00     ; 05B9 E0F0
          lsl    ZL           ; 05BA 0FEE
          rol    ZH           ; 05BB 1FFF
          add    ZL, XL       ; 05BC 0FEA
          adc    ZH, XH       ; 05BD 1FFB
          lds    XL, 0x053D   ; 05BE 91A0 053D
          lds    XH, 0x053E   ; 05C0 91B0 053E
          st     Z, XL        ; 05C2 83A0
          std    Z+1, XH      ; 05C3 83B1
          lds    ZL, 0x061B   ; 05C4 91E0 061B
          subi   ZL, 0xBA     ; 05C6 5BEA
          ldi    XL, 0x6F     ; 05C7 E6AF
          ldi    XH, 0x04     ; 05C8 E0B4
          ldi    ZH, 0x00     ; 05C9 E0F0
          lsl    ZL           ; 05CA 0FEE
          rol    ZH           ; 05CB 1FFF
          add    ZL, XL       ; 05CC 0FEA
          adc    ZH, XH       ; 05CD 1FFB
          lds    XL, 0x053F   ; 05CE 91A0 053F
          lds    XH, 0x0540   ; 05D0 91B0 0540
          st     Z, XL        ; 05D2 83A0
          std    Z+1, XH      ; 05D3 83B1
          lds    ZL, 0x061B   ; 05D4 91E0 061B
          subi   ZL, 0xAC     ; 05D6 5AEC
          ldi    XL, 0x6F     ; 05D7 E6AF
          ldi    XH, 0x04     ; 05D8 E0B4
          ldi    ZH, 0x00     ; 05D9 E0F0
          lsl    ZL           ; 05DA 0FEE
          rol    ZH           ; 05DB 1FFF
          add    ZL, XL       ; 05DC 0FEA
          adc    ZH, XH       ; 05DD 1FFB
          lds    XL, 0x0541   ; 05DE 91A0 0541
          lds    XH, 0x0542   ; 05E0 91B0 0542
          st     Z, XL        ; 05E2 83A0
          std    Z+1, XH      ; 05E3 83B1
          lds    XL, 0x061B   ; 05E4 91A0 061B
          cpi    XL, 0x0E     ; 05E6 30AE
           brsh  avr0608      ; 05E7 F500
          ldi    ZL, 0x0F     ; 05E8 E0EF
          sub    ZL, XL       ; 05E9 1BEA
          sts    0x061D, ZL   ; 05EA 93E0 061D
          nop                 ; 05EC 0000
          ldi    r24, 0x05    ; 05ED E085
          ldi    r25, 0x00    ; 05EE E090
avr05EF:  sbiw   r24, 0x01    ; 05EF 9701
           brne  avr05EF      ; 05F0 F7F1
avr05F1:  lds    ZL, 0x061D   ; 05F1 91E0 061D
          subi   ZL, 0x01     ; 05F3 50E1
          sts    0x061D, ZL   ; 05F4 93E0 061D
          cpi    ZL, 0x00     ; 05F6 30E0
           breq  avr05FF      ; 05F7 F039
          nop                 ; 05F8 0000
          nop                 ; 05F9 0000
          ldi    r24, 0x05    ; 05FA E085
          ldi    r25, 0x00    ; 05FB E090
avr05FC:  sbiw   r24, 0x01    ; 05FC 9701
           brne  avr05FC      ; 05FD F7F1
          rjmp   avr05F1      ; 05FE CFF2
avr05FF:  movw   XL r6        ; 05FF 01D3
          subi   XL, 0xE4     ; 0600 5EA4
          sbci   XH, 0x02     ; 0601 40B2
          call   avr0350      ; 0602 940E 0350
          ldi    r24, 0x02    ; 0604 E082
          ldi    r25, 0x00    ; 0605 E090
avr0606:  sbiw   r24, 0x01    ; 0606 9701
           brne  avr0606      ; 0607 F7F1
avr0608:  lds    ZL, 0x061B   ; 0608 91E0 061B
          subi   ZL, 0xFF     ; 060A 5FEF
          sts    0x061B, ZL   ; 060B 93E0 061B
          rjmp   avr04BD      ; 060D CEAF
avr060E:  ldi    ZL, 0x00     ; 060E E0E0
          sts    0x061C, ZL   ; 060F 93E0 061C
          ldi    ZL, 0x04     ; 0611 E0E4
          sts    0x061B, ZL   ; 0612 93E0 061B
avr0614:  lds    XL, 0x061B   ; 0614 91A0 061B
          cpi    XL, 0x63     ; 0616 36A3
           brlo  avr0619      ; 0617 F008
          rjmp   avr0675      ; 0618 C05C
avr0619:  lds    ZL, 0x061B   ; 0619 91E0 061B
          subi   ZL, 0x02     ; 061B 50E2
          ldi    XL, 0x6F     ; 061C E6AF
          ldi    XH, 0x04     ; 061D E0B4
          ldi    ZH, 0x00     ; 061E E0F0
          lsl    ZL           ; 061F 0FEE
          rol    ZH           ; 0620 1FFF
          add    XL, ZL       ; 0621 0FAE
          adc    XH, ZH       ; 0622 1FBF
          call   avr27AD      ; 0623 940E 27AD
          movw   XL ZL        ; 0625 01DF
          sbiw   ZL, 0x1F     ; 0626 977F
           brlo  avr0666      ; 0627 F1F0
          movw   ZL XL        ; 0628 01FD
          cpi    ZL, 0x90     ; 0629 39E0
          ldi    XL, 0x01     ; 062A E0A1
          cpc    ZH, XL       ; 062B 07FA
           brsh  avr0666      ; 062C F5C8
          lds    ZL, 0x061B   ; 062D 91E0 061B
          ldi    XL, 0x6F     ; 062F E6AF
          ldi    XH, 0x04     ; 0630 E0B4
          ldi    ZH, 0x00     ; 0631 E0F0
          lsl    ZL           ; 0632 0FEE
          rol    ZH           ; 0633 1FFF
          add    XL, ZL       ; 0634 0FAE
          adc    XH, ZH       ; 0635 1FBF
          ld     r0, X+       ; 0636 900D
          ld     r1, X        ; 0637 901C
          lds    ZL, 0x061B   ; 0638 91E0 061B
          subi   ZL, 0x01     ; 063A 50E1
          ldi    XL, 0x6F     ; 063B E6AF
          ldi    XH, 0x04     ; 063C E0B4
          ldi    ZH, 0x00     ; 063D E0F0
          lsl    ZL           ; 063E 0FEE
          rol    ZH           ; 063F 1FFF
          add    XL, ZL       ; 0640 0FAE
          adc    XH, ZH       ; 0641 1FBF
          call   avr27AD      ; 0642 940E 27AD
          movw   XL r0        ; 0644 01D0
          sub    XL, ZL       ; 0645 1BAE
          sbc    XH, ZH       ; 0646 0BBF
          sbiw   XL, 0x0B     ; 0647 971B
           brlo  avr0666      ; 0648 F0E8
          lds    ZL, 0x061B   ; 0649 91E0 061B
          subi   ZL, 0x01     ; 064B 50E1
          ldi    XL, 0x6F     ; 064C E6AF
          ldi    XH, 0x04     ; 064D E0B4
          ldi    ZH, 0x00     ; 064E E0F0
          lsl    ZL           ; 064F 0FEE
          rol    ZH           ; 0650 1FFF
          add    XL, ZL       ; 0651 0FAE
          adc    XH, ZH       ; 0652 1FBF
          ld     r0, X+       ; 0653 900D
          ld     r1, X        ; 0654 901C
          lds    ZL, 0x061B   ; 0655 91E0 061B
          subi   ZL, 0x02     ; 0657 50E2
          ldi    XL, 0x6F     ; 0658 E6AF
          ldi    XH, 0x04     ; 0659 E0B4
          ldi    ZH, 0x00     ; 065A E0F0
          lsl    ZL           ; 065B 0FEE
          rol    ZH           ; 065C 1FFF
          add    XL, ZL       ; 065D 0FAE
          adc    XH, ZH       ; 065E 1FBF
          call   avr27AD      ; 065F 940E 27AD
          movw   XL r0        ; 0661 01D0
          sub    XL, ZL       ; 0662 1BAE
          sbc    XH, ZH       ; 0663 0BBF
          sbiw   XL, 0x0B     ; 0664 971B
           brsh  avr0667      ; 0665 F408
avr0666:  rjmp   avr066F      ; 0666 C008
avr0667:  lds    ZL, 0x061B   ; 0667 91E0 061B
          subi   ZL, 0x02     ; 0669 50E2
          sts    0x061C, ZL   ; 066A 93E0 061C
          ldi    ZL, 0x64     ; 066C E6E4
          sts    0x061B, ZL   ; 066D 93E0 061B
avr066F:  lds    ZL, 0x061B   ; 066F 91E0 061B
          subi   ZL, 0xFF     ; 0671 5FEF
          sts    0x061B, ZL   ; 0672 93E0 061B
          rjmp   avr0614      ; 0674 CF9F
avr0675:  lds    ZL, 0x061C   ; 0675 91E0 061C
          cpi    ZL, 0x00     ; 0677 30E0
           brne  avr0686      ; 0678 F469
          ldi    ZL, 0x01     ; 0679 E0E1
          sts    0x0624, ZL   ; 067A 93E0 0624
          ldi    ZL, 0x00     ; 067C E0E0
          st     -Y, ZL       ; 067D 93EA
          ldi    XL, 0x01     ; 067E E0A1
          call   avr229C      ; 067F 940E 229C
          ldi    XL, 0xE2     ; 0681 EEA2
          ldi    XH, 0x02     ; 0682 E0B2
          call   avr22F0      ; 0683 940E 22F0
          rjmp   avr0711      ; 0685 C08B
avr0686:  ldi    ZL, 0x00     ; 0686 E0E0
          sts    0x0624, ZL   ; 0687 93E0 0624
          lds    ZL, 0x061C   ; 0689 91E0 061C
          clr    ZH           ; 068B 27FF
          clr    r22          ; 068C 2766
          clr    r23          ; 068D 2777
          call   avr25F8      ; 068E 940E 25F8
          ldi    XL, 0xCD     ; 0690 ECAD
          ldi    XH, 0xCC     ; 0691 ECBC
          ldi    r24, 0xCC    ; 0692 EC8C
          ldi    r25, 0x3F    ; 0693 E39F
          call   avr2682      ; 0694 940E 2682
          ldi    XL, 0xCD     ; 0696 ECAD
          ldi    XH, 0xCC     ; 0697 ECBC
          ldi    r24, 0x6C    ; 0698 E68C
          ldi    r25, 0x40    ; 0699 E490
          call   avr2632      ; 069A 940E 2632
          ldi    XL, 0x27     ; 069C E2A7
          ldi    XH, 0x06     ; 069D E0B6
          call   avr25BF      ; 069E 940E 25BF
          st     X, ZL        ; 06A0 93EC
          lds    ZL, 0x063F   ; 06A1 91E0 063F
          cpi    ZL, 0x00     ; 06A3 30E0
           brne  avr06BE      ; 06A4 F4C9
          ldi    ZL, 0x03     ; 06A5 E0E3
          st     -Y, ZL       ; 06A6 93EA
          ldi    XL, 0x01     ; 06A7 E0A1
          call   avr229C      ; 06A8 940E 229C
          ldi    ZL, 0x41     ; 06AA E4E1
          ldi    ZH, 0x06     ; 06AB E0F6
          st     -Y, ZH       ; 06AC 93FA
          st     -Y, ZL       ; 06AD 93EA
          ldi    ZL, 0xF1     ; 06AE EFE1
          ldi    ZH, 0x02     ; 06AF E0F2
          st     -Y, ZH       ; 06B0 93FA
          st     -Y, ZL       ; 06B1 93EA
          lds    ZL, 0x0627   ; 06B2 91E0 0627
          clr    ZH           ; 06B4 27FF
          clr    r22          ; 06B5 2766
          clr    r23          ; 06B6 2777
          call   avr27B5      ; 06B7 940E 27B5
          ldi    r24, 0x04    ; 06B9 E084
          call   avr248B      ; 06BA 940E 248B
          adiw   YL, 0x08     ; 06BC 9628
          rjmp   avr06DC      ; 06BD C01E
avr06BE:  ldi    ZL, 0x04     ; 06BE E0E4
          st     -Y, ZL       ; 06BF 93EA
          ldi    XL, 0x01     ; 06C0 E0A1
          call   avr229C      ; 06C1 940E 229C
          ldi    ZL, 0x41     ; 06C3 E4E1
          ldi    ZH, 0x06     ; 06C4 E0F6
          st     -Y, ZH       ; 06C5 93FA
          st     -Y, ZL       ; 06C6 93EA
          ldi    ZL, 0xFB     ; 06C7 EFEB
          ldi    ZH, 0x02     ; 06C8 E0F2
          st     -Y, ZH       ; 06C9 93FA
          st     -Y, ZL       ; 06CA 93EA
          lds    ZL, 0x0627   ; 06CB 91E0 0627
          clr    ZH           ; 06CD 27FF
          clr    r22          ; 06CE 2766
          clr    r23          ; 06CF 2777
          call   avr27B5      ; 06D0 940E 27B5
          lds    ZL, 0x063F   ; 06D2 91E0 063F
          call   avr2759      ; 06D4 940E 2759
          call   avr27B5      ; 06D6 940E 27B5
          ldi    r24, 0x08    ; 06D8 E088
          call   avr248B      ; 06D9 940E 248B
          adiw   YL, 0x0C     ; 06DB 962C
avr06DC:  ldi    XL, 0x41     ; 06DC E4A1
          ldi    XH, 0x06     ; 06DD E0B6
          call   avr22E1      ; 06DE 940E 22E1
          clr    r10          ; 06E0 24AA
          clr    r11          ; 06E1 24BB
          ldi    ZL, 0x01     ; 06E2 E0E1
          sts    0x061B, ZL   ; 06E3 93E0 061B
avr06E5:  lds    XL, 0x061B   ; 06E5 91A0 061B
          cpi    XL, 0x65     ; 06E7 36A5
           brsh  avr06FC      ; 06E8 F498
          lds    ZL, 0x061B   ; 06E9 91E0 061B
          ldi    XL, 0x4D     ; 06EB E4AD
          ldi    XH, 0x05     ; 06EC E0B5
          ldi    ZH, 0x00     ; 06ED E0F0
          lsl    ZL           ; 06EE 0FEE
          rol    ZH           ; 06EF 1FFF
          add    XL, ZL       ; 06F0 0FAE
          adc    XH, ZH       ; 06F1 1FBF
          ldi    ZL, 0x00     ; 06F2 E0E0
          ldi    ZH, 0x00     ; 06F3 E0F0
          st     X+, ZL       ; 06F4 93ED
          st     X, ZH        ; 06F5 93FC
          lds    ZL, 0x061B   ; 06F6 91E0 061B
          subi   ZL, 0xFF     ; 06F8 5FEF
          sts    0x061B, ZL   ; 06F9 93E0 061B
          rjmp   avr06E5      ; 06FB CFE9
avr06FC:  ldi    ZL, 0x00     ; 06FC E0E0
          sts    0x0626, ZL   ; 06FD 93E0 0626
          sts    0x0620, ZL   ; 06FF 93E0 0620
          sts    0x0628, ZL   ; 0701 93E0 0628
          ldi    XL, 0x0F     ; 0703 E0AF
          ldi    XH, 0x00     ; 0704 E0B0
          call   avr27D0      ; 0705 940E 27D0
          lds    XL, 0x0623   ; 0707 91A0 0623
          cp     ZL, XL       ; 0709 17EA
           breq  avr0711      ; 070A F031
          lds    ZL, 0x0623   ; 070B 91E0 0623
          ldi    XL, 0x0F     ; 070D E0AF
          ldi    XH, 0x00     ; 070E E0B0
          call   avr27E4      ; 070F 940E 27E4
avr0711:  ldi    XL, 0x8A     ; 0711 E8AA
          ldi    XH, 0x02     ; 0712 E0B2
          call   avr2571      ; 0713 940E 2571
          call   avr22AD      ; 0715 940E 22AD
          rcall  avr03CB      ; 0717 DCB3
          ret                 ; 0718 9508
************************************************ Return from Subroutine
avr0719:  ldi    ZL, 0x00     ; 0719 E0E0
          st     -Y, ZL       ; 071A 93EA
          ldi    XL, 0x01     ; 071B E0A1
          call   avr229C      ; 071C 940E 229C
          ldi    ZL, 0x00     ; 071E E0E0
          sts    0x061B, ZL   ; 071F 93E0 061B
avr0721:  lds    XL, 0x061B   ; 0721 91A0 061B
          cpi    XL, 0x10     ; 0723 31A0
           brlo  avr0726      ; 0724 F008
          rjmp   avr0770      ; 0725 C04A
avr0726:  ldi    ZL, 0x00     ; 0726 E0E0
          sts    0x0627, ZL   ; 0727 93E0 0627
          ldi    XL, 0xFA     ; 0729 EFAA
          ldi    XH, 0x00     ; 072A E0B0
          call   avr2571      ; 072B 940E 2571
avr072D:  sbis   ?0x03?, 5    ; 072D 9B1D
          rjmp   avr0772      ; 072E C043
          sbic   ?0x06?, 2    ; 072F 9932        //sbic tests a single bit in an I/O Register and skips the next instruction if the bit is cleared
          rjmp   avr0734      ; 0730 C003
          ldi    ZL, 0x04     ; 0731 E0E4
          sts    0x0627, ZL   ; 0732 93E0 0627
avr0734:  sbic   ?0x06?, 3    ; 0734 9933
          rjmp   avr0739      ; 0735 C003
          ldi    ZL, 0x03     ; 0736 E0E3
          sts    0x0627, ZL   ; 0737 93E0 0627
avr0739:  sbic   ?0x06?, 4    ; 0739 9934
          rjmp   avr073E      ; 073A C003
          ldi    ZL, 0x02     ; 073B E0E2
          sts    0x0627, ZL   ; 073C 93E0 0627
avr073E:  sbic   ?0x06?, 5    ; 073E 9935
          rjmp   avr0743      ; 073F C003
          ldi    ZL, 0x01     ; 0740 E0E1
          sts    0x0627, ZL   ; 0741 93E0 0627
avr0743:  lds    ZL, 0x0627   ; 0743 91E0 0627
          cpi    ZL, 0x00     ; 0745 30E0
           breq  avr0766      ; 0746 F0F9
          lds    ZL, 0x061B   ; 0747 91E0 061B
          ldi    ZH, 0x00     ; 0749 E0F0
          subi   ZL, 0xD4     ; 074A 5DE4
          sbci   ZH, 0xF9     ; 074B 4FF9
          lds    XL, 0x0627   ; 074C 91A0 0627
          st     Z, XL        ; 074E 83A0
          ldi    ZL, 0x41     ; 074F E4E1
          ldi    ZH, 0x06     ; 0750 E0F6
          st     -Y, ZH       ; 0751 93FA
          st     -Y, ZL       ; 0752 93EA
          ldi    ZL, 0xA1     ; 0753 EAE1
          ldi    ZH, 0x02     ; 0754 E0F2
          st     -Y, ZH       ; 0755 93FA
          st     -Y, ZL       ; 0756 93EA
          lds    ZL, 0x0627   ; 0757 91E0 0627
          clr    ZH           ; 0759 27FF
          clr    r22          ; 075A 2766
          clr    r23          ; 075B 2777
          call   avr27B5      ; 075C 940E 27B5
          ldi    r24, 0x04    ; 075E E084
          call   avr248B      ; 075F 940E 248B
          adiw   YL, 0x08     ; 0761 9628
          ldi    XL, 0x41     ; 0762 E4A1
          ldi    XH, 0x06     ; 0763 E0B6
          call   avr22E1      ; 0764 940E 22E1
avr0766:  lds    ZL, 0x0627   ; 0766 91E0 0627
          cpi    ZL, 0x00     ; 0768 30E0
           breq  avr072D      ; 0769 F219
          lds    ZL, 0x061B   ; 076A 91E0 061B
          subi   ZL, 0xFF     ; 076C 5FEF
          sts    0x061B, ZL   ; 076D 93E0 061B
          rjmp   avr0721      ; 076F CFB1
avr0770:  sbic   ?0x03?, 5    ; 0770 991D
          rjmp   avr0770      ; 0771 CFFE
avr0772:  lds    ZL, 0x061B   ; 0772 91E0 061B
          sts    0x0627, ZL   ; 0774 93E0 0627
          sts    0x061B, ZL   ; 0776 93E0 061B
avr0778:  lds    XL, 0x061B   ; 0778 91A0 061B
          cpi    XL, 0x10     ; 077A 31A0
           brsh  avr0789      ; 077B F468
          lds    ZL, 0x061B   ; 077C 91E0 061B
          ldi    ZH, 0x00     ; 077E E0F0
          subi   ZL, 0xD4     ; 077F 5DE4
          sbci   ZH, 0xF9     ; 0780 4FF9
          ldi    XL, 0x00     ; 0781 E0A0
          st     Z, XL        ; 0782 83A0
          lds    ZL, 0x061B   ; 0783 91E0 061B
          subi   ZL, 0xFF     ; 0785 5FEF
          sts    0x061B, ZL   ; 0786 93E0 061B
          rjmp   avr0778      ; 0788 CFEF
avr0789:  ret                 ; 0789 9508
************************************************ Return from Subroutine
avr078A:  ldi    ZL, 0x00     ; 078A E0E0
          sts    0x061B, ZL   ; 078B 93E0 061B
avr078D:  lds    XL, 0x061B   ; 078D 91A0 061B
          cpi    XL, 0x10     ; 078F 31A0
           brsh  avr07A5      ; 0790 F4A0
          ldi    XH, 0x00     ; 0791 E0B0
          subi   XL, 0xF0     ; 0792 5FA0
          sbci   XH, 0xFF     ; 0793 4FBF
          call   avr27D0      ; 0794 940E 27D0
          mov    XL, ZL       ; 0796 2FAE
          lds    ZL, 0x061B   ; 0797 91E0 061B
          ldi    ZH, 0x00     ; 0799 E0F0
          subi   ZL, 0xD4     ; 079A 5DE4
          sbci   ZH, 0xF9     ; 079B 4FF9
          ld     ZL, Z        ; 079C 81E0
          cp     ZL, XL       ; 079D 17EA
           brne  avr07A5      ; 079E F431
          lds    ZL, 0x061B   ; 079F 91E0 061B
          subi   ZL, 0xFF     ; 07A1 5FEF
          sts    0x061B, ZL   ; 07A2 93E0 061B
          rjmp   avr078D      ; 07A4 CFE8
avr07A5:  lds    XL, 0x061B   ; 07A5 91A0 061B
          cpi    XL, 0x10     ; 07A7 31A0
           brne  avr07AB      ; 07A8 F411
          ldi    ZL, 0x01     ; 07A9 E0E1
          rjmp   avr07AC      ; 07AA C001
avr07AB:  ldi    ZL, 0x00     ; 07AB E0E0
avr07AC:  ret                 ; 07AC 9508
************************************************ Return from Subroutine
avr07AD:  st     -Y, XH       ; 07AD 93BA
          st     -Y, XL       ; 07AE 93AA
          st     -Y, r17      ; 07AF 931A
          st     -Y, r16      ; 07B0 930A
          ldd    ZL, Y+2      ; 07B1 81EA
          lsl    ZL           ; 07B2 0FEE
          lsl    ZL           ; 07B3 0FEE
          lsl    ZL           ; 07B4 0FEE
          ori    ZL, 0x40     ; 07B5 64E0
          mov    r16, ZL      ; 07B6 2F0E
          ldi    r17, 0x00    ; 07B7 E010
avr07B8:  cpi    r17, 0x08    ; 07B8 3018
           brsh  avr07C7      ; 07B9 F468
          st     -Y, r16      ; 07BA 930A
          inc    r16          ; 07BB 9503
          ldd    ZL, Y+5      ; 07BC 81ED
          ldd    ZH, Y+6      ; 07BD 81FE
          adiw   ZL, 0x01     ; 07BE 9631
          std    Y+5, ZL      ; 07BF 83ED
          std    Y+6, ZH      ; 07C0 83FE
          sbiw   ZL, 0x01     ; 07C1 9731
          lpm    XL, Z        ; 07C2 91A4
          call   avr2294      ; 07C3 940E 2294
          subi   r17, 0xFF    ; 07C5 5F1F
          rjmp   avr07B8      ; 07C6 CFF1
avr07C7:  ldd    r17, Y+1     ; 07C7 8119
          ld     r16, Y       ; 07C8 8108
          adiw   YL, 0x06     ; 07C9 9626
          ret                 ; 07CA 9508
************************************************ Return from Subroutine
avr07CB:  lds    XL, 0x0655   ; 07CB 91A0 0655
          cpi    XL, 0x06     ; 07CD 30A6
           brlt  avr07D2      ; 07CE F01C
          ldi    ZL, 0x0A     ; 07CF E0EA
          sub    ZL, XL       ; 07D0 1BEA
          rjmp   avr07E7      ; 07D1 C015
avr07D2:  lds    ZL, 0x0655   ; 07D2 91E0 0655
          cpi    ZL, 0x05     ; 07D4 30E5
           brne  avr07D8      ; 07D5 F411
          ldi    ZL, 0x06     ; 07D6 E0E6
          rjmp   avr07E7      ; 07D7 C00F
avr07D8:  cpi    ZL, 0x04     ; 07D8 30E4
           brne  avr07DC      ; 07D9 F411
          ldi    ZL, 0x08     ; 07DA E0E8
          rjmp   avr07E7      ; 07DB C00B
avr07DC:  cpi    ZL, 0x03     ; 07DC 30E3
           brne  avr07E0      ; 07DD F411
          ldi    ZL, 0x0B     ; 07DE E0EB
          rjmp   avr07E7      ; 07DF C007
avr07E0:  cpi    ZL, 0x02     ; 07E0 30E2
           brne  avr07E4      ; 07E1 F411
          ldi    ZL, 0x0F     ; 07E2 E0EF
          rjmp   avr07E7      ; 07E3 C003
avr07E4:  cpi    ZL, 0x01     ; 07E4 30E1
           brne  avr07E9      ; 07E5 F419
          ldi    ZL, 0x14     ; 07E6 E1E4
avr07E7:  sts    0x062B, ZL   ; 07E7 93E0 062B
avr07E9:  ret                 ; 07E9 9508
************************************************ Return from Subroutine
avr07EA:  lds    ZL, 0x063F   ; 07EA 91E0 063F
          call   avr2759      ; 07EC 940E 2759
          call   avr25F8      ; 07EE 940E 25F8
          ldi    XL, 0x00     ; 07F0 E0A0
          ldi    XH, 0x00     ; 07F1 E0B0
          ldi    r24, 0x20    ; 07F2 E280
          ldi    r25, 0x3F    ; 07F3 E39F
          call   avr2682      ; 07F4 940E 2682
          ldi    XL, 0x00     ; 07F6 E0A0
          ldi    XH, 0x00     ; 07F7 E0B0
          ldi    r24, 0x00    ; 07F8 E080
          ldi    r25, 0x3F    ; 07F9 E39F
          call   avr2632      ; 07FA 940E 2632
          ldi    XL, 0x29     ; 07FC E2A9
          ldi    XH, 0x06     ; 07FD E0B6
          call   avr25BF      ; 07FE 940E 25BF
          st     X, ZL        ; 0800 93EC
          lds    ZL, 0x0653   ; 0801 91E0 0653
          call   avr2759      ; 0803 940E 2759
          call   avr25F8      ; 0805 940E 25F8
          ldi    XL, 0x00     ; 0807 E0A0
          ldi    XH, 0x00     ; 0808 E0B0
          ldi    r24, 0x20    ; 0809 E280
          ldi    r25, 0x3F    ; 080A E39F
          call   avr2682      ; 080B 940E 2682
          ldi    XL, 0x00     ; 080D E0A0
          ldi    XH, 0x00     ; 080E E0B0
          ldi    r24, 0x00    ; 080F E080
          ldi    r25, 0x3F    ; 0810 E39F
          call   avr2632      ; 0811 940E 2632
          movw   XL ZL        ; 0813 01DF
          movw   r24 r22      ; 0814 01CB
          lds    ZL, 0x0629   ; 0815 91E0 0629
          clr    ZH           ; 0817 27FF
          clr    r22          ; 0818 2766
          clr    r23          ; 0819 2777
          call   avr25F8      ; 081A 940E 25F8
          call   avr2632      ; 081C 940E 2632
          ldi    XL, 0x2A     ; 081E E2AA
          ldi    XH, 0x06     ; 081F E0B6
          call   avr25BF      ; 0820 940E 25BF
          st     X, ZL        ; 0822 93EC
          ret                 ; 0823 9508
************************************************ Return from Subroutine
avr0824:  sbiw   YL, 0x3F     ; 0824 97EF
          sbiw   YL, 0x17     ; 0825 9767
          ldi    r24, 0x3C    ; 0826 E38C
          ldi    XL, 0x1A     ; 0827 E1AA
          ldi    XH, 0x00     ; 0828 E0B0
          ldi    ZL, 0xE2     ; 0829 EEE2
          ldi    ZH, 0x00     ; 082A E0F0
          call   avr2809      ; 082B 940E 2809
          call   avr27FD      ; 082D 940E 27FD
          ldi    r16, 0x01    ; 082F E001
          ldi    r19, 0x00    ; 0830 E030
          ldi    r18, 0x00    ; 0831 E020
          std    Y+4, r4      ; 0832 824C
          std    Y+5, r5      ; 0833 825D
          movw   ZL YL        ; 0834 01FE
          adiw   ZL, 0x06     ; 0835 9636
          st     Z, r8        ; 0836 8280
          std    Z+1, r9      ; 0837 8291
          lds    ZL, 0x063F   ; 0838 91E0 063F
          ldi    ZH, 0x00     ; 083A E0F0
          sbrc   ZL, 7        ; 083B FDE7
          ldi    ZH, 0xFF     ; 083C EFFF
          std    Y+8, ZL      ; 083D 87E8
          std    Y+9, ZH      ; 083E 87F9
          lds    ZL, 0x0653   ; 083F 91E0 0653
          ldi    ZH, 0x00     ; 0841 E0F0
          sbrc   ZL, 7        ; 0842 FDE7
          ldi    ZH, 0xFF     ; 0843 EFFF
          std    Y+10, ZL     ; 0844 87EA
          std    Y+11, ZH     ; 0845 87FB
          lds    ZL, 0x0654   ; 0846 91E0 0654
          ldi    ZH, 0x00     ; 0848 E0F0
          sbrc   ZL, 7        ; 0849 FDE7
          ldi    ZH, 0xFF     ; 084A EFFF
          std    Y+12, ZL     ; 084B 87EC
          std    Y+13, ZH     ; 084C 87FD
          lds    ZL, 0x0655   ; 084D 91E0 0655
          ldi    ZH, 0x00     ; 084F E0F0
          sbrc   ZL, 7        ; 0850 FDE7
          ldi    ZH, 0xFF     ; 0851 EFFF
          std    Y+14, ZL     ; 0852 87EE
          std    Y+15, ZH     ; 0853 87FF
          lds    ZL, 0x0640   ; 0854 91E0 0640
          ldi    ZH, 0x00     ; 0856 E0F0
          sbrc   ZL, 7        ; 0857 FDE7
          ldi    ZH, 0xFF     ; 0858 EFFF
          std    Y+16, ZL     ; 0859 8BE8
          std    Y+17, ZH     ; 085A 8BF9
          lds    ZL, 0x063C   ; 085B 91E0 063C
          ldi    ZH, 0x00     ; 085D E0F0
          sbrc   ZL, 7        ; 085E FDE7
          ldi    ZH, 0xFF     ; 085F EFFF
          std    Y+18, ZL     ; 0860 8BEA
          std    Y+19, ZH     ; 0861 8BFB
          lds    ZL, 0x063E   ; 0862 91E0 063E
          ldi    ZH, 0x00     ; 0864 E0F0
          sbrc   ZL, 7        ; 0865 FDE7
          ldi    ZH, 0xFF     ; 0866 EFFF
          std    Y+20, ZL     ; 0867 8BEC
          std    Y+21, ZH     ; 0868 8BFD
          lds    ZL, 0x063D   ; 0869 91E0 063D
          ldi    ZH, 0x00     ; 086B E0F0
          sbrc   ZL, 7        ; 086C FDE7
          ldi    ZH, 0xFF     ; 086D EFFF
          std    Y+22, ZL     ; 086E 8BEE
          std    Y+23, ZH     ; 086F 8BFF
          lds    ZL, 0x0652   ; 0870 91E0 0652
          ldi    ZH, 0x00     ; 0872 E0F0
          sbrc   ZL, 7        ; 0873 FDE7
          ldi    ZH, 0xFF     ; 0874 EFFF
          std    Y+24, ZL     ; 0875 8FE8
          std    Y+25, ZH     ; 0876 8FF9
          ldi    XL, 0x10     ; 0877 E1A0
          ldi    XH, 0x00     ; 0878 E0B0
          call   avr27D0      ; 0879 940E 27D0
          cpi    ZL, 0x01     ; 087B 30E1
           brlo  avr087F      ; 087C F010
          cpi    ZL, 0x05     ; 087D 30E5
           brlo  avr0880      ; 087E F008
avr087F:  rjmp   avr0883      ; 087F C003
avr0880:  ldi    ZL, 0x01     ; 0880 E0E1
          ldi    ZH, 0x00     ; 0881 E0F0
          rjmp   avr0885      ; 0882 C002
avr0883:  ldi    ZL, 0x00     ; 0883 E0E0
          ldi    ZH, 0x00     ; 0884 E0F0
avr0885:  std    Y+26, ZL     ; 0885 8FEA
          std    Y+27, ZH     ; 0886 8FFB
          ldi    ZL, 0x00     ; 0887 E0E0
          std    Y+28, ZL     ; 0888 8FEC
          std    Y+29, ZL     ; 0889 8FED
          lds    ZL, 0x063D   ; 088A 91E0 063D
          cpi    ZL, 0x00     ; 088C 30E0
           breq  avr0894      ; 088D F031
          ldi    ZL, 0x00     ; 088E E0E0
          sts    0x00B0, ZL   ; 088F 93E0 00B0
          sts    0x00B1, ZL   ; 0891 93E0 00B1
          rjmp   avr089D      ; 0893 C009
avr0894:  lds    ZL, 0x063C   ; 0894 91E0 063C
          cpi    ZL, 0x00     ; 0896 30E0
           breq  avr089D      ; 0897 F029
          ldi    XL, 0x0E     ; 0898 E0AE
          muls   ZL, XL       ; 0899 02EA
          movw   ZL r0        ; 089A 01F0
          subi   ZL, 0x8E     ; 089B 58EE
          out    ?0x27?, ZL   ; 089C BDE7
avr089D:  call   avr22AD      ; 089D 940E 22AD
          clr    r2           ; 089F 2422
          clr    r3           ; 08A0 2433
          ldi    ZL, 0x01     ; 08A1 E0E1
          sts    0x061B, ZL   ; 08A2 93E0 061B
avr08A4:  lds    XL, 0x061B   ; 08A4 91A0 061B
          cpi    XL, 0x11     ; 08A6 31A1
           brsh  avr08C3      ; 08A7 F4D8         
          lds    ZL, 0x061B   ; 08A8 91E0 061B
          ldi    ZH, 0x00     ; 08AA E0F0
          movw   r0 ZL        ; 08AB 010F
          subi   ZL, 0xAA     ; 08AC 5AEA
          sbci   ZH, 0xF9     ; 08AD 4FF9
          ld     XL, Z        ; 08AE 81A0
          ldi    XH, 0x00     ; 08AF E0B0
          sbrc   XL, 7        ; 08B0 FDA7
          ldi    XH, 0xFF     ; 08B1 EFBF
          movw   ZL r0        ; 08B2 01F0
          subi   ZL, 0x99     ; 08B3 59E9
          sbci   ZH, 0xF9     ; 08B4 4FF9
          ld     ZL, Z        ; 08B5 81E0
          ldi    ZH, 0x00     ; 08B6 E0F0
          sbrc   ZL, 7        ; 08B7 FDE7
          ldi    ZH, 0xFF     ; 08B8 EFFF
          add    ZL, XL       ; 08B9 0FEA
          adc    ZH, XH       ; 08BA 1FFB
          add    r2, ZL       ; 08BB 0E2E
          adc    r3, ZH       ; 08BC 1E3F
          lds    ZL, 0x061B   ; 08BD 91E0 061B
          subi   ZL, 0xFF     ; 08BF 5FEF
          sts    0x061B, ZL   ; 08C0 93E0 061B
          rjmp   avr08A4      ; 08C2 CFE1
avr08C3:  movw   ZL r2        ; 08C3 01F1
          ldi    XL, 0x03     ; 08C4 E0A3
          ldi    XH, 0x00     ; 08C5 E0B0
          call   avr2764      ; 08C6 940E 2764
          cpi    ZL, 0x68     ; 08C8 36E8
          ldi    XL, 0x16     ; 08C9 E1A6
          cpc    ZH, XL       ; 08CA 07FA
           breq  avr08D2      ; 08CB F031
          call   avr2804      ; 08CC 940E 2804
          adiw   YL, 0x3F     ; 08CE 96EF
          adiw   YL, 0x1B     ; 08CF 966B
          ret                 ; 08D0 9508
************************************************ Return from Subroutine
avr08D1:  rjmp   $            ; 08D1 CFFF
avr08D2:  ldi    XL, 0x04     ; 08D2 E0A4
          ldi    XH, 0x00     ; 08D3 E0B0
          call   avr27CC      ; 08D4 940E 27CC
          movw   r22 ZL       ; 08D6 01BF
          movw   r0 ZL        ; 08D7 010F
          adiw   ZL, 0x31     ; 08D8 96F1
          cpi    ZL, 0x11     ; 08D9 31E1
          ldi    XL, 0x08     ; 08DA E0A8
          cpc    ZH, XL       ; 08DB 07FA
           brlo  avr08ED      ; 08DC F080
          movw   ZL r0        ; 08DD 01F0
          subi   ZL, 0xD0     ; 08DE 5DE0
          sbci   ZH, 0x07     ; 08DF 40F7
          cpi    ZL, 0x3C     ; 08E0 33EC
          ldi    XL, 0x01     ; 08E1 E0A1
          cpc    ZH, XL       ; 08E2 07FA
           brsh  avr08ED      ; 08E3 F448
          movw   XL r22       ; 08E4 01DB
          lds    ZL, 0x0549   ; 08E5 91E0 0549
          lds    ZH, 0x054A   ; 08E7 91F0 054A
          sub    XL, ZL       ; 08E9 1BAE
          sbc    XH, ZH       ; 08EA 0BBF
          sbiw   XL, 0x01     ; 08EB 9711
           breq  avr08EE      ; 08EC F009
avr08ED:  rjmp   $            ; 08ED CFFF
avr08EE:  lds    XL, 0x054B   ; 08EE 91A0 054B
          lds    XH, 0x054C   ; 08F0 91B0 054C
          cpi    XL, 0x18     ; 08F2 31A8
          ldi    ZL, 0x79     ; 08F3 E7E9
          cpc    XH, ZL       ; 08F4 07BE
           brlo  avr08FA      ; 08F5 F020
          lds    XL, 0x0625   ; 08F6 91A0 0625
          cpi    XL, 0x28     ; 08F8 32A8
           brsh  avr08FB      ; 08F9 F408
avr08FA:  rjmp   $            ; 08FA CFFF
avr08FB:  lds    ZL, 0x0617   ; 08FB 91E0 0617
          lds    ZH, 0x0618   ; 08FD 91F0 0618
          lds    XL, 0x0549   ; 08FF 91A0 0549
          lds    XH, 0x054A   ; 0901 91B0 054A
          cp     ZL, XL       ; 0903 17EA
          cpc    ZH, XH       ; 0904 07FB
           breq  avr0907      ; 0905 F009
          rjmp   avr0FB8      ; 0906 C6B1
avr0907:  ldi    ZL, 0x04     ; 0907 E0E4
          ldi    ZH, 0x00     ; 0908 E0F0
          st     -Y, ZH       ; 0909 93FA
          st     -Y, ZL       ; 090A 93EA
          ldi    XL, 0x00     ; 090B E0A0
          ldi    XH, 0x00     ; 090C E0B0
          rcall  avr07AD      ; 090D DE9F
          clr    r2           ; 090E 2422
          clr    r3           ; 090F 2433
          ldi    ZL, 0x01     ; 0910 E0E1
          sts    0x061B, ZL   ; 0911 93E0 061B
avr0913:  lds    XL, 0x061B   ; 0913 91A0 061B
          cpi    XL, 0x11     ; 0915 31A1
           brsh  avr0938      ; 0916 F508
          lds    ZL, 0x061B   ; 0917 91E0 061B
          ldi    ZH, 0x00     ; 0919 E0F0
          movw   r22 ZL       ; 091A 01BF
          movw   XL YL        ; 091B 01DE
          subi   XL, 0xB7     ; 091C 5BA7
          sbci   XH, 0xFF     ; 091D 4FBF
          add    XL, ZL       ; 091E 0FAE
          adc    XH, ZH       ; 091F 1FBF
          ld     ZL, X        ; 0920 91EC
          ldi    ZH, 0x00     ; 0921 E0F0
          sbrc   ZL, 7        ; 0922 FDE7
          ldi    ZH, 0xFF     ; 0923 EFFF
          movw   r0 ZL        ; 0924 010F
          movw   ZL r22       ; 0925 01FB
          movw   XL YL        ; 0926 01DE
          adiw   XL, 0x38     ; 0927 96D8
          add    XL, ZL       ; 0928 0FAE
          adc    XH, ZH       ; 0929 1FBF
          ld     ZL, X        ; 092A 91EC
          ldi    ZH, 0x00     ; 092B E0F0
          sbrc   ZL, 7        ; 092C FDE7
          ldi    ZH, 0xFF     ; 092D EFFF
          add    ZL, r0       ; 092E 0DE0
          adc    ZH, r1       ; 092F 1DF1
          add    r2, ZL       ; 0930 0E2E
          adc    r3, ZH       ; 0931 1E3F
          lds    ZL, 0x061B   ; 0932 91E0 061B
          subi   ZL, 0xFF     ; 0934 5FEF
          sts    0x061B, ZL   ; 0935 93E0 061B
          rjmp   avr0913      ; 0937 CFDB
avr0938:  movw   ZL r2        ; 0938 01F1
          ldi    XL, 0x03     ; 0939 E0A3
          ldi    XH, 0x00     ; 093A E0B0
          call   avr2764      ; 093B 940E 2764
          cpi    ZL, 0x62     ; 093D 36E2
          ldi    XL, 0x19     ; 093E E1A9
          cpc    ZH, XL       ; 093F 07FA
           breq  avr0943      ; 0940 F011
          rjmp   avr0FB8      ; 0941 C676
avr0942:  rjmp   $            ; 0942 CFFF
avr0943:  sbic   ?0x06?, 2    ; 0943 9932
          rjmp   avr0955      ; 0944 C010
          lds    XL, 0x061E   ; 0945 91A0 061E
          cpi    XL, 0x0C     ; 0947 30AC
           brsh  avr0950      ; 0948 F438
          lds    ZL, 0x061E   ; 0949 91E0 061E
          subi   ZL, 0xFF     ; 094B 5FEF
          sts    0x061E, ZL   ; 094C 93E0 061E
          ldi    ZL, 0x01     ; 094E E0E1
          rjmp   avr0953      ; 094F C003
avr0950:  ldi    ZL, 0x00     ; 0950 E0E0
          sts    0x061E, ZL   ; 0951 93E0 061E
avr0953:  sts    0x061F, ZL   ; 0953 93E0 061F
avr0955:  sbic   ?0x06?, 4    ; 0955 9934
          rjmp   avr0968      ; 0956 C011
          lds    XL, 0x061E   ; 0957 91A0 061E
          cpi    XL, 0x01     ; 0959 30A1
           brlo  avr0962      ; 095A F038
          lds    ZL, 0x061E   ; 095B 91E0 061E
          subi   ZL, 0x01     ; 095D 50E1
          sts    0x061E, ZL   ; 095E 93E0 061E
          ldi    ZL, 0x00     ; 0960 E0E0
          rjmp   avr0966      ; 0961 C004
avr0962:  ldi    ZL, 0x0C     ; 0962 E0EC
          sts    0x061E, ZL   ; 0963 93E0 061E
          ldi    ZL, 0x01     ; 0965 E0E1
avr0966:  sts    0x061F, ZL   ; 0966 93E0 061F
avr0968:  sbis   ?0x06?, 2    ; 0968 9B32
          rjmp   avr096F      ; 0969 C005
          sbis   ?0x06?, 4    ; 096A 9B34
          rjmp   avr096F      ; 096B C003
          cpi    r16, 0x00    ; 096C 3000
           brne  avr096F      ; 096D F409
          rjmp   avr0A15      ; 096E C0A6
avr096F:  ldi    ZL, 0x00     ; 096F E0E0
          st     -Y, ZL       ; 0970 93EA
          lds    XL, 0x061F   ; 0971 91A0 061F
          call   avr229C      ; 0973 940E 229C
          ldi    XL, 0x00     ; 0975 E0A0
          call   avr22C1      ; 0976 940E 22C1
          ldi    ZL, 0x00     ; 0978 E0E0
          st     -Y, ZL       ; 0979 93EA
          lds    XL, 0x061F   ; 097A 91A0 061F
          ldi    ZL, 0x01     ; 097C E0E1
          sub    ZL, XL       ; 097D 1BEA
          mov    XL, ZL       ; 097E 2FAE
          call   avr229C      ; 097F 940E 229C
          ldi    XL, 0xB3     ; 0981 EBA3
          ldi    XH, 0x02     ; 0982 E0B2
          call   avr22F0      ; 0983 940E 22F0
          ldi    ZL, 0x00     ; 0985 E0E0
          sts    0x061B, ZL   ; 0986 93E0 061B
avr0988:  lds    XL, 0x061B   ; 0988 91A0 061B
          cpi    XL, 0x02     ; 098A 30A2
           brlo  avr098D      ; 098B F008
          rjmp   avr0A15      ; 098C C088
avr098D:  lds    ZL, 0x061E   ; 098D 91E0 061E
          add    ZL, XL       ; 098F 0FEA
          lds    XL, 0x061F   ; 0990 91A0 061F
          sub    ZL, XL       ; 0992 1BEA
          sts    0x0627, ZL   ; 0993 93E0 0627
          ldi    ZL, 0x01     ; 0995 E0E1
          st     -Y, ZL       ; 0996 93EA
          lds    XL, 0x061B   ; 0997 91A0 061B
          call   avr229C      ; 0999 940E 229C
          lds    ZL, 0x0627   ; 099B 91E0 0627
          ldi    ZH, 0x00     ; 099D E0F0
          movw   XL YL        ; 099E 01DE
          adiw   XL, 0x1E     ; 099F 965E
          lsl    ZL           ; 09A0 0FEE
          rol    ZH           ; 09A1 1FFF
          add    XL, ZL       ; 09A2 0FAE
          adc    XH, ZH       ; 09A3 1FBF
          call   avr27AD      ; 09A4 940E 27AD
          movw   XL ZL        ; 09A6 01DF
          call   avr22F0      ; 09A7 940E 22F0
          ldi    ZL, 0x0D     ; 09A9 E0ED
          st     -Y, ZL       ; 09AA 93EA
          lds    XL, 0x061B   ; 09AB 91A0 061B
          call   avr229C      ; 09AD 940E 229C
          lds    ZL, 0x0627   ; 09AF 91E0 0627
          ldi    ZH, 0x00     ; 09B1 E0F0
          movw   XL YL        ; 09B2 01DE
          adiw   XL, 0x04     ; 09B3 9614
          lsl    ZL           ; 09B4 0FEE
          rol    ZH           ; 09B5 1FFF
          add    XL, ZL       ; 09B6 0FAE
          adc    XH, ZH       ; 09B7 1FBF
          ld     r2, X+       ; 09B8 902D
          ld     r3, X        ; 09B9 903C
          lds    XL, 0x0627   ; 09BA 91A0 0627
          cpi    XL, 0x04     ; 09BC 30A4
           breq  avr09C6      ; 09BD F041
          cpi    XL, 0x06     ; 09BE 30A6
           breq  avr09C6      ; 09BF F031
          cpi    XL, 0x07     ; 09C0 30A7
           breq  avr09C6      ; 09C1 F021
          cpi    XL, 0x09     ; 09C2 30A9
           breq  avr09C6      ; 09C3 F011
          cpi    XL, 0x0B     ; 09C4 30AB
           brne  avr09C9      ; 09C5 F419
avr09C6:  mov    r0, r2       ; 09C6 2C02
          or     r0, r3       ; 09C7 2803
           breq  avr09CA      ; 09C8 F009
avr09C9:  rjmp   avr09CF      ; 09C9 C005
avr09CA:  ldi    XL, 0xD4     ; 09CA EDA4
          ldi    XH, 0x03     ; 09CB E0B3
          call   avr22F0      ; 09CC 940E 22F0
          rjmp   avr0A0F      ; 09CE C040
avr09CF:  lds    XL, 0x0627   ; 09CF 91A0 0627
          cpi    XL, 0x02     ; 09D1 30A2
           brne  avr09D6      ; 09D2 F419
          mov    r0, r2       ; 09D3 2C02
          or     r0, r3       ; 09D4 2803
           breq  avr09D7      ; 09D5 F009
avr09D6:  rjmp   avr09DC      ; 09D6 C005
avr09D7:  ldi    XL, 0xD8     ; 09D7 EDA8
          ldi    XH, 0x03     ; 09D8 E0B3
          call   avr22F0      ; 09D9 940E 22F0
          rjmp   avr0A0F      ; 09DB C033
avr09DC:  lds    XL, 0x0627   ; 09DC 91A0 0627
          cpi    XL, 0x0B     ; 09DE 30AB
           brne  avr09E3      ; 09DF F419
          mov    r0, r2       ; 09E0 2C02
          or     r0, r3       ; 09E1 2803
           brne  avr09E4      ; 09E2 F409
avr09E3:  rjmp   avr09E9      ; 09E3 C005
avr09E4:  ldi    XL, 0xDC     ; 09E4 EDAC
          ldi    XH, 0x03     ; 09E5 E0B3
          call   avr22F0      ; 09E6 940E 22F0
          rjmp   avr0A0F      ; 09E8 C026
avr09E9:  lds    XL, 0x0627   ; 09E9 91A0 0627
          cpi    XL, 0x0C     ; 09EB 30AC
           brne  avr09F2      ; 09EC F429
          ldi    XL, 0xE0     ; 09ED EEA0
          ldi    XH, 0x03     ; 09EE E0B3
          call   avr22F0      ; 09EF 940E 22F0
          rjmp   avr0A0F      ; 09F1 C01D
avr09F2:  lds    XL, 0x0627   ; 09F2 91A0 0627
          cpi    XL, 0x02     ; 09F4 30A2
           brne  avr09FA      ; 09F5 F421
          ldi    XL, 0xE4     ; 09F6 EEA4
          ldi    XH, 0x03     ; 09F7 E0B3
          call   avr22F0      ; 09F8 940E 22F0
avr09FA:  ldi    ZL, 0x41     ; 09FA E4E1
          ldi    ZH, 0x06     ; 09FB E0F6
          st     -Y, ZH       ; 09FC 93FA
          st     -Y, ZL       ; 09FD 93EA
          ldi    ZL, 0xA1     ; 09FE EAE1
          ldi    ZH, 0x02     ; 09FF E0F2
          st     -Y, ZH       ; 0A00 93FA
          st     -Y, ZL       ; 0A01 93EA
          movw   ZL r2        ; 0A02 01F1
          clr    r22          ; 0A03 2766
          clr    r23          ; 0A04 2777
          call   avr27B5      ; 0A05 940E 27B5
          ldi    r24, 0x04    ; 0A07 E084
          call   avr248B      ; 0A08 940E 248B
          adiw   YL, 0x08     ; 0A0A 9628
          ldi    XL, 0x41     ; 0A0B E4A1
          ldi    XH, 0x06     ; 0A0C E0B6
          call   avr22E1      ; 0A0D 940E 22E1
avr0A0F:  lds    ZL, 0x061B   ; 0A0F 91E0 061B
          subi   ZL, 0xFF     ; 0A11 5FEF
          sts    0x061B, ZL   ; 0A12 93E0 061B
          rjmp   avr0988      ; 0A14 CF73
avr0A15:  sbis   ?0x06?, 5    ; 0A15 9B35
          rjmp   avr0A19      ; 0A16 C002
          sbic   ?0x06?, 3    ; 0A17 9933
          rjmp   avr0E19      ; 0A18 C400
avr0A19:  ldi    ZL, 0x0D     ; 0A19 E0ED
          st     -Y, ZL       ; 0A1A 93EA
          lds    XL, 0x061F   ; 0A1B 91A0 061F
          call   avr229C      ; 0A1D 940E 229C
          sbic   ?0x06?, 5    ; 0A1F 9935
          rjmp   avr0A23      ; 0A20 C002
          ldi    ZL, 0xFF     ; 0A21 EFEF
          rjmp   avr0A24      ; 0A22 C001
avr0A23:  ldi    ZL, 0x01     ; 0A23 E0E1
avr0A24:  mov    r17, ZL      ; 0A24 2F1E
          lds    ZL, 0x061E   ; 0A25 91E0 061E
          cpi    ZL, 0x00     ; 0A27 30E0
           brne  avr0A60      ; 0A28 F5B9
          mov    ZL, r17      ; 0A29 2FE1
          ldi    ZH, 0x00     ; 0A2A E0F0
          sbrc   ZL, 7        ; 0A2B FDE7
          ldi    ZH, 0xFF     ; 0A2C EFFF
          add    r4, ZL       ; 0A2D 0E4E
          adc    r5, ZH       ; 0A2E 1E5F
          ldi    ZL, 0x23     ; 0A2F E2E3
          ldi    ZH, 0x00     ; 0A30 E0F0
          cp     r4, ZL       ; 0A31 164E
          cpc    r5, ZH       ; 0A32 065F
           brsh  avr0A37      ; 0A33 F418
          ldi    ZL, 0xE7     ; 0A34 EEE7
          ldi    ZH, 0x03     ; 0A35 E0F3
          rjmp   avr0A3E      ; 0A36 C007
avr0A37:  ldi    ZL, 0xE7     ; 0A37 EEE7
          ldi    ZH, 0x03     ; 0A38 E0F3
          cp     ZL, r4       ; 0A39 15E4
          cpc    ZH, r5       ; 0A3A 05F5
           brsh  avr0A3F      ; 0A3B F418
          ldi    ZL, 0x23     ; 0A3C E2E3
          ldi    ZH, 0x00     ; 0A3D E0F0
avr0A3E:  movw   r4 ZL        ; 0A3E 012F
avr0A3F:  ldi    ZL, 0x41     ; 0A3F E4E1
          ldi    ZH, 0x06     ; 0A40 E0F6
          st     -Y, ZH       ; 0A41 93FA
          st     -Y, ZL       ; 0A42 93EA
          ldi    ZL, 0xA1     ; 0A43 EAE1
          ldi    ZH, 0x02     ; 0A44 E0F2
          st     -Y, ZH       ; 0A45 93FA
          st     -Y, ZL       ; 0A46 93EA
          movw   ZL r4        ; 0A47 01F2
          clr    r22          ; 0A48 2766
          clr    r23          ; 0A49 2777
          call   avr27B5      ; 0A4A 940E 27B5
          ldi    r24, 0x04    ; 0A4C E084
          call   avr248B      ; 0A4D 940E 248B
          adiw   YL, 0x08     ; 0A4F 9628
          ldi    XL, 0x41     ; 0A50 E4A1
          ldi    XH, 0x06     ; 0A51 E0B6
          call   avr22E1      ; 0A52 940E 22E1
          ldi    ZL, 0x64     ; 0A54 E6E4
          ldi    ZH, 0x00     ; 0A55 E0F0
          cp     r4, ZL       ; 0A56 164E
          cpc    r5, ZH       ; 0A57 065F
           brsh  avr0A5D      ; 0A58 F420
          ldi    XL, 0xB3     ; 0A59 EBA3
          ldi    XH, 0x02     ; 0A5A E0B2
          call   avr22F0      ; 0A5B 940E 22F0
avr0A5D:  std    Y+4, r4      ; 0A5D 824C
          std    Y+5, r5      ; 0A5E 825D
          rjmp   avr0E19      ; 0A5F C3B9
avr0A60:  cpi    ZL, 0x01     ; 0A60 30E1
           brne  avr0A94      ; 0A61 F591
          ldi    XL, 0x05     ; 0A62 E0A5
          muls   r17, XL      ; 0A63 021A
          movw   ZL r0        ; 0A64 01F0
          ldi    ZH, 0x00     ; 0A65 E0F0
          sbrc   ZL, 7        ; 0A66 FDE7
          ldi    ZH, 0xFF     ; 0A67 EFFF
          add    r8, ZL       ; 0A68 0E8E
          adc    r9, ZH       ; 0A69 1E9F
          ldi    ZL, 0x64     ; 0A6A E6E4
          ldi    ZH, 0x00     ; 0A6B E0F0
          cp     r8, ZL       ; 0A6C 168E
          cpc    r9, ZH       ; 0A6D 069F
           brsh  avr0A72      ; 0A6E F418
          ldi    ZL, 0xF4     ; 0A6F EFE4
          ldi    ZH, 0x01     ; 0A70 E0F1
          rjmp   avr0A79      ; 0A71 C007
avr0A72:  ldi    ZL, 0xF4     ; 0A72 EFE4
          ldi    ZH, 0x01     ; 0A73 E0F1
          cp     ZL, r8       ; 0A74 15E8
          cpc    ZH, r9       ; 0A75 05F9
           brsh  avr0A7A      ; 0A76 F418
          ldi    ZL, 0x64     ; 0A77 E6E4
          ldi    ZH, 0x00     ; 0A78 E0F0
avr0A79:  movw   r8 ZL        ; 0A79 014F
avr0A7A:  ldi    ZL, 0x41     ; 0A7A E4E1
          ldi    ZH, 0x06     ; 0A7B E0F6
          st     -Y, ZH       ; 0A7C 93FA
          st     -Y, ZL       ; 0A7D 93EA
          ldi    ZL, 0xA1     ; 0A7E EAE1
          ldi    ZH, 0x02     ; 0A7F E0F2
          st     -Y, ZH       ; 0A80 93FA
          st     -Y, ZL       ; 0A81 93EA
          movw   ZL r8        ; 0A82 01F4
          clr    r22          ; 0A83 2766
          clr    r23          ; 0A84 2777
          call   avr27B5      ; 0A85 940E 27B5
          ldi    r24, 0x04    ; 0A87 E084
          call   avr248B      ; 0A88 940E 248B
          adiw   YL, 0x08     ; 0A8A 9628
          ldi    XL, 0x41     ; 0A8B E4A1
          ldi    XH, 0x06     ; 0A8C E0B6
          call   avr22E1      ; 0A8D 940E 22E1
          movw   ZL YL        ; 0A8F 01FE
          adiw   ZL, 0x06     ; 0A90 9636
          st     Z, r8        ; 0A91 8280
          std    Z+1, r9      ; 0A92 8291
          rjmp   avr0E19      ; 0A93 C385
avr0A94:  cpi    ZL, 0x02     ; 0A94 30E2
           breq  avr0A97      ; 0A95 F009
          rjmp   avr0ADE      ; 0A96 C047
avr0A97:  mov    ZL, r17      ; 0A97 2FE1
          lsl    ZL           ; 0A98 0FEE
          lds    XL, 0x063F   ; 0A99 91A0 063F
          add    ZL, XL       ; 0A9B 0FEA
          sts    0x063F, ZL   ; 0A9C 93E0 063F
          lds    XL, 0x063F   ; 0A9E 91A0 063F
          cpi    XL, 0x00     ; 0AA0 30A0
           brlt  avr0AAA      ; 0AA1 F044
          cpi    XL, 0x63     ; 0AA2 36A3
           brge  avr0AAA      ; 0AA3 F434
          ldi    ZL, 0x6E     ; 0AA4 E6EE
          sub    ZL, XL       ; 0AA5 1BEA
          lds    XL, 0x0653   ; 0AA6 91A0 0653
          cp     ZL, XL       ; 0AA8 17EA
           brge  avr0AB1      ; 0AA9 F43C
avr0AAA:  mov    ZL, r17      ; 0AAA 2FE1
          lsl    ZL           ; 0AAB 0FEE
          lds    XL, 0x063F   ; 0AAC 91A0 063F
          sub    XL, ZL       ; 0AAE 1BAE
          sts    0x063F, XL   ; 0AAF 93A0 063F
avr0AB1:  lds    ZL, 0x063F   ; 0AB1 91E0 063F
          cpi    ZL, 0x00     ; 0AB3 30E0
           brne  avr0AB8      ; 0AB4 F419
          ldi    XL, 0xD8     ; 0AB5 EDA8
          ldi    XH, 0x03     ; 0AB6 E0B3
          rjmp   avr0AD4      ; 0AB7 C01C
avr0AB8:  ldi    ZL, 0x41     ; 0AB8 E4E1
          ldi    ZH, 0x06     ; 0AB9 E0F6
          st     -Y, ZH       ; 0ABA 93FA
          st     -Y, ZL       ; 0ABB 93EA
          ldi    ZL, 0xE6     ; 0ABC EEE6
          ldi    ZH, 0x03     ; 0ABD E0F3
          st     -Y, ZH       ; 0ABE 93FA
          st     -Y, ZL       ; 0ABF 93EA
          lds    ZL, 0x063F   ; 0AC0 91E0 063F
          call   avr2759      ; 0AC2 940E 2759
          call   avr27B5      ; 0AC4 940E 27B5
          ldi    r24, 0x04    ; 0AC6 E084
          call   avr248B      ; 0AC7 940E 248B
          adiw   YL, 0x08     ; 0AC9 9628
          ldi    XL, 0x41     ; 0ACA E4A1
          ldi    XH, 0x06     ; 0ACB E0B6
          call   avr22E1      ; 0ACC 940E 22E1
          lds    XL, 0x063F   ; 0ACE 91A0 063F
          cpi    XL, 0x0A     ; 0AD0 30AA
           brge  avr0AD6      ; 0AD1 F424
          ldi    XL, 0xB3     ; 0AD2 EBA3
          ldi    XH, 0x02     ; 0AD3 E0B2
avr0AD4:  call   avr22F0      ; 0AD4 940E 22F0
avr0AD6:  lds    ZL, 0x063F   ; 0AD6 91E0 063F
          ldi    ZH, 0x00     ; 0AD8 E0F0
          sbrc   ZL, 7        ; 0AD9 FDE7
          ldi    ZH, 0xFF     ; 0ADA EFFF
          std    Y+8, ZL      ; 0ADB 87E8
          std    Y+9, ZH      ; 0ADC 87F9
          rjmp   avr0E19      ; 0ADD C33B
avr0ADE:  cpi    ZL, 0x03     ; 0ADE 30E3
           brne  avr0B1A      ; 0ADF F5D1
          mov    ZL, r17      ; 0AE0 2FE1
          lsl    ZL           ; 0AE1 0FEE
          lds    XL, 0x0653   ; 0AE2 91A0 0653
          add    ZL, XL       ; 0AE4 0FEA
          sts    0x0653, ZL   ; 0AE5 93E0 0653
          lds    XL, 0x0653   ; 0AE7 91A0 0653
          cpi    XL, 0x0A     ; 0AE9 30AA
           brlt  avr0AF5      ; 0AEA F054
          cpi    XL, 0x63     ; 0AEB 36A3
           brge  avr0AF5      ; 0AEC F444
          lds    XL, 0x063F   ; 0AED 91A0 063F
          ldi    ZL, 0x6E     ; 0AEF E6EE
          sub    ZL, XL       ; 0AF0 1BEA
          lds    XL, 0x0653   ; 0AF1 91A0 0653
          cp     ZL, XL       ; 0AF3 17EA
           brge  avr0AFC      ; 0AF4 F43C
avr0AF5:  mov    ZL, r17      ; 0AF5 2FE1
          lsl    ZL           ; 0AF6 0FEE
          lds    XL, 0x0653   ; 0AF7 91A0 0653
          sub    XL, ZL       ; 0AF9 1BAE
          sts    0x0653, XL   ; 0AFA 93A0 0653
avr0AFC:  ldi    ZL, 0x41     ; 0AFC E4E1
          ldi    ZH, 0x06     ; 0AFD E0F6
          st     -Y, ZH       ; 0AFE 93FA
          st     -Y, ZL       ; 0AFF 93EA
          ldi    ZL, 0xA1     ; 0B00 EAE1
          ldi    ZH, 0x02     ; 0B01 E0F2
          st     -Y, ZH       ; 0B02 93FA
          st     -Y, ZL       ; 0B03 93EA
          lds    ZL, 0x0653   ; 0B04 91E0 0653
          call   avr2759      ; 0B06 940E 2759
          call   avr27B5      ; 0B08 940E 27B5
          ldi    r24, 0x04    ; 0B0A E084
          call   avr248B      ; 0B0B 940E 248B
          adiw   YL, 0x08     ; 0B0D 9628
          ldi    XL, 0x41     ; 0B0E E4A1
          ldi    XH, 0x06     ; 0B0F E0B6
          call   avr22E1      ; 0B10 940E 22E1
          lds    ZL, 0x0653   ; 0B12 91E0 0653
          ldi    ZH, 0x00     ; 0B14 E0F0
          sbrc   ZL, 7        ; 0B15 FDE7
          ldi    ZH, 0xFF     ; 0B16 EFFF
          std    Y+10, ZL     ; 0B17 87EA
          std    Y+11, ZH     ; 0B18 87FB
          rjmp   avr0E19      ; 0B19 C2FF
avr0B1A:  cpi    ZL, 0x04     ; 0B1A 30E4
           breq  avr0B1D      ; 0B1B F009
          rjmp   avr0B5D      ; 0B1C C040
avr0B1D:  mov    ZL, r17      ; 0B1D 2FE1
          lds    XL, 0x0654   ; 0B1E 91A0 0654
          add    ZL, XL       ; 0B20 0FEA
          sts    0x0654, ZL   ; 0B21 93E0 0654
          lds    XL, 0x0654   ; 0B23 91A0 0654
          cpi    XL, 0x00     ; 0B25 30A0
           brge  avr0B29      ; 0B26 F414
          ldi    ZL, 0x0A     ; 0B27 E0EA
          rjmp   avr0B2E      ; 0B28 C005
avr0B29:  lds    XL, 0x0654   ; 0B29 91A0 0654
          cpi    XL, 0x0B     ; 0B2B 30AB
           brlt  avr0B30      ; 0B2C F01C
          ldi    ZL, 0x00     ; 0B2D E0E0
avr0B2E:  sts    0x0654, ZL   ; 0B2E 93E0 0654
avr0B30:  lds    ZL, 0x0654   ; 0B30 91E0 0654
          cpi    ZL, 0x00     ; 0B32 30E0
           brne  avr0B37      ; 0B33 F419
          ldi    XL, 0xD4     ; 0B34 EDA4
          ldi    XH, 0x03     ; 0B35 E0B3
          rjmp   avr0B53      ; 0B36 C01C
avr0B37:  ldi    ZL, 0x41     ; 0B37 E4E1
          ldi    ZH, 0x06     ; 0B38 E0F6
          st     -Y, ZH       ; 0B39 93FA
          st     -Y, ZL       ; 0B3A 93EA
          ldi    ZL, 0xEA     ; 0B3B EEEA
          ldi    ZH, 0x03     ; 0B3C E0F3
          st     -Y, ZH       ; 0B3D 93FA
          st     -Y, ZL       ; 0B3E 93EA
          lds    ZL, 0x0654   ; 0B3F 91E0 0654
          call   avr2759      ; 0B41 940E 2759
          call   avr27B5      ; 0B43 940E 27B5
          ldi    r24, 0x04    ; 0B45 E084
          call   avr248B      ; 0B46 940E 248B
          adiw   YL, 0x08     ; 0B48 9628
          ldi    XL, 0x41     ; 0B49 E4A1
          ldi    XH, 0x06     ; 0B4A E0B6
          call   avr22E1      ; 0B4B 940E 22E1
          lds    XL, 0x0654   ; 0B4D 91A0 0654
          cpi    XL, 0x0A     ; 0B4F 30AA
           brge  avr0B55      ; 0B50 F424
          ldi    XL, 0xB3     ; 0B51 EBA3
          ldi    XH, 0x02     ; 0B52 E0B2
avr0B53:  call   avr22F0      ; 0B53 940E 22F0
avr0B55:  lds    ZL, 0x0654   ; 0B55 91E0 0654
          ldi    ZH, 0x00     ; 0B57 E0F0
          sbrc   ZL, 7        ; 0B58 FDE7
          ldi    ZH, 0xFF     ; 0B59 EFFF
          std    Y+12, ZL     ; 0B5A 87EC
          std    Y+13, ZH     ; 0B5B 87FD
          rjmp   avr0E19      ; 0B5C C2BC
avr0B5D:  cpi    ZL, 0x05     ; 0B5D 30E5
           brne  avr0B96      ; 0B5E F5B9
          mov    ZL, r17      ; 0B5F 2FE1
          lds    XL, 0x0655   ; 0B60 91A0 0655
          add    ZL, XL       ; 0B62 0FEA
          sts    0x0655, ZL   ; 0B63 93E0 0655
          lds    XL, 0x0655   ; 0B65 91A0 0655
          cpi    XL, 0x01     ; 0B67 30A1
           brlt  avr0B6B      ; 0B68 F014
          cpi    XL, 0x0B     ; 0B69 30AB
           brlt  avr0B70      ; 0B6A F02C
avr0B6B:  lds    ZL, 0x0655   ; 0B6B 91E0 0655
          sub    ZL, r17      ; 0B6D 1BE1
          sts    0x0655, ZL   ; 0B6E 93E0 0655
avr0B70:  ldi    ZL, 0x41     ; 0B70 E4E1
          ldi    ZH, 0x06     ; 0B71 E0F6
          st     -Y, ZH       ; 0B72 93FA
          st     -Y, ZL       ; 0B73 93EA
          ldi    ZL, 0xA1     ; 0B74 EAE1
          ldi    ZH, 0x02     ; 0B75 E0F2
          st     -Y, ZH       ; 0B76 93FA
          st     -Y, ZL       ; 0B77 93EA
          lds    ZL, 0x0655   ; 0B78 91E0 0655
          call   avr2759      ; 0B7A 940E 2759
          call   avr27B5      ; 0B7C 940E 27B5
          ldi    r24, 0x04    ; 0B7E E084
          call   avr248B      ; 0B7F 940E 248B
          adiw   YL, 0x08     ; 0B81 9628
          ldi    XL, 0x41     ; 0B82 E4A1
          ldi    XH, 0x06     ; 0B83 E0B6
          call   avr22E1      ; 0B84 940E 22E1
          lds    XL, 0x0655   ; 0B86 91A0 0655
          cpi    XL, 0x0A     ; 0B88 30AA
           brge  avr0B8E      ; 0B89 F424
          ldi    XL, 0xB3     ; 0B8A EBA3
          ldi    XH, 0x02     ; 0B8B E0B2
          call   avr22F0      ; 0B8C 940E 22F0
avr0B8E:  lds    ZL, 0x0655   ; 0B8E 91E0 0655
          ldi    ZH, 0x00     ; 0B90 E0F0
          sbrc   ZL, 7        ; 0B91 FDE7
          ldi    ZH, 0xFF     ; 0B92 EFFF
          std    Y+14, ZL     ; 0B93 87EE
          std    Y+15, ZH     ; 0B94 87FF
          rjmp   avr0E19      ; 0B95 C283
avr0B96:  cpi    ZL, 0x06     ; 0B96 30E6
           breq  avr0B99      ; 0B97 F009
          rjmp   avr0BD7      ; 0B98 C03E
avr0B99:  mov    ZL, r17      ; 0B99 2FE1
          lds    XL, 0x0640   ; 0B9A 91A0 0640
          add    ZL, XL       ; 0B9C 0FEA
          sts    0x0640, ZL   ; 0B9D 93E0 0640
          lds    XL, 0x0640   ; 0B9F 91A0 0640
          cpi    XL, 0x00     ; 0BA1 30A0
           brlt  avr0BA5      ; 0BA2 F014
          cpi    XL, 0x1F     ; 0BA3 31AF
           brlt  avr0BAA      ; 0BA4 F02C
avr0BA5:  lds    ZL, 0x0640   ; 0BA5 91E0 0640
          sub    ZL, r17      ; 0BA7 1BE1
          sts    0x0640, ZL   ; 0BA8 93E0 0640
avr0BAA:  lds    ZL, 0x0640   ; 0BAA 91E0 0640
          cpi    ZL, 0x00     ; 0BAC 30E0
           brne  avr0BB1      ; 0BAD F419
          ldi    XL, 0xD4     ; 0BAE EDA4
          ldi    XH, 0x03     ; 0BAF E0B3
          rjmp   avr0BCD      ; 0BB0 C01C
avr0BB1:  ldi    ZL, 0x41     ; 0BB1 E4E1
          ldi    ZH, 0x06     ; 0BB2 E0F6
          st     -Y, ZH       ; 0BB3 93FA
          st     -Y, ZL       ; 0BB4 93EA
          ldi    ZL, 0xEA     ; 0BB5 EEEA
          ldi    ZH, 0x03     ; 0BB6 E0F3
          st     -Y, ZH       ; 0BB7 93FA
          st     -Y, ZL       ; 0BB8 93EA
          lds    ZL, 0x0640   ; 0BB9 91E0 0640
          call   avr2759      ; 0BBB 940E 2759
          call   avr27B5      ; 0BBD 940E 27B5
          ldi    r24, 0x04    ; 0BBF E084
          call   avr248B      ; 0BC0 940E 248B
          adiw   YL, 0x08     ; 0BC2 9628
          ldi    XL, 0x41     ; 0BC3 E4A1
          ldi    XH, 0x06     ; 0BC4 E0B6
          call   avr22E1      ; 0BC5 940E 22E1
          lds    XL, 0x0640   ; 0BC7 91A0 0640
          cpi    XL, 0x0A     ; 0BC9 30AA
           brge  avr0BCF      ; 0BCA F424
          ldi    XL, 0xB3     ; 0BCB EBA3
          ldi    XH, 0x02     ; 0BCC E0B2
avr0BCD:  call   avr22F0      ; 0BCD 940E 22F0
avr0BCF:  lds    ZL, 0x0640   ; 0BCF 91E0 0640
          ldi    ZH, 0x00     ; 0BD1 E0F0
          sbrc   ZL, 7        ; 0BD2 FDE7
          ldi    ZH, 0xFF     ; 0BD3 EFFF
          std    Y+16, ZL     ; 0BD4 8BE8
          std    Y+17, ZH     ; 0BD5 8BF9
          rjmp   avr0E19      ; 0BD6 C242
avr0BD7:  cpi    ZL, 0x07     ; 0BD7 30E7
           breq  avr0BDA      ; 0BD8 F009
          rjmp   avr0C25      ; 0BD9 C04B
avr0BDA:  mov    ZL, r17      ; 0BDA 2FE1
          lds    XL, 0x063C   ; 0BDB 91A0 063C
          add    ZL, XL       ; 0BDD 0FEA
          sts    0x063C, ZL   ; 0BDE 93E0 063C
          lds    XL, 0x063C   ; 0BE0 91A0 063C
          cpi    XL, 0x00     ; 0BE2 30A0
           brlt  avr0BE6      ; 0BE3 F014
          cpi    XL, 0x0B     ; 0BE4 30AB
           brlt  avr0BEB      ; 0BE5 F02C
avr0BE6:  lds    ZL, 0x063C   ; 0BE6 91E0 063C
          sub    ZL, r17      ; 0BE8 1BE1
          sts    0x063C, ZL   ; 0BE9 93E0 063C
avr0BEB:  lds    XL, 0x063C   ; 0BEB 91A0 063C
          cpi    XL, 0x01     ; 0BED 30A1
           brlt  avr0BF6      ; 0BEE F03C
          lds    ZL, 0x063C   ; 0BEF 91E0 063C
          ldi    XL, 0x0E     ; 0BF1 E0AE
          muls   ZL, XL       ; 0BF2 02EA
          movw   ZL r0        ; 0BF3 01F0
          subi   ZL, 0x8E     ; 0BF4 58EE
          rjmp   avr0BF7      ; 0BF5 C001
avr0BF6:  ldi    ZL, 0x00     ; 0BF6 E0E0
avr0BF7:  out    ?0x27?, ZL   ; 0BF7 BDE7
          lds    ZL, 0x063C   ; 0BF8 91E0 063C
          cpi    ZL, 0x00     ; 0BFA 30E0
           brne  avr0BFF      ; 0BFB F419
          ldi    XL, 0xD4     ; 0BFC EDA4
          ldi    XH, 0x03     ; 0BFD E0B3
          rjmp   avr0C1B      ; 0BFE C01C
avr0BFF:  ldi    ZL, 0x41     ; 0BFF E4E1
          ldi    ZH, 0x06     ; 0C00 E0F6
          st     -Y, ZH       ; 0C01 93FA
          st     -Y, ZL       ; 0C02 93EA
          ldi    ZL, 0xEA     ; 0C03 EEEA
          ldi    ZH, 0x03     ; 0C04 E0F3
          st     -Y, ZH       ; 0C05 93FA
          st     -Y, ZL       ; 0C06 93EA
          lds    ZL, 0x063C   ; 0C07 91E0 063C
          call   avr2759      ; 0C09 940E 2759
          call   avr27B5      ; 0C0B 940E 27B5
          ldi    r24, 0x04    ; 0C0D E084
          call   avr248B      ; 0C0E 940E 248B
          adiw   YL, 0x08     ; 0C10 9628
          ldi    XL, 0x41     ; 0C11 E4A1
          ldi    XH, 0x06     ; 0C12 E0B6
          call   avr22E1      ; 0C13 940E 22E1
          lds    XL, 0x063C   ; 0C15 91A0 063C
          cpi    XL, 0x0A     ; 0C17 30AA
           brge  avr0C1D      ; 0C18 F424
          ldi    XL, 0xB3     ; 0C19 EBA3
          ldi    XH, 0x02     ; 0C1A E0B2
avr0C1B:  call   avr22F0      ; 0C1B 940E 22F0
avr0C1D:  lds    ZL, 0x063C   ; 0C1D 91E0 063C
          ldi    ZH, 0x00     ; 0C1F E0F0
          sbrc   ZL, 7        ; 0C20 FDE7
          ldi    ZH, 0xFF     ; 0C21 EFFF
          std    Y+18, ZL     ; 0C22 8BEA
          std    Y+19, ZH     ; 0C23 8BFB
          rjmp   avr0E19      ; 0C24 C1F4
avr0C25:  cpi    ZL, 0x08     ; 0C25 30E8
           brne  avr0C5A      ; 0C26 F599
          mov    ZL, r17      ; 0C27 2FE1
          lds    XL, 0x063E   ; 0C28 91A0 063E
          add    ZL, XL       ; 0C2A 0FEA
          sts    0x063E, ZL   ; 0C2B 93E0 063E
          lds    XL, 0x063E   ; 0C2D 91A0 063E
          cpi    XL, 0x00     ; 0C2F 30A0
           brlt  avr0C33      ; 0C30 F014
          cpi    XL, 0x33     ; 0C31 33A3
           brlt  avr0C38      ; 0C32 F02C
avr0C33:  lds    ZL, 0x063E   ; 0C33 91E0 063E
          sub    ZL, r17      ; 0C35 1BE1
          sts    0x063E, ZL   ; 0C36 93E0 063E
avr0C38:  lds    ZL, 0x063E   ; 0C38 91E0 063E
          lsl    ZL           ; 0C3A 0FEE
          out    OCR1BL, ZL   ; 0C3B BDE8
          ldi    ZL, 0x41     ; 0C3C E4E1
          ldi    ZH, 0x06     ; 0C3D E0F6
          st     -Y, ZH       ; 0C3E 93FA
          st     -Y, ZL       ; 0C3F 93EA
          ldi    ZL, 0xEA     ; 0C40 EEEA
          ldi    ZH, 0x03     ; 0C41 E0F3
          st     -Y, ZH       ; 0C42 93FA
          st     -Y, ZL       ; 0C43 93EA
          lds    ZL, 0x063E   ; 0C44 91E0 063E
          call   avr2759      ; 0C46 940E 2759
          call   avr27B5      ; 0C48 940E 27B5
          ldi    r24, 0x04    ; 0C4A E084
          call   avr248B      ; 0C4B 940E 248B
          adiw   YL, 0x08     ; 0C4D 9628
          ldi    XL, 0x41     ; 0C4E E4A1
          ldi    XH, 0x06     ; 0C4F E0B6
          call   avr22E1      ; 0C50 940E 22E1
          lds    ZL, 0x063E   ; 0C52 91E0 063E
          ldi    ZH, 0x00     ; 0C54 E0F0
          sbrc   ZL, 7        ; 0C55 FDE7
          ldi    ZH, 0xFF     ; 0C56 EFFF
          std    Y+20, ZL     ; 0C57 8BEC
          std    Y+21, ZH     ; 0C58 8BFD
          rjmp   avr0E19      ; 0C59 C1BF
avr0C5A:  cpi    ZL, 0x09     ; 0C5A 30E9
           breq  avr0C5D      ; 0C5B F009
          rjmp   avr0C9B      ; 0C5C C03E
avr0C5D:  mov    ZL, r17      ; 0C5D 2FE1
          lds    XL, 0x063D   ; 0C5E 91A0 063D
          add    ZL, XL       ; 0C60 0FEA
          sts    0x063D, ZL   ; 0C61 93E0 063D
          lds    XL, 0x063D   ; 0C63 91A0 063D
          cpi    XL, 0x00     ; 0C65 30A0
           brlt  avr0C69      ; 0C66 F014
          cpi    XL, 0x0B     ; 0C67 30AB
           brlt  avr0C6E      ; 0C68 F02C
avr0C69:  lds    ZL, 0x063D   ; 0C69 91E0 063D
          sub    ZL, r17      ; 0C6B 1BE1
          sts    0x063D, ZL   ; 0C6C 93E0 063D
avr0C6E:  lds    ZL, 0x063D   ; 0C6E 91E0 063D
          cpi    ZL, 0x00     ; 0C70 30E0
           brne  avr0C75      ; 0C71 F419
          ldi    XL, 0xD4     ; 0C72 EDA4
          ldi    XH, 0x03     ; 0C73 E0B3
          rjmp   avr0C91      ; 0C74 C01C
avr0C75:  ldi    ZL, 0x41     ; 0C75 E4E1
          ldi    ZH, 0x06     ; 0C76 E0F6
          st     -Y, ZH       ; 0C77 93FA
          st     -Y, ZL       ; 0C78 93EA
          ldi    ZL, 0xEA     ; 0C79 EEEA
          ldi    ZH, 0x03     ; 0C7A E0F3
          st     -Y, ZH       ; 0C7B 93FA
          st     -Y, ZL       ; 0C7C 93EA
          lds    ZL, 0x063D   ; 0C7D 91E0 063D
          call   avr2759      ; 0C7F 940E 2759
          call   avr27B5      ; 0C81 940E 27B5
          ldi    r24, 0x04    ; 0C83 E084
          call   avr248B      ; 0C84 940E 248B
          adiw   YL, 0x08     ; 0C86 9628
          ldi    XL, 0x41     ; 0C87 E4A1
          ldi    XH, 0x06     ; 0C88 E0B6
          call   avr22E1      ; 0C89 940E 22E1
          lds    XL, 0x063D   ; 0C8B 91A0 063D
          cpi    XL, 0x0A     ; 0C8D 30AA
           brge  avr0C93      ; 0C8E F424
          ldi    XL, 0xB3     ; 0C8F EBA3
          ldi    XH, 0x02     ; 0C90 E0B2
avr0C91:  call   avr22F0      ; 0C91 940E 22F0
avr0C93:  lds    ZL, 0x063D   ; 0C93 91E0 063D
          ldi    ZH, 0x00     ; 0C95 E0F0
          sbrc   ZL, 7        ; 0C96 FDE7
          ldi    ZH, 0xFF     ; 0C97 EFFF
          std    Y+22, ZL     ; 0C98 8BEE
          std    Y+23, ZH     ; 0C99 8BFF
          rjmp   avr0E19      ; 0C9A C17E
avr0C9B:  cpi    ZL, 0x0A     ; 0C9B 30EA
           brne  avr0CCC      ; 0C9C F579
          mov    ZL, r17      ; 0C9D 2FE1
          lds    XL, 0x0652   ; 0C9E 91A0 0652
          add    ZL, XL       ; 0CA0 0FEA
          sts    0x0652, ZL   ; 0CA1 93E0 0652
          lds    XL, 0x0652   ; 0CA3 91A0 0652
          cpi    XL, 0x01     ; 0CA5 30A1
           brlt  avr0CA9      ; 0CA6 F014
          cpi    XL, 0x0C     ; 0CA7 30AC
           brlt  avr0CAE      ; 0CA8 F02C
avr0CA9:  lds    ZL, 0x0652   ; 0CA9 91E0 0652
          sub    ZL, r17      ; 0CAB 1BE1
          sts    0x0652, ZL   ; 0CAC 93E0 0652
avr0CAE:  ldi    ZL, 0x41     ; 0CAE E4E1
          ldi    ZH, 0x06     ; 0CAF E0F6
          st     -Y, ZH       ; 0CB0 93FA
          st     -Y, ZL       ; 0CB1 93EA
          ldi    ZL, 0xEA     ; 0CB2 EEEA
          ldi    ZH, 0x03     ; 0CB3 E0F3
          st     -Y, ZH       ; 0CB4 93FA
          st     -Y, ZL       ; 0CB5 93EA
          lds    ZL, 0x0652   ; 0CB6 91E0 0652
          call   avr2759      ; 0CB8 940E 2759
          call   avr27B5      ; 0CBA 940E 27B5
          ldi    r24, 0x04    ; 0CBC E084
          call   avr248B      ; 0CBD 940E 248B
          adiw   YL, 0x08     ; 0CBF 9628
          ldi    XL, 0x41     ; 0CC0 E4A1
          ldi    XH, 0x06     ; 0CC1 E0B6
          call   avr22E1      ; 0CC2 940E 22E1
          lds    ZL, 0x0652   ; 0CC4 91E0 0652
          ldi    ZH, 0x00     ; 0CC6 E0F0
          sbrc   ZL, 7        ; 0CC7 FDE7
          ldi    ZH, 0xFF     ; 0CC8 EFFF
          std    Y+24, ZL     ; 0CC9 8FE8
          std    Y+25, ZH     ; 0CCA 8FF9
          rjmp   avr0E19      ; 0CCB C14D
avr0CCC:  cpi    ZL, 0x0B     ; 0CCC 30EB
           breq  avr0CCF      ; 0CCD F009
          rjmp   avr0D7F      ; 0CCE C0B0
avr0CCF:  ldd    ZL, Y+26     ; 0CCF 8DEA
          ldd    ZH, Y+27     ; 0CD0 8DFB
          sbiw   ZL, 0x00     ; 0CD1 9730
           breq  avr0CE9      ; 0CD2 F0B1
          call   avr22AD      ; 0CD3 940E 22AD
          ldi    XL, 0xEE     ; 0CD5 EEAE
          ldi    XH, 0x03     ; 0CD6 E0B3
          call   avr22F0      ; 0CD7 940E 22F0
          rcall  avr0719      ; 0CD9 DA3F
          rcall  avr078A      ; 0CDA DAAF
          cpi    ZL, 0x00     ; 0CDB 30E0
           brne  avr0CE9      ; 0CDC F461
avr0CDD:  ldi    r16, 0x01    ; 0CDD E001
          call   avr22AD      ; 0CDE 940E 22AD
          ldi    XL, 0xFE     ; 0CE0 EFAE
          ldi    XH, 0x03     ; 0CE1 E0B3
          call   avr22F0      ; 0CE2 940E 22F0
          ldi    XL, 0xDC     ; 0CE4 EDAC
          ldi    XH, 0x05     ; 0CE5 E0B5
          call   avr2571      ; 0CE6 940E 2571
          rjmp   avr0943      ; 0CE8 CC5A
avr0CE9:  call   avr22AD      ; 0CE9 940E 22AD
          ldi    XL, 0x0F     ; 0CEB E0AF
          ldi    XH, 0x04     ; 0CEC E0B4
          call   avr22F0      ; 0CED 940E 22F0
          rcall  avr0719      ; 0CEF DA29
          ldi    ZL, 0x00     ; 0CF0 E0E0
          sts    0x061B, ZL   ; 0CF1 93E0 061B
avr0CF3:  lds    XL, 0x061B   ; 0CF3 91A0 061B
          cpi    XL, 0x10     ; 0CF5 31A0
           brsh  avr0D0F      ; 0CF6 F4C0
          lds    ZL, 0x061B   ; 0CF7 91E0 061B
          ldi    XL, 0x6F     ; 0CF9 E6AF
          ldi    XH, 0x04     ; 0CFA E0B4
          ldi    ZH, 0x00     ; 0CFB E0F0
          lsl    ZL           ; 0CFC 0FEE
          rol    ZH           ; 0CFD 1FFF
          add    XL, ZL       ; 0CFE 0FAE
          adc    XH, ZH       ; 0CFF 1FBF
          lds    ZL, 0x061B   ; 0D00 91E0 061B
          ldi    ZH, 0x00     ; 0D02 E0F0
          subi   ZL, 0xD4     ; 0D03 5DE4
          sbci   ZH, 0xF9     ; 0D04 4FF9
          ld     ZL, Z        ; 0D05 81E0
          ldi    ZH, 0x00     ; 0D06 E0F0
          st     X+, ZL       ; 0D07 93ED
          st     X, ZH        ; 0D08 93FC
          lds    ZL, 0x061B   ; 0D09 91E0 061B
          subi   ZL, 0xFF     ; 0D0B 5FEF
          sts    0x061B, ZL   ; 0D0C 93E0 061B
          rjmp   avr0CF3      ; 0D0E CFE4
avr0D0F:  call   avr22AD      ; 0D0F 940E 22AD
          ldi    XL, 0x1F     ; 0D11 E1AF
          ldi    XH, 0x04     ; 0D12 E0B4
          call   avr22F0      ; 0D13 940E 22F0
          rcall  avr0719      ; 0D15 DA03
          ldi    ZL, 0x00     ; 0D16 E0E0
          sts    0x061B, ZL   ; 0D17 93E0 061B
avr0D19:  lds    XL, 0x061B   ; 0D19 91A0 061B
          cpi    XL, 0x10     ; 0D1B 31A0
           brsh  avr0D39      ; 0D1C F4E0
          lds    ZL, 0x061B   ; 0D1D 91E0 061B
          ldi    ZH, 0x00     ; 0D1F E0F0
          subi   ZL, 0xD4     ; 0D20 5DE4
          sbci   ZH, 0xF9     ; 0D21 4FF9
          ld     r0, Z        ; 0D22 8000
          lds    ZL, 0x061B   ; 0D23 91E0 061B
          ldi    XL, 0x6F     ; 0D25 E6AF
          ldi    XH, 0x04     ; 0D26 E0B4
          ldi    ZH, 0x00     ; 0D27 E0F0
          lsl    ZL           ; 0D28 0FEE
          rol    ZH           ; 0D29 1FFF
          add    XL, ZL       ; 0D2A 0FAE
          adc    XH, ZH       ; 0D2B 1FBF
          call   avr27AD      ; 0D2C 940E 27AD
          mov    XL, r0       ; 0D2E 2DA0
          ldi    XH, 0x00     ; 0D2F E0B0
          cp     ZL, XL       ; 0D30 17EA
          cpc    ZH, XH       ; 0D31 07FB
           brne  avr0D39      ; 0D32 F431
          lds    ZL, 0x061B   ; 0D33 91E0 061B
          subi   ZL, 0xFF     ; 0D35 5FEF
          sts    0x061B, ZL   ; 0D36 93E0 061B
          rjmp   avr0D19      ; 0D38 CFE0
avr0D39:  lds    XL, 0x061B   ; 0D39 91A0 061B
          cpi    XL, 0x10     ; 0D3B 31A0
           breq  avr0D3E      ; 0D3C F009
          rjmp   avr0CDD      ; 0D3D CF9F
avr0D3E:  ldi    ZL, 0x00     ; 0D3E E0E0
          sts    0x061B, ZL   ; 0D3F 93E0 061B
avr0D41:  lds    XL, 0x061B   ; 0D41 91A0 061B
          cpi    XL, 0x10     ; 0D43 31A0
           brsh  avr0D66      ; 0D44 F508
          ldi    XH, 0x00     ; 0D45 E0B0
          subi   XL, 0xF0     ; 0D46 5FA0
          sbci   XH, 0xFF     ; 0D47 4FBF
          call   avr27D0      ; 0D48 940E 27D0
          mov    XL, ZL       ; 0D4A 2FAE
          lds    ZL, 0x061B   ; 0D4B 91E0 061B
          ldi    ZH, 0x00     ; 0D4D E0F0
          subi   ZL, 0xD4     ; 0D4E 5DE4
          sbci   ZH, 0xF9     ; 0D4F 4FF9
          ld     ZL, Z        ; 0D50 81E0
          cp     ZL, XL       ; 0D51 17EA
           breq  avr0D60      ; 0D52 F069
          lds    XL, 0x061B   ; 0D53 91A0 061B
          ldi    XH, 0x00     ; 0D55 E0B0
          subi   XL, 0xF0     ; 0D56 5FA0
          sbci   XH, 0xFF     ; 0D57 4FBF
          lds    ZL, 0x061B   ; 0D58 91E0 061B
          ldi    ZH, 0x00     ; 0D5A E0F0
          subi   ZL, 0xD4     ; 0D5B 5DE4
          sbci   ZH, 0xF9     ; 0D5C 4FF9
          ld     ZL, Z        ; 0D5D 81E0
          call   avr27E4      ; 0D5E 940E 27E4
avr0D60:  lds    ZL, 0x061B   ; 0D60 91E0 061B
          subi   ZL, 0xFF     ; 0D62 5FEF
          sts    0x061B, ZL   ; 0D63 93E0 061B
          rjmp   avr0D41      ; 0D65 CFDB
avr0D66:  call   avr22AD      ; 0D66 940E 22AD
          ldi    XL, 0x30     ; 0D68 E3A0
          ldi    XH, 0x04     ; 0D69 E0B4
          call   avr22F0      ; 0D6A 940E 22F0
          ldi    XL, 0x10     ; 0D6C E1A0
          ldi    XH, 0x00     ; 0D6D E0B0
          call   avr27D0      ; 0D6E 940E 27D0
          cpi    ZL, 0x00     ; 0D70 30E0
           breq  avr0D75      ; 0D71 F019
          ldi    ZL, 0x01     ; 0D72 E0E1
          ldi    ZH, 0x00     ; 0D73 E0F0
          rjmp   avr0D77      ; 0D74 C002
avr0D75:  ldi    ZL, 0x00     ; 0D75 E0E0
          ldi    ZH, 0x00     ; 0D76 E0F0
avr0D77:  std    Y+26, ZL     ; 0D77 8FEA
          std    Y+27, ZH     ; 0D78 8FFB
          ldi    XL, 0xDC     ; 0D79 EDAC
          ldi    XH, 0x05     ; 0D7A E0B5
          call   avr2571      ; 0D7B 940E 2571
          ldi    r16, 0x01    ; 0D7D E001
          rjmp   avr0943      ; 0D7E CBC4
avr0D7F:  cpi    ZL, 0x0C     ; 0D7F 30EC
           breq  avr0D82      ; 0D80 F009
          rjmp   avr0E19      ; 0D81 C097
avr0D82:  call   avr22AD      ; 0D82 940E 22AD
          ldi    XL, 0x56     ; 0D84 E5A6
          ldi    XH, 0x06     ; 0D85 E0B6
          call   avr22E1      ; 0D86 940E 22E1
          ldi    XL, 0x67     ; 0D88 E6A7
          ldi    XH, 0x06     ; 0D89 E0B6
          call   avr22E1      ; 0D8A 940E 22E1
          ldi    XL, 0xCF     ; 0D8C ECAF
          ldi    XH, 0x07     ; 0D8D E0B7
          call   avr2571      ; 0D8E 940E 2571
          call   avr22AD      ; 0D90 940E 22AD
          movw   XL YL        ; 0D92 01DE
          subi   XL, 0xB7     ; 0D93 5BA7
          sbci   XH, 0xFF     ; 0D94 4FBF
          call   avr22E1      ; 0D95 940E 22E1
          ldi    XL, 0x2A     ; 0D97 E2AA
          ldi    XH, 0x01     ; 0D98 E0B1
          call   avr2571      ; 0D99 940E 2571
          ldi    ZL, 0x00     ; 0D9B E0E0
          sts    0x061B, ZL   ; 0D9C 93E0 061B
avr0D9E:  lds    XL, 0x061B   ; 0D9E 91A0 061B
          cpi    XL, 0x10     ; 0DA0 31A0
           brsh  avr0DDA      ; 0DA1 F5C0
          ldi    ZL, 0x00     ; 0DA2 E0E0
          st     -Y, ZL       ; 0DA3 93EA
          ldi    XL, 0x01     ; 0DA4 E0A1
          call   avr229C      ; 0DA5 940E 229C
          ldi    XL, 0x41     ; 0DA7 E4A1
          ldi    XH, 0x04     ; 0DA8 E0B4
          call   avr22F0      ; 0DA9 940E 22F0
          lds    XL, 0x061B   ; 0DAB 91A0 061B
          ldi    ZL, 0x0F     ; 0DAD E0EF
          sub    ZL, XL       ; 0DAE 1BEA
          st     -Y, ZL       ; 0DAF 93EA
          ldi    XL, 0x01     ; 0DB0 E0A1
          call   avr229C      ; 0DB1 940E 229C
          ldi    XL, 0x0A     ; 0DB3 E0AA
          ldi    XH, 0x00     ; 0DB4 E0B0
          call   avr2571      ; 0DB5 940E 2571
          ldi    ZL, 0x00     ; 0DB7 E0E0
          sts    0x0627, ZL   ; 0DB8 93E0 0627
avr0DBA:  lds    ZL, 0x061B   ; 0DBA 91E0 061B
          lds    XL, 0x0627   ; 0DBC 91A0 0627
          cp     ZL, XL       ; 0DBE 17EA
           brlo  avr0DD0      ; 0DBF F080
          lds    ZL, 0x0627   ; 0DC0 91E0 0627
          ldi    ZH, 0x00     ; 0DC2 E0F0
          movw   XL YL        ; 0DC3 01DE
          adiw   XL, 0x38     ; 0DC4 96D8
          add    XL, ZL       ; 0DC5 0FAE
          adc    XH, ZH       ; 0DC6 1FBF
          ld     XL, X        ; 0DC7 91AC
          call   avr22C1      ; 0DC8 940E 22C1
          lds    ZL, 0x0627   ; 0DCA 91E0 0627
          subi   ZL, 0xFF     ; 0DCC 5FEF
          sts    0x0627, ZL   ; 0DCD 93E0 0627
          rjmp   avr0DBA      ; 0DCF CFEA
avr0DD0:  ldi    XL, 0x64     ; 0DD0 E6A4
          ldi    XH, 0x00     ; 0DD1 E0B0
          call   avr2571      ; 0DD2 940E 2571
          lds    ZL, 0x061B   ; 0DD4 91E0 061B
          subi   ZL, 0xFF     ; 0DD6 5FEF
          sts    0x061B, ZL   ; 0DD7 93E0 061B
          rjmp   avr0D9E      ; 0DD9 CFC4
avr0DDA:  ldi    ZL, 0x00     ; 0DDA E0E0
          sts    0x061B, ZL   ; 0DDB 93E0 061B
avr0DDD:  lds    XL, 0x061B   ; 0DDD 91A0 061B
          cpi    XL, 0x07     ; 0DDF 30A7
           brsh  avr0E13      ; 0DE0 F590
          ldi    ZL, 0x01     ; 0DE1 E0E1
          sub    ZL, r16      ; 0DE2 1BE0
          mov    r16, ZL      ; 0DE3 2F0E
          ldi    ZL, 0x09     ; 0DE4 E0E9
          st     -Y, ZL       ; 0DE5 93EA
          ldi    XL, 0x01     ; 0DE6 E0A1
          call   avr229C      ; 0DE7 940E 229C
          cpi    r16, 0x00    ; 0DE9 3000
           brne  avr0DF2      ; 0DEA F439
          ldi    XL, 0xC0     ; 0DEB ECA0
          ldi    XH, 0x02     ; 0DEC E0B2
          call   avr22F0      ; 0DED 940E 22F0
          ldi    XL, 0xC8     ; 0DEF ECA8
          ldi    XH, 0x00     ; 0DF0 E0B0
          rjmp   avr0E0B      ; 0DF1 C019
avr0DF2:  ldi    ZL, 0x09     ; 0DF2 E0E9
          sts    0x0627, ZL   ; 0DF3 93E0 0627
avr0DF5:  lds    XL, 0x0627   ; 0DF5 91A0 0627
          cpi    XL, 0x0D     ; 0DF7 30AD
           brsh  avr0E09      ; 0DF8 F480
          lds    ZL, 0x0627   ; 0DF9 91E0 0627
          ldi    ZH, 0x00     ; 0DFB E0F0
          movw   XL YL        ; 0DFC 01DE
          adiw   XL, 0x38     ; 0DFD 96D8
          add    XL, ZL       ; 0DFE 0FAE
          adc    XH, ZH       ; 0DFF 1FBF
          ld     XL, X        ; 0E00 91AC
          call   avr22C1      ; 0E01 940E 22C1
          lds    ZL, 0x0627   ; 0E03 91E0 0627
          subi   ZL, 0xFF     ; 0E05 5FEF
          sts    0x0627, ZL   ; 0E06 93E0 0627
          rjmp   avr0DF5      ; 0E08 CFEC
avr0E09:  ldi    XL, 0xF4     ; 0E09 EFA4
          ldi    XH, 0x01     ; 0E0A E0B1
avr0E0B:  call   avr2571      ; 0E0B 940E 2571
          lds    ZL, 0x061B   ; 0E0D 91E0 061B
          subi   ZL, 0xFF     ; 0E0F 5FEF
          sts    0x061B, ZL   ; 0E10 93E0 061B
          rjmp   avr0DDD      ; 0E12 CFCA
avr0E13:  ldi    XL, 0xE6     ; 0E13 EEA6
          ldi    XH, 0x03     ; 0E14 E0B3
          call   avr2571      ; 0E15 940E 2571
          ldi    r16, 0x01    ; 0E17 E001
          rjmp   avr0943      ; 0E18 CB2A
avr0E19:  sbis   ?0x06?, 5    ; 0E19 9B35
          rjmp   avr0E1D      ; 0E1A C002
          sbic   ?0x06?, 3    ; 0E1B 9933
          rjmp   avr0E1F      ; 0E1C C002
avr0E1D:  ldi    ZL, 0x01     ; 0E1D E0E1
          rjmp   avr0E20      ; 0E1E C001
avr0E1F:  ldi    ZL, 0x00     ; 0E1F E0E0
avr0E20:  mov    r19, ZL      ; 0E20 2F3E
          cpi    r16, 0x00    ; 0E21 3000
           breq  avr0E26      ; 0E22 F019
          ldi    XL, 0x2C     ; 0E23 E2AC
          ldi    XH, 0x01     ; 0E24 E0B1
          rjmp   avr0E44      ; 0E25 C01E
avr0E26:  sbis   ?0x06?, 2    ; 0E26 9B32
          rjmp   avr0E2A      ; 0E27 C002
          sbic   ?0x06?, 4    ; 0E28 9934
          rjmp   avr0E2C      ; 0E29 C002
avr0E2A:  ldi    XL, 0xE1     ; 0E2A EEA1
          rjmp   avr0E43      ; 0E2B C017
avr0E2C:  lds    XL, 0x061E   ; 0E2C 91A0 061E
          cpi    XL, 0x00     ; 0E2E 30A0
           brne  avr0E34      ; 0E2F F421
          cpi    r19, 0x00    ; 0E30 3030
           breq  avr0E34      ; 0E31 F011
          cpi    r18, 0x00    ; 0E32 3020
           brne  avr0E35      ; 0E33 F409
avr0E34:  rjmp   avr0E37      ; 0E34 C002
avr0E35:  ldi    XL, 0x0A     ; 0E35 E0AA
          rjmp   avr0E43      ; 0E36 C00C
avr0E37:  lds    XL, 0x061E   ; 0E37 91A0 061E
          cpi    XL, 0x01     ; 0E39 30A1
           brne  avr0E3F      ; 0E3A F421
          cpi    r19, 0x00    ; 0E3B 3030
           breq  avr0E3F      ; 0E3C F011
          cpi    r18, 0x00    ; 0E3D 3020
           brne  avr0E40      ; 0E3E F409
avr0E3F:  rjmp   avr0E42      ; 0E3F C002
avr0E40:  ldi    XL, 0x64     ; 0E40 E6A4
          rjmp   avr0E43      ; 0E41 C001
avr0E42:  ldi    XL, 0xA5     ; 0E42 EAA5
avr0E43:  ldi    XH, 0x00     ; 0E43 E0B0
avr0E44:  call   avr2571      ; 0E44 940E 2571
          cpi    r19, 0x00    ; 0E46 3030
           breq  avr0E4D      ; 0E47 F029
          sbis   ?0x06?, 5    ; 0E48 9B35
          rjmp   avr0E4C      ; 0E49 C002
          sbic   ?0x06?, 3    ; 0E4A 9933
          rjmp   avr0E4D      ; 0E4B C001
avr0E4C:  rjmp   avr0E4E      ; 0E4C C001
avr0E4D:  rjmp   avr0E50      ; 0E4D C002
avr0E4E:  ldi    ZL, 0x01     ; 0E4E E0E1
          rjmp   avr0E51      ; 0E4F C001
avr0E50:  ldi    ZL, 0x00     ; 0E50 E0E0
avr0E51:  mov    r18, ZL      ; 0E51 2F2E
          ldi    r16, 0x00    ; 0E52 E000
          sbic   ?0x03?, 5    ; 0E53 991D
          rjmp   avr0FB7      ; 0E54 C162
          movw   ZL r8        ; 0E55 01F4
          clr    r22          ; 0E56 2766
          clr    r23          ; 0E57 2777
          call   avr25F8      ; 0E58 940E 25F8
          movw   XL ZL        ; 0E5A 01DF
          movw   r24 r22      ; 0E5B 01CB
          call   avr24C7      ; 0E5C 940E 24C7
          ldi    XL, 0x81     ; 0E5E E8A1
          ldi    XH, 0x04     ; 0E5F E0B4
          ldi    r24, 0xB5    ; 0E60 EB85
          ldi    r25, 0x3F    ; 0E61 E39F
          call   avr2682      ; 0E62 940E 2682
          push   r23          ; 0E64 937F
          push   r22          ; 0E65 936F
          push   ZH           ; 0E66 93FF
          push   ZL           ; 0E67 93EF
          movw   ZL r4        ; 0E68 01F2
          clr    r22          ; 0E69 2766
          clr    r23          ; 0E6A 2777
          call   avr25F8      ; 0E6B 940E 25F8
          movw   XL ZL        ; 0E6D 01DF
          movw   r24 r22      ; 0E6E 01CB
          call   avr24C7      ; 0E6F 940E 24C7
          pop    XL           ; 0E71 91AF
          pop    XH           ; 0E72 91BF
          pop    r24          ; 0E73 918F
          pop    r25          ; 0E74 919F
          call   avr2632      ; 0E75 940E 2632
          movw   XL ZL        ; 0E77 01DF
          movw   r24 r22      ; 0E78 01CB
          ldi    ZL, 0x00     ; 0E79 E0E0
          ldi    ZH, 0x00     ; 0E7A E0F0
          ldi    r22, 0x68    ; 0E7B E668
          ldi    r23, 0x41    ; 0E7C E471
          call   avr2715      ; 0E7D 940E 2715
           breq  avr0E81      ; 0E7F F009
           brsh  avr0E82      ; 0E80 F408
avr0E81:  rjmp   avr0E8E      ; 0E81 C00C
avr0E82:  call   avr22AD      ; 0E82 940E 22AD
          ldi    XL, 0x52     ; 0E84 E5A2
          ldi    XH, 0x04     ; 0E85 E0B4
          call   avr22F0      ; 0E86 940E 22F0
          ldi    XL, 0xDC     ; 0E88 EDAC
          ldi    XH, 0x05     ; 0E89 E0B5
          call   avr2571      ; 0E8A 940E 2571
          ldi    r16, 0x01    ; 0E8C E001
          rjmp   avr0943      ; 0E8D CAB5
avr0E8E:  ldi    XL, 0x06     ; 0E8E E0A6
          ldi    XH, 0x00     ; 0E8F E0B0
          call   avr27D0      ; 0E90 940E 27D0
          mov    XL, ZL       ; 0E92 2FAE
          lds    ZL, 0x063C   ; 0E93 91E0 063C
          cp     ZL, XL       ; 0E95 17EA
           breq  avr0E9B      ; 0E96 F021
          ldi    XL, 0x06     ; 0E97 E0A6
          ldi    XH, 0x00     ; 0E98 E0B0
          call   avr27E4      ; 0E99 940E 27E4
avr0E9B:  ldi    XL, 0x08     ; 0E9B E0A8
          ldi    XH, 0x00     ; 0E9C E0B0
          call   avr27D0      ; 0E9D 940E 27D0
          mov    XL, ZL       ; 0E9F 2FAE
          lds    ZL, 0x063E   ; 0EA0 91E0 063E
          cp     ZL, XL       ; 0EA2 17EA
           breq  avr0EA8      ; 0EA3 F021
          ldi    XL, 0x08     ; 0EA4 E0A8
          ldi    XH, 0x00     ; 0EA5 E0B0
          call   avr27E4      ; 0EA6 940E 27E4
avr0EA8:  ldi    XL, 0x07     ; 0EA8 E0A7
          ldi    XH, 0x00     ; 0EA9 E0B0
          call   avr27D0      ; 0EAA 940E 27D0
          mov    XL, ZL       ; 0EAC 2FAE
          lds    ZL, 0x063D   ; 0EAD 91E0 063D
          cp     ZL, XL       ; 0EAF 17EA
           breq  avr0EBD      ; 0EB0 F061
          ldi    XL, 0x07     ; 0EB1 E0A7
          ldi    XH, 0x00     ; 0EB2 E0B0
          call   avr27E4      ; 0EB3 940E 27E4
          cpi    ZL, 0x00     ; 0EB5 30E0
           breq  avr0EBD      ; 0EB6 F031
          subi   ZL, 0x01     ; 0EB7 50E1
          ldi    XL, 0x05     ; 0EB8 E0A5
          muls   ZL, XL       ; 0EB9 02EA
          movw   ZL r0        ; 0EBA 01F0
          sts    0x0621, ZL   ; 0EBB 93E0 0621
avr0EBD:  ldi    XL, 0x0A     ; 0EBD E0AA
          ldi    XH, 0x00     ; 0EBE E0B0
          call   avr27D0      ; 0EBF 940E 27D0
          mov    XL, ZL       ; 0EC1 2FAE
          lds    ZL, 0x0652   ; 0EC2 91E0 0652
          cp     ZL, XL       ; 0EC4 17EA
           breq  avr0ECA      ; 0EC5 F021
          ldi    XL, 0x0A     ; 0EC6 E0AA
          ldi    XH, 0x00     ; 0EC7 E0B0
          call   avr27E4      ; 0EC8 940E 27E4
avr0ECA:  ldi    XL, 0x0F     ; 0ECA E0AF
          ldi    XH, 0x00     ; 0ECB E0B0
          call   avr27D0      ; 0ECC 940E 27D0
          mov    XL, ZL       ; 0ECE 2FAE
          lds    ZL, 0x0623   ; 0ECF 91E0 0623
          cp     ZL, XL       ; 0ED1 17EA
           breq  avr0ED7      ; 0ED2 F021
          ldi    XL, 0x0F     ; 0ED3 E0AF
          ldi    XH, 0x00     ; 0ED4 E0B0
          call   avr27E4      ; 0ED5 940E 27E4
avr0ED7:  ldi    XL, 0x0D     ; 0ED7 E0AD
          ldi    XH, 0x00     ; 0ED8 E0B0
          call   avr27D0      ; 0ED9 940E 27D0
          mov    XL, ZL       ; 0EDB 2FAE
          lds    ZL, 0x0655   ; 0EDC 91E0 0655
          cp     ZL, XL       ; 0EDE 17EA
           breq  avr0EE5      ; 0EDF F029
          ldi    XL, 0x0D     ; 0EE0 E0AD
          ldi    XH, 0x00     ; 0EE1 E0B0
          call   avr27E4      ; 0EE2 940E 27E4
          rcall  avr07CB      ; 0EE4 D8E6
avr0EE5:  ldi    XL, 0x0E     ; 0EE5 E0AE
          ldi    XH, 0x00     ; 0EE6 E0B0
          call   avr27D0      ; 0EE7 940E 27D0
          mov    XL, ZL       ; 0EE9 2FAE
          lds    ZL, 0x0640   ; 0EEA 91E0 0640
          cp     ZL, XL       ; 0EEC 17EA
           breq  avr0EF2      ; 0EED F021
          ldi    XL, 0x0E     ; 0EEE E0AE
          ldi    XH, 0x00     ; 0EEF E0B0
          call   avr27E4      ; 0EF0 940E 27E4
avr0EF2:  ldi    XL, 0x0C     ; 0EF2 E0AC
          ldi    XH, 0x00     ; 0EF3 E0B0
          call   avr27D0      ; 0EF4 940E 27D0
          mov    XL, ZL       ; 0EF6 2FAE
          lds    ZL, 0x0654   ; 0EF7 91E0 0654
          cp     ZL, XL       ; 0EF9 17EA
           breq  avr0F1F      ; 0EFA F121
          ldi    XL, 0x0C     ; 0EFB E0AC
          ldi    XH, 0x00     ; 0EFC E0B0
          call   avr27E4      ; 0EFD 940E 27E4
          ldi    ZL, 0x06     ; 0EFF E0E6
          sts    0x061B, ZL   ; 0F00 93E0 061B
avr0F02:  lds    XL, 0x061B   ; 0F02 91A0 061B
          cpi    XL, 0x65     ; 0F04 36A5
           brsh  avr0F19      ; 0F05 F498
          lds    ZL, 0x061B   ; 0F06 91E0 061B
          ldi    XL, 0x4D     ; 0F08 E4AD
          ldi    XH, 0x05     ; 0F09 E0B5
          ldi    ZH, 0x00     ; 0F0A E0F0
          lsl    ZL           ; 0F0B 0FEE
          rol    ZH           ; 0F0C 1FFF
          add    XL, ZL       ; 0F0D 0FAE
          adc    XH, ZH       ; 0F0E 1FBF
          ldi    ZL, 0x00     ; 0F0F E0E0
          ldi    ZH, 0x00     ; 0F10 E0F0
          st     X+, ZL       ; 0F11 93ED
          st     X, ZH        ; 0F12 93FC
          lds    ZL, 0x061B   ; 0F13 91E0 061B
          subi   ZL, 0xFF     ; 0F15 5FEF
          sts    0x061B, ZL   ; 0F16 93E0 061B
          rjmp   avr0F02      ; 0F18 CFE9
avr0F19:  ldi    ZL, 0x05     ; 0F19 E0E5
          sts    0x0626, ZL   ; 0F1A 93E0 0626
          ldi    ZL, 0x00     ; 0F1C E0E0
          sts    0x0620, ZL   ; 0F1D 93E0 0620
avr0F1F:  ldi    XL, 0x00     ; 0F1F E0A0
          ldi    XH, 0x00     ; 0F20 E0B0
          call   avr27CC      ; 0F21 940E 27CC
          cp     r4, ZL       ; 0F23 164E
          cpc    r5, ZH       ; 0F24 065F
           brne  avr0F40      ; 0F25 F4D1
          ldi    XL, 0x02     ; 0F26 E0A2
          ldi    XH, 0x00     ; 0F27 E0B0
          call   avr27CC      ; 0F28 940E 27CC
          cp     r8, ZL       ; 0F2A 168E
          cpc    r9, ZH       ; 0F2B 069F
           brne  avr0F40      ; 0F2C F499
          ldi    XL, 0x09     ; 0F2D E0A9
          ldi    XH, 0x00     ; 0F2E E0B0
          call   avr27D0      ; 0F2F 940E 27D0
          mov    XL, ZL       ; 0F31 2FAE
          lds    ZL, 0x063F   ; 0F32 91E0 063F
          cp     ZL, XL       ; 0F34 17EA
           brne  avr0F40      ; 0F35 F451
          ldi    XL, 0x0B     ; 0F36 E0AB
          ldi    XH, 0x00     ; 0F37 E0B0
          call   avr27D0      ; 0F38 940E 27D0
          mov    XL, ZL       ; 0F3A 2FAE
          lds    ZL, 0x0653   ; 0F3B 91E0 0653
          cp     ZL, XL       ; 0F3D 17EA
           brne  avr0F40      ; 0F3E F409
          rjmp   avr0FA3      ; 0F3F C063
avr0F40:  ldi    XL, 0x09     ; 0F40 E0A9
          ldi    XH, 0x00     ; 0F41 E0B0
          call   avr27D0      ; 0F42 940E 27D0
          mov    XL, ZL       ; 0F44 2FAE
          lds    ZL, 0x063F   ; 0F45 91E0 063F
          cp     ZL, XL       ; 0F47 17EA
           brne  avr0F52      ; 0F48 F449
          ldi    XL, 0x0B     ; 0F49 E0AB
          ldi    XH, 0x00     ; 0F4A E0B0
          call   avr27D0      ; 0F4B 940E 27D0
          mov    XL, ZL       ; 0F4D 2FAE
          lds    ZL, 0x0653   ; 0F4E 91E0 0653
          cp     ZL, XL       ; 0F50 17EA
           breq  avr0F6D      ; 0F51 F0D9
avr0F52:  ldi    XL, 0x09     ; 0F52 E0A9
          ldi    XH, 0x00     ; 0F53 E0B0
          call   avr27D0      ; 0F54 940E 27D0
          mov    XL, ZL       ; 0F56 2FAE
          lds    ZL, 0x063F   ; 0F57 91E0 063F
          cp     ZL, XL       ; 0F59 17EA
           breq  avr0F5F      ; 0F5A F021
          ldi    XL, 0x09     ; 0F5B E0A9
          ldi    XH, 0x00     ; 0F5C E0B0
          call   avr27E4      ; 0F5D 940E 27E4
avr0F5F:  ldi    XL, 0x0B     ; 0F5F E0AB
          ldi    XH, 0x00     ; 0F60 E0B0
          call   avr27D0      ; 0F61 940E 27D0
          mov    XL, ZL       ; 0F63 2FAE
          lds    ZL, 0x0653   ; 0F64 91E0 0653
          cp     ZL, XL       ; 0F66 17EA
           breq  avr0F6C      ; 0F67 F021
          ldi    XL, 0x0B     ; 0F68 E0AB
          ldi    XH, 0x00     ; 0F69 E0B0
          call   avr27E4      ; 0F6A 940E 27E4
avr0F6C:  rcall  avr07EA      ; 0F6C D87D
avr0F6D:  ldi    XL, 0x00     ; 0F6D E0A0
          ldi    XH, 0x00     ; 0F6E E0B0
          call   avr27CC      ; 0F6F 940E 27CC
          cp     r4, ZL       ; 0F71 164E
          cpc    r5, ZH       ; 0F72 065F
           breq  avr0F8C      ; 0F73 F0C1
          movw   ZL r4        ; 0F74 01F2
          ldi    XL, 0x00     ; 0F75 E0A0
          ldi    XH, 0x00     ; 0F76 E0B0
          call   avr27DC      ; 0F77 940E 27DC
          clr    r22          ; 0F79 2766
          clr    r23          ; 0F7A 2777
          call   avr25F8      ; 0F7B 940E 25F8
          ldi    XL, 0x00     ; 0F7D E0A0
          ldi    XH, 0x24     ; 0F7E E2B4
          ldi    r24, 0x74    ; 0F7F E784
          ldi    r25, 0x49    ; 0F80 E499
          call   avr26D0      ; 0F81 940E 26D0
          ldi    XL, 0x00     ; 0F83 E0A0
          ldi    XH, 0x00     ; 0F84 E0B0
          ldi    r24, 0x00    ; 0F85 E080
          ldi    r25, 0x3F    ; 0F86 E39F
          call   avr2632      ; 0F87 940E 2632
          call   avr25BF      ; 0F89 940E 25BF
          movw   r6 ZL        ; 0F8B 013F
avr0F8C:  ldi    XL, 0x02     ; 0F8C E0A2
          ldi    XH, 0x00     ; 0F8D E0B0
          call   avr27CC      ; 0F8E 940E 27CC
          cp     r8, ZL       ; 0F90 168E
          cpc    r9, ZH       ; 0F91 069F
           breq  avr0F98      ; 0F92 F029
          movw   ZL r8        ; 0F93 01F4
          ldi    XL, 0x02     ; 0F94 E0A2
          ldi    XH, 0x00     ; 0F95 E0B0
          call   avr27DC      ; 0F96 940E 27DC
avr0F98:  ldi    ZL, 0x44     ; 0F98 E4E4
          ldi    ZH, 0x00     ; 0F99 E0F0
          st     -Y, ZH       ; 0F9A 93FA
          st     -Y, ZL       ; 0F9B 93EA
          ldi    XL, 0x00     ; 0F9C E0A0
          ldi    XH, 0x00     ; 0F9D E0B0
          call   avr07AD      ; 0F9E 940E 07AD
          call   avr0430      ; 0FA0 940E 0430
          rjmp   avr0FB6      ; 0FA2 C013
avr0FA3:  ldi    ZL, 0x00     ; 0FA3 E0E0
          sts    0x0628, ZL   ; 0FA4 93E0 0628
          ldi    XL, 0xC8     ; 0FA6 ECA8
          ldi    XH, 0x00     ; 0FA7 E0B0
          call   avr2571      ; 0FA8 940E 2571
          call   avr22AD      ; 0FAA 940E 22AD
          ldi    ZL, 0x44     ; 0FAC E4E4
          ldi    ZH, 0x00     ; 0FAD E0F0
          st     -Y, ZH       ; 0FAE 93FA
          st     -Y, ZL       ; 0FAF 93EA
          ldi    XL, 0x00     ; 0FB0 E0A0
          ldi    XH, 0x00     ; 0FB1 E0B0
          call   avr07AD      ; 0FB2 940E 07AD
          call   avr03CB      ; 0FB4 940E 03CB
avr0FB6:  rjmp   avr0FB8      ; 0FB6 C001
avr0FB7:  rjmp   avr0943      ; 0FB7 C98B
avr0FB8:  call   avr2804      ; 0FB8 940E 2804
          adiw   YL, 0x3F     ; 0FBA 96EF
          adiw   YL, 0x1B     ; 0FBB 966B
          ret                 ; 0FBC 9508
************************************************ Return from Subroutine
avr0FBD:  ldi    ZL, 0x03     ; 0FBD E0E3
          sts    0x061B, ZL   ; 0FBE 93E0 061B
          lds    ZL, 0x063D   ; 0FC0 91E0 063D
          cpi    ZL, 0x00     ; 0FC2 30E0
           breq  avr0FE8      ; 0FC3 F121
          lds    ZL, 0x0621   ; 0FC4 91E0 0621
          sts    0x00B3, ZL   ; 0FC6 93E0 00B3
avr0FC8:  lds    ZL, 0x061B   ; 0FC8 91E0 061B
          subi   ZL, 0x01     ; 0FCA 50E1
          sts    0x061B, ZL   ; 0FCB 93E0 061B
          subi   ZL, 0xFF     ; 0FCD 5FEF
           breq  avr0FE7      ; 0FCE F0C1
          ldi    ZL, 0x83     ; 0FCF E8E3
          sts    0x00B0, ZL   ; 0FD0 93E0 00B0
          ldi    ZL, 0x06     ; 0FD2 E0E6
          sts    0x00B1, ZL   ; 0FD3 93E0 00B1
          ldi    XL, 0x4B     ; 0FD5 E4AB
          ldi    XH, 0x00     ; 0FD6 E0B0
          call   avr2571      ; 0FD7 940E 2571
          ldi    ZL, 0x00     ; 0FD9 E0E0
          sts    0x00B0, ZL   ; 0FDA 93E0 00B0
          sts    0x00B1, ZL   ; 0FDC 93E0 00B1
          lds    ZL, 0x061B   ; 0FDE 91E0 061B
          cpi    ZL, 0x00     ; 0FE0 30E0
           breq  avr0FE6      ; 0FE1 F021
          ldi    XL, 0x4B     ; 0FE2 E4AB
          ldi    XH, 0x00     ; 0FE3 E0B0
          call   avr2571      ; 0FE4 940E 2571
avr0FE6:  rjmp   avr0FC8      ; 0FE6 CFE1
avr0FE7:  rjmp   avr100B      ; 0FE7 C023
avr0FE8:  lds    ZL, 0x063C   ; 0FE8 91E0 063C
          cpi    ZL, 0x00     ; 0FEA 30E0
           breq  avr100B      ; 0FEB F0F9
avr0FEC:  lds    ZL, 0x061B   ; 0FEC 91E0 061B
          subi   ZL, 0x01     ; 0FEE 50E1
          sts    0x061B, ZL   ; 0FEF 93E0 061B
          subi   ZL, 0xFF     ; 0FF1 5FEF
           breq  avr1004      ; 0FF2 F089
          ldi    ZL, 0x7F     ; 0FF3 E7EF
          out    ?0x27?, ZL   ; 0FF4 BDE7
          ldi    XL, 0x4B     ; 0FF5 E4AB
          ldi    XH, 0x00     ; 0FF6 E0B0
          call   avr2571      ; 0FF7 940E 2571
          ldi    ZL, 0xA9     ; 0FF9 EAE9
          out    ?0x27?, ZL   ; 0FFA BDE7
          lds    ZL, 0x061B   ; 0FFB 91E0 061B
          cpi    ZL, 0x00     ; 0FFD 30E0
           breq  avr1003      ; 0FFE F021
          ldi    XL, 0x4B     ; 0FFF E4AB
          ldi    XH, 0x00     ; 1000 E0B0
          call   avr2571      ; 1001 940E 2571
avr1003:  rjmp   avr0FEC      ; 1003 CFE8
avr1004:  lds    ZL, 0x063C   ; 1004 91E0 063C
          ldi    XL, 0x0E     ; 1006 E0AE
          muls   ZL, XL       ; 1007 02EA
          movw   ZL r0        ; 1008 01F0
          subi   ZL, 0x8E     ; 1009 58EE
          out    ?0x27?, ZL   ; 100A BDE7
avr100B:  ldi    ZL, 0x00     ; 100B E0E0
          sts    0x0619, ZL   ; 100C 93E0 0619
          sts    0x061A, ZL   ; 100E 93E0 061A
          ret                 ; 1010 9508        
************************************************ Return from Subroutine
****************************************************avr1011*********************
avr1011:  sbiw   YL, 0x3F     ; 1011 97EF       // Subtracts an immediate value (0-63) from a reg. pair and places result in the register pair.
          sbiw   YL, 0x37     ; 1012 97E7       // Subtracts an immediate value (0-63) from a reg. pair and places result in the register pair.
          subi   YH, 0x01     ; 1013 50D1       // Subtracts a register and a constant and places the result in the destination register Rd.
          ldi    r24, 0x76    ; 1014 E786       // Loads an 8 bit constant directly to register 16 to 31.*** 76=118
          ldi    r25, 0x01    ; 1015 E091       // 
          ldi    XL, 0x00     ; 1016 E0A0       //
          ldi    XH, 0x00     ; 1017 E0B0       //
          ldi    ZL, 0x1E     ; 1018 E1EE       // 
          ldi    ZH, 0x01     ; 1019 E0F1       //
          call   avr280A      ; 101A 940E 280A
          ldi    r19, 0x00    ; 101C E030
          ldi    r18, 0x00    ; 101D E020
          ldi    r21, 0x00    ; 101E E050
          ldi    r20, 0x00    ; 101F E040
          sbi    ?0x04?, 2    ; 1020 9A22
          sbi    ?0x05?, 2    ; 1021 9A2A
          ldi    XL, 0x04     ; 1022 E0A4
          ldi    XH, 0x00     ; 1023 E0B0
          call   avr27CC      ; 1024 940E 27CC
          sbiw   ZL, 0x00     ; 1026 9730
           breq  avr102C      ; 1027 F021
          cpi    ZL, 0xFF     ; 1028 3FEF
          ldi    XL, 0xFF     ; 1029 EFAF
          cpc    ZH, XL       ; 102A 07FA
           brne  avr103B      ; 102B F479
avr102C:  ldi    XL, 0x00     ; 102C E0A0
          ldi    XH, 0x00     ; 102D E0B0
          call   avr27CC      ; 102E 940E 27CC
          sbiw   ZL, 0x23     ; 1030 97B3
           brlo  avr103A      ; 1031 F040
          ldi    XL, 0x00     ; 1032 E0A0
          ldi    XH, 0x00     ; 1033 E0B0
          call   avr27CC      ; 1034 940E 27CC
          cpi    ZL, 0xE8     ; 1036 3EE8
          ldi    XL, 0x03     ; 1037 E0A3
          cpc    ZH, XL       ; 1038 07FA
           brlo  avr103B      ; 1039 F008
avr103A:  rjmp   avr103C      ; 103A C001
avr103B:  rjmp   avr1042      ; 103B C006
**************************************************
avr103C:  ldi    XL, 0x04     ; 103C E0A4
          ldi    XH, 0x00     ; 103D E0B0
          ldi    ZL, 0xDF     ; 103E EDEF        // DF=223
          ldi    ZH, 0x07     ; 103F E0F7        // 7
          call   avr27DC      ; 1040 940E 27DC

avr1042:  ldi    XL, 0x04     ; 1042 E0A4
          ldi    XH, 0x00     ; 1043 E0B0
          call   avr27CC      ; 1044 940E 27CC
          sts    0x0549, ZL   ; 1046 93E0 0549
          sts    0x054A, ZH   ; 1048 93F0 054A
          ldi    XL, 0x00     ; 104A E0A0
          ldi    XH, 0x00     ; 104B E0B0
          call   avr27CC      ; 104C 940E 27CC
          movw   XL ZL        ; 104E 01DF
          sbiw   ZL, 0x23     ; 104F 97B3
           brlo  avr1056      ; 1050 F028
          movw   ZL XL        ; 1051 01FD
          cpi    ZL, 0xE8     ; 1052 3EE8
          ldi    XL, 0x03     ; 1053 E0A3
          cpc    ZH, XL       ; 1054 07FA
           brlo  avr1057      ; 1055 F008
avr1056:  rjmp   avr110A      ; 1056 C0B3
avr1057:  ldi    XL, 0x00     ; 1057 E0A0
          ldi    XH, 0x00     ; 1058 E0B0
          call   avr27CC      ; 1059 940E 27CC
          movw   r4 ZL        ; 105B 012F
          ldi    XL, 0x02     ; 105C E0A2
          ldi    XH, 0x00     ; 105D E0B0
          call   avr27CC      ; 105E 940E 27CC
          cpi    ZL, 0x64     ; 1060 36E4
          ldi    XL, 0x00     ; 1061 E0A0
          cpc    ZH, XL       ; 1062 07FA
           brlo  avr1068      ; 1063 F020
          cpi    ZL, 0xF5     ; 1064 3FE5
          ldi    XL, 0x01     ; 1065 E0A1
          cpc    ZH, XL       ; 1066 07FA
           brlo  avr1069      ; 1067 F008
avr1068:  rjmp   avr106E      ; 1068 C005
avr1069:  ldi    XL, 0x02     ; 1069 E0A2
          ldi    XH, 0x00     ; 106A E0B0
          call   avr27CC      ; 106B 940E 27CC
          movw   r8 ZL        ; 106D 014F
avr106E:  ldi    XL, 0x06     ; 106E E0A6
          ldi    XH, 0x00     ; 106F E0B0
          call   avr27D0      ; 1070 940E 27D0
          cpi    ZL, 0x00     ; 1072 30E0
           brlt  avr1076      ; 1073 F014
          cpi    ZL, 0x0B     ; 1074 30EB
           brlt  avr1077      ; 1075 F00C
avr1076:  rjmp   avr107D      ; 1076 C006
avr1077:  ldi    XL, 0x06     ; 1077 E0A6
          ldi    XH, 0x00     ; 1078 E0B0
          call   avr27D0      ; 1079 940E 27D0
          sts    0x063C, ZL   ; 107B 93E0 063C
avr107D:  ldi    XL, 0x07     ; 107D E0A7
          ldi    XH, 0x00     ; 107E E0B0
          call   avr27D0      ; 107F 940E 27D0
          cpi    ZL, 0x00     ; 1081 30E0
           brlt  avr1085      ; 1082 F014
          cpi    ZL, 0x0B     ; 1083 30EB
           brlt  avr1086      ; 1084 F00C
avr1085:  rjmp   avr108C      ; 1085 C006
avr1086:  ldi    XL, 0x07     ; 1086 E0A7
          ldi    XH, 0x00     ; 1087 E0B0
          call   avr27D0      ; 1088 940E 27D0
          sts    0x063D, ZL   ; 108A 93E0 063D
avr108C:  ldi    XL, 0x0F     ; 108C E0AF
          ldi    XH, 0x00     ; 108D E0B0
          call   avr27D0      ; 108E 940E 27D0
          cpi    ZL, 0x01     ; 1090 30E1
           brlo  avr1094      ; 1091 F010
          cpi    ZL, 0x15     ; 1092 31E5
           brlo  avr1095      ; 1093 F008
avr1094:  rjmp   avr109B      ; 1094 C006
avr1095:  ldi    XL, 0x0F     ; 1095 E0AF
          ldi    XH, 0x00     ; 1096 E0B0
          call   avr27D0      ; 1097 940E 27D0
          sts    0x0623, ZL   ; 1099 93E0 0623
avr109B:  ldi    XL, 0x09     ; 109B E0A9
          ldi    XH, 0x00     ; 109C E0B0
          call   avr27D0      ; 109D 940E 27D0
          mov    r1, ZL       ; 109F 2E1E
          cpi    ZL, 0x00     ; 10A0 30E0
           brlt  avr10AD      ; 10A1 F05C
          cpi    ZL, 0x63     ; 10A2 36E3
           brge  avr10AD      ; 10A3 F44C
          ldi    XL, 0x0B     ; 10A4 E0AB
          ldi    XH, 0x00     ; 10A5 E0B0
          call   avr27D0      ; 10A6 940E 27D0
          mov    r0, ZL       ; 10A8 2E0E
          ldi    ZL, 0x70     ; 10A9 E7E0
          sub    ZL, r1       ; 10AA 19E1
          cp     r0, ZL       ; 10AB 160E
           brlt  avr10AE      ; 10AC F00C
avr10AD:  rjmp   avr10B4      ; 10AD C006
avr10AE:  ldi    XL, 0x09     ; 10AE E0A9
          ldi    XH, 0x00     ; 10AF E0B0
          call   avr27D0      ; 10B0 940E 27D0
          sts    0x063F, ZL   ; 10B2 93E0 063F
avr10B4:  ldi    XL, 0x0A     ; 10B4 E0AA
          ldi    XH, 0x00     ; 10B5 E0B0
          call   avr27D0      ; 10B6 940E 27D0
          cpi    ZL, 0x01     ; 10B8 30E1
           brlt  avr10BC      ; 10B9 F014
          cpi    ZL, 0x0C     ; 10BA 30EC
           brlt  avr10BD      ; 10BB F00C
avr10BC:  rjmp   avr10C3      ; 10BC C006
avr10BD:  ldi    XL, 0x0A     ; 10BD E0AA
          ldi    XH, 0x00     ; 10BE E0B0
          call   avr27D0      ; 10BF 940E 27D0
          sts    0x0652, ZL   ; 10C1 93E0 0652
avr10C3:  ldi    XL, 0x0B     ; 10C3 E0AB
          ldi    XH, 0x00     ; 10C4 E0B0
          call   avr27D0      ; 10C5 940E 27D0
          cpi    ZL, 0x0A     ; 10C7 30EA
           brlt  avr10D6      ; 10C8 F06C
          cpi    ZL, 0x63     ; 10C9 36E3
           brge  avr10D6      ; 10CA F45C
          mov    r0, ZL       ; 10CB 2E0E
          ldi    XL, 0x09     ; 10CC E0A9
          ldi    XH, 0x00     ; 10CD E0B0
          call   avr27D0      ; 10CE 940E 27D0
          ldi    XL, 0x70     ; 10D0 E7A0
          call   avr27C8      ; 10D1 940E 27C8
          sub    ZL, XL       ; 10D3 1BEA
          cp     r0, ZL       ; 10D4 160E
           brlt  avr10D7      ; 10D5 F00C
avr10D6:  rjmp   avr10DD      ; 10D6 C006
avr10D7:  ldi    XL, 0x0B     ; 10D7 E0AB
          ldi    XH, 0x00     ; 10D8 E0B0
          call   avr27D0      ; 10D9 940E 27D0
          sts    0x0653, ZL   ; 10DB 93E0 0653
avr10DD:  ldi    XL, 0x0C     ; 10DD E0AC
          ldi    XH, 0x00     ; 10DE E0B0
          call   avr27D0      ; 10DF 940E 27D0
          cpi    ZL, 0x00     ; 10E1 30E0
           brlt  avr10E5      ; 10E2 F014
          cpi    ZL, 0x0B     ; 10E3 30EB
           brlt  avr10E6      ; 10E4 F00C
avr10E5:  rjmp   avr10EC      ; 10E5 C006
avr10E6:  ldi    XL, 0x0C     ; 10E6 E0AC
          ldi    XH, 0x00     ; 10E7 E0B0
          call   avr27D0      ; 10E8 940E 27D0
          sts    0x0654, ZL   ; 10EA 93E0 0654
avr10EC:  ldi    XL, 0x0D     ; 10EC E0AD
          ldi    XH, 0x00     ; 10ED E0B0
          call   avr27D0      ; 10EE 940E 27D0
          cpi    ZL, 0x01     ; 10F0 30E1
           brlt  avr10F4      ; 10F1 F014
          cpi    ZL, 0x0B     ; 10F2 30EB
           brlt  avr10F5      ; 10F3 F00C
avr10F4:  rjmp   avr10FB      ; 10F4 C006
avr10F5:  ldi    XL, 0x0D     ; 10F5 E0AD
          ldi    XH, 0x00     ; 10F6 E0B0
          call   avr27D0      ; 10F7 940E 27D0
          sts    0x0655, ZL   ; 10F9 93E0 0655
avr10FB:  ldi    XL, 0x0E     ; 10FB E0AE
          ldi    XH, 0x00     ; 10FC E0B0
          call   avr27D0      ; 10FD 940E 27D0
          cpi    ZL, 0x00     ; 10FF 30E0
           brlt  avr1103      ; 1100 F014
          cpi    ZL, 0x1F     ; 1101 31EF
           brlt  avr1104      ; 1102 F00C
avr1103:  rjmp   avr110A      ; 1103 C006
avr1104:  ldi    XL, 0x0E     ; 1104 E0AE
          ldi    XH, 0x00     ; 1105 E0B0
          call   avr27D0      ; 1106 940E 27D0
          sts    0x0640, ZL   ; 1108 93E0 0640
avr110A:  ldi    XL, 0x00     ; 110A E0A0
          ldi    XH, 0x00     ; 110B E0B0
          call   avr27CC      ; 110C 940E 27CC
          movw   XL ZL        ; 110E 01DF
          sbiw   ZL, 0x23     ; 110F 97B3
           brlo  avr111F      ; 1110 F070
          movw   ZL XL        ; 1111 01FD
          cpi    ZL, 0xE8     ; 1112 3EE8
          ldi    XL, 0x03     ; 1113 E0A3
          cpc    ZH, XL       ; 1114 07FA
           brsh  avr111F      ; 1115 F448
          lds    XL, 0x0549   ; 1116 91A0 0549
          lds    XH, 0x054A   ; 1118 91B0 054A
          cpi    XL, 0xE0     ; 111A 3EA0
          ldi    ZL, 0x07     ; 111B E0E7
          cpc    XH, ZL       ; 111C 07BE
           brlo  avr111F      ; 111D F008
          rjmp   avr1162      ; 111E C043
avr111F:  movw   ZL r4        ; 111F 01F2
          ldi    XL, 0x00     ; 1120 E0A0
          ldi    XH, 0x00     ; 1121 E0B0
          call   avr27DC      ; 1122 940E 27DC
          movw   ZL r8        ; 1124 01F4
          ldi    XL, 0x02     ; 1125 E0A2
          ldi    XH, 0x00     ; 1126 E0B0
          call   avr27DC      ; 1127 940E 27DC
          lds    ZL, 0x063C   ; 1129 91E0 063C
          ldi    XL, 0x06     ; 112B E0A6
          ldi    XH, 0x00     ; 112C E0B0
          call   avr27E4      ; 112D 940E 27E4
          lds    ZL, 0x063D   ; 112F 91E0 063D
          ldi    XL, 0x07     ; 1131 E0A7
          ldi    XH, 0x00     ; 1132 E0B0
          call   avr27E4      ; 1133 940E 27E4
          lds    ZL, 0x0623   ; 1135 91E0 0623
          ldi    XL, 0x0F     ; 1137 E0AF
          ldi    XH, 0x00     ; 1138 E0B0
          call   avr27E4      ; 1139 940E 27E4
          lds    ZL, 0x063F   ; 113B 91E0 063F
          ldi    XL, 0x09     ; 113D E0A9
          ldi    XH, 0x00     ; 113E E0B0
          call   avr27E4      ; 113F 940E 27E4
          lds    ZL, 0x0652   ; 1141 91E0 0652
          ldi    XL, 0x0A     ; 1143 E0AA
          ldi    XH, 0x00     ; 1144 E0B0
          call   avr27E4      ; 1145 940E 27E4
          lds    ZL, 0x0653   ; 1147 91E0 0653
          ldi    XL, 0x0B     ; 1149 E0AB
          ldi    XH, 0x00     ; 114A E0B0
          call   avr27E4      ; 114B 940E 27E4
          lds    ZL, 0x0654   ; 114D 91E0 0654
          ldi    XL, 0x0C     ; 114F E0AC
          ldi    XH, 0x00     ; 1150 E0B0
          call   avr27E4      ; 1151 940E 27E4
          lds    ZL, 0x0655   ; 1153 91E0 0655
          ldi    XL, 0x0D     ; 1155 E0AD
          ldi    XH, 0x00     ; 1156 E0B0
          call   avr27E4      ; 1157 940E 27E4
          lds    ZL, 0x0640   ; 1159 91E0 0640
          ldi    XL, 0x0E     ; 115B E0AE
          ldi    XH, 0x00     ; 115C E0B0
          call   avr27E4      ; 115D 940E 27E4
          ldi    ZL, 0x01     ; 115F E0E1
          sts    0x0627, ZL   ; 1160 93E0 0627
avr1162:  lds    r2, 0x0549   ; 1162 9020 0549
          lds    r3, 0x054A   ; 1164 9030 054A
          lds    ZL, 0x0623   ; 1166 91E0 0623
          ldi    ZH, 0x00     ; 1168 E0F0
          subi   ZL, 0xB4     ; 1169 5BE4
          sbci   ZH, 0xFF     ; 116A 4FFF
          lpm    r17, Z       ; 116B 9114
          lds    XL, 0x0623   ; 116C 91A0 0623
          cpi    XL, 0x02     ; 116E 30A2
           brlo  avr117A      ; 116F F050
          lds    ZL, 0x0623   ; 1170 91E0 0623
          subi   ZL, 0x01     ; 1172 50E1
          ldi    ZH, 0x00     ; 1173 E0F0
          subi   ZL, 0xB4     ; 1174 5BE4
          sbci   ZH, 0xFF     ; 1175 4FFF
          lpm    ZL, Z        ; 1176 91E4
          sub    ZL, r17      ; 1177 1BE1
          lsl    ZL           ; 1178 0FEE
          rjmp   avr117B      ; 1179 C001
avr117A:  ldi    ZL, 0x3C     ; 117A E3EC
avr117B:  mov    r16, ZL      ; 117B 2F0E
          movw   ZL r4        ; 117C 01F2
          clr    r22          ; 117D 2766
          clr    r23          ; 117E 2777
          call   avr25F8      ; 117F 940E 25F8
          ldi    XL, 0x00     ; 1181 E0A0
          ldi    XH, 0x24     ; 1182 E2B4
          ldi    r24, 0x74    ; 1183 E784
          ldi    r25, 0x49    ; 1184 E499
          call   avr26D0      ; 1185 940E 26D0
          ldi    XL, 0x00     ; 1187 E0A0
          ldi    XH, 0x00     ; 1188 E0B0
          ldi    r24, 0x00    ; 1189 E080
          ldi    r25, 0x3F    ; 118A E39F
          call   avr2632      ; 118B 940E 2632
          call   avr25BF      ; 118D 940E 25BF
          movw   r6 ZL        ; 118F 013F
          call   avr07EA      ; 1190 940E 07EA
          call   avr07CB      ; 1192 940E 07CB
          ldi    ZL, 0x00     ; 1194 E0E0
          sts    0x007E, ZL   ; 1195 93E0 007E
          ldi    ZL, 0x40     ; 1197 E4E0
          sts    0x007C, ZL   ; 1198 93E0 007C
          ldi    ZL, 0x00     ; 119A E0E0
          sts    0x007B, ZL   ; 119B 93E0 007B
          sts    0x0617, r2   ; 119D 9220 0617
          sts    0x0618, r3   ; 119F 9230 0618
          cbi    USR, 6       ; 11A1 985E
          sbi    UCR, 6       ; 11A2 9A56
          cbi    USR, 5       ; 11A3 985D
          sbi    UCR, 5       ; 11A4 9A55
          cbi    ?0x05?, 3    ; 11A5 982B
          sbi    ?0x04?, 3    ; 11A6 9A23
          sbi    ?0x05?, 5    ; 11A7 9A2D
          cbi    ?0x04?, 5    ; 11A8 9825
          sbi    ACSR, 5      ; 11A9 9A45
          cbi    ?0x07?, 5    ; 11AA 983D
          sbi    ACSR, 3      ; 11AB 9A43
          cbi    ?0x07?, 3    ; 11AC 983B
          sbi    ACSR, 2      ; 11AD 9A42
          cbi    ?0x07?, 2    ; 11AE 983A
          sbi    ACSR, 4      ; 11AF 9A44
          cbi    ?0x07?, 4    ; 11B0 983C
          ldi    XL, 0x10     ; 11B1 E1A0
          call   avr2303      ; 11B2 940E 2303
          call   avr22AD      ; 11B4 940E 22AD
          ldi    ZL, 0x44     ; 11B6 E4E4
          ldi    ZH, 0x00     ; 11B7 E0F0
          st     -Y, ZH       ; 11B8 93FA
          st     -Y, ZL       ; 11B9 93EA
          ldi    XL, 0x00     ; 11BA E0A0
          ldi    XH, 0x00     ; 11BB E0B0
          call   avr07AD      ; 11BC 940E 07AD
          ldi    ZL, 0x0C     ; 11BE E0EC
          ldi    ZH, 0x00     ; 11BF E0F0
          st     -Y, ZH       ; 11C0 93FA
          st     -Y, ZL       ; 11C1 93EA
          ldi    XL, 0x01     ; 11C2 E0A1
          ldi    XH, 0x00     ; 11C3 E0B0
          call   avr07AD      ; 11C4 940E 07AD
          ldi    ZL, 0x14     ; 11C6 E1E4
          ldi    ZH, 0x00     ; 11C7 E0F0
          st     -Y, ZH       ; 11C8 93FA
          st     -Y, ZL       ; 11C9 93EA
          ldi    XL, 0x02     ; 11CA E0A2
          ldi    XH, 0x00     ; 11CB E0B0
          call   avr07AD      ; 11CC 940E 07AD
          ldi    ZL, 0x1C     ; 11CE E1EC
          ldi    ZH, 0x00     ; 11CF E0F0
          st     -Y, ZH       ; 11D0 93FA
          st     -Y, ZL       ; 11D1 93EA
          ldi    XL, 0x03     ; 11D2 E0A3
          ldi    XH, 0x00     ; 11D3 E0B0
          call   avr07AD      ; 11D4 940E 07AD
          ldi    ZL, 0x24     ; 11D6 E2E4
          ldi    ZH, 0x00     ; 11D7 E0F0
          st     -Y, ZH       ; 11D8 93FA
          st     -Y, ZL       ; 11D9 93EA
          ldi    XL, 0x04     ; 11DA E0A4
          ldi    XH, 0x00     ; 11DB E0B0
          call   avr07AD      ; 11DC 940E 07AD
          ldi    ZL, 0x2C     ; 11DE E2EC
          ldi    ZH, 0x00     ; 11DF E0F0
          st     -Y, ZH       ; 11E0 93FA
          st     -Y, ZL       ; 11E1 93EA
          ldi    XL, 0x05     ; 11E2 E0A5
          ldi    XH, 0x00     ; 11E3 E0B0
          call   avr07AD      ; 11E4 940E 07AD
          ldi    ZL, 0x34     ; 11E6 E3E4
          ldi    ZH, 0x00     ; 11E7 E0F0
          st     -Y, ZH       ; 11E8 93FA
          st     -Y, ZL       ; 11E9 93EA
          ldi    XL, 0x06     ; 11EA E0A6
          ldi    XH, 0x00     ; 11EB E0B0
          call   avr07AD      ; 11EC 940E 07AD
          ldi    ZL, 0x3C     ; 11EE E3EC
          ldi    ZH, 0x00     ; 11EF E0F0
          st     -Y, ZH       ; 11F0 93FA
          st     -Y, ZL       ; 11F1 93EA
          ldi    XL, 0x07     ; 11F2 E0A7
          ldi    XH, 0x00     ; 11F3 E0B0
          call   avr07AD      ; 11F4 940E 07AD
          ldi    ZL, 0xA3     ; 11F6 EAE3
          out    ICR1L, ZL    ; 11F7 BDE4
          ldi    ZL, 0x02     ; 11F8 E0E2
          out    ICR1H, ZL    ; 11F9 BDE5
          lds    XL, 0x063C   ; 11FA 91A0 063C
          cpi    XL, 0x01     ; 11FC 30A1
           brlt  avr1205      ; 11FD F03C
          lds    ZL, 0x063C   ; 11FE 91E0 063C
          ldi    XL, 0x0E     ; 1200 E0AE
          muls   ZL, XL       ; 1201 02EA
          movw   ZL r0        ; 1202 01F0
          subi   ZL, 0x8E     ; 1203 58EE
          rjmp   avr1206      ; 1204 C001
avr1205:  ldi    ZL, 0x00     ; 1205 E0E0
avr1206:  out    ?0x27?, ZL   ; 1206 BDE7
          ldi    ZL, 0x00     ; 1207 E0E0
          sts    0x00B6, ZL   ; 1208 93E0 00B6
          lds    ZL, 0x063D   ; 120A 91E0 063D
          cpi    ZL, 0x00     ; 120C 30E0
           breq  avr1225      ; 120D F0B9
          subi   ZL, 0x01     ; 120E 50E1
          ldi    XL, 0x05     ; 120F E0A5
          muls   ZL, XL       ; 1210 02EA
          movw   ZL r0        ; 1211 01F0
          sts    0x0621, ZL   ; 1212 93E0 0621
          sts    0x00B3, ZL   ; 1214 93E0 00B3
          ldi    ZL, 0x83     ; 1216 E8E3
          sts    0x00B0, ZL   ; 1217 93E0 00B0
          ldi    ZL, 0x04     ; 1219 E0E4
          sts    0x00B1, ZL   ; 121A 93E0 00B1
          ldi    XL, 0x28     ; 121C E2A8
          ldi    XH, 0x00     ; 121D E0B0
          call   avr2571      ; 121E 940E 2571
          ldi    ZL, 0x00     ; 1220 E0E0
          sts    0x00B0, ZL   ; 1221 93E0 00B0
          sts    0x00B1, ZL   ; 1223 93E0 00B1
avr1225:  ldi    XL, 0x08     ; 1225 E0A8
          ldi    XH, 0x00     ; 1226 E0B0
          call   avr27D0      ; 1227 940E 27D0
          cpi    ZL, 0x00     ; 1229 30E0
           brlt  avr1232      ; 122A F03C
          cpi    ZL, 0x33     ; 122B 33E3
           brge  avr1232      ; 122C F42C
          lds    ZL, 0x0627   ; 122D 91E0 0627
          cpi    ZL, 0x00     ; 122F 30E0
           brne  avr1232      ; 1230 F409
          rjmp   avr127D      ; 1231 C04B
avr1232:  call   avr22AD      ; 1232 940E 22AD
          ldi    XL, 0x61     ; 1234 E6A1
          ldi    XH, 0x04     ; 1235 E0B4
          call   avr22F0      ; 1236 940E 22F0
          ldi    ZL, 0x00     ; 1238 E0E0
          sts    0x061B, ZL   ; 1239 93E0 061B
avr123B:  lds    XL, 0x061B   ; 123B 91A0 061B
          cpi    XL, 0x65     ; 123D 36A5
           brsh  avr1276      ; 123E F5B8
          lds    ZL, 0x061B   ; 123F 91E0 061B
          out    OCR1BL, ZL   ; 1241 BDE8
          lsr    ZL           ; 1242 95E6
          sts    0x063E, ZL   ; 1243 93E0 063E
          ldi    ZL, 0x41     ; 1245 E4E1
          ldi    ZH, 0x06     ; 1246 E0F6
          st     -Y, ZH       ; 1247 93FA
          st     -Y, ZL       ; 1248 93EA
          ldi    ZL, 0xEA     ; 1249 EEEA
          ldi    ZH, 0x03     ; 124A E0F3
          st     -Y, ZH       ; 124B 93FA
          st     -Y, ZL       ; 124C 93EA
          lds    ZL, 0x063E   ; 124D 91E0 063E
          call   avr2759      ; 124F 940E 2759
          call   avr27B5      ; 1251 940E 27B5
          ldi    r24, 0x04    ; 1253 E084
          call   avr248B      ; 1254 940E 248B
          adiw   YL, 0x08     ; 1256 9628
          ldi    ZL, 0x07     ; 1257 E0E7
          st     -Y, ZL       ; 1258 93EA
          ldi    XL, 0x01     ; 1259 E0A1
          call   avr229C      ; 125A 940E 229C
          ldi    XL, 0x41     ; 125C E4A1
          ldi    XH, 0x06     ; 125D E0B6
          call   avr22E1      ; 125E 940E 22E1
          ldi    XL, 0xFA     ; 1260 EFAA
          ldi    XH, 0x00     ; 1261 E0B0
          call   avr2571      ; 1262 940E 2571
          lds    XL, 0x061B   ; 1264 91A0 061B
          cpi    XL, 0x64     ; 1266 36A4
           brne  avr126B      ; 1267 F419
          ldi    ZL, 0x00     ; 1268 E0E0
          sts    0x061B, ZL   ; 1269 93E0 061B
avr126B:  sbic   ?0x03?, 5    ; 126B 991D
          rjmp   avr1270      ; 126C C003
          ldi    ZL, 0x65     ; 126D E6E5
          sts    0x061B, ZL   ; 126E 93E0 061B
avr1270:  lds    ZL, 0x061B   ; 1270 91E0 061B
          subi   ZL, 0xFE     ; 1272 5FEE
          sts    0x061B, ZL   ; 1273 93E0 061B
          rjmp   avr123B      ; 1275 CFC5
avr1276:  lds    ZL, 0x063E   ; 1276 91E0 063E
          ldi    XL, 0x08     ; 1278 E0A8
          ldi    XH, 0x00     ; 1279 E0B0
          call   avr27E4      ; 127A 940E 27E4
          rjmp   avr1283      ; 127C C006
avr127D:  ldi    XL, 0x08     ; 127D E0A8
          ldi    XH, 0x00     ; 127E E0B0
          call   avr27D0      ; 127F 940E 27D0
          sts    0x063E, ZL   ; 1281 93E0 063E
avr1283:  lds    ZL, 0x063E   ; 1283 91E0 063E
          lsl    ZL           ; 1285 0FEE
          out    OCR1BL, ZL   ; 1286 BDE8
          lds    XL, 0x054B   ; 1287 91A0 054B
          lds    XH, 0x054C   ; 1289 91B0 054C
          cpi    XL, 0x72     ; 128B 37A2
          ldi    ZL, 0x75     ; 128C E7E5
          cpc    XH, ZL       ; 128D 07BE
           brlo  avr1293      ; 128E F020
          lds    XL, 0x0625   ; 128F 91A0 0625
          cpi    XL, 0x2E     ; 1291 32AE
           brsh  avr1295      ; 1292 F410
avr1293:  jmp    avr225E      ; 1293 940C 225E
avr1295:  call   avr22AD      ; 1295 940E 22AD
          clr    r2           ; 1297 2422
          clr    r3           ; 1298 2433
          ldi    ZL, 0x01     ; 1299 E0E1
          sts    0x061B, ZL   ; 129A 93E0 061B
avr129C:  lds    XL, 0x061B   ; 129C 91A0 061B
          cpi    XL, 0x11     ; 129E 31A1
           brsh  avr12BB      ; 129F F4D8
          lds    ZL, 0x061B   ; 12A0 91E0 061B
          ldi    ZH, 0x00     ; 12A2 E0F0
          movw   r0 ZL        ; 12A3 010F
          subi   ZL, 0xAA     ; 12A4 5AEA
          sbci   ZH, 0xF9     ; 12A5 4FF9
          ld     XL, Z        ; 12A6 81A0
          ldi    XH, 0x00     ; 12A7 E0B0
          sbrc   XL, 7        ; 12A8 FDA7
          ldi    XH, 0xFF     ; 12A9 EFBF
          movw   ZL r0        ; 12AA 01F0
          subi   ZL, 0x99     ; 12AB 59E9
          sbci   ZH, 0xF9     ; 12AC 4FF9
          ld     ZL, Z        ; 12AD 81E0
          ldi    ZH, 0x00     ; 12AE E0F0
          sbrc   ZL, 7        ; 12AF FDE7
          ldi    ZH, 0xFF     ; 12B0 EFFF
          add    ZL, XL       ; 12B1 0FEA
          adc    ZH, XH       ; 12B2 1FFB
          add    r2, ZL       ; 12B3 0E2E
          adc    r3, ZH       ; 12B4 1E3F
          lds    ZL, 0x061B   ; 12B5 91E0 061B
          subi   ZL, 0xFF     ; 12B7 5FEF
          sts    0x061B, ZL   ; 12B8 93E0 061B
          rjmp   avr129C      ; 12BA CFE1
avr12BB:  movw   ZL r2        ; 12BB 01F1
          lsl    ZL           ; 12BC 0FEE
          rol    ZH           ; 12BD 1FFF
          cpi    ZL, 0xF0     ; 12BE 3FE0
          ldi    XL, 0x0E     ; 12BF E0AE
          cpc    ZH, XL       ; 12C0 07FA
           breq  avr12C3      ; 12C1 F009
avr12C2:  rjmp   $            ; 12C2 CFFF
avr12C3:  ldi    XL, 0x04     ; 12C3 E0A4
          ldi    XH, 0x00     ; 12C4 E0B0
          call   avr27CC      ; 12C5 940E 27CC
          adiw   ZL, 0x01     ; 12C7 9631
          call   avr27DC      ; 12C8 940E 27DC
          ldi    ZL, 0x01     ; 12CA E0E1
          ldi    ZH, 0x70     ; 12CB E7F0
          movw   r2 ZL        ; 12CC 011F
avr12CD:  ldi    ZL, 0xFD     ; 12CD EFED
          ldi    ZH, 0x7F     ; 12CE E7FF
          cp     ZL, r2       ; 12CF 15E2
          cpc    ZH, r3       ; 12D0 05F3
           brlo  avr12D9      ; 12D1 F038
          movw   ZL r2        ; 12D2 01F1
          lpm    XL, Z        ; 12D3 91A4
          cpi    XL, 0xFF     ; 12D4 3FAF
           brne  avr12D9      ; 12D5 F419
          adiw   ZL, 0x01     ; 12D6 9631
          movw   r2 ZL        ; 12D7 011F
          rjmp   avr12CD      ; 12D8 CFF4
avr12D9:  ldi    ZL, 0xFE     ; 12D9 EFEE
          ldi    ZH, 0x7F     ; 12DA E7FF
          cp     r2, ZL       ; 12DB 162E
          cpc    r3, ZH       ; 12DC 063F
           brsh  avr12E4      ; 12DD F430
          ldi    XL, 0x04     ; 12DE E0A4
          ldi    XH, 0x00     ; 12DF E0B0
          ldi    ZL, 0xC4     ; 12E0 ECE4
          ldi    ZH, 0x09     ; 12E1 E0F9
          call   avr27DC      ; 12E2 940E 27DC
avr12E4:  ldi    XL, 0x04     ; 12E4 E0A4
          ldi    XH, 0x00     ; 12E5 E0B0
          call   avr27CC      ; 12E6 940E 27CC
          movw   r22 ZL       ; 12E8 01BF
          movw   r0 ZL        ; 12E9 010F
          adiw   ZL, 0x31     ; 12EA 96F1
          cpi    ZL, 0x11     ; 12EB 31E1
          ldi    XL, 0x08     ; 12EC E0A8
          cpc    ZH, XL       ; 12ED 07FA
           brlo  avr12FF      ; 12EE F080
          movw   ZL r0        ; 12EF 01F0
          subi   ZL, 0xBB     ; 12F0 5BEB
          sbci   ZH, 0x07     ; 12F1 40F7
          cpi    ZL, 0x51     ; 12F2 35E1
          ldi    XL, 0x01     ; 12F3 E0A1
          cpc    ZH, XL       ; 12F4 07FA
           brsh  avr12FF      ; 12F5 F448
          movw   XL r22       ; 12F6 01DB
          sbiw   XL, 0x01     ; 12F7 9711
          lds    ZL, 0x0617   ; 12F8 91E0 0617
          lds    ZH, 0x0618   ; 12FA 91F0 0618
          cp     ZL, XL       ; 12FC 17EA
          cpc    ZH, XH       ; 12FD 07FB
           breq  avr1312      ; 12FE F099
avr12FF:  ldi    XL, 0xEE     ; 12FF EEAE
          ldi    XH, 0x01     ; 1300 E0B1
          call   avr0350      ; 1301 940E 0350
          ldi    XL, 0x6F     ; 1303 E6AF
          ldi    XH, 0x04     ; 1304 E0B4
          call   avr22F0      ; 1305 940E 22F0
          ldi    XL, 0xE8     ; 1307 EEA8
          ldi    XH, 0x01     ; 1308 E0B1
          call   avr0350      ; 1309 940E 0350
          ldi    XL, 0x04     ; 130B E0A4
          ldi    XH, 0x00     ; 130C E0B0
          ldi    ZL, 0x22     ; 130D E2E2
          ldi    ZH, 0xC8     ; 130E ECF8
          call   avr27DC      ; 130F 940E 27DC
avr1311:  rjmp   $            ; 1311 CFFF
avr1312:  lds    XL, 0x054B   ; 1312 91A0 054B
          lds    XH, 0x054C   ; 1314 91B0 054C
          cpi    XL, 0x30     ; 1316 33A0
          ldi    ZL, 0x75     ; 1317 E7E5
          cpc    XH, ZL       ; 1318 07BE
           brlo  avr131E      ; 1319 F020
          lds    XL, 0x0625   ; 131A 91A0 0625
          cpi    XL, 0x2D     ; 131C 32AD
           brsh  avr131F      ; 131D F408
avr131E:  rjmp   $            ; 131E CFFF
avr131F:  lds    XL, 0x066A   ; 131F 91A0 066A
          lds    ZL, 0x066B   ; 1321 91E0 066B
          add    XL, ZL       ; 1323 0FAE
          cpi    XL, 0x89     ; 1324 38A9
           brne  avr133B      ; 1325 F4A9
          lds    XL, 0x066C   ; 1326 91A0 066C
          lds    ZL, 0x066D   ; 1328 91E0 066D
          add    XL, ZL       ; 132A 0FAE
          cpi    XL, 0x9C     ; 132B 39AC
           brne  avr133B      ; 132C F471
          lds    XL, 0x0658   ; 132D 91A0 0658
          lds    ZL, 0x065D   ; 132F 91E0 065D
          add    XL, ZL       ; 1331 0FAE
          cpi    XL, 0x90     ; 1332 39A0
           brne  avr133B      ; 1333 F439
          lds    XL, 0x065E   ; 1334 91A0 065E
          lds    ZL, 0x065F   ; 1336 91E0 065F
          add    XL, ZL       ; 1338 0FAE
          cpi    XL, 0xDE     ; 1339 3DAE
           breq  avr133D      ; 133A F011
avr133B:  jmp    avr225E      ; 133B 940C 225E
avr133D:  lds    XL, 0x0549   ; 133D 91A0 0549
          lds    XH, 0x054A   ; 133F 91B0 054A
          cpi    XL, 0xD0     ; 1341 3DA0
          ldi    ZL, 0x07     ; 1342 E0E7
          cpc    XH, ZL       ; 1343 07BE
           brlo  avr1349      ; 1344 F020
          cpi    XL, 0x11     ; 1345 31A1
          ldi    ZL, 0x09     ; 1346 E0E9
          cpc    XH, ZL       ; 1347 07BE
           brlo  avr134B      ; 1348 F010
avr1349:  jmp    avr225E      ; 1349 940C 225E
avr134B:  ldi    XL, 0x10     ; 134B E1A0
          ldi    XH, 0x00     ; 134C E0B0
          call   avr27D0      ; 134D 940E 27D0
          cpi    ZL, 0x01     ; 134F 30E1
           brlo  avr1353      ; 1350 F010
          cpi    ZL, 0x05     ; 1351 30E5
           brlo  avr1354      ; 1352 F008
avr1353:  rjmp   avr1360      ; 1353 C00C
avr1354:  call   avr22AD      ; 1354 940E 22AD
          ldi    XL, 0x7C     ; 1356 E7AC
          ldi    XH, 0x04     ; 1357 E0B4
          call   avr22F0      ; 1358 940E 22F0
          call   avr0719      ; 135A 940E 0719
          call   avr078A      ; 135C 940E 078A
          cpi    ZL, 0x00     ; 135E 30E0
           breq  avr1354      ; 135F F3A1
avr1360:  call   avr22AD      ; 1360 940E 22AD
          ldi    XL, 0x56     ; 1362 E5A6
          ldi    XH, 0x06     ; 1363 E0B6
          call   avr22E1      ; 1364 940E 22E1
          ldi    XL, 0x25     ; 1366 E2A5
          ldi    XH, 0x00     ; 1367 E0B0
          call   avr2571      ; 1368 940E 2571
          ldi    XL, 0x67     ; 136A E6A7
          ldi    XH, 0x06     ; 136B E0B6
          call   avr22E1      ; 136C 940E 22E1
          ldi    XL, 0xE4     ; 136E EEA4
          ldi    XH, 0x03     ; 136F E0B3
          call   avr2571      ; 1370 940E 2571
          ldi    ZL, 0x00     ; 1372 E0E0
          sts    0x061B, ZL   ; 1373 93E0 061B
avr1375:  lds    ZL, 0x0625   ; 1375 91E0 0625
          lds    XL, 0x061B   ; 1377 91A0 061B
          cp     XL, ZL       ; 1379 17AE
           brsh  avr1387      ; 137A F460
          lds    XL, 0x054B   ; 137B 91A0 054B
          lds    XH, 0x054C   ; 137D 91B0 054C
          call   avr0350      ; 137F 940E 0350
          lds    ZL, 0x061B   ; 1381 91E0 061B
          subi   ZL, 0xFF     ; 1383 5FEF
          sts    0x061B, ZL   ; 1384 93E0 061B
          rjmp   avr1375      ; 1386 CFEE
avr1387:  call   avr22AD      ; 1387 940E 22AD
          clr    r2           ; 1389 2422
          clr    r3           ; 138A 2433
          ldi    ZL, 0x01     ; 138B E0E1
          sts    0x061B, ZL   ; 138C 93E0 061B
avr138E:  lds    XL, 0x061B   ; 138E 91A0 061B
          cpi    XL, 0x11     ; 1390 31A1
           brsh  avr13A4      ; 1391 F490
          lds    ZL, 0x061B   ; 1392 91E0 061B
          ldi    ZH, 0x00     ; 1394 E0F0
          movw   XL YL        ; 1395 01DE
          add    XL, ZL       ; 1396 0FAE
          adc    XH, ZH       ; 1397 1FBF
          ld     ZL, X        ; 1398 91EC
          ldi    ZH, 0x00     ; 1399 E0F0
          sbrc   ZL, 7        ; 139A FDE7
          ldi    ZH, 0xFF     ; 139B EFFF
          add    r2, ZL       ; 139C 0E2E
          adc    r3, ZH       ; 139D 1E3F
          lds    ZL, 0x061B   ; 139E 91E0 061B
          subi   ZL, 0xFF     ; 13A0 5FEF
          sts    0x061B, ZL   ; 13A1 93E0 061B
          rjmp   avr138E      ; 13A3 CFEA
avr13A4:  movw   ZL r2        ; 13A4 01F1
          lsl    ZL           ; 13A5 0FEE
          rol    ZH           ; 13A6 1FFF
          cpi    ZL, 0x82     ; 13A7 38E2
          ldi    XL, 0x0A     ; 13A8 E0AA
          cpc    ZH, XL       ; 13A9 07FA
           breq  avr13AD      ; 13AA F011
          jmp    avr225E      ; 13AB 940C 225E
avr13AD:  movw   XL YL        ; 13AD 01DE
          call   avr22E1      ; 13AE 940E 22E1
          lds    ZL, 0x0617   ; 13B0 91E0 0617
          lds    ZH, 0x0618   ; 13B2 91F0 0618
          subi   ZL, 0xD5     ; 13B4 5DE5
          sbci   ZH, 0x07     ; 13B5 40F7
          movw   r2 ZL        ; 13B6 011F
          ldi    ZL, 0x36     ; 13B7 E3E6
          ldi    ZH, 0x01     ; 13B8 E0F1
          sub    ZL, r2       ; 13B9 19E2
          sbc    ZH, r3       ; 13BA 09F3
          movw   r2 ZL        ; 13BB 011F
          lsl    ZL           ; 13BC 0FEE
          rol    ZH           ; 13BD 1FFF
          sbiw   ZL, 0x02     ; 13BE 9732
           brlo  avr13C7      ; 13BF F038
          movw   ZL r2        ; 13C0 01F1
          call   avr274F      ; 13C1 940E 274F
          cpi    ZL, 0xB1     ; 13C3 3BE1
          ldi    XL, 0x04     ; 13C4 E0A4
          cpc    ZH, XL       ; 13C5 07FA
           brlo  avr13C8      ; 13C6 F008
avr13C7:  rjmp   $            ; 13C7 CFFF
avr13C8:  ldi    ZL, 0x41     ; 13C8 E4E1
          ldi    ZH, 0x06     ; 13C9 E0F6
          st     -Y, ZH       ; 13CA 93FA
          st     -Y, ZL       ; 13CB 93EA
          ldi    ZL, 0xA1     ; 13CC EAE1
          ldi    ZH, 0x02     ; 13CD E0F2
          st     -Y, ZH       ; 13CE 93FA
          st     -Y, ZL       ; 13CF 93EA
          movw   ZL r2        ; 13D0 01F1
          clr    r22          ; 13D1 2766
          clr    r23          ; 13D2 2777
          call   avr27B5      ; 13D3 940E 27B5
          ldi    r24, 0x04    ; 13D5 E084
          call   avr248B      ; 13D6 940E 248B
          adiw   YL, 0x08     ; 13D8 9628
          ldi    ZL, 0x07     ; 13D9 E0E7
          st     -Y, ZL       ; 13DA 93EA
          ldi    XL, 0x01     ; 13DB E0A1
          call   avr229C      ; 13DC 940E 229C
          ldi    XL, 0x41     ; 13DE E4A1
          ldi    XH, 0x06     ; 13DF E0B6
          call   avr22E1      ; 13E0 940E 22E1
          ldi    XL, 0xDF     ; 13E2 EDAF
          ldi    XH, 0x03     ; 13E3 E0B3
          call   avr2571      ; 13E4 940E 2571
          ldi    ZL, 0x00     ; 13E6 E0E0
          sts    0x061B, ZL   ; 13E7 93E0 061B
avr13E9:  lds    ZL, 0x0625   ; 13E9 91E0 0625
          lds    XL, 0x061B   ; 13EB 91A0 061B
          cp     XL, ZL       ; 13ED 17AE
           brsh  avr13FB      ; 13EE F460
          lds    XL, 0x054B   ; 13EF 91A0 054B
          lds    XH, 0x054C   ; 13F1 91B0 054C
          call   avr0350      ; 13F3 940E 0350
          lds    ZL, 0x061B   ; 13F5 91E0 061B
          subi   ZL, 0xFF     ; 13F7 5FEF
          sts    0x061B, ZL   ; 13F8 93E0 061B
          rjmp   avr13E9      ; 13FA CFEE
avr13FB:  cli                 ; 13FB 94F8
          call   avr0430      ; 13FC 940E 0430
avr13FE:  lds    ZL, 0x0624   ; 13FE 91E0 0624
          cpi    ZL, 0x00     ; 1400 30E0
           breq  avr1404      ; 1401 F011
          jmp    avr215C      ; 1402 940C 215C
avr1404:  ldi    ZL, 0x00     ; 1404 E0E0
          sts    0x061B, ZL   ; 1405 93E0 061B
avr1407:  lds    XL, 0x061B   ; 1407 91A0 061B
          cpi    XL, 0x0E     ; 1409 30AE
           brlo  avr140C      ; 140A F008
          rjmp   avr151B      ; 140B C10F
avr140C:  ldi    ZL, 0x00     ; 140C E0E0
          sts    0x007A, ZL   ; 140D 93E0 007A
          lds    ZL, 0x061B   ; 140F 91E0 061B
          lds    XL, 0x061C   ; 1411 91A0 061C
          add    ZL, XL       ; 1413 0FEA
          sts    0x061D, ZL   ; 1414 93E0 061D
          ldi    ZL, 0xFF     ; 1416 EFEF
          ldi    ZH, 0x01     ; 1417 E0F1
          sub    ZL, r8       ; 1418 19E8
          sbc    ZH, r9       ; 1419 09F9
          sts    0x0543, ZL   ; 141A 93E0 0543
          sts    0x0544, ZH   ; 141C 93F0 0544
          sbis   USR, 6       ; 141E 9B5E
          rjmp   avr1422      ; 141F C002
          cbi    USR, 6       ; 1420 985E
          rjmp   avr1423      ; 1421 C001
avr1422:  sbi    USR, 6       ; 1422 9A5E
avr1423:  ldi    ZL, 0x85     ; 1423 E8E5
          sts    0x007A, ZL   ; 1424 93E0 007A
          lds    ZL, 0x007A   ; 1426 91E0 007A
          ori    ZL, 0x40     ; 1428 64E0
          sts    0x007A, ZL   ; 1429 93E0 007A
avr142B:  lds    ZL, 0x007A   ; 142B 91E0 007A
          andi   ZL, 0x40     ; 142D 74E0
           brne  avr142B      ; 142E F7E1
          lds    XL, 0x0543   ; 142F 91A0 0543
          lds    XH, 0x0544   ; 1431 91B0 0544
          call   avr0350      ; 1433 940E 0350
          cbi    ?0x05?, 2    ; 1435 982A
          movw   XL r8        ; 1436 01D4
          call   avr0350      ; 1437 940E 0350
          sbi    ?0x05?, 2    ; 1439 9A2A
          nop                 ; 143A 0000
          ldi    r24, 0x05    ; 143B E085
          ldi    r25, 0x00    ; 143C E090
avr143D:  sbiw   r24, 0x01    ; 143D 9701
           brne  avr143D      ; 143E F7F1
avr143F:  lds    ZL, 0x061D   ; 143F 91E0 061D
          subi   ZL, 0x01     ; 1441 50E1
          sts    0x061D, ZL   ; 1442 93E0 061D
          cpi    ZL, 0x00     ; 1444 30E0
           breq  avr144D      ; 1445 F039
          nop                 ; 1446 0000
          nop                 ; 1447 0000
          ldi    r24, 0x05    ; 1448 E085
          ldi    r25, 0x00    ; 1449 E090
avr144A:  sbiw   r24, 0x01    ; 144A 9701
           brne  avr144A      ; 144B F7F1
          rjmp   avr143F      ; 144C CFF2
avr144D:  ldi    ZL, 0x00     ; 144D E0E0
          out    ICR1L, ZL    ; 144E BDE4
          out    ICR1H, ZL    ; 144F BDE5
          lds    ZL, 0x007A   ; 1450 91E0 007A
          ori    ZL, 0x40     ; 1452 64E0
          sts    0x007A, ZL   ; 1453 93E0 007A
avr1455:  lds    ZL, 0x007A   ; 1455 91E0 007A
          andi   ZL, 0x40     ; 1457 74E0
           brne  avr1455      ; 1458 F7E1
          lds    r12, 0x0078  ; 1459 90C0 0078
          lds    r13, 0x0079  ; 145B 90D0 0079
          lds    ZL, 0x007A   ; 145D 91E0 007A
          ori    ZL, 0x40     ; 145F 64E0
          sts    0x007A, ZL   ; 1460 93E0 007A
avr1462:  lds    ZL, 0x007A   ; 1462 91E0 007A
          andi   ZL, 0x40     ; 1464 74E0
           brne  avr1462      ; 1465 F7E1
          lds    ZL, 0x0078   ; 1466 91E0 0078
          lds    ZH, 0x0079   ; 1468 91F0 0079
          sts    0x0537, ZL   ; 146A 93E0 0537
          sts    0x0538, ZH   ; 146C 93F0 0538
          lds    ZL, 0x007A   ; 146E 91E0 007A
          ori    ZL, 0x40     ; 1470 64E0
          sts    0x007A, ZL   ; 1471 93E0 007A
avr1473:  lds    ZL, 0x007A   ; 1473 91E0 007A
          andi   ZL, 0x40     ; 1475 74E0
           brne  avr1473      ; 1476 F7E1
          lds    ZL, 0x0078   ; 1477 91E0 0078
          lds    ZH, 0x0079   ; 1479 91F0 0079
          sts    0x0539, ZL   ; 147B 93E0 0539
          sts    0x053A, ZH   ; 147D 93F0 053A
          lds    ZL, 0x007A   ; 147F 91E0 007A
          ori    ZL, 0x40     ; 1481 64E0
          sts    0x007A, ZL   ; 1482 93E0 007A
avr1484:  lds    ZL, 0x007A   ; 1484 91E0 007A
          andi   ZL, 0x40     ; 1486 74E0
           brne  avr1484      ; 1487 F7E1
          lds    ZL, 0x0078   ; 1488 91E0 0078
          lds    ZH, 0x0079   ; 148A 91F0 0079
          sts    0x053B, ZL   ; 148C 93E0 053B
          sts    0x053C, ZH   ; 148E 93F0 053C
          lds    ZL, 0x007A   ; 1490 91E0 007A
          ori    ZL, 0x40     ; 1492 64E0
          sts    0x007A, ZL   ; 1493 93E0 007A
avr1495:  lds    ZL, 0x007A   ; 1495 91E0 007A
          andi   ZL, 0x40     ; 1497 74E0
           brne  avr1495      ; 1498 F7E1
          lds    ZL, 0x0078   ; 1499 91E0 0078
          lds    ZH, 0x0079   ; 149B 91F0 0079
          sts    0x053D, ZL   ; 149D 93E0 053D
          sts    0x053E, ZH   ; 149F 93F0 053E
          ldi    ZL, 0xA3     ; 14A1 EAE3
          out    ICR1L, ZL    ; 14A2 BDE4
          ldi    ZL, 0x02     ; 14A3 E0E2
          out    ICR1H, ZL    ; 14A4 BDE5
          lds    ZL, 0x061B   ; 14A5 91E0 061B
          ldi    XL, 0x6F     ; 14A7 E6AF
          ldi    XH, 0x04     ; 14A8 E0B4
          ldi    ZH, 0x00     ; 14A9 E0F0
          lsl    ZL           ; 14AA 0FEE
          rol    ZH           ; 14AB 1FFF
          add    ZL, XL       ; 14AC 0FEA
          adc    ZH, XH       ; 14AD 1FFB
          st     Z, r12       ; 14AE 82C0
          std    Z+1, r13     ; 14AF 82D1
          lds    ZL, 0x061B   ; 14B0 91E0 061B
          subi   ZL, 0xF2     ; 14B2 5FE2
          ldi    XL, 0x6F     ; 14B3 E6AF
          ldi    XH, 0x04     ; 14B4 E0B4
          ldi    ZH, 0x00     ; 14B5 E0F0
          lsl    ZL           ; 14B6 0FEE
          rol    ZH           ; 14B7 1FFF
          add    ZL, XL       ; 14B8 0FEA
          adc    ZH, XH       ; 14B9 1FFB
          lds    XL, 0x0537   ; 14BA 91A0 0537
          lds    XH, 0x0538   ; 14BC 91B0 0538
          st     Z, XL        ; 14BE 83A0
          std    Z+1, XH      ; 14BF 83B1
          lds    ZL, 0x061B   ; 14C0 91E0 061B
          subi   ZL, 0xE4     ; 14C2 5EE4
          ldi    XL, 0x6F     ; 14C3 E6AF
          ldi    XH, 0x04     ; 14C4 E0B4
          ldi    ZH, 0x00     ; 14C5 E0F0
          lsl    ZL           ; 14C6 0FEE
          rol    ZH           ; 14C7 1FFF
          add    ZL, XL       ; 14C8 0FEA
          adc    ZH, XH       ; 14C9 1FFB
          lds    XL, 0x0539   ; 14CA 91A0 0539
          lds    XH, 0x053A   ; 14CC 91B0 053A
          st     Z, XL        ; 14CE 83A0
          std    Z+1, XH      ; 14CF 83B1
          lds    ZL, 0x061B   ; 14D0 91E0 061B
          subi   ZL, 0xD6     ; 14D2 5DE6
          ldi    XL, 0x6F     ; 14D3 E6AF
          ldi    XH, 0x04     ; 14D4 E0B4
          ldi    ZH, 0x00     ; 14D5 E0F0
          lsl    ZL           ; 14D6 0FEE
          rol    ZH           ; 14D7 1FFF
          add    ZL, XL       ; 14D8 0FEA
          adc    ZH, XH       ; 14D9 1FFB
          lds    XL, 0x053B   ; 14DA 91A0 053B
          lds    XH, 0x053C   ; 14DC 91B0 053C
          st     Z, XL        ; 14DE 83A0
          std    Z+1, XH      ; 14DF 83B1
          lds    ZL, 0x061B   ; 14E0 91E0 061B
          subi   ZL, 0xC8     ; 14E2 5CE8
          ldi    XL, 0x6F     ; 14E3 E6AF
          ldi    XH, 0x04     ; 14E4 E0B4
          ldi    ZH, 0x00     ; 14E5 E0F0
          lsl    ZL           ; 14E6 0FEE
          rol    ZH           ; 14E7 1FFF
          add    ZL, XL       ; 14E8 0FEA
          adc    ZH, XH       ; 14E9 1FFB
          lds    XL, 0x053D   ; 14EA 91A0 053D
          lds    XH, 0x053E   ; 14EC 91B0 053E
          st     Z, XL        ; 14EE 83A0
          std    Z+1, XH      ; 14EF 83B1
          lds    XL, 0x061B   ; 14F0 91A0 061B
          cpi    XL, 0x0D     ; 14F2 30AD
           brsh  avr1515      ; 14F3 F508
          lds    XL, 0x061C   ; 14F4 91A0 061C
          ldi    ZL, 0x73     ; 14F6 E7E3
          sub    ZL, XL       ; 14F7 1BEA
          lds    XL, 0x061B   ; 14F8 91A0 061B
          sub    ZL, XL       ; 14FA 1BEA
          sts    0x061D, ZL   ; 14FB 93E0 061D
          nop                 ; 14FD 0000
          ldi    r24, 0x05    ; 14FE E085
          ldi    r25, 0x00    ; 14FF E090
avr1500:  sbiw   r24, 0x01    ; 1500 9701
           brne  avr1500      ; 1501 F7F1
avr1502:  lds    ZL, 0x061D   ; 1502 91E0 061D
          subi   ZL, 0x01     ; 1504 50E1
          sts    0x061D, ZL   ; 1505 93E0 061D
          cpi    ZL, 0x00     ; 1507 30E0
           breq  avr1510      ; 1508 F039
          nop                 ; 1509 0000
          nop                 ; 150A 0000
          ldi    r24, 0x05    ; 150B E085
          ldi    r25, 0x00    ; 150C E090
avr150D:  sbiw   r24, 0x01    ; 150D 9701
           brne  avr150D      ; 150E F7F1
          rjmp   avr1502      ; 150F CFF2
avr1510:  movw   XL r6        ; 1510 01D3
          subi   XL, 0x57     ; 1511 55A7
          sbci   XH, 0x03     ; 1512 40B3
          call   avr0350      ; 1513 940E 0350
avr1515:  lds    ZL, 0x061B   ; 1515 91E0 061B
          subi   ZL, 0xFF     ; 1517 5FEF
          sts    0x061B, ZL   ; 1518 93E0 061B
          rjmp   avr1407      ; 151A CEEC
avr151B:  ldi    ZL, 0x41     ; 151B E4E1
          sts    0x007C, ZL   ; 151C 93E0 007C
          clr    r2           ; 151E 2422
          clr    r3           ; 151F 2433
          lds    ZL, 0x0629   ; 1520 91E0 0629
          sts    0x061B, ZL   ; 1522 93E0 061B
avr1524:  lds    ZL, 0x062A   ; 1524 91E0 062A
          lds    XL, 0x061B   ; 1526 91A0 061B
          cp     XL, ZL       ; 1528 17AE
           brsh  avr153D      ; 1529 F498
          lds    ZL, 0x061B   ; 152A 91E0 061B
          ldi    XL, 0x6F     ; 152C E6AF
          ldi    XH, 0x04     ; 152D E0B4
          ldi    ZH, 0x00     ; 152E E0F0
          lsl    ZL           ; 152F 0FEE
          rol    ZH           ; 1530 1FFF
          add    XL, ZL       ; 1531 0FAE
          adc    XH, ZH       ; 1532 1FBF
          call   avr27AD      ; 1533 940E 27AD
          add    r2, ZL       ; 1535 0E2E
          adc    r3, ZH       ; 1536 1E3F
          lds    ZL, 0x061B   ; 1537 91E0 061B
          subi   ZL, 0xFF     ; 1539 5FEF
          sts    0x061B, ZL   ; 153A 93E0 061B
          rjmp   avr1524      ; 153C CFE7
avr153D:  std    Y+42, r2     ; 153D A62A
          std    Y+43, r3     ; 153E A63B
          mov    r0, r10      ; 153F 2C0A
          or     r0, r11      ; 1540 280B
           breq  avr1551      ; 1541 F079
          ldd    XL, Y+42     ; 1542 A5AA
          ldd    XH, Y+43     ; 1543 A5BB
          clr    r24          ; 1544 2788
          clr    r25          ; 1545 2799
          ldd    ZL, Y+44     ; 1546 A5EC
          ldd    ZH, Y+45     ; 1547 A5FD
          clr    r22          ; 1548 2766
          clr    r23          ; 1549 2777
          call   avr273E      ; 154A 940E 273E
          movw   ZL XL        ; 154C 01FD
          movw   r22 r24      ; 154D 01BC
          call   avr2754      ; 154E 940E 2754
          movw   r2 ZL        ; 1550 011F
avr1551:  ldd    ZL, Y+42     ; 1551 A5EA
          ldd    ZH, Y+43     ; 1552 A5FB
          std    Y+44, ZL     ; 1553 A7EC
          std    Y+45, ZH     ; 1554 A7FD
          ldi    ZL, 0x00     ; 1555 E0E0
          sts    0x053F, ZL   ; 1556 93E0 053F
          sts    0x0540, ZL   ; 1558 93E0 0540
          mov    r0, r10      ; 155A 2C0A
          or     r0, r11      ; 155B 280B
           breq  avr155E      ; 155C F009
          rjmp   avr1604      ; 155D C0A6
avr155E:  lds    ZL, 0x054F   ; 155E 91E0 054F
          lds    ZH, 0x0550   ; 1560 91F0 0550
          sbiw   ZL, 0x00     ; 1562 9730
           brne  avr159B      ; 1563 F5B9
          ldi    ZL, 0x00     ; 1564 E0E0
          sts    0x061B, ZL   ; 1565 93E0 061B
avr1567:  lds    XL, 0x061B   ; 1567 91A0 061B
          cpi    XL, 0x1E     ; 1569 31AE
           brsh  avr159A      ; 156A F578
          lds    ZL, 0x061B   ; 156B 91E0 061B
          ldi    ZH, 0x00     ; 156D E0F0
          movw   XL YL        ; 156E 01DE
          subi   XL, 0x4E     ; 156F 54AE
          sbci   XH, 0xFF     ; 1570 4FBF
          lsl    ZL           ; 1571 0FEE
          rol    ZH           ; 1572 1FFF
          add    XL, ZL       ; 1573 0FAE
          adc    XH, ZH       ; 1574 1FBF
          ldi    ZL, 0x00     ; 1575 E0E0
          ldi    ZH, 0x00     ; 1576 E0F0
          st     X+, ZL       ; 1577 93ED
          st     X, ZH        ; 1578 93FC
          lds    ZL, 0x061B   ; 1579 91E0 061B
          ldi    ZH, 0x00     ; 157B E0F0
          movw   XL YL        ; 157C 01DE
          subi   XL, 0x8A     ; 157D 58AA
          sbci   XH, 0xFF     ; 157E 4FBF
          lsl    ZL           ; 157F 0FEE
          rol    ZH           ; 1580 1FFF
          add    XL, ZL       ; 1581 0FAE
          adc    XH, ZH       ; 1582 1FBF
          ldi    ZL, 0x00     ; 1583 E0E0
          ldi    ZH, 0x00     ; 1584 E0F0
          st     X+, ZL       ; 1585 93ED
          st     X, ZH        ; 1586 93FC
          lds    ZL, 0x061B   ; 1587 91E0 061B
          ldi    ZH, 0x00     ; 1589 E0F0
          movw   XL YL        ; 158A 01DE
          adiw   XL, 0x3A     ; 158B 96DA
          lsl    ZL           ; 158C 0FEE
          rol    ZH           ; 158D 1FFF
          add    XL, ZL       ; 158E 0FAE
          adc    XH, ZH       ; 158F 1FBF
          ldi    ZL, 0x00     ; 1590 E0E0
          ldi    ZH, 0x00     ; 1591 E0F0
          st     X+, ZL       ; 1592 93ED
          st     X, ZH        ; 1593 93FC
          lds    ZL, 0x061B   ; 1594 91E0 061B
          subi   ZL, 0xFF     ; 1596 5FEF
          sts    0x061B, ZL   ; 1597 93E0 061B
          rjmp   avr1567      ; 1599 CFCD
avr159A:  ldi    r21, 0x00    ; 159A E050
avr159B:  ldi    ZL, 0x01     ; 159B E0E1
          sts    0x061B, ZL   ; 159C 93E0 061B
avr159E:  lds    XL, 0x061B   ; 159E 91A0 061B
          cpi    XL, 0x06     ; 15A0 30A6
           brsh  avr15C3      ; 15A1 F508
          lds    ZL, 0x061B   ; 15A2 91E0 061B
          ldi    XL, 0x4D     ; 15A4 E4AD
          ldi    XH, 0x05     ; 15A5 E0B5
          ldi    ZH, 0x00     ; 15A6 E0F0
          lsl    ZL           ; 15A7 0FEE
          rol    ZH           ; 15A8 1FFF
          add    XL, ZL       ; 15A9 0FAE
          adc    XH, ZH       ; 15AA 1FBF
          call   avr27AD      ; 15AB 940E 27AD
          sbiw   ZL, 0x00     ; 15AD 9730
           brne  avr15BD      ; 15AE F471
          lds    ZL, 0x061B   ; 15AF 91E0 061B
          ldi    XL, 0x4D     ; 15B1 E4AD
          ldi    XH, 0x05     ; 15B2 E0B5
          ldi    ZH, 0x00     ; 15B3 E0F0
          lsl    ZL           ; 15B4 0FEE
          rol    ZH           ; 15B5 1FFF
          add    ZL, XL       ; 15B6 0FEA
          adc    ZH, XH       ; 15B7 1FFB
          st     Z, r2        ; 15B8 8220
          std    Z+1, r3      ; 15B9 8231
          ldi    ZL, 0x06     ; 15BA E0E6
          sts    0x061B, ZL   ; 15BB 93E0 061B
avr15BD:  lds    ZL, 0x061B   ; 15BD 91E0 061B
          subi   ZL, 0xFF     ; 15BF 5FEF
          sts    0x061B, ZL   ; 15C0 93E0 061B
          rjmp   avr159E      ; 15C2 CFDB
avr15C3:  lds    ZL, 0x0557   ; 15C3 91E0 0557
          lds    ZH, 0x0558   ; 15C5 91F0 0558
          sbiw   ZL, 0x00     ; 15C7 9730
           breq  avr15F7      ; 15C8 F171
          lds    XL, 0x054F   ; 15C9 91A0 054F
          lds    XH, 0x0550   ; 15CB 91B0 0550
          clr    r24          ; 15CD 2788
          clr    r25          ; 15CE 2799
          lds    ZL, 0x0551   ; 15CF 91E0 0551
          lds    ZH, 0x0552   ; 15D1 91F0 0552
          clr    r22          ; 15D3 2766
          clr    r23          ; 15D4 2777
          call   avr273E      ; 15D5 940E 273E
          lds    ZL, 0x0553   ; 15D7 91E0 0553
          lds    ZH, 0x0554   ; 15D9 91F0 0554
          clr    r22          ; 15DB 2766
          clr    r23          ; 15DC 2777
          call   avr273E      ; 15DD 940E 273E
          lds    ZL, 0x0555   ; 15DF 91E0 0555
          lds    ZH, 0x0556   ; 15E1 91F0 0556
          clr    r22          ; 15E3 2766
          clr    r23          ; 15E4 2777
          call   avr273E      ; 15E5 940E 273E
          lds    ZL, 0x0557   ; 15E7 91E0 0557
          lds    ZH, 0x0558   ; 15E9 91F0 0558
          clr    r22          ; 15EB 2766
          clr    r23          ; 15EC 2777
          call   avr273E      ; 15ED 940E 273E
          ldi    ZL, 0x05     ; 15EF E0E5
          ldi    ZH, 0x00     ; 15F0 E0F0
          ldi    r22, 0x00    ; 15F1 E060
          ldi    r23, 0x00    ; 15F2 E070
          call   avr2785      ; 15F3 940E 2785
          sbiw   ZL, 0x01     ; 15F5 9731
          movw   r10 ZL       ; 15F6 015F
avr15F7:  ldi    ZL, 0x04     ; 15F7 E0E4
          sts    0x0626, ZL   ; 15F8 93E0 0626
          ldi    ZL, 0x00     ; 15FA E0E0
          st     -Y, ZL       ; 15FB 93EA
          ldi    XL, 0x01     ; 15FC E0A1
          call   avr229C      ; 15FD 940E 229C
          ldi    XL, 0x85     ; 15FF E8A5
          ldi    XH, 0x04     ; 1600 E0B4
          call   avr22F0      ; 1601 940E 22F0
          rjmp   avr1D27      ; 1603 C723
avr1604:  cp     r2, r10      ; 1604 142A
          cpc    r3, r11      ; 1605 043B
           brsh  avr160F      ; 1606 F440
          movw   XL r10       ; 1607 01D5
          sub    XL, r2       ; 1608 19A2
          sbc    XH, r3       ; 1609 09B3
          mov    ZL, r17      ; 160A 2FE1
          ldi    ZH, 0x00     ; 160B E0F0
          call   avr2772      ; 160C 940E 2772
          rjmp   avr1611      ; 160E C002
avr160F:  ldi    ZL, 0x00     ; 160F E0E0
          ldi    ZH, 0x00     ; 1610 E0F0
avr1611:  sts    0x0547, ZL   ; 1611 93E0 0547
          sts    0x0548, ZH   ; 1613 93F0 0548
          lds    ZL, 0x062B   ; 1615 91E0 062B
          lds    XL, 0x0628   ; 1617 91A0 0628
          cp     ZL, XL       ; 1619 17EA
           brlo  avr1629      ; 161A F070
          cpi    XL, 0x02     ; 161B 30A2
           brlo  avr1628      ; 161C F058
          movw   XL r2        ; 161D 01D1
          subi   XL, 0xB0     ; 161E 5BA0
          sbci   XH, 0xFF     ; 161F 4FBF
          ldi    ZL, 0x03     ; 1620 E0E3
          mul    ZL, r17      ; 1621 9FE1
          movw   ZL r0        ; 1622 01F0
          add    XL, ZL       ; 1623 0FAE
          adc    XH, ZH       ; 1624 1FBF
          cp     XL, r10      ; 1625 15AA
          cpc    XH, r11      ; 1626 05BB
           brlo  avr1629      ; 1627 F008
avr1628:  rjmp   avr1631      ; 1628 C008
avr1629:  lds    ZL, 0x0547   ; 1629 91E0 0547
          lds    ZH, 0x0548   ; 162B 91F0 0548
          sts    0x053F, ZL   ; 162D 93E0 053F
          sts    0x0540, ZH   ; 162F 93F0 0540
avr1631:  lds    ZL, 0x0547   ; 1631 91E0 0547
          lds    ZH, 0x0548   ; 1633 91F0 0548
          sbiw   ZL, 0x00     ; 1635 9730
           breq  avr163B      ; 1636 F021
          lds    ZL, 0x0628   ; 1637 91E0 0628
          subi   ZL, 0xFF     ; 1639 5FEF
          rjmp   avr163C      ; 163A C001
avr163B:  ldi    ZL, 0x00     ; 163B E0E0
avr163C:  sts    0x0628, ZL   ; 163C 93E0 0628
          lds    XL, 0x0628   ; 163E 91A0 0628
          cpi    XL, 0x1F     ; 1640 31AF
           brlo  avr1645      ; 1641 F018
          ldi    ZL, 0x1E     ; 1642 E1EE
          sts    0x0628, ZL   ; 1643 93E0 0628
avr1645:  lds    ZL, 0x0628   ; 1645 91E0 0628
          cpi    ZL, 0x00     ; 1647 30E0
           breq  avr164E      ; 1648 F029
          movw   XL r2        ; 1649 01D1
          adiw   XL, 0x14     ; 164A 9654
          cp     XL, r10      ; 164B 15AA
          cpc    XH, r11      ; 164C 05BB
           brlo  avr164F      ; 164D F008
avr164E:  rjmp   avr19C4      ; 164E C375
avr164F:  clr    r12          ; 164F 24CC
          clr    r13          ; 1650 24DD
          ldi    ZL, 0x00     ; 1651 E0E0
          sts    0x0537, ZL   ; 1652 93E0 0537
          sts    0x0538, ZL   ; 1654 93E0 0538
          sts    0x0539, ZL   ; 1656 93E0 0539
          sts    0x053A, ZL   ; 1658 93E0 053A
          sts    0x0541, ZL   ; 165A 93E0 0541
          sts    0x0542, ZL   ; 165C 93E0 0542
          sts    0x0543, ZL   ; 165E 93E0 0543
          sts    0x0544, ZL   ; 1660 93E0 0544
          sts    0x0545, ZL   ; 1662 93E0 0545
          sts    0x0546, ZL   ; 1664 93E0 0546
          sts    0x061B, ZL   ; 1666 93E0 061B
avr1668:  lds    XL, 0x061B   ; 1668 91A0 061B
          cpi    XL, 0x0C     ; 166A 30AC
           brlo  avr166D      ; 166B F008
          rjmp   avr16AE      ; 166C C041
avr166D:  lds    ZL, 0x061B   ; 166D 91E0 061B
          ldi    XL, 0x6F     ; 166F E6AF
          ldi    XH, 0x04     ; 1670 E0B4
          ldi    ZH, 0x00     ; 1671 E0F0
          lsl    ZL           ; 1672 0FEE
          rol    ZH           ; 1673 1FFF
          add    XL, ZL       ; 1674 0FAE
          adc    XH, ZH       ; 1675 1FBF
          call   avr27AD      ; 1676 940E 27AD
          lds    XL, 0x0541   ; 1678 91A0 0541
          lds    XH, 0x0542   ; 167A 91B0 0542
          add    ZL, XL       ; 167C 0FEA
          adc    ZH, XH       ; 167D 1FFB
          sts    0x0541, ZL   ; 167E 93E0 0541
          sts    0x0542, ZH   ; 1680 93F0 0542
          lds    XL, 0x061B   ; 1682 91A0 061B
          ldi    XH, 0x00     ; 1684 E0B0
          lsl    XL           ; 1685 0FAA
          rol    XH           ; 1686 1FBB
          subi   XL, 0x6D     ; 1687 56AD
          sbci   XH, 0xFB     ; 1688 4FBB
          call   avr27AD      ; 1689 940E 27AD
          lds    XL, 0x0543   ; 168B 91A0 0543
          lds    XH, 0x0544   ; 168D 91B0 0544
          add    ZL, XL       ; 168F 0FEA
          adc    ZH, XH       ; 1690 1FFB
          sts    0x0543, ZL   ; 1691 93E0 0543
          sts    0x0544, ZH   ; 1693 93F0 0544
          lds    XL, 0x061B   ; 1695 91A0 061B
          ldi    XH, 0x00     ; 1697 E0B0
          lsl    XL           ; 1698 0FAA
          rol    XH           ; 1699 1FBB
          subi   XL, 0x49     ; 169A 54A9
          sbci   XH, 0xFB     ; 169B 4FBB
          call   avr27AD      ; 169C 940E 27AD
          lds    XL, 0x0545   ; 169E 91A0 0545
          lds    XH, 0x0546   ; 16A0 91B0 0546
          add    ZL, XL       ; 16A2 0FEA
          adc    ZH, XH       ; 16A3 1FFB
          sts    0x0545, ZL   ; 16A4 93E0 0545
          sts    0x0546, ZH   ; 16A6 93F0 0546
          lds    ZL, 0x061B   ; 16A8 91E0 061B
          subi   ZL, 0xFF     ; 16AA 5FEF
          sts    0x061B, ZL   ; 16AB 93E0 061B
          rjmp   avr1668      ; 16AD CFBA
avr16AE:  lds    ZL, 0x0541   ; 16AE 91E0 0541
          lds    ZH, 0x0542   ; 16B0 91F0 0542
          ldd    XL, Y+50     ; 16B2 A9AA
          ldd    XH, Y+51     ; 16B3 A9BB
          cp     ZL, XL       ; 16B4 17EA
          cpc    ZH, XH       ; 16B5 07FB
           brsh  avr16C9      ; 16B6 F490
          lds    ZL, 0x0543   ; 16B7 91E0 0543
          lds    ZH, 0x0544   ; 16B9 91F0 0544
          ldd    XL, Y+48     ; 16BB A9A8
          ldd    XH, Y+49     ; 16BC A9B9
          cp     ZL, XL       ; 16BD 17EA
          cpc    ZH, XH       ; 16BE 07FB
           brsh  avr16C9      ; 16BF F448
          lds    ZL, 0x0545   ; 16C0 91E0 0545
          lds    ZH, 0x0546   ; 16C2 91F0 0546
          ldd    XL, Y+46     ; 16C4 A5AE
          ldd    XH, Y+47     ; 16C5 A5BF
          cp     ZL, XL       ; 16C6 17EA
          cpc    ZH, XH       ; 16C7 07FB
           brlo  avr16CA      ; 16C8 F008
avr16C9:  rjmp   avr16EB      ; 16C9 C021
avr16CA:  lds    XL, 0x0541   ; 16CA 91A0 0541
          lds    XH, 0x0542   ; 16CC 91B0 0542
          ldd    ZL, Y+50     ; 16CE A9EA
          ldd    ZH, Y+51     ; 16CF A9FB
          sub    ZL, XL       ; 16D0 1BEA
          sbc    ZH, XH       ; 16D1 0BFB
          movw   r12 ZL       ; 16D2 016F
          lds    XL, 0x0543   ; 16D3 91A0 0543
          lds    XH, 0x0544   ; 16D5 91B0 0544
          ldd    ZL, Y+48     ; 16D7 A9E8
          ldd    ZH, Y+49     ; 16D8 A9F9
          sub    ZL, XL       ; 16D9 1BEA
          sbc    ZH, XH       ; 16DA 0BFB
          sts    0x0537, ZL   ; 16DB 93E0 0537
          sts    0x0538, ZH   ; 16DD 93F0 0538
          lds    XL, 0x0545   ; 16DF 91A0 0545
          lds    XH, 0x0546   ; 16E1 91B0 0546
          ldd    ZL, Y+46     ; 16E3 A5EE
          ldd    ZH, Y+47     ; 16E4 A5FF
          sub    ZL, XL       ; 16E5 1BEA
          sbc    ZH, XH       ; 16E6 0BFB
          sts    0x0539, ZL   ; 16E7 93E0 0539
          sts    0x053A, ZH   ; 16E9 93F0 053A
avr16EB:  mov    r0, r12      ; 16EB 2C0C
          or     r0, r13      ; 16EC 280D
           breq  avr16F3      ; 16ED F029
          ldi    ZL, 0xDC     ; 16EE EDEC
          ldi    ZH, 0x05     ; 16EF E0F5
          cp     r12, ZL      ; 16F0 16CE
          cpc    r13, ZH      ; 16F1 06DF
           brlo  avr16F4      ; 16F2 F008
avr16F3:  rjmp   avr17BF      ; 16F3 C0CB
avr16F4:  mov    ZL, r18      ; 16F4 2FE2
          ldi    ZH, 0x00     ; 16F5 E0F0
          movw   XL YL        ; 16F6 01DE
          subi   XL, 0xC2     ; 16F7 5CA2
          sbci   XH, 0xFE     ; 16F8 4FBE
          lsl    ZL           ; 16F9 0FEE
          rol    ZH           ; 16FA 1FFF
          add    ZL, XL       ; 16FB 0FEA
          adc    ZH, XH       ; 16FC 1FFB
          st     Z, r12       ; 16FD 82C0
          std    Z+1, r13     ; 16FE 82D1
          mov    ZL, r18      ; 16FF 2FE2
          ldi    ZH, 0x00     ; 1700 E0F0
          movw   XL YL        ; 1701 01DE
          subi   XL, 0xEA     ; 1702 5EAA
          sbci   XH, 0xFE     ; 1703 4FBE
          lsl    ZL           ; 1704 0FEE
          rol    ZH           ; 1705 1FFF
          add    ZL, XL       ; 1706 0FEA
          adc    ZH, XH       ; 1707 1FFB
          lds    XL, 0x0537   ; 1708 91A0 0537
          lds    XH, 0x0538   ; 170A 91B0 0538
          st     Z, XL        ; 170C 83A0
          std    Z+1, XH      ; 170D 83B1
          mov    ZL, r18      ; 170E 2FE2
          ldi    ZH, 0x00     ; 170F E0F0
          movw   XL YL        ; 1710 01DE
          subi   XL, 0x12     ; 1711 51A2
          sbci   XH, 0xFF     ; 1712 4FBF
          lsl    ZL           ; 1713 0FEE
          rol    ZH           ; 1714 1FFF
          add    ZL, XL       ; 1715 0FEA
          adc    ZH, XH       ; 1716 1FFB
          lds    XL, 0x0539   ; 1717 91A0 0539
          lds    XH, 0x053A   ; 1719 91B0 053A
          st     Z, XL        ; 171B 83A0
          std    Z+1, XH      ; 171C 83B1
          cpi    r18, 0x13    ; 171D 3123
           brsh  avr1722      ; 171E F418
          mov    ZL, r18      ; 171F 2FE2
          subi   ZL, 0xFF     ; 1720 5FEF
          rjmp   avr1723      ; 1721 C001
avr1722:  ldi    ZL, 0x00     ; 1722 E0E0
avr1723:  mov    r18, ZL      ; 1723 2F2E
          ldi    ZL, 0x00     ; 1724 E0E0
          std    Y+34, ZL     ; 1725 A3EA
          std    Y+35, ZL     ; 1726 A3EB
          std    Y+36, ZL     ; 1727 A3EC
          std    Y+37, ZL     ; 1728 A3ED
          std    Y+30, ZL     ; 1729 8FEE
          std    Y+31, ZL     ; 172A 8FEF
          std    Y+32, ZL     ; 172B A3E8
          std    Y+33, ZL     ; 172C A3E9
          std    Y+26, ZL     ; 172D 8FEA
          std    Y+27, ZL     ; 172E 8FEB
          std    Y+28, ZL     ; 172F 8FEC
          std    Y+29, ZL     ; 1730 8FED
          sts    0x061B, ZL   ; 1731 93E0 061B
avr1733:  lds    XL, 0x061B   ; 1733 91A0 061B
          cpi    XL, 0x14     ; 1735 31A4
           brlo  avr1738      ; 1736 F008
          rjmp   avr178B      ; 1737 C053
avr1738:  lds    ZL, 0x061B   ; 1738 91E0 061B
          ldi    ZH, 0x00     ; 173A E0F0
          movw   XL YL        ; 173B 01DE
          subi   XL, 0xC2     ; 173C 5CA2
          sbci   XH, 0xFE     ; 173D 4FBE
          lsl    ZL           ; 173E 0FEE
          rol    ZH           ; 173F 1FFF
          add    XL, ZL       ; 1740 0FAE
          adc    XH, ZH       ; 1741 1FBF
          ld     r12, X+      ; 1742 90CD
          ld     r13, X       ; 1743 90DC
          mov    r0, r12      ; 1744 2C0C
          or     r0, r13      ; 1745 280D
           brne  avr1748      ; 1746 F409
          rjmp   avr178B      ; 1747 C043
avr1748:  movw   ZL r12       ; 1748 01F6
          ldd    XL, Y+34     ; 1749 A1AA
          ldd    XH, Y+35     ; 174A A1BB
          ldd    r24, Y+36    ; 174B A18C
          ldd    r25, Y+37    ; 174C A19D
          clr    r22          ; 174D 2766
          clr    r23          ; 174E 2777
          call   avr2739      ; 174F 940E 2739
          std    Y+34, ZL     ; 1751 A3EA
          std    Y+35, ZH     ; 1752 A3FB
          std    Y+36, r22    ; 1753 A36C
          std    Y+37, r23    ; 1754 A37D
          lds    ZL, 0x061B   ; 1755 91E0 061B
          ldi    ZH, 0x00     ; 1757 E0F0
          movw   XL YL        ; 1758 01DE
          subi   XL, 0xEA     ; 1759 5EAA
          sbci   XH, 0xFE     ; 175A 4FBE
          lsl    ZL           ; 175B 0FEE
          rol    ZH           ; 175C 1FFF
          add    XL, ZL       ; 175D 0FAE
          adc    XH, ZH       ; 175E 1FBF
          call   avr27AD      ; 175F 940E 27AD
          ldd    XL, Y+30     ; 1761 8DAE
          ldd    XH, Y+31     ; 1762 8DBF
          ldd    r24, Y+32    ; 1763 A188
          ldd    r25, Y+33    ; 1764 A199
          clr    r22          ; 1765 2766
          clr    r23          ; 1766 2777
          call   avr2739      ; 1767 940E 2739
          std    Y+30, ZL     ; 1769 8FEE
          std    Y+31, ZH     ; 176A 8FFF
          std    Y+32, r22    ; 176B A368
          std    Y+33, r23    ; 176C A379
          lds    ZL, 0x061B   ; 176D 91E0 061B
          ldi    ZH, 0x00     ; 176F E0F0
          movw   XL YL        ; 1770 01DE
          subi   XL, 0x12     ; 1771 51A2
          sbci   XH, 0xFF     ; 1772 4FBF
          lsl    ZL           ; 1773 0FEE
          rol    ZH           ; 1774 1FFF
          add    XL, ZL       ; 1775 0FAE
          adc    XH, ZH       ; 1776 1FBF
          call   avr27AD      ; 1777 940E 27AD
          ldd    XL, Y+26     ; 1779 8DAA
          ldd    XH, Y+27     ; 177A 8DBB
          ldd    r24, Y+28    ; 177B 8D8C
          ldd    r25, Y+29    ; 177C 8D9D
          clr    r22          ; 177D 2766
          clr    r23          ; 177E 2777
          call   avr2739      ; 177F 940E 2739
          std    Y+26, ZL     ; 1781 8FEA
          std    Y+27, ZH     ; 1782 8FFB
          std    Y+28, r22    ; 1783 8F6C
          std    Y+29, r23    ; 1784 8F7D
          lds    ZL, 0x061B   ; 1785 91E0 061B
          subi   ZL, 0xFF     ; 1787 5FEF
          sts    0x061B, ZL   ; 1788 93E0 061B
          rjmp   avr1733      ; 178A CFA8
avr178B:  lds    ZL, 0x061B   ; 178B 91E0 061B
          movw   XL YL        ; 178D 01DE
          subi   XL, 0x8C     ; 178E 58AC
          sbci   XH, 0xFE     ; 178F 4FBE
          st     X, ZL        ; 1790 93EC
          ldd    XL, Y+34     ; 1791 A1AA
          ldd    XH, Y+35     ; 1792 A1BB
          ldd    r24, Y+36    ; 1793 A18C
          ldd    r25, Y+37    ; 1794 A19D
          clr    ZH           ; 1795 27FF
          clr    r22          ; 1796 2766
          clr    r23          ; 1797 2777
          call   avr2785      ; 1798 940E 2785
          movw   XL YL        ; 179A 01DE
          subi   XL, 0x96     ; 179B 59A6
          sbci   XH, 0xFE     ; 179C 4FBE
          st     X+, ZL       ; 179D 93ED
          st     X, ZH        ; 179E 93FC
          lds    ZL, 0x061B   ; 179F 91E0 061B
          ldd    XL, Y+30     ; 17A1 8DAE
          ldd    XH, Y+31     ; 17A2 8DBF
          ldd    r24, Y+32    ; 17A3 A188
          ldd    r25, Y+33    ; 17A4 A199
          clr    ZH           ; 17A5 27FF
          clr    r22          ; 17A6 2766
          clr    r23          ; 17A7 2777
          call   avr2785      ; 17A8 940E 2785
          movw   XL YL        ; 17AA 01DE
          subi   XL, 0x98     ; 17AB 59A8
          sbci   XH, 0xFE     ; 17AC 4FBE
          st     X+, ZL       ; 17AD 93ED
          st     X, ZH        ; 17AE 93FC
          lds    ZL, 0x061B   ; 17AF 91E0 061B
          ldd    XL, Y+26     ; 17B1 8DAA
          ldd    XH, Y+27     ; 17B2 8DBB
          ldd    r24, Y+28    ; 17B3 8D8C
          ldd    r25, Y+29    ; 17B4 8D9D
          clr    ZH           ; 17B5 27FF
          clr    r22          ; 17B6 2766
          clr    r23          ; 17B7 2777
          call   avr2785      ; 17B8 940E 2785
          movw   XL YL        ; 17BA 01DE
          subi   XL, 0x9A     ; 17BB 59AA
          sbci   XH, 0xFE     ; 17BC 4FBE
          st     X+, ZL       ; 17BD 93ED
          st     X, ZH        ; 17BE 93FC
avr17BF:  movw   XL YL        ; 17BF 01DE
          subi   XL, 0x96     ; 17C0 59A6
          sbci   XH, 0xFE     ; 17C1 4FBE
          ld     r0, X+       ; 17C2 900D
          ld     XH, X        ; 17C3 91BC
          mov    XL, r0       ; 17C4 2DA0
          sbiw   XL, 0x0A     ; 17C5 971A
           brlo  avr17D7      ; 17C6 F080
          movw   XL YL        ; 17C7 01DE
          subi   XL, 0x98     ; 17C8 59A8
          sbci   XH, 0xFE     ; 17C9 4FBE
          ld     r0, X+       ; 17CA 900D
          ld     XH, X        ; 17CB 91BC
          mov    XL, r0       ; 17CC 2DA0
          sbiw   XL, 0x0A     ; 17CD 971A
           brlo  avr17D7      ; 17CE F040
          movw   XL YL        ; 17CF 01DE
          subi   XL, 0x9A     ; 17D0 59AA
          sbci   XH, 0xFE     ; 17D1 4FBE
          ld     r0, X+       ; 17D2 900D
          ld     XH, X        ; 17D3 91BC
          mov    XL, r0       ; 17D4 2DA0
          sbiw   XL, 0x0A     ; 17D5 971A
           brsh  avr17D8      ; 17D6 F408
avr17D7:  rjmp   avr19B4      ; 17D7 C1DC
avr17D8:  lds    ZL, 0x053F   ; 17D8 91E0 053F
          lds    ZH, 0x0540   ; 17DA 91F0 0540
          sbiw   ZL, 0x00     ; 17DC 9730
           breq  avr17E8      ; 17DD F051
          movw   XL YL        ; 17DE 01DE
          subi   XL, 0x96     ; 17DF 59A6
          sbci   XH, 0xFE     ; 17E0 4FBE
          ld     r0, X+       ; 17E1 900D
          ld     XH, X        ; 17E2 91BC
          mov    XL, r0       ; 17E3 2DA0
          cpi    XL, 0xDC     ; 17E4 3DAC
          ldi    ZL, 0x05     ; 17E5 E0E5
          cpc    XH, ZL       ; 17E6 07BE
           brlo  avr17E9      ; 17E7 F008
avr17E8:  rjmp   avr19B3      ; 17E8 C1CA
avr17E9:  movw   ZL YL        ; 17E9 01FE
          subi   ZL, 0x9A     ; 17EA 59EA
          sbci   ZH, 0xFE     ; 17EB 4FFE
          ld     r0, Z+       ; 17EC 9001
          ld     ZH, Z        ; 17ED 81F0
          mov    ZL, r0       ; 17EE 2DE0
          clr    r22          ; 17EF 2766
          clr    r23          ; 17F0 2777
          call   avr25F8      ; 17F1 940E 25F8
          movw   XL ZL        ; 17F3 01DF
          movw   r24 r22      ; 17F4 01CB
          movw   ZL YL        ; 17F5 01FE
          subi   ZL, 0x98     ; 17F6 59E8
          sbci   ZH, 0xFE     ; 17F7 4FFE
          ld     r0, Z+       ; 17F8 9001
          ld     ZH, Z        ; 17F9 81F0
          mov    ZL, r0       ; 17FA 2DE0
          clr    r22          ; 17FB 2766
          clr    r23          ; 17FC 2777
          call   avr25F8      ; 17FD 940E 25F8
          call   avr26D0      ; 17FF 940E 26D0
          std    Y+38, ZL     ; 1801 A3EE
          std    Y+39, ZH     ; 1802 A3FF
          std    Y+40, r22    ; 1803 A768
          std    Y+41, r23    ; 1804 A779
          ldd    XL, Y+38     ; 1805 A1AE
          ldd    XH, Y+39     ; 1806 A1BF
          ldd    r24, Y+40    ; 1807 A588
          ldd    r25, Y+41    ; 1808 A599
          ldi    ZL, 0x00     ; 1809 E0E0
          ldi    ZH, 0x00     ; 180A E0F0
          ldi    r22, 0xC8    ; 180B EC68
          ldi    r23, 0x42    ; 180C E472
          call   avr2682      ; 180D 940E 2682
          ldi    XL, 0x43     ; 180F E4A3
          ldi    XH, 0x05     ; 1810 E0B5
          call   avr25BF      ; 1811 940E 25BF
          st     X+, ZL       ; 1813 93ED
          st     X, ZH        ; 1814 93FC
          lds    XL, 0x0543   ; 1815 91A0 0543
          lds    XH, 0x0544   ; 1817 91B0 0544
          cpi    XL, 0x64     ; 1819 36A4
          ldi    ZL, 0x00     ; 181A E0E0
          cpc    XH, ZL       ; 181B 07BE
           brlo  avr181F      ; 181C F010
          ldi    ZL, 0x63     ; 181D E6E3
          rjmp   avr1821      ; 181E C002
avr181F:  lds    ZL, 0x0543   ; 181F 91E0 0543
avr1821:  movw   XL YL        ; 1821 01DE
          subi   XL, 0x92     ; 1822 59A2
          sbci   XH, 0xFE     ; 1823 4FBE
          st     X, ZL        ; 1824 93EC
          movw   XL YL        ; 1825 01DE
          subi   XL, 0x8C     ; 1826 58AC
          sbci   XH, 0xFE     ; 1827 4FBE
          ld     XL, X        ; 1828 91AC
          cpi    XL, 0x03     ; 1829 30A3
           brlo  avr182F      ; 182A F020
          lds    ZL, 0x0622   ; 182B 91E0 0622
          cpi    ZL, 0x00     ; 182D 30E0
           breq  avr1830      ; 182E F009
avr182F:  rjmp   avr1871      ; 182F C041
avr1830:  ldi    ZL, 0x01     ; 1830 E0E1
          movw   XL YL        ; 1831 01DE
          subi   XL, 0x8B     ; 1832 58AB
          sbci   XH, 0xFE     ; 1833 4FBE
          st     X, ZL        ; 1834 93EC
          movw   ZL YL        ; 1835 01FE
          subi   ZL, 0x8F     ; 1836 58EF
          sbci   ZH, 0xFE     ; 1837 4FFE
          ld     ZL, Z        ; 1838 81E0
          cpi    ZL, 0x00     ; 1839 30E0
           brne  avr1849      ; 183A F471
          ldi    ZL, 0x01     ; 183B E0E1
          movw   XL YL        ; 183C 01DE
          subi   XL, 0x8F     ; 183D 58AF
          sbci   XH, 0xFE     ; 183E 4FBE
          st     X, ZL        ; 183F 93EC
          ldi    ZL, 0x00     ; 1840 E0E0
          st     -Y, ZL       ; 1841 93EA
          ldi    XL, 0x00     ; 1842 E0A0
          call   avr229C      ; 1843 940E 229C
          ldi    XL, 0x04     ; 1845 E0A4
          ldi    XH, 0x04     ; 1846 E0B4
          call   avr22E1      ; 1847 940E 22E1
avr1849:  ldi    ZL, 0x41     ; 1849 E4E1
          ldi    ZH, 0x06     ; 184A E0F6
          st     -Y, ZH       ; 184B 93FA
          st     -Y, ZL       ; 184C 93EA
          ldi    ZL, 0xEA     ; 184D EEEA
          ldi    ZH, 0x03     ; 184E E0F3
          st     -Y, ZH       ; 184F 93FA
          st     -Y, ZL       ; 1850 93EA
          movw   ZL YL        ; 1851 01FE
          subi   ZL, 0x8E     ; 1852 58EE
          sbci   ZH, 0xFE     ; 1853 4FFE
          ld     ZL, Z        ; 1854 81E0
          clr    ZH           ; 1855 27FF
          clr    r22          ; 1856 2766
          clr    r23          ; 1857 2777
          call   avr27B5      ; 1858 940E 27B5
          ldi    r24, 0x04    ; 185A E084
          call   avr248B      ; 185B 940E 248B
          adiw   YL, 0x08     ; 185D 9628
          ldi    ZL, 0x03     ; 185E E0E3
          st     -Y, ZL       ; 185F 93EA
          ldi    XL, 0x00     ; 1860 E0A0
          call   avr229C      ; 1861 940E 229C
          ldi    XL, 0x41     ; 1863 E4A1
          ldi    XH, 0x06     ; 1864 E0B6
          call   avr22E1      ; 1865 940E 22E1
          movw   XL YL        ; 1867 01DE
          subi   XL, 0x92     ; 1868 59A2
          sbci   XH, 0xFE     ; 1869 4FBE
          ld     XL, X        ; 186A 91AC
          cpi    XL, 0x0A     ; 186B 30AA
           brsh  avr1871      ; 186C F420
          ldi    XL, 0x15     ; 186D E1A5
          ldi    XH, 0x04     ; 186E E0B4
          call   avr22E1      ; 186F 940E 22E1
avr1871:  movw   ZL YL        ; 1871 01FE
          subi   ZL, 0x98     ; 1872 59E8
          sbci   ZH, 0xFE     ; 1873 4FFE
          ld     r0, Z+       ; 1874 9001
          ld     ZH, Z        ; 1875 81F0
          mov    ZL, r0       ; 1876 2DE0
          clr    r22          ; 1877 2766
          clr    r23          ; 1878 2777
          call   avr25F8      ; 1879 940E 25F8
          movw   XL ZL        ; 187B 01DF
          movw   r24 r22      ; 187C 01CB
          ldd    ZL, Y+50     ; 187D A9EA
          ldd    ZH, Y+51     ; 187E A9FB
          clr    r22          ; 187F 2766
          clr    r23          ; 1880 2777
          call   avr25F8      ; 1881 940E 25F8
          call   avr2682      ; 1883 940E 2682
          push   r23          ; 1885 937F
          push   r22          ; 1886 936F
          push   ZH           ; 1887 93FF
          push   ZL           ; 1888 93EF
          movw   ZL YL        ; 1889 01FE
          subi   ZL, 0x96     ; 188A 59E6
          sbci   ZH, 0xFE     ; 188B 4FFE
          ld     r0, Z+       ; 188C 9001
          ld     ZH, Z        ; 188D 81F0
          mov    ZL, r0       ; 188E 2DE0
          clr    r22          ; 188F 2766
          clr    r23          ; 1890 2777
          call   avr25F8      ; 1891 940E 25F8
          movw   XL ZL        ; 1893 01DF
          movw   r24 r22      ; 1894 01CB
          ldd    ZL, Y+48     ; 1895 A9E8
          ldd    ZH, Y+49     ; 1896 A9F9
          clr    r22          ; 1897 2766
          clr    r23          ; 1898 2777
          call   avr25F8      ; 1899 940E 25F8
          call   avr2682      ; 189B 940E 2682
          pop    XL           ; 189D 91AF
          pop    XH           ; 189E 91BF
          pop    r24          ; 189F 918F
          pop    r25          ; 18A0 919F
          call   avr26D0      ; 18A1 940E 26D0
          movw   XL ZL        ; 18A3 01DF
          movw   r24 r22      ; 18A4 01CB
          call   avr24C7      ; 18A5 940E 24C7
          ldi    XL, 0x66     ; 18A7 E6A6
          ldi    XH, 0x66     ; 18A8 E6B6
          ldi    r24, 0x26    ; 18A9 E286
          ldi    r25, 0x3F    ; 18AA E39F
          call   avr2632      ; 18AB 940E 2632
          push   r23          ; 18AD 937F
          push   r22          ; 18AE 936F
          push   ZH           ; 18AF 93FF
          push   ZL           ; 18B0 93EF
          ldd    XL, Y+38     ; 18B1 A1AE
          ldd    XH, Y+39     ; 18B2 A1BF
          ldd    r24, Y+40    ; 18B3 A588
          ldd    r25, Y+41    ; 18B4 A599
          call   avr24C7      ; 18B5 940E 24C7
          ldi    XL, 0x2F     ; 18B7 E2AF
          ldi    XH, 0xDD     ; 18B8 EDBD
          ldi    r24, 0x44    ; 18B9 E484
          ldi    r25, 0x3F    ; 18BA E39F
          call   avr2682      ; 18BB 940E 2682
          pop    XL           ; 18BD 91AF
          pop    XH           ; 18BE 91BF
          pop    r24          ; 18BF 918F
          pop    r25          ; 18C0 919F
          call   avr27BF      ; 18C1 940E 27BF
          call   avr262B      ; 18C3 940E 262B
          push   r23          ; 18C5 937F
          push   r22          ; 18C6 936F
          push   ZH           ; 18C7 93FF
          push   ZL           ; 18C8 93EF
          lds    ZL, 0x0640   ; 18C9 91E0 0640
          call   avr2759      ; 18CB 940E 2759
          call   avr25F8      ; 18CD 940E 25F8
          ldi    XL, 0x8F     ; 18CF E8AF
          ldi    XH, 0xC2     ; 18D0 ECB2
          ldi    r24, 0xF5    ; 18D1 EF85
          ldi    r25, 0x3C    ; 18D2 E39C
          call   avr2682      ; 18D3 940E 2682
          pop    XL           ; 18D5 91AF
          pop    XH           ; 18D6 91BF
          pop    r24          ; 18D7 918F
          pop    r25          ; 18D8 919F
          call   avr27BF      ; 18D9 940E 27BF
          call   avr262B      ; 18DB 940E 262B
          std    Y+38, ZL     ; 18DD A3EE
          std    Y+39, ZH     ; 18DE A3FF
          std    Y+40, r22    ; 18DF A768
          std    Y+41, r23    ; 18E0 A779
          ldd    XL, Y+41     ; 18E1 A5A9
          tst    XL           ; 18E2 23AA
           brpl  avr18FB      ; 18E3 F4BA
          ldi    r19, 0x01    ; 18E4 E031
          ldi    ZL, 0x2D     ; 18E5 E2ED
          std    Y+17, ZL     ; 18E6 8BE9
          lds    ZL, 0x0640   ; 18E7 91E0 0640
          cpi    ZL, 0x00     ; 18E9 30E0
           breq  avr18F2      ; 18EA F039
          ldd    ZL, Y+38     ; 18EB A1EE
          ldd    ZH, Y+39     ; 18EC A1FF
          ldd    r22, Y+40    ; 18ED A568
          ldd    r23, Y+41    ; 18EE A579
          call   avr258C      ; 18EF 940E 258C
          rjmp   avr18F6      ; 18F1 C004
avr18F2:  ldi    ZL, 0x00     ; 18F2 E0E0
          ldi    ZH, 0x00     ; 18F3 E0F0
          ldi    r22, 0x00    ; 18F4 E060
          ldi    r23, 0x00    ; 18F5 E070
avr18F6:  std    Y+38, ZL     ; 18F6 A3EE
          std    Y+39, ZH     ; 18F7 A3FF
          std    Y+40, r22    ; 18F8 A768
          std    Y+41, r23    ; 18F9 A779
          rjmp   avr18FE      ; 18FA C003
avr18FB:  ldi    r19, 0x00    ; 18FB E030
          ldi    ZL, 0x2B     ; 18FC E2EB
          std    Y+17, ZL     ; 18FD 8BE9
avr18FE:  lds    ZL, 0x0640   ; 18FE 91E0 0640
          cpi    ZL, 0x00     ; 1900 30E0
           breq  avr190C      ; 1901 F051
          movw   XL YL        ; 1902 01DE
          subi   XL, 0x92     ; 1903 59A2
          sbci   XH, 0xFE     ; 1904 4FBE
          ld     XL, X        ; 1905 91AC
          cpi    XL, 0x19     ; 1906 31A9
           brlo  avr190C      ; 1907 F020
          cpi    XL, 0x4A     ; 1908 34AA
           brsh  avr190C      ; 1909 F410
          cpi    r19, 0x00    ; 190A 3030
           brne  avr190D      ; 190B F409
avr190C:  rjmp   avr190F      ; 190C C002
avr190D:  ldi    ZL, 0x01     ; 190D E0E1
          rjmp   avr1910      ; 190E C001
avr190F:  ldi    ZL, 0x00     ; 190F E0E0
avr1910:  mov    r19, ZL      ; 1910 2F3E
          cpi    r19, 0x00    ; 1911 3030
           breq  avr1921      ; 1912 F071
          movw   XL YL        ; 1913 01DE
          subi   XL, 0x91     ; 1914 59A1
          sbci   XH, 0xFE     ; 1915 4FBE
          ld     XL, X        ; 1916 91AC
          cpi    XL, 0x04     ; 1917 30A4
           brsh  avr191F      ; 1918 F430
          movw   ZL YL        ; 1919 01FE
          subi   ZL, 0x91     ; 191A 59E1
          sbci   ZH, 0xFE     ; 191B 4FFE
          ld     ZL, Z        ; 191C 81E0
          subi   ZL, 0xFF     ; 191D 5FEF
          rjmp   avr1920      ; 191E C001
avr191F:  ldi    ZL, 0x04     ; 191F E0E4
avr1920:  rjmp   avr192E      ; 1920 C00D
avr1921:  movw   XL YL        ; 1921 01DE
          subi   XL, 0x91     ; 1922 59A1
          sbci   XH, 0xFE     ; 1923 4FBE
          ld     XL, X        ; 1924 91AC
          cpi    XL, 0x02     ; 1925 30A2
           brlo  avr192D      ; 1926 F030
          movw   ZL YL        ; 1927 01FE
          subi   ZL, 0x91     ; 1928 59E1
          sbci   ZH, 0xFE     ; 1929 4FFE
          ld     ZL, Z        ; 192A 81E0
          subi   ZL, 0x02     ; 192B 50E2
          rjmp   avr192E      ; 192C C001
avr192D:  ldi    ZL, 0x00     ; 192D E0E0
avr192E:  movw   XL YL        ; 192E 01DE
          subi   XL, 0x91     ; 192F 59A1
          sbci   XH, 0xFE     ; 1930 4FBE
          st     X, ZL        ; 1931 93EC
          movw   XL YL        ; 1932 01DE
          subi   XL, 0x8C     ; 1933 58AC
          sbci   XH, 0xFE     ; 1934 4FBE
          ld     XL, X        ; 1935 91AC
          cpi    XL, 0x03     ; 1936 30A3
           brlo  avr193E      ; 1937 F030
          movw   XL YL        ; 1938 01DE
          subi   XL, 0x91     ; 1939 59A1
          sbci   XH, 0xFE     ; 193A 4FBE
          ld     XL, X        ; 193B 91AC
          cpi    XL, 0x03     ; 193C 30A3
           brsh  avr193F      ; 193D F408
avr193E:  rjmp   avr1941      ; 193E C002
avr193F:  ldi    ZL, 0x01     ; 193F E0E1
          rjmp   avr1942      ; 1940 C001
avr1941:  ldi    ZL, 0x00     ; 1941 E0E0
avr1942:  mov    r19, ZL      ; 1942 2F3E
          movw   XL YL        ; 1943 01DE
          subi   XL, 0x8C     ; 1944 58AC
          sbci   XH, 0xFE     ; 1945 4FBE
          ld     XL, X        ; 1946 91AC
          cpi    XL, 0x03     ; 1947 30A3
           brlo  avr194D      ; 1948 F020
          lds    ZL, 0x0622   ; 1949 91E0 0622
          cpi    ZL, 0x00     ; 194B 30E0
           breq  avr194E      ; 194C F009
avr194D:  rjmp   avr19B3      ; 194D C065
avr194E:  ldd    XL, Y+38     ; 194E A1AE
          ldd    XH, Y+39     ; 194F A1BF
          ldd    r24, Y+40    ; 1950 A588
          ldd    r25, Y+41    ; 1951 A599
          ldi    ZL, 0x00     ; 1952 E0E0
          ldi    ZH, 0x00     ; 1953 E0F0
          ldi    r22, 0xC8    ; 1954 EC68
          ldi    r23, 0x42    ; 1955 E472
          call   avr2682      ; 1956 940E 2682
          ldi    XL, 0x43     ; 1958 E4A3
          ldi    XH, 0x05     ; 1959 E0B5
          call   avr25BF      ; 195A 940E 25BF
          st     X+, ZL       ; 195C 93ED
          st     X, ZH        ; 195D 93FC
          lds    XL, 0x0543   ; 195E 91A0 0543
          lds    XH, 0x0544   ; 1960 91B0 0544
          cpi    XL, 0x64     ; 1962 36A4
          ldi    ZL, 0x00     ; 1963 E0E0
          cpc    XH, ZL       ; 1964 07BE
           brlo  avr196C      ; 1965 F030
          ldi    ZL, 0x63     ; 1966 E6E3
          ldi    ZH, 0x00     ; 1967 E0F0
          sts    0x0543, ZL   ; 1968 93E0 0543
          sts    0x0544, ZH   ; 196A 93F0 0544
avr196C:  lds    ZL, 0x0640   ; 196C 91E0 0640
          cpi    ZL, 0x00     ; 196E 30E0
           breq  avr197A      ; 196F F051
          cpi    r19, 0x00    ; 1970 3030
           breq  avr1975      ; 1971 F019
          ldi    XL, 0x17     ; 1972 E1A7
          ldi    XH, 0x04     ; 1973 E0B4
          rjmp   avr1977      ; 1974 C002
avr1975:  ldi    XL, 0x1F     ; 1975 E1AF
          ldi    XH, 0x04     ; 1976 E0B4
avr1977:  call   avr22E1      ; 1977 940E 22E1
          rjmp   avr198C      ; 1979 C012
avr197A:  lds    XL, 0x0543   ; 197A 91A0 0543
          lds    XH, 0x0544   ; 197C 91B0 0544
          ldi    ZL, 0x63     ; 197E E6E3
          ldi    ZH, 0x00     ; 197F E0F0
          sub    ZL, XL       ; 1980 1BEA
          sbc    ZH, XH       ; 1981 0BFB
          sts    0x0543, ZL   ; 1982 93E0 0543
          sts    0x0544, ZH   ; 1984 93F0 0544
          ldi    ZL, 0x20     ; 1986 E2E0
          std    Y+17, ZL     ; 1987 8BE9
          ldi    XL, 0x27     ; 1988 E2A7
          ldi    XH, 0x04     ; 1989 E0B4
          call   avr22E1      ; 198A 940E 22E1
avr198C:  ldi    ZL, 0x41     ; 198C E4E1
          ldi    ZH, 0x06     ; 198D E0F6
          st     -Y, ZH       ; 198E 93FA
          st     -Y, ZL       ; 198F 93EA
          ldi    ZL, 0xBA     ; 1990 EBEA
          ldi    ZH, 0x04     ; 1991 E0F4
          st     -Y, ZH       ; 1992 93FA
          st     -Y, ZL       ; 1993 93EA
          ldd    ZL, Y+21     ; 1994 89ED
          call   avr2759      ; 1995 940E 2759
          call   avr27B5      ; 1997 940E 27B5
          lds    ZL, 0x0543   ; 1999 91E0 0543
          lds    ZH, 0x0544   ; 199B 91F0 0544
          clr    r22          ; 199D 2766
          clr    r23          ; 199E 2777
          call   avr27B5      ; 199F 940E 27B5
          ldi    r24, 0x08    ; 19A1 E088
          call   avr248B      ; 19A2 940E 248B
          adiw   YL, 0x0C     ; 19A4 962C
          ldi    XL, 0x41     ; 19A5 E4A1
          ldi    XH, 0x06     ; 19A6 E0B6
          call   avr22E1      ; 19A7 940E 22E1
          lds    XL, 0x0543   ; 19A9 91A0 0543
          lds    XH, 0x0544   ; 19AB 91B0 0544
          sbiw   XL, 0x0A     ; 19AD 971A
           brsh  avr19B3      ; 19AE F420
          ldi    XL, 0x2F     ; 19AF E2AF
          ldi    XH, 0x04     ; 19B0 E0B4
          call   avr22E1      ; 19B1 940E 22E1
avr19B3:  rjmp   avr19BE      ; 19B3 C00A
avr19B4:  ldi    ZL, 0x00     ; 19B4 E0E0
          movw   XL YL        ; 19B5 01DE
          subi   XL, 0x91     ; 19B6 59A1
          sbci   XH, 0xFE     ; 19B7 4FBE
          st     X, ZL        ; 19B8 93EC
          ldi    r19, 0x00    ; 19B9 E030
          movw   XL YL        ; 19BA 01DE
          subi   XL, 0x8B     ; 19BB 58AB
          sbci   XH, 0xFE     ; 19BC 4FBE
          st     X, ZL        ; 19BD 93EC
avr19BE:  ldi    ZL, 0x00     ; 19BE E0E0
          movw   XL YL        ; 19BF 01DE
          subi   XL, 0x90     ; 19C0 59A0
          sbci   XH, 0xFE     ; 19C1 4FBE
          st     X, ZL        ; 19C2 93EC
          rjmp   avr1A44      ; 19C3 C080
avr19C4:  movw   ZL YL        ; 19C4 01FE
          subi   ZL, 0x8F     ; 19C5 58EF
          sbci   ZH, 0xFE     ; 19C6 4FFE
          ld     ZL, Z        ; 19C7 81E0
          cpi    ZL, 0x00     ; 19C8 30E0
           breq  avr19CE      ; 19C9 F021
          lds    ZL, 0x0622   ; 19CA 91E0 0622
          cpi    ZL, 0x00     ; 19CC 30E0
           breq  avr19CF      ; 19CD F009
avr19CE:  rjmp   avr19EB      ; 19CE C01C
avr19CF:  movw   XL YL        ; 19CF 01DE
          subi   XL, 0x90     ; 19D0 59A0
          sbci   XH, 0xFE     ; 19D1 4FBE
          ld     ZL, X        ; 19D2 91EC
          subi   ZL, 0xFF     ; 19D3 5FEF
          st     X, ZL        ; 19D4 93EC
          mov    r22, ZL      ; 19D5 2F6E
          movw   XL r4        ; 19D6 01D2
          ldi    ZL, 0x06     ; 19D7 E0E6
          ldi    ZH, 0x00     ; 19D8 E0F0
          call   avr2772      ; 19D9 940E 2772
          mov    XL, r22      ; 19DB 2FA6
          ldi    XH, 0x00     ; 19DC E0B0
          cp     ZL, XL       ; 19DD 17EA
          cpc    ZH, XH       ; 19DE 07FB
           brsh  avr19EB      ; 19DF F458
          ldi    ZL, 0x00     ; 19E0 E0E0
          movw   XL YL        ; 19E1 01DE
          subi   XL, 0x90     ; 19E2 59A0
          sbci   XH, 0xFE     ; 19E3 4FBE
          st     X, ZL        ; 19E4 93EC
          movw   XL YL        ; 19E5 01DE
          subi   XL, 0x8F     ; 19E6 58AF
          sbci   XH, 0xFE     ; 19E7 4FBE
          st     X, ZL        ; 19E8 93EC
          call   avr03CB      ; 19E9 940E 03CB
avr19EB:  ldi    ZL, 0x00     ; 19EB E0E0
          sts    0x061B, ZL   ; 19EC 93E0 061B
avr19EE:  lds    XL, 0x061B   ; 19EE 91A0 061B
          cpi    XL, 0x14     ; 19F0 31A4
           brsh  avr1A22      ; 19F1 F580
          lds    ZL, 0x061B   ; 19F2 91E0 061B
          ldi    ZH, 0x00     ; 19F4 E0F0
          movw   XL YL        ; 19F5 01DE
          subi   XL, 0xC2     ; 19F6 5CA2
          sbci   XH, 0xFE     ; 19F7 4FBE
          lsl    ZL           ; 19F8 0FEE
          rol    ZH           ; 19F9 1FFF
          add    XL, ZL       ; 19FA 0FAE
          adc    XH, ZH       ; 19FB 1FBF
          ldi    ZL, 0x00     ; 19FC E0E0
          ldi    ZH, 0x00     ; 19FD E0F0
          st     X+, ZL       ; 19FE 93ED
          st     X, ZH        ; 19FF 93FC
          lds    ZL, 0x061B   ; 1A00 91E0 061B
          ldi    ZH, 0x00     ; 1A02 E0F0
          movw   XL YL        ; 1A03 01DE
          subi   XL, 0xEA     ; 1A04 5EAA
          sbci   XH, 0xFE     ; 1A05 4FBE
          lsl    ZL           ; 1A06 0FEE
          rol    ZH           ; 1A07 1FFF
          add    XL, ZL       ; 1A08 0FAE
          adc    XH, ZH       ; 1A09 1FBF
          ldi    ZL, 0x00     ; 1A0A E0E0
          ldi    ZH, 0x00     ; 1A0B E0F0
          st     X+, ZL       ; 1A0C 93ED
          st     X, ZH        ; 1A0D 93FC
          lds    ZL, 0x061B   ; 1A0E 91E0 061B
          ldi    ZH, 0x00     ; 1A10 E0F0
          movw   XL YL        ; 1A11 01DE
          subi   XL, 0x12     ; 1A12 51A2
          sbci   XH, 0xFF     ; 1A13 4FBF
          lsl    ZL           ; 1A14 0FEE
          rol    ZH           ; 1A15 1FFF
          add    XL, ZL       ; 1A16 0FAE
          adc    XH, ZH       ; 1A17 1FBF
          ldi    ZL, 0x00     ; 1A18 E0E0
          ldi    ZH, 0x00     ; 1A19 E0F0
          st     X+, ZL       ; 1A1A 93ED
          st     X, ZH        ; 1A1B 93FC
          lds    ZL, 0x061B   ; 1A1C 91E0 061B
          subi   ZL, 0xFF     ; 1A1E 5FEF
          sts    0x061B, ZL   ; 1A1F 93E0 061B
          rjmp   avr19EE      ; 1A21 CFCC
avr1A22:  ldi    ZL, 0x00     ; 1A22 E0E0
          movw   XL YL        ; 1A23 01DE
          subi   XL, 0x91     ; 1A24 59A1
          sbci   XH, 0xFE     ; 1A25 4FBE
          st     X, ZL        ; 1A26 93EC
          ldi    r19, 0x00    ; 1A27 E030
          ldi    r18, 0x00    ; 1A28 E020
          movw   XL YL        ; 1A29 01DE
          subi   XL, 0x8C     ; 1A2A 58AC
          sbci   XH, 0xFE     ; 1A2B 4FBE
          st     X, ZL        ; 1A2C 93EC
          movw   XL YL        ; 1A2D 01DE
          subi   XL, 0x96     ; 1A2E 59A6
          sbci   XH, 0xFE     ; 1A2F 4FBE
          st     X+, ZL       ; 1A30 93ED
          st     X, ZL        ; 1A31 93EC
          movw   XL YL        ; 1A32 01DE
          subi   XL, 0x98     ; 1A33 59A8
          sbci   XH, 0xFE     ; 1A34 4FBE
          st     X+, ZL       ; 1A35 93ED
          st     X, ZL        ; 1A36 93EC
          movw   XL YL        ; 1A37 01DE
          subi   XL, 0x9A     ; 1A38 59AA
          sbci   XH, 0xFE     ; 1A39 4FBE
          st     X+, ZL       ; 1A3A 93ED
          st     X, ZL        ; 1A3B 93EC
          movw   XL YL        ; 1A3C 01DE
          subi   XL, 0x8B     ; 1A3D 58AB
          sbci   XH, 0xFE     ; 1A3E 4FBE
          st     X, ZL        ; 1A3F 93EC
          movw   XL YL        ; 1A40 01DE
          subi   XL, 0x92     ; 1A41 59A2
          sbci   XH, 0xFE     ; 1A42 4FBE
          st     X, ZL        ; 1A43 93EC
avr1A44:  lds    ZL, 0x053F   ; 1A44 91E0 053F
          lds    ZH, 0x0540   ; 1A46 91F0 0540
          sbiw   ZL, 0x00     ; 1A48 9730
           breq  avr1A5A      ; 1A49 F081
          lds    ZL, 0x063D   ; 1A4A 91E0 063D
          cpi    ZL, 0x00     ; 1A4C 30E0
           breq  avr1A5A      ; 1A4D F061
          movw   XL YL        ; 1A4E 01DE
          subi   XL, 0x94     ; 1A4F 59A4
          sbci   XH, 0xFE     ; 1A50 4FBE
          ld     r0, X+       ; 1A51 900D
          ld     XH, X        ; 1A52 91BC
          mov    XL, r0       ; 1A53 2DA0
          cpi    XL, 0x91     ; 1A54 39A1
          ldi    ZL, 0x00     ; 1A55 E0E0
          cpc    XH, ZL       ; 1A56 07BE
           brlo  avr1A5A      ; 1A57 F010
          cpi    r19, 0x00    ; 1A58 3030
           breq  avr1A5B      ; 1A59 F009
avr1A5A:  rjmp   avr1B27      ; 1A5A C0CC
avr1A5B:  lds    XL, 0x0652   ; 1A5B 91A0 0652
          cpi    XL, 0x09     ; 1A5D 30A9
           brge  avr1A60      ; 1A5E F40C
          rjmp   avr1AAC      ; 1A5F C04C
avr1A60:  cpi    XL, 0x09     ; 1A60 30A9
           breq  avr1A64      ; 1A61 F011
          cpi    XL, 0x0A     ; 1A62 30AA
           brne  avr1A7A      ; 1A63 F4B1
avr1A64:  movw   ZL r10       ; 1A64 01F5
          sub    ZL, r2       ; 1A65 19E2
          sbc    ZH, r3       ; 1A66 09F3
          clr    r22          ; 1A67 2766
          clr    r23          ; 1A68 2777
          call   avr25F8      ; 1A69 940E 25F8
          movw   XL ZL        ; 1A6B 01DF
          movw   r24 r22      ; 1A6C 01CB
          call   avr24C7      ; 1A6D 940E 24C7
          ldi    XL, 0x00     ; 1A6F E0A0
          ldi    XH, 0x00     ; 1A70 E0B0
          ldi    r24, 0x70    ; 1A71 E780
          ldi    r25, 0x41    ; 1A72 E491
          call   avr2682      ; 1A73 940E 2682
          ldi    XL, 0x27     ; 1A75 E2A7
          ldi    XH, 0x06     ; 1A76 E0B6
          call   avr25BF      ; 1A77 940E 25BF
          st     X, ZL        ; 1A79 93EC
avr1A7A:  ldi    ZL, 0x42     ; 1A7A E4E2
          sts    0x00B0, ZL   ; 1A7B 93E0 00B0
          ldi    ZL, 0x05     ; 1A7D E0E5
          sts    0x00B1, ZL   ; 1A7E 93E0 00B1
          lds    XL, 0x0652   ; 1A80 91A0 0652
          cpi    XL, 0x09     ; 1A82 30A9
           brne  avr1A8E      ; 1A83 F451
          lds    XL, 0x0627   ; 1A84 91A0 0627
          cpi    XL, 0x9B     ; 1A86 39AB
           brsh  avr1A8C      ; 1A87 F420
          lds    ZL, 0x0627   ; 1A88 91E0 0627
          subi   ZL, 0x9C     ; 1A8A 59EC
          rjmp   avr1A8D      ; 1A8B C001
avr1A8C:  ldi    ZL, 0xFF     ; 1A8C EFEF
avr1A8D:  rjmp   avr1AA9      ; 1A8D C01B
avr1A8E:  lds    XL, 0x0652   ; 1A8E 91A0 0652
          cpi    XL, 0x0A     ; 1A90 30AA
           brne  avr1A9B      ; 1A91 F449
          lds    XL, 0x0627   ; 1A92 91A0 0627
          cpi    XL, 0x9B     ; 1A94 39AB
           brsh  avr1A99      ; 1A95 F418
          ldi    ZL, 0xFF     ; 1A96 EFEF
          sub    ZL, XL       ; 1A97 1BEA
          rjmp   avr1A9A      ; 1A98 C001
avr1A99:  ldi    ZL, 0x64     ; 1A99 E6E4
avr1A9A:  rjmp   avr1AA9      ; 1A9A C00E
avr1A9B:  lds    XL, 0x0652   ; 1A9B 91A0 0652
          cpi    XL, 0x0B     ; 1A9D 30AB
           brne  avr1AAB      ; 1A9E F461
          movw   ZL YL        ; 1A9F 01FE
          subi   ZL, 0x92     ; 1AA0 59E2
          sbci   ZH, 0xFE     ; 1AA1 4FFE
          ld     ZL, Z        ; 1AA2 81E0
          cpi    ZL, 0x00     ; 1AA3 30E0
           breq  avr1AA8      ; 1AA4 F019
          lsl    ZL           ; 1AA5 0FEE
          subi   ZL, 0xC7     ; 1AA6 5CE7
          rjmp   avr1AA9      ; 1AA7 C001
avr1AA8:  ldi    ZL, 0x39     ; 1AA8 E3E9
avr1AA9:  sts    0x00B3, ZL   ; 1AA9 93E0 00B3
avr1AAB:  rjmp   avr1B26      ; 1AAB C07A
avr1AAC:  lds    XL, 0x053F   ; 1AAC 91A0 053F
          lds    XH, 0x0540   ; 1AAE 91B0 0540
          sbiw   XL, 0x11     ; 1AB0 9751
           brsh  avr1AB8      ; 1AB1 F430
          lds    ZL, 0x053F   ; 1AB2 91E0 053F
          lds    ZH, 0x0540   ; 1AB4 91F0 0540
          sbiw   ZL, 0x01     ; 1AB6 9731
          rjmp   avr1AB9      ; 1AB7 C001
avr1AB8:  ldi    ZL, 0x0F     ; 1AB8 E0EF
avr1AB9:  sts    0x0627, ZL   ; 1AB9 93E0 0627
          lds    ZL, 0x0621   ; 1ABB 91E0 0621
          lds    XL, 0x0627   ; 1ABD 91A0 0627
          add    ZL, XL       ; 1ABF 0FEA
          sts    0x0627, ZL   ; 1AC0 93E0 0627
          lds    XL, 0x0627   ; 1AC2 91A0 0627
          cpi    XL, 0x2E     ; 1AC4 32AE
           brsh  avr1AC7      ; 1AC5 F408
          rjmp   avr1AC8      ; 1AC6 C001
avr1AC7:  ldi    ZL, 0x2D     ; 1AC7 E2ED
avr1AC8:  sts    0x00B3, ZL   ; 1AC8 93E0 00B3
          ldi    ZL, 0x83     ; 1ACA E8E3
          sts    0x00B0, ZL   ; 1ACB 93E0 00B0
          lds    ZL, 0x0652   ; 1ACD 91E0 0652
          cpi    ZL, 0x08     ; 1ACF 30E8
           brne  avr1AE7      ; 1AD0 F4B1
          lds    XL, 0x053F   ; 1AD1 91A0 053F
          lds    XH, 0x0540   ; 1AD3 91B0 0540
          cpi    XL, 0x51     ; 1AD5 35A1
          ldi    ZL, 0x00     ; 1AD6 E0E0
          cpc    XH, ZL       ; 1AD7 07BE
           brlo  avr1ADB      ; 1AD8 F010
          ldi    ZL, 0x06     ; 1AD9 E0E6
          rjmp   avr1AE4      ; 1ADA C009
avr1ADB:  lds    XL, 0x053F   ; 1ADB 91A0 053F
          lds    XH, 0x0540   ; 1ADD 91B0 0540
          sbiw   XL, 0x11     ; 1ADF 9751
           brlo  avr1AE3      ; 1AE0 F010
          ldi    ZL, 0x05     ; 1AE1 E0E5
          rjmp   avr1AE4      ; 1AE2 C001
avr1AE3:  ldi    ZL, 0x04     ; 1AE3 E0E4
avr1AE4:  sts    0x00B1, ZL   ; 1AE4 93E0 00B1
          rjmp   avr1B26      ; 1AE6 C03F
avr1AE7:  cpi    ZL, 0x01     ; 1AE7 30E1
           breq  avr1B23      ; 1AE8 F1D1
          cpi    ZL, 0x02     ; 1AE9 30E2
           brne  avr1AED      ; 1AEA F411
          ldi    ZL, 0x05     ; 1AEB E0E5
          rjmp   avr1B24      ; 1AEC C037
avr1AED:  cpi    ZL, 0x03     ; 1AED 30E3
           brne  avr1AF1      ; 1AEE F411
          ldi    ZL, 0x06     ; 1AEF E0E6
          rjmp   avr1B24      ; 1AF0 C033
avr1AF1:  cpi    ZL, 0x04     ; 1AF1 30E4
           brne  avr1AFD      ; 1AF2 F451
          lds    XL, 0x00B1   ; 1AF3 91A0 00B1
          cpi    XL, 0x04     ; 1AF5 30A4
           brne  avr1AF9      ; 1AF6 F411
          ldi    ZL, 0x05     ; 1AF7 E0E5
          rjmp   avr1AFA      ; 1AF8 C001
avr1AF9:  ldi    ZL, 0x04     ; 1AF9 E0E4
avr1AFA:  sts    0x00B1, ZL   ; 1AFA 93E0 00B1
          rjmp   avr1B26      ; 1AFC C029
avr1AFD:  cpi    ZL, 0x05     ; 1AFD 30E5
           brne  avr1B09      ; 1AFE F451
          lds    XL, 0x00B1   ; 1AFF 91A0 00B1
          cpi    XL, 0x05     ; 1B01 30A5
           brne  avr1B05      ; 1B02 F411
          ldi    ZL, 0x06     ; 1B03 E0E6
          rjmp   avr1B06      ; 1B04 C001
avr1B05:  ldi    ZL, 0x05     ; 1B05 E0E5
avr1B06:  sts    0x00B1, ZL   ; 1B06 93E0 00B1
          rjmp   avr1B26      ; 1B08 C01D
avr1B09:  cpi    ZL, 0x06     ; 1B09 30E6
           brne  avr1B15      ; 1B0A F451
          lds    XL, 0x00B1   ; 1B0B 91A0 00B1
          cpi    XL, 0x04     ; 1B0D 30A4
           brne  avr1B11      ; 1B0E F411
          ldi    ZL, 0x06     ; 1B0F E0E6
          rjmp   avr1B12      ; 1B10 C001
avr1B11:  ldi    ZL, 0x04     ; 1B11 E0E4
avr1B12:  sts    0x00B1, ZL   ; 1B12 93E0 00B1
          rjmp   avr1B26      ; 1B14 C011
avr1B15:  cpi    ZL, 0x07     ; 1B15 30E7
           brne  avr1B26      ; 1B16 F479
          lds    XL, 0x00B1   ; 1B17 91A0 00B1
          cpi    XL, 0x04     ; 1B19 30A4
           brne  avr1B1D      ; 1B1A F411
          ldi    ZL, 0x05     ; 1B1B E0E5
          rjmp   avr1B24      ; 1B1C C007
avr1B1D:  lds    XL, 0x00B1   ; 1B1D 91A0 00B1
          cpi    XL, 0x05     ; 1B1F 30A5
           brne  avr1B23      ; 1B20 F411
          ldi    ZL, 0x06     ; 1B21 E0E6
          rjmp   avr1B24      ; 1B22 C001
avr1B23:  ldi    ZL, 0x04     ; 1B23 E0E4
avr1B24:  sts    0x00B1, ZL   ; 1B24 93E0 00B1
avr1B26:  rjmp   avr1B2C      ; 1B26 C005
avr1B27:  ldi    ZL, 0x00     ; 1B27 E0E0
          sts    0x00B0, ZL   ; 1B28 93E0 00B0
          sts    0x00B1, ZL   ; 1B2A 93E0 00B1
avr1B2C:  ldi    ZL, 0x00     ; 1B2C E0E0
          st     -Y, ZL       ; 1B2D 93EA
          ldi    XL, 0x01     ; 1B2E E0A1
          call   avr229C      ; 1B2F 940E 229C
          lds    ZL, 0x053F   ; 1B31 91E0 053F
          lds    ZH, 0x0540   ; 1B33 91F0 0540
          sbiw   ZL, 0x00     ; 1B35 9730
           brne  avr1B38      ; 1B36 F409
          rjmp   avr1C53      ; 1B37 C11B
avr1B38:  lds    ZL, 0x063D   ; 1B38 91E0 063D
          cpi    ZL, 0x00     ; 1B3A 30E0
           brne  avr1B40      ; 1B3B F421
          lds    ZL, 0x063C   ; 1B3C 91E0 063C
          cpi    ZL, 0x00     ; 1B3E 30E0
           brne  avr1B41      ; 1B3F F409
avr1B40:  rjmp   avr1B68      ; 1B40 C027
avr1B41:  cpi    r19, 0x00    ; 1B41 3030
           brne  avr1B61      ; 1B42 F4F1
          movw   XL YL        ; 1B43 01DE
          subi   XL, 0x8D     ; 1B44 58AD
          sbci   XH, 0xFE     ; 1B45 4FBE
          ld     ZL, X        ; 1B46 91EC
          subi   ZL, 0xFF     ; 1B47 5FEF
          st     X, ZL        ; 1B48 93EC
          mov    r22, ZL      ; 1B49 2F6E
          movw   XL r4        ; 1B4A 01D2
          ldi    ZL, 0x96     ; 1B4B E9E6
          ldi    ZH, 0x00     ; 1B4C E0F0
          call   avr2772      ; 1B4D 940E 2772
          mov    XL, r22      ; 1B4F 2FA6
          ldi    XH, 0x00     ; 1B50 E0B0
          cp     XL, ZL       ; 1B51 17AE
          cpc    XH, ZH       ; 1B52 07BF
           brlo  avr1B60      ; 1B53 F060
          in     ZL, ?0x27?   ; 1B54 B5E7
          cpi    ZL, 0x7F     ; 1B55 37EF
           breq  avr1B59      ; 1B56 F011
          ldi    ZL, 0x7F     ; 1B57 E7EF
          rjmp   avr1B5A      ; 1B58 C001
avr1B59:  ldi    ZL, 0xA9     ; 1B59 EAE9
avr1B5A:  out    ?0x27?, ZL   ; 1B5A BDE7
          ldi    ZL, 0x00     ; 1B5B E0E0
          movw   XL YL        ; 1B5C 01DE
          subi   XL, 0x8D     ; 1B5D 58AD
          sbci   XH, 0xFE     ; 1B5E 4FBE
          st     X, ZL        ; 1B5F 93EC
avr1B60:  rjmp   avr1B68      ; 1B60 C007
avr1B61:  lds    ZL, 0x063C   ; 1B61 91E0 063C
          ldi    XL, 0x0E     ; 1B63 E0AE
          muls   ZL, XL       ; 1B64 02EA
          movw   ZL r0        ; 1B65 01F0
          subi   ZL, 0x8E     ; 1B66 58EE
          out    ?0x27?, ZL   ; 1B67 BDE7
avr1B68:  movw   ZL r10       ; 1B68 01F5
          sub    ZL, r2       ; 1B69 19E2
          sbc    ZH, r3       ; 1B6A 09F3
          sts    0x0537, ZL   ; 1B6B 93E0 0537
          sts    0x0538, ZH   ; 1B6D 93F0 0538
          mov    ZL, r17      ; 1B6F 2FE1
          lds    XL, 0x0537   ; 1B70 91A0 0537
          lds    XH, 0x0538   ; 1B72 91B0 0538
          ldi    ZH, 0x00     ; 1B74 E0F0
          sub    XL, ZL       ; 1B75 1BAE
          sbc    XH, ZH       ; 1B76 0BBF
          movw   ZL XL        ; 1B77 01FD
          lsr    ZH           ; 1B78 95F6
          ror    ZL           ; 1B79 95E7
          adiw   ZL, 0x03     ; 1B7A 9633
          clr    r22          ; 1B7B 2766
          clr    r23          ; 1B7C 2777
          call   avr25F8      ; 1B7D 940E 25F8
          movw   XL ZL        ; 1B7F 01DF
          movw   r24 r22      ; 1B80 01CB
          call   avr24C7      ; 1B81 940E 24C7
          ldi    XL, 0x27     ; 1B83 E2A7
          ldi    XH, 0x06     ; 1B84 E0B6
          call   avr25BF      ; 1B85 940E 25BF
          st     X, ZL        ; 1B87 93EC
          ldi    ZL, 0x01     ; 1B88 E0E1
          sts    0x061B, ZL   ; 1B89 93E0 061B
avr1B8B:  lds    ZL, 0x0627   ; 1B8B 91E0 0627
          lds    XL, 0x061B   ; 1B8D 91A0 061B
          cp     ZL, XL       ; 1B8F 17EA
           brlo  avr1B93      ; 1B90 F010
          cpi    XL, 0x08     ; 1B91 30A8
           brlo  avr1B94      ; 1B92 F008
avr1B93:  rjmp   avr1B9E      ; 1B93 C00A
avr1B94:  lds    XL, 0x061B   ; 1B94 91A0 061B
          call   avr22C1      ; 1B96 940E 22C1
          lds    ZL, 0x061B   ; 1B98 91E0 061B
          subi   ZL, 0xFF     ; 1B9A 5FEF
          sts    0x061B, ZL   ; 1B9B 93E0 061B
          rjmp   avr1B8B      ; 1B9D CFED
avr1B9E:  lds    XL, 0x0627   ; 1B9E 91A0 0627
          cpi    XL, 0x08     ; 1BA0 30A8
           brlo  avr1BA6      ; 1BA1 F020
          ldi    XL, 0x31     ; 1BA2 E3A1
          ldi    XH, 0x04     ; 1BA3 E0B4
          call   avr22E1      ; 1BA4 940E 22E1
avr1BA6:  lds    XL, 0x061B   ; 1BA6 91A0 061B
          ldi    ZL, 0x09     ; 1BA8 E0E9
          sub    ZL, XL       ; 1BA9 1BEA
          sts    0x061B, ZL   ; 1BAA 93E0 061B
avr1BAC:  lds    ZL, 0x061B   ; 1BAC 91E0 061B
          subi   ZL, 0x01     ; 1BAE 50E1
          sts    0x061B, ZL   ; 1BAF 93E0 061B
          subi   ZL, 0xFF     ; 1BB1 5FEF
           breq  avr1BB8      ; 1BB2 F029
          ldi    XL, 0x33     ; 1BB3 E3A3
          ldi    XH, 0x04     ; 1BB4 E0B4
          call   avr22E1      ; 1BB5 940E 22E1
          rjmp   avr1BAC      ; 1BB7 CFF4
avr1BB8:  lds    XL, 0x0537   ; 1BB8 91A0 0537
          lds    XH, 0x0538   ; 1BBA 91B0 0538
          ldi    ZL, 0x03     ; 1BBC E0E3
          ldi    ZH, 0x00     ; 1BBD E0F0
          call   avr2772      ; 1BBE 940E 2772
          sts    0x0537, ZL   ; 1BC0 93E0 0537
          sts    0x0538, ZH   ; 1BC2 93F0 0538
          lds    XL, 0x0537   ; 1BC4 91A0 0537
          lds    XH, 0x0538   ; 1BC6 91B0 0538
          cpi    XL, 0xE8     ; 1BC8 3EA8
          ldi    ZL, 0x03     ; 1BC9 E0E3
          cpc    XH, ZL       ; 1BCA 07BE
           brlo  avr1BD2      ; 1BCB F030
          ldi    ZL, 0xE7     ; 1BCC EEE7
          ldi    ZH, 0x03     ; 1BCD E0F3
          sts    0x0537, ZL   ; 1BCE 93E0 0537
          sts    0x0538, ZH   ; 1BD0 93F0 0538
avr1BD2:  mov    ZL, r20      ; 1BD2 2FE4
          ldi    ZH, 0x00     ; 1BD3 E0F0
          movw   XL YL        ; 1BD4 01DE
          adiw   XL, 0x34     ; 1BD5 96D4
          lsl    ZL           ; 1BD6 0FEE
          rol    ZH           ; 1BD7 1FFF
          add    ZL, XL       ; 1BD8 0FEA
          adc    ZH, XH       ; 1BD9 1FFB
          lds    XL, 0x0537   ; 1BDA 91A0 0537
          lds    XH, 0x0538   ; 1BDC 91B0 0538
          st     Z, XL        ; 1BDE 83A0
          std    Z+1, XH      ; 1BDF 83B1
          ldi    ZL, 0x00     ; 1BE0 E0E0
          sts    0x0537, ZL   ; 1BE1 93E0 0537
          sts    0x0538, ZL   ; 1BE3 93E0 0538
          sts    0x061B, ZL   ; 1BE5 93E0 061B
avr1BE7:  lds    XL, 0x061B   ; 1BE7 91A0 061B
          cpi    XL, 0x03     ; 1BE9 30A3
           brsh  avr1C0C      ; 1BEA F508
          lds    ZL, 0x061B   ; 1BEB 91E0 061B
          ldi    ZH, 0x00     ; 1BED E0F0
          movw   XL YL        ; 1BEE 01DE
          adiw   XL, 0x34     ; 1BEF 96D4
          lsl    ZL           ; 1BF0 0FEE
          rol    ZH           ; 1BF1 1FFF
          add    XL, ZL       ; 1BF2 0FAE
          adc    XH, ZH       ; 1BF3 1FBF
          ld     r12, X+      ; 1BF4 90CD
          ld     r13, X       ; 1BF5 90DC
          mov    r0, r12      ; 1BF6 2C0C
          or     r0, r13      ; 1BF7 280D
           breq  avr1C05      ; 1BF8 F061
          movw   ZL r12       ; 1BF9 01F6
          lds    XL, 0x0537   ; 1BFA 91A0 0537
          lds    XH, 0x0538   ; 1BFC 91B0 0538
          add    ZL, XL       ; 1BFE 0FEA
          adc    ZH, XH       ; 1BFF 1FFB
          sts    0x0537, ZL   ; 1C00 93E0 0537
          sts    0x0538, ZH   ; 1C02 93F0 0538
          rjmp   avr1C06      ; 1C04 C001
avr1C05:  rjmp   avr1C0C      ; 1C05 C006
avr1C06:  lds    ZL, 0x061B   ; 1C06 91E0 061B
          subi   ZL, 0xFF     ; 1C08 5FEF
          sts    0x061B, ZL   ; 1C09 93E0 061B
          rjmp   avr1BE7      ; 1C0B CFDB
avr1C0C:  lds    ZL, 0x061B   ; 1C0C 91E0 061B
          lds    XL, 0x0537   ; 1C0E 91A0 0537
          lds    XH, 0x0538   ; 1C10 91B0 0538
          ldi    ZH, 0x00     ; 1C12 E0F0
          call   avr2772      ; 1C13 940E 2772
          sts    0x0537, ZL   ; 1C15 93E0 0537
          sts    0x0538, ZH   ; 1C17 93F0 0538
          ldi    ZL, 0x41     ; 1C19 E4E1
          ldi    ZH, 0x06     ; 1C1A E0F6
          st     -Y, ZH       ; 1C1B 93FA
          st     -Y, ZL       ; 1C1C 93EA
          ldi    ZL, 0xA1     ; 1C1D EAE1
          ldi    ZH, 0x02     ; 1C1E E0F2
          st     -Y, ZH       ; 1C1F 93FA
          st     -Y, ZL       ; 1C20 93EA
          lds    ZL, 0x0537   ; 1C21 91E0 0537
          lds    ZH, 0x0538   ; 1C23 91F0 0538
          clr    r22          ; 1C25 2766
          clr    r23          ; 1C26 2777
          call   avr27B5      ; 1C27 940E 27B5
          ldi    r24, 0x04    ; 1C29 E084
          call   avr248B      ; 1C2A 940E 248B
          adiw   YL, 0x08     ; 1C2C 9628
          ldi    ZL, 0x08     ; 1C2D E0E8
          st     -Y, ZL       ; 1C2E 93EA
          ldi    XL, 0x01     ; 1C2F E0A1
          call   avr229C      ; 1C30 940E 229C
          ldi    XL, 0x41     ; 1C32 E4A1
          ldi    XH, 0x06     ; 1C33 E0B6
          call   avr22E1      ; 1C34 940E 22E1
          lds    XL, 0x0537   ; 1C36 91A0 0537
          lds    XH, 0x0538   ; 1C38 91B0 0538
          sbiw   XL, 0x0A     ; 1C3A 971A
           brsh  avr1C3F      ; 1C3B F418
          ldi    XL, 0x35     ; 1C3C E3A5
          ldi    XH, 0x04     ; 1C3D E0B4
          rjmp   avr1C49      ; 1C3E C00A
avr1C3F:  lds    XL, 0x0537   ; 1C3F 91A0 0537
          lds    XH, 0x0538   ; 1C41 91B0 0538
          cpi    XL, 0x64     ; 1C43 36A4
          ldi    ZL, 0x00     ; 1C44 E0E0
          cpc    XH, ZL       ; 1C45 07BE
           brsh  avr1C4B      ; 1C46 F420
          ldi    XL, 0x38     ; 1C47 E3A8
          ldi    XH, 0x04     ; 1C48 E0B4
avr1C49:  call   avr22E1      ; 1C49 940E 22E1
avr1C4B:  cpi    r20, 0x02    ; 1C4B 3042
           brsh  avr1C50      ; 1C4C F418
          mov    ZL, r20      ; 1C4D 2FE4
          subi   ZL, 0xFF     ; 1C4E 5FEF
          rjmp   avr1C51      ; 1C4F C001
avr1C50:  ldi    ZL, 0x00     ; 1C50 E0E0
avr1C51:  mov    r20, ZL      ; 1C51 2F4E
          rjmp   avr1D27      ; 1C52 C0D4
avr1C53:  lds    ZL, 0x063D   ; 1C53 91E0 063D
          cpi    ZL, 0x00     ; 1C55 30E0
           brne  avr1C5B      ; 1C56 F421
          lds    ZL, 0x063C   ; 1C57 91E0 063C
          cpi    ZL, 0x00     ; 1C59 30E0
           brne  avr1C5C      ; 1C5A F409
avr1C5B:  rjmp   avr1C63      ; 1C5B C007
avr1C5C:  lds    ZL, 0x063C   ; 1C5C 91E0 063C
          ldi    XL, 0x0E     ; 1C5E E0AE
          muls   ZL, XL       ; 1C5F 02EA
          movw   ZL r0        ; 1C60 01F0
          subi   ZL, 0x8E     ; 1C61 58EE
          out    ?0x27?, ZL   ; 1C62 BDE7
avr1C63:  ldi    ZL, 0x00     ; 1C63 E0E0
          std    Y+52, ZL     ; 1C64 ABEC
          std    Y+53, ZL     ; 1C65 ABED
          std    Y+54, ZL     ; 1C66 ABEE
          std    Y+55, ZL     ; 1C67 ABEF
          std    Y+56, ZL     ; 1C68 AFE8
          std    Y+57, ZL     ; 1C69 AFE9
          ldi    r20, 0x00    ; 1C6A E040
          movw   XL YL        ; 1C6B 01DE
          subi   XL, 0x8D     ; 1C6C 58AD
          sbci   XH, 0xFE     ; 1C6D 4FBE
          st     X, ZL        ; 1C6E 93EC
          mov    ZL, r16      ; 1C6F 2FE0
          ldi    ZH, 0x00     ; 1C70 E0F0
          add    ZL, r10      ; 1C71 0DEA
          adc    ZH, r11      ; 1C72 1DFB
          cp     r2, ZL       ; 1C73 162E
          cpc    r3, ZH       ; 1C74 063F
           brsh  avr1C8F      ; 1C75 F4C8
          ldi    XL, 0x3A     ; 1C76 E3AA
          ldi    XH, 0x04     ; 1C77 E0B4
          call   avr22E1      ; 1C78 940E 22E1
          movw   XL YL        ; 1C7A 01DE
          subi   XL, 0x94     ; 1C7B 59A4
          sbci   XH, 0xFE     ; 1C7C 4FBE
          ld     r0, X+       ; 1C7D 900D
          ld     XH, X        ; 1C7E 91BC
          mov    XL, r0       ; 1C7F 2DA0
          cpi    XL, 0x91     ; 1C80 39A1
          ldi    ZL, 0x00     ; 1C81 E0E0
          cpc    XH, ZL       ; 1C82 07BE
           brlo  avr1C89      ; 1C83 F028
          ldi    ZL, 0x00     ; 1C84 E0E0
          sts    0x0619, ZL   ; 1C85 93E0 0619
          sts    0x061A, ZL   ; 1C87 93E0 061A
avr1C89:  ldi    ZL, 0x00     ; 1C89 E0E0
          movw   XL YL        ; 1C8A 01DE
          subi   XL, 0x8E     ; 1C8B 58AE
          sbci   XH, 0xFE     ; 1C8C 4FBE
          st     X, ZL        ; 1C8D 93EC
          rjmp   avr1D1F      ; 1C8E C090
avr1C8F:  mov    ZL, r17      ; 1C8F 2FE1
          ldi    ZH, 0x00     ; 1C90 E0F0
          add    ZL, r10      ; 1C91 0DEA
          adc    ZH, r11      ; 1C92 1DFB
          cp     r2, ZL       ; 1C93 162E
          cpc    r3, ZH       ; 1C94 063F
           brsh  avr1C97      ; 1C95 F408
          rjmp   avr1D14      ; 1C96 C07D
avr1C97:  ldi    XL, 0x19     ; 1C97 E1A9
          ldi    XH, 0x06     ; 1C98 E0B6
          ld     ZL, X+       ; 1C99 91ED
          ld     ZH, X+       ; 1C9A 91FD
          adiw   ZL, 0x01     ; 1C9B 9631
          st     -X, ZH       ; 1C9C 93FE
          st     -X, ZL       ; 1C9D 93EE
          movw   XL YL        ; 1C9E 01DE
          subi   XL, 0x8E     ; 1C9F 58AE
          sbci   XH, 0xFE     ; 1CA0 4FBE
          ld     XL, X        ; 1CA1 91AC
          cpi    XL, 0x1E     ; 1CA2 31AE
           brsh  avr1CAA      ; 1CA3 F430
          movw   ZL YL        ; 1CA4 01FE
          subi   ZL, 0x8E     ; 1CA5 58EE
          sbci   ZH, 0xFE     ; 1CA6 4FFE
          ld     ZL, Z        ; 1CA7 81E0
          subi   ZL, 0xFF     ; 1CA8 5FEF
          rjmp   avr1CAB      ; 1CA9 C001
avr1CAA:  ldi    ZL, 0x1E     ; 1CAA E1EE
avr1CAB:  movw   XL YL        ; 1CAB 01DE
          subi   XL, 0x8E     ; 1CAC 58AE
          sbci   XH, 0xFE     ; 1CAD 4FBE
          st     X, ZL        ; 1CAE 93EC
          lds    ZL, 0x062B   ; 1CAF 91E0 062B
          subi   ZL, 0xFE     ; 1CB1 5FEE
          movw   XL YL        ; 1CB2 01DE
          subi   XL, 0x8E     ; 1CB3 58AE
          sbci   XH, 0xFE     ; 1CB4 4FBE
          ld     XL, X        ; 1CB5 91AC
          cp     ZL, XL       ; 1CB6 17EA
           brlo  avr1CB9      ; 1CB7 F008
          rjmp   avr1D0B      ; 1CB8 C052
avr1CB9:  movw   XL r2        ; 1CB9 01D1
          sub    XL, r10      ; 1CBA 19AA
          sbc    XH, r11      ; 1CBB 09BB
          ldi    ZL, 0x03     ; 1CBC E0E3
          ldi    ZH, 0x00     ; 1CBD E0F0
          call   avr2772      ; 1CBE 940E 2772
          sts    0x0547, ZL   ; 1CC0 93E0 0547
          sts    0x0548, ZH   ; 1CC2 93F0 0548
          lds    XL, 0x0547   ; 1CC4 91A0 0547
          lds    XH, 0x0548   ; 1CC6 91B0 0548
          cpi    XL, 0xE8     ; 1CC8 3EA8
          ldi    ZL, 0x03     ; 1CC9 E0E3
          cpc    XH, ZL       ; 1CCA 07BE
           brlo  avr1CD2      ; 1CCB F030
          ldi    ZL, 0xE7     ; 1CCC EEE7
          ldi    ZH, 0x03     ; 1CCD E0F3
          sts    0x0547, ZL   ; 1CCE 93E0 0547
          sts    0x0548, ZH   ; 1CD0 93F0 0548
avr1CD2:  ldi    ZL, 0x41     ; 1CD2 E4E1
          ldi    ZH, 0x06     ; 1CD3 E0F6
          st     -Y, ZH       ; 1CD4 93FA
          st     -Y, ZL       ; 1CD5 93EA
          ldi    ZL, 0xCD     ; 1CD6 ECED
          ldi    ZH, 0x04     ; 1CD7 E0F4
          st     -Y, ZH       ; 1CD8 93FA
          st     -Y, ZL       ; 1CD9 93EA
          lds    ZL, 0x0547   ; 1CDA 91E0 0547
          lds    ZH, 0x0548   ; 1CDC 91F0 0548
          clr    r22          ; 1CDE 2766
          clr    r23          ; 1CDF 2777
          call   avr27B5      ; 1CE0 940E 27B5
          ldi    r24, 0x04    ; 1CE2 E084
          call   avr248B      ; 1CE3 940E 248B
          adiw   YL, 0x08     ; 1CE5 9628
          ldi    XL, 0x41     ; 1CE6 E4A1
          ldi    XH, 0x06     ; 1CE7 E0B6
          call   avr22E1      ; 1CE8 940E 22E1
          lds    XL, 0x0547   ; 1CEA 91A0 0547
          lds    XH, 0x0548   ; 1CEC 91B0 0548
          sbiw   XL, 0x0A     ; 1CEE 971A
           brsh  avr1CF3      ; 1CEF F418
          ldi    XL, 0x46     ; 1CF0 E4A6
          ldi    XH, 0x04     ; 1CF1 E0B4
          rjmp   avr1CFD      ; 1CF2 C00A
avr1CF3:  lds    XL, 0x0547   ; 1CF3 91A0 0547
          lds    XH, 0x0548   ; 1CF5 91B0 0548
          cpi    XL, 0x64     ; 1CF7 36A4
          ldi    ZL, 0x00     ; 1CF8 E0E0
          cpc    XH, ZL       ; 1CF9 07BE
           brsh  avr1CFF      ; 1CFA F420
          ldi    XL, 0x49     ; 1CFB E4A9
          ldi    XH, 0x04     ; 1CFC E0B4
avr1CFD:  call   avr22E1      ; 1CFD 940E 22E1
avr1CFF:  lds    ZL, 0x0654   ; 1CFF 91E0 0654
          cpi    ZL, 0x00     ; 1D01 30E0
           brne  avr1D0A      ; 1D02 F439
          ldi    XL, 0x19     ; 1D03 E1A9
          ldi    XH, 0x06     ; 1D04 E0B6
          ld     ZL, X+       ; 1D05 91ED
          ld     ZH, X+       ; 1D06 91FD
          adiw   ZL, 0x01     ; 1D07 9631
          st     -X, ZH       ; 1D08 93FE
          st     -X, ZL       ; 1D09 93EE
avr1D0A:  rjmp   avr1D13      ; 1D0A C008
avr1D0B:  ldi    XL, 0x4B     ; 1D0B E4AB
          ldi    XH, 0x04     ; 1D0C E0B4
          call   avr22E1      ; 1D0D 940E 22E1
          ldi    r24, 0xF4    ; 1D0F EF84
          ldi    r25, 0x01    ; 1D10 E091
avr1D11:  sbiw   r24, 0x01    ; 1D11 9701
           brne  avr1D11      ; 1D12 F7F1
avr1D13:  rjmp   avr1D23      ; 1D13 C00F
avr1D14:  ldi    XL, 0x57     ; 1D14 E5A7
          ldi    XH, 0x04     ; 1D15 E0B4
          call   avr22E1      ; 1D16 940E 22E1
          ldi    XL, 0x19     ; 1D18 E1A9
          ldi    XH, 0x06     ; 1D19 E0B6
          ld     ZL, X+       ; 1D1A 91ED
          ld     ZH, X+       ; 1D1B 91FD
          adiw   ZL, 0x01     ; 1D1C 9631
          st     -X, ZH       ; 1D1D 93FE
          st     -X, ZL       ; 1D1E 93EE
avr1D1F:  ldi    r24, 0xF4    ; 1D1F EF84
          ldi    r25, 0x01    ; 1D20 E091
avr1D21:  sbiw   r24, 0x01    ; 1D21 9701
           brne  avr1D21      ; 1D22 F7F1
avr1D23:  ldi    r24, 0xE8    ; 1D23 EE88
          ldi    r25, 0x03    ; 1D24 E093
avr1D25:  sbiw   r24, 0x01    ; 1D25 9701
           brne  avr1D25      ; 1D26 F7F1
avr1D27:  lds    ZL, 0x0622   ; 1D27 91E0 0622
          cpi    ZL, 0x00     ; 1D29 30E0
           brne  avr1D2C      ; 1D2A F409
          rjmp   avr1E1A      ; 1D2B C0EE
avr1D2C:  lds    XL, 0x0622   ; 1D2C 91A0 0622
          cpi    XL, 0x01     ; 1D2E 30A1
           brne  avr1D66      ; 1D2F F5B1
          ldi    ZL, 0x02     ; 1D30 E0E2
          st     -Y, ZL       ; 1D31 93EA
          ldi    XL, 0x00     ; 1D32 E0A0
          call   avr229C      ; 1D33 940E 229C
          ldi    ZL, 0x41     ; 1D35 E4E1
          ldi    ZH, 0x06     ; 1D36 E0F6
          st     -Y, ZH       ; 1D37 93FA
          st     -Y, ZL       ; 1D38 93EA
          ldi    ZL, 0xA1     ; 1D39 EAE1
          ldi    ZH, 0x02     ; 1D3A E0F2
          st     -Y, ZH       ; 1D3B 93FA
          st     -Y, ZL       ; 1D3C 93EA
          movw   ZL r2        ; 1D3D 01F1
          clr    r22          ; 1D3E 2766
          clr    r23          ; 1D3F 2777
          call   avr27B5      ; 1D40 940E 27B5
          ldi    r24, 0x04    ; 1D42 E084
          call   avr248B      ; 1D43 940E 248B
          adiw   YL, 0x08     ; 1D45 9628
          ldi    XL, 0x41     ; 1D46 E4A1
          ldi    XH, 0x06     ; 1D47 E0B6
          call   avr22E1      ; 1D48 940E 22E1
          ldi    ZL, 0x10     ; 1D4A E1E0
          ldi    ZH, 0x27     ; 1D4B E2F7
          cp     r2, ZL       ; 1D4C 162E
          cpc    r3, ZH       ; 1D4D 063F
           brsh  avr1D53      ; 1D4E F420
          ldi    XL, 0x63     ; 1D4F E6A3
          ldi    XH, 0x04     ; 1D50 E0B4
          call   avr22E1      ; 1D51 940E 22E1
avr1D53:  ldi    ZL, 0xE8     ; 1D53 EEE8
          ldi    ZH, 0x03     ; 1D54 E0F3
          cp     r2, ZL       ; 1D55 162E
          cpc    r3, ZH       ; 1D56 063F
           brsh  avr1D5C      ; 1D57 F420
          ldi    XL, 0x65     ; 1D58 E6A5
          ldi    XH, 0x04     ; 1D59 E0B4
          call   avr22E1      ; 1D5A 940E 22E1
avr1D5C:  ldi    ZL, 0x64     ; 1D5C E6E4
          ldi    ZH, 0x00     ; 1D5D E0F0
          cp     r2, ZL       ; 1D5E 162E
          cpc    r3, ZH       ; 1D5F 063F
           brsh  avr1D65      ; 1D60 F420
          ldi    XL, 0x67     ; 1D61 E6A7
          ldi    XH, 0x04     ; 1D62 E0B4
          call   avr22E1      ; 1D63 940E 22E1
avr1D65:  rjmp   avr1E1A      ; 1D65 C0B4
avr1D66:  movw   XL YL        ; 1D66 01DE
          subi   XL, 0x96     ; 1D67 59A6
          sbci   XH, 0xFE     ; 1D68 4FBE
          ld     r0, X+       ; 1D69 900D
          ld     XH, X        ; 1D6A 91BC
          mov    XL, r0       ; 1D6B 2DA0
          ldd    ZL, Y+50     ; 1D6C A9EA
          ldd    ZH, Y+51     ; 1D6D A9FB
          sub    ZL, XL       ; 1D6E 1BEA
          sbc    ZH, XH       ; 1D6F 0BFB
          movw   XL ZL        ; 1D70 01DF
          ldi    ZL, 0x0D     ; 1D71 E0ED
          ldi    ZH, 0x00     ; 1D72 E0F0
          call   avr2772      ; 1D73 940E 2772
          sts    0x0543, ZL   ; 1D75 93E0 0543
          sts    0x0544, ZH   ; 1D77 93F0 0544
          ldi    ZL, 0x41     ; 1D79 E4E1
          ldi    ZH, 0x06     ; 1D7A E0F6
          st     -Y, ZH       ; 1D7B 93FA
          st     -Y, ZL       ; 1D7C 93EA
          ldi    ZL, 0xA1     ; 1D7D EAE1
          ldi    ZH, 0x02     ; 1D7E E0F2
          st     -Y, ZH       ; 1D7F 93FA
          st     -Y, ZL       ; 1D80 93EA
          lds    ZL, 0x0543   ; 1D81 91E0 0543
          lds    ZH, 0x0544   ; 1D83 91F0 0544
          clr    r22          ; 1D85 2766
          clr    r23          ; 1D86 2777
          call   avr27B5      ; 1D87 940E 27B5
          ldi    r24, 0x04    ; 1D89 E084
          call   avr248B      ; 1D8A 940E 248B
          adiw   YL, 0x08     ; 1D8C 9628
          ldi    ZL, 0x02     ; 1D8D E0E2
          st     -Y, ZL       ; 1D8E 93EA
          ldi    XL, 0x00     ; 1D8F E0A0
          call   avr229C      ; 1D90 940E 229C
          ldi    XL, 0x41     ; 1D92 E4A1
          ldi    XH, 0x06     ; 1D93 E0B6
          call   avr22E1      ; 1D94 940E 22E1
          lds    XL, 0x0543   ; 1D96 91A0 0543
          lds    XH, 0x0544   ; 1D98 91B0 0544
          cpi    XL, 0x64     ; 1D9A 36A4
          ldi    ZL, 0x00     ; 1D9B E0E0
          cpc    XH, ZL       ; 1D9C 07BE
           brsh  avr1DA2      ; 1D9D F420
          ldi    XL, 0x69     ; 1D9E E6A9
          ldi    XH, 0x04     ; 1D9F E0B4
          call   avr22E1      ; 1DA0 940E 22E1
avr1DA2:  movw   XL YL        ; 1DA2 01DE
          subi   XL, 0x98     ; 1DA3 59A8
          sbci   XH, 0xFE     ; 1DA4 4FBE
          ld     r0, X+       ; 1DA5 900D
          ld     XH, X        ; 1DA6 91BC
          mov    XL, r0       ; 1DA7 2DA0
          ldd    ZL, Y+48     ; 1DA8 A9E8
          ldd    ZH, Y+49     ; 1DA9 A9F9
          sub    ZL, XL       ; 1DAA 1BEA
          sbc    ZH, XH       ; 1DAB 0BFB
          movw   XL ZL        ; 1DAC 01DF
          ldi    ZL, 0x0D     ; 1DAD E0ED
          ldi    ZH, 0x00     ; 1DAE E0F0
          call   avr2772      ; 1DAF 940E 2772
          sts    0x0543, ZL   ; 1DB1 93E0 0543
          sts    0x0544, ZH   ; 1DB3 93F0 0544
          ldi    ZL, 0x41     ; 1DB5 E4E1
          ldi    ZH, 0x06     ; 1DB6 E0F6
          st     -Y, ZH       ; 1DB7 93FA
          st     -Y, ZL       ; 1DB8 93EA
          ldi    ZL, 0xA1     ; 1DB9 EAE1
          ldi    ZH, 0x02     ; 1DBA E0F2
          st     -Y, ZH       ; 1DBB 93FA
          st     -Y, ZL       ; 1DBC 93EA
          lds    ZL, 0x0543   ; 1DBD 91E0 0543
          lds    ZH, 0x0544   ; 1DBF 91F0 0544
          clr    r22          ; 1DC1 2766
          clr    r23          ; 1DC2 2777
          call   avr27B5      ; 1DC3 940E 27B5
          ldi    r24, 0x04    ; 1DC5 E084
          call   avr248B      ; 1DC6 940E 248B
          adiw   YL, 0x08     ; 1DC8 9628
          ldi    ZL, 0x07     ; 1DC9 E0E7
          st     -Y, ZL       ; 1DCA 93EA
          ldi    XL, 0x00     ; 1DCB E0A0
          call   avr229C      ; 1DCC 940E 229C
          ldi    XL, 0x41     ; 1DCE E4A1
          ldi    XH, 0x06     ; 1DCF E0B6
          call   avr22E1      ; 1DD0 940E 22E1
          lds    XL, 0x0543   ; 1DD2 91A0 0543
          lds    XH, 0x0544   ; 1DD4 91B0 0544
          cpi    XL, 0x64     ; 1DD6 36A4
          ldi    ZL, 0x00     ; 1DD7 E0E0
          cpc    XH, ZL       ; 1DD8 07BE
           brsh  avr1DDE      ; 1DD9 F420
          ldi    XL, 0x6B     ; 1DDA E6AB
          ldi    XH, 0x04     ; 1DDB E0B4
          call   avr22E1      ; 1DDC 940E 22E1
avr1DDE:  movw   XL YL        ; 1DDE 01DE
          subi   XL, 0x9A     ; 1DDF 59AA
          sbci   XH, 0xFE     ; 1DE0 4FBE
          ld     r0, X+       ; 1DE1 900D
          ld     XH, X        ; 1DE2 91BC
          mov    XL, r0       ; 1DE3 2DA0
          ldd    ZL, Y+46     ; 1DE4 A5EE
          ldd    ZH, Y+47     ; 1DE5 A5FF
          sub    ZL, XL       ; 1DE6 1BEA
          sbc    ZH, XH       ; 1DE7 0BFB
          movw   XL ZL        ; 1DE8 01DF
          ldi    ZL, 0x0D     ; 1DE9 E0ED
          ldi    ZH, 0x00     ; 1DEA E0F0
          call   avr2772      ; 1DEB 940E 2772
          sts    0x0543, ZL   ; 1DED 93E0 0543
          sts    0x0544, ZH   ; 1DEF 93F0 0544
          ldi    ZL, 0x41     ; 1DF1 E4E1
          ldi    ZH, 0x06     ; 1DF2 E0F6
          st     -Y, ZH       ; 1DF3 93FA
          st     -Y, ZL       ; 1DF4 93EA
          ldi    ZL, 0xA1     ; 1DF5 EAE1
          ldi    ZH, 0x02     ; 1DF6 E0F2
          st     -Y, ZH       ; 1DF7 93FA
          st     -Y, ZL       ; 1DF8 93EA
          lds    ZL, 0x0543   ; 1DF9 91E0 0543
          lds    ZH, 0x0544   ; 1DFB 91F0 0544
          clr    r22          ; 1DFD 2766
          clr    r23          ; 1DFE 2777
          call   avr27B5      ; 1DFF 940E 27B5
          ldi    r24, 0x04    ; 1E01 E084
          call   avr248B      ; 1E02 940E 248B
          adiw   YL, 0x08     ; 1E04 9628
          ldi    ZL, 0x0C     ; 1E05 E0EC
          st     -Y, ZL       ; 1E06 93EA
          ldi    XL, 0x00     ; 1E07 E0A0
          call   avr229C      ; 1E08 940E 229C
          ldi    XL, 0x41     ; 1E0A E4A1
          ldi    XH, 0x06     ; 1E0B E0B6
          call   avr22E1      ; 1E0C 940E 22E1
          lds    XL, 0x0543   ; 1E0E 91A0 0543
          lds    XH, 0x0544   ; 1E10 91B0 0544
          cpi    XL, 0x64     ; 1E12 36A4
          ldi    ZL, 0x00     ; 1E13 E0E0
          cpc    XH, ZL       ; 1E14 07BE
           brsh  avr1E1A      ; 1E15 F420
          ldi    XL, 0x6D     ; 1E16 E6AD
          ldi    XH, 0x04     ; 1E17 E0B4
          call   avr22E1      ; 1E18 940E 22E1
avr1E1A:  lds    ZL, 0x0654   ; 1E1A 91E0 0654
          cpi    ZL, 0x00     ; 1E1C 30E0
           breq  avr1E2B      ; 1E1D F069
          lds    ZL, 0x0628   ; 1E1E 91E0 0628
          cpi    ZL, 0x00     ; 1E20 30E0
           breq  avr1E28      ; 1E21 F031
          lds    ZL, 0x0561   ; 1E22 91E0 0561
          lds    ZH, 0x0562   ; 1E24 91F0 0562
          sbiw   ZL, 0x00     ; 1E26 9730
           brne  avr1E2B      ; 1E27 F419
avr1E28:  mov    r0, r10      ; 1E28 2C0A
          or     r0, r11      ; 1E29 280B
           brne  avr1E2C      ; 1E2A F409
avr1E2B:  rjmp   avr1EB4      ; 1E2B C088
avr1E2C:  mov    ZL, r17      ; 1E2C 2FE1
          ldi    ZH, 0x00     ; 1E2D E0F0
          add    ZL, r10      ; 1E2E 0DEA
          adc    ZH, r11      ; 1E2F 1DFB
          cp     r2, ZL       ; 1E30 162E
          cpc    r3, ZH       ; 1E31 063F
           brlo  avr1E38      ; 1E32 F028
          lds    XL, 0x0620   ; 1E33 91A0 0620
          cpi    XL, 0x04     ; 1E35 30A4
           breq  avr1E38      ; 1E36 F009
          rjmp   avr1E99      ; 1E37 C061
avr1E38:  lds    ZL, 0x0654   ; 1E38 91E0 0654
          ldi    XL, 0x0A     ; 1E3A E0AA
          muls   ZL, XL       ; 1E3B 02EA
          movw   ZL r0        ; 1E3C 01F0
          sts    0x0627, ZL   ; 1E3D 93E0 0627
          lds    XL, 0x0626   ; 1E3F 91A0 0626
          cp     XL, ZL       ; 1E41 17AE
           brsh  avr1E47      ; 1E42 F420
          lds    ZL, 0x0626   ; 1E43 91E0 0626
          subi   ZL, 0xFF     ; 1E45 5FEF
          rjmp   avr1E48      ; 1E46 C001
avr1E47:  ldi    ZL, 0x01     ; 1E47 E0E1
avr1E48:  sts    0x0626, ZL   ; 1E48 93E0 0626
          ldi    XL, 0x4D     ; 1E4A E4AD
          ldi    XH, 0x05     ; 1E4B E0B5
          ldi    ZH, 0x00     ; 1E4C E0F0
          lsl    ZL           ; 1E4D 0FEE
          rol    ZH           ; 1E4E 1FFF
          add    ZL, XL       ; 1E4F 0FEA
          adc    ZH, XH       ; 1E50 1FFB
          st     Z, r2        ; 1E51 8220
          std    Z+1, r3      ; 1E52 8231
          ldi    ZL, 0x00     ; 1E53 E0E0
          std    Y+22, ZL     ; 1E54 8BEE
          std    Y+23, ZL     ; 1E55 8BEF
          std    Y+24, ZL     ; 1E56 8FE8
          std    Y+25, ZL     ; 1E57 8FE9
          ldi    ZL, 0x01     ; 1E58 E0E1
          sts    0x061B, ZL   ; 1E59 93E0 061B
avr1E5B:  lds    ZL, 0x0627   ; 1E5B 91E0 0627
          lds    XL, 0x061B   ; 1E5D 91A0 061B
          cp     ZL, XL       ; 1E5F 17EA
           brlo  avr1E84      ; 1E60 F118
          lds    ZL, 0x061B   ; 1E61 91E0 061B
          ldi    XL, 0x4D     ; 1E63 E4AD
          ldi    XH, 0x05     ; 1E64 E0B5
          ldi    ZH, 0x00     ; 1E65 E0F0
          lsl    ZL           ; 1E66 0FEE
          rol    ZH           ; 1E67 1FFF
          add    XL, ZL       ; 1E68 0FAE
          adc    XH, ZH       ; 1E69 1FBF
          ld     r12, X+      ; 1E6A 90CD
          ld     r13, X       ; 1E6B 90DC
          mov    r0, r12      ; 1E6C 2C0C
          or     r0, r13      ; 1E6D 280D
           breq  avr1E7D      ; 1E6E F071
          movw   ZL r12       ; 1E6F 01F6
          ldd    XL, Y+22     ; 1E70 89AE
          ldd    XH, Y+23     ; 1E71 89BF
          ldd    r24, Y+24    ; 1E72 8D88
          ldd    r25, Y+25    ; 1E73 8D99
          clr    r22          ; 1E74 2766
          clr    r23          ; 1E75 2777
          call   avr2739      ; 1E76 940E 2739
          std    Y+22, ZL     ; 1E78 8BEE
          std    Y+23, ZH     ; 1E79 8BFF
          std    Y+24, r22    ; 1E7A 8F68
          std    Y+25, r23    ; 1E7B 8F79
          rjmp   avr1E7E      ; 1E7C C001
avr1E7D:  rjmp   avr1E84      ; 1E7D C006
avr1E7E:  lds    ZL, 0x061B   ; 1E7E 91E0 061B
          subi   ZL, 0xFF     ; 1E80 5FEF
          sts    0x061B, ZL   ; 1E81 93E0 061B
          rjmp   avr1E5B      ; 1E83 CFD7
avr1E84:  lds    XL, 0x061B   ; 1E84 91A0 061B
          cpi    XL, 0x06     ; 1E86 30A6
           brlo  avr1E95      ; 1E87 F068
          lds    ZL, 0x061B   ; 1E88 91E0 061B
          subi   ZL, 0x01     ; 1E8A 50E1
          ldd    XL, Y+22     ; 1E8B 89AE
          ldd    XH, Y+23     ; 1E8C 89BF
          ldd    r24, Y+24    ; 1E8D 8D88
          ldd    r25, Y+25    ; 1E8E 8D99
          clr    ZH           ; 1E8F 27FF
          clr    r22          ; 1E90 2766
          clr    r23          ; 1E91 2777
          call   avr2785      ; 1E92 940E 2785
          movw   r10 ZL       ; 1E94 015F
avr1E95:  ldi    ZL, 0x00     ; 1E95 E0E0
          sts    0x0620, ZL   ; 1E96 93E0 0620
          rjmp   avr1EB3      ; 1E98 C01A
avr1E99:  lds    XL, 0x0620   ; 1E99 91A0 0620
          cpi    XL, 0x04     ; 1E9B 30A4
           brsh  avr1EA1      ; 1E9C F420
          lds    ZL, 0x0620   ; 1E9D 91E0 0620
          subi   ZL, 0xFF     ; 1E9F 5FEF
          rjmp   avr1EA2      ; 1EA0 C001
avr1EA1:  ldi    ZL, 0x04     ; 1EA1 E0E4
avr1EA2:  sts    0x0620, ZL   ; 1EA2 93E0 0620
          movw   ZL YL        ; 1EA4 01FE
          subi   ZL, 0x8B     ; 1EA5 58EB
          sbci   ZH, 0xFE     ; 1EA6 4FFE
          ld     ZL, Z        ; 1EA7 81E0
          cpi    ZL, 0x00     ; 1EA8 30E0
           brne  avr1EB3      ; 1EA9 F449
          lds    XL, 0x0654   ; 1EAA 91A0 0654
          ldi    ZL, 0x1F     ; 1EAC E1EF
          mul    ZL, XL       ; 1EAD 9FEA
          movw   ZL r0        ; 1EAE 01F0
          adiw   ZL, 0x25     ; 1EAF 96B5
          movw   XL ZL        ; 1EB0 01DF
          call   avr0350      ; 1EB1 940E 0350
avr1EB3:  rjmp   avr1EC3      ; 1EB3 C00F
avr1EB4:  movw   ZL YL        ; 1EB4 01FE
          subi   ZL, 0x8B     ; 1EB5 58EB
          sbci   ZH, 0xFE     ; 1EB6 4FFE
          ld     ZL, Z        ; 1EB7 81E0
          cpi    ZL, 0x00     ; 1EB8 30E0
           brne  avr1EC3      ; 1EB9 F449
          lds    XL, 0x0654   ; 1EBA 91A0 0654
          ldi    ZL, 0x1F     ; 1EBC E1EF
          mul    ZL, XL       ; 1EBD 9FEA
          movw   ZL r0        ; 1EBE 01F0
          adiw   ZL, 0x26     ; 1EBF 96B6
          movw   XL ZL        ; 1EC0 01DF
          call   avr0350      ; 1EC1 940E 0350
avr1EC3:  lds    ZL, 0x0628   ; 1EC3 91E0 0628
          cpi    ZL, 0x00     ; 1EC5 30E0
           brne  avr1ECB      ; 1EC6 F421
          lds    ZL, 0x0620   ; 1EC7 91E0 0620
          cpi    ZL, 0x00     ; 1EC9 30E0
           breq  avr1ECC      ; 1ECA F009
avr1ECB:  rjmp   avr1FD5      ; 1ECB C109
avr1ECC:  clr    r12          ; 1ECC 24CC
          clr    r13          ; 1ECD 24DD
          ldi    ZL, 0x00     ; 1ECE E0E0
          sts    0x0537, ZL   ; 1ECF 93E0 0537
          sts    0x0538, ZL   ; 1ED1 93E0 0538
          sts    0x0539, ZL   ; 1ED3 93E0 0539
          sts    0x053A, ZL   ; 1ED5 93E0 053A
          std    Y+34, ZL     ; 1ED7 A3EA
          std    Y+35, ZL     ; 1ED8 A3EB
          std    Y+36, ZL     ; 1ED9 A3EC
          std    Y+37, ZL     ; 1EDA A3ED
          std    Y+30, ZL     ; 1EDB 8FEE
          std    Y+31, ZL     ; 1EDC 8FEF
          std    Y+32, ZL     ; 1EDD A3E8
          std    Y+33, ZL     ; 1EDE A3E9
          std    Y+26, ZL     ; 1EDF 8FEA
          std    Y+27, ZL     ; 1EE0 8FEB
          std    Y+28, ZL     ; 1EE1 8FEC
          std    Y+29, ZL     ; 1EE2 8FED
          sts    0x061B, ZL   ; 1EE3 93E0 061B
avr1EE5:  lds    XL, 0x061B   ; 1EE5 91A0 061B
          cpi    XL, 0x0C     ; 1EE7 30AC
           brsh  avr1F22      ; 1EE8 F5C8
          lds    ZL, 0x061B   ; 1EE9 91E0 061B
          ldi    XL, 0x6F     ; 1EEB E6AF
          ldi    XH, 0x04     ; 1EEC E0B4
          ldi    ZH, 0x00     ; 1EED E0F0
          lsl    ZL           ; 1EEE 0FEE
          rol    ZH           ; 1EEF 1FFF
          add    XL, ZL       ; 1EF0 0FAE
          adc    XH, ZH       ; 1EF1 1FBF
          call   avr27AD      ; 1EF2 940E 27AD
          add    r12, ZL      ; 1EF4 0ECE
          adc    r13, ZH      ; 1EF5 1EDF
          lds    XL, 0x061B   ; 1EF6 91A0 061B
          ldi    XH, 0x00     ; 1EF8 E0B0
          lsl    XL           ; 1EF9 0FAA
          rol    XH           ; 1EFA 1FBB
          subi   XL, 0x6D     ; 1EFB 56AD
          sbci   XH, 0xFB     ; 1EFC 4FBB
          call   avr27AD      ; 1EFD 940E 27AD
          lds    XL, 0x0537   ; 1EFF 91A0 0537
          lds    XH, 0x0538   ; 1F01 91B0 0538
          add    ZL, XL       ; 1F03 0FEA
          adc    ZH, XH       ; 1F04 1FFB
          sts    0x0537, ZL   ; 1F05 93E0 0537
          sts    0x0538, ZH   ; 1F07 93F0 0538
          lds    XL, 0x061B   ; 1F09 91A0 061B
          ldi    XH, 0x00     ; 1F0B E0B0
          lsl    XL           ; 1F0C 0FAA
          rol    XH           ; 1F0D 1FBB
          subi   XL, 0x49     ; 1F0E 54A9
          sbci   XH, 0xFB     ; 1F0F 4FBB
          call   avr27AD      ; 1F10 940E 27AD
          lds    XL, 0x0539   ; 1F12 91A0 0539
          lds    XH, 0x053A   ; 1F14 91B0 053A
          add    ZL, XL       ; 1F16 0FEA
          adc    ZH, XH       ; 1F17 1FFB
          sts    0x0539, ZL   ; 1F18 93E0 0539
          sts    0x053A, ZH   ; 1F1A 93F0 053A
          lds    ZL, 0x061B   ; 1F1C 91E0 061B
          subi   ZL, 0xFF     ; 1F1E 5FEF
          sts    0x061B, ZL   ; 1F1F 93E0 061B
          rjmp   avr1EE5      ; 1F21 CFC3
avr1F22:  mov    ZL, r21      ; 1F22 2FE5
          ldi    ZH, 0x00     ; 1F23 E0F0
          movw   XL YL        ; 1F24 01DE
          subi   XL, 0x4E     ; 1F25 54AE
          sbci   XH, 0xFF     ; 1F26 4FBF
          lsl    ZL           ; 1F27 0FEE
          rol    ZH           ; 1F28 1FFF
          add    ZL, XL       ; 1F29 0FEA
          adc    ZH, XH       ; 1F2A 1FFB
          st     Z, r12       ; 1F2B 82C0
          std    Z+1, r13     ; 1F2C 82D1
          mov    ZL, r21      ; 1F2D 2FE5
          ldi    ZH, 0x00     ; 1F2E E0F0
          movw   XL YL        ; 1F2F 01DE
          subi   XL, 0x8A     ; 1F30 58AA
          sbci   XH, 0xFF     ; 1F31 4FBF
          lsl    ZL           ; 1F32 0FEE
          rol    ZH           ; 1F33 1FFF
          add    ZL, XL       ; 1F34 0FEA
          adc    ZH, XH       ; 1F35 1FFB
          lds    XL, 0x0537   ; 1F36 91A0 0537
          lds    XH, 0x0538   ; 1F38 91B0 0538
          st     Z, XL        ; 1F3A 83A0
          std    Z+1, XH      ; 1F3B 83B1
          mov    ZL, r21      ; 1F3C 2FE5
          ldi    ZH, 0x00     ; 1F3D E0F0
          movw   XL YL        ; 1F3E 01DE
          adiw   XL, 0x3A     ; 1F3F 96DA
          lsl    ZL           ; 1F40 0FEE
          rol    ZH           ; 1F41 1FFF
          add    ZL, XL       ; 1F42 0FEA
          adc    ZH, XH       ; 1F43 1FFB
          lds    XL, 0x0539   ; 1F44 91A0 0539
          lds    XH, 0x053A   ; 1F46 91B0 053A
          st     Z, XL        ; 1F48 83A0
          std    Z+1, XH      ; 1F49 83B1
          ldi    ZL, 0x00     ; 1F4A E0E0
          sts    0x061B, ZL   ; 1F4B 93E0 061B
avr1F4D:  lds    XL, 0x061B   ; 1F4D 91A0 061B
          cpi    XL, 0x1E     ; 1F4F 31AE
           brlo  avr1F52      ; 1F50 F008
          rjmp   avr1FA4      ; 1F51 C052
avr1F52:  lds    ZL, 0x061B   ; 1F52 91E0 061B
          ldi    ZH, 0x00     ; 1F54 E0F0
          movw   XL YL        ; 1F55 01DE
          subi   XL, 0x4E     ; 1F56 54AE
          sbci   XH, 0xFF     ; 1F57 4FBF
          lsl    ZL           ; 1F58 0FEE
          rol    ZH           ; 1F59 1FFF
          add    XL, ZL       ; 1F5A 0FAE
          adc    XH, ZH       ; 1F5B 1FBF
          ld     r12, X+      ; 1F5C 90CD
          ld     r13, X       ; 1F5D 90DC
          mov    r0, r12      ; 1F5E 2C0C
          or     r0, r13      ; 1F5F 280D
           brne  avr1F62      ; 1F60 F409
          rjmp   avr1FA4      ; 1F61 C042
avr1F62:  movw   ZL r12       ; 1F62 01F6
          ldd    XL, Y+34     ; 1F63 A1AA
          ldd    XH, Y+35     ; 1F64 A1BB
          ldd    r24, Y+36    ; 1F65 A18C
          ldd    r25, Y+37    ; 1F66 A19D
          clr    r22          ; 1F67 2766
          clr    r23          ; 1F68 2777
          call   avr2739      ; 1F69 940E 2739
          std    Y+34, ZL     ; 1F6B A3EA
          std    Y+35, ZH     ; 1F6C A3FB
          std    Y+36, r22    ; 1F6D A36C
          std    Y+37, r23    ; 1F6E A37D
          lds    ZL, 0x061B   ; 1F6F 91E0 061B
          ldi    ZH, 0x00     ; 1F71 E0F0
          movw   XL YL        ; 1F72 01DE
          subi   XL, 0x8A     ; 1F73 58AA
          sbci   XH, 0xFF     ; 1F74 4FBF
          lsl    ZL           ; 1F75 0FEE
          rol    ZH           ; 1F76 1FFF
          add    XL, ZL       ; 1F77 0FAE
          adc    XH, ZH       ; 1F78 1FBF
          call   avr27AD      ; 1F79 940E 27AD
          ldd    XL, Y+30     ; 1F7B 8DAE
          ldd    XH, Y+31     ; 1F7C 8DBF
          ldd    r24, Y+32    ; 1F7D A188
          ldd    r25, Y+33    ; 1F7E A199
          clr    r22          ; 1F7F 2766
          clr    r23          ; 1F80 2777
          call   avr2739      ; 1F81 940E 2739
          std    Y+30, ZL     ; 1F83 8FEE
          std    Y+31, ZH     ; 1F84 8FFF
          std    Y+32, r22    ; 1F85 A368
          std    Y+33, r23    ; 1F86 A379
          lds    ZL, 0x061B   ; 1F87 91E0 061B
          ldi    ZH, 0x00     ; 1F89 E0F0
          movw   XL YL        ; 1F8A 01DE
          adiw   XL, 0x3A     ; 1F8B 96DA
          lsl    ZL           ; 1F8C 0FEE
          rol    ZH           ; 1F8D 1FFF
          add    XL, ZL       ; 1F8E 0FAE
          adc    XH, ZH       ; 1F8F 1FBF
          call   avr27AD      ; 1F90 940E 27AD
          ldd    XL, Y+26     ; 1F92 8DAA
          ldd    XH, Y+27     ; 1F93 8DBB
          ldd    r24, Y+28    ; 1F94 8D8C
          ldd    r25, Y+29    ; 1F95 8D9D
          clr    r22          ; 1F96 2766
          clr    r23          ; 1F97 2777
          call   avr2739      ; 1F98 940E 2739
          std    Y+26, ZL     ; 1F9A 8FEA
          std    Y+27, ZH     ; 1F9B 8FFB
          std    Y+28, r22    ; 1F9C 8F6C
          std    Y+29, r23    ; 1F9D 8F7D
          lds    ZL, 0x061B   ; 1F9E 91E0 061B
          subi   ZL, 0xFF     ; 1FA0 5FEF
          sts    0x061B, ZL   ; 1FA1 93E0 061B
          rjmp   avr1F4D      ; 1FA3 CFA9
avr1FA4:  lds    ZL, 0x061B   ; 1FA4 91E0 061B
          cpi    ZL, 0x00     ; 1FA6 30E0
           breq  avr1FD4      ; 1FA7 F161
          ldd    XL, Y+34     ; 1FA8 A1AA
          ldd    XH, Y+35     ; 1FA9 A1BB
          ldd    r24, Y+36    ; 1FAA A18C
          ldd    r25, Y+37    ; 1FAB A19D
          clr    ZH           ; 1FAC 27FF
          clr    r22          ; 1FAD 2766
          clr    r23          ; 1FAE 2777
          call   avr2785      ; 1FAF 940E 2785
          std    Y+50, ZL     ; 1FB1 ABEA
          std    Y+51, ZH     ; 1FB2 ABFB
          lds    ZL, 0x061B   ; 1FB3 91E0 061B
          ldd    XL, Y+30     ; 1FB5 8DAE
          ldd    XH, Y+31     ; 1FB6 8DBF
          ldd    r24, Y+32    ; 1FB7 A188
          ldd    r25, Y+33    ; 1FB8 A199
          clr    ZH           ; 1FB9 27FF
          clr    r22          ; 1FBA 2766
          clr    r23          ; 1FBB 2777
          call   avr2785      ; 1FBC 940E 2785
          std    Y+48, ZL     ; 1FBE ABE8
          std    Y+49, ZH     ; 1FBF ABF9
          lds    ZL, 0x061B   ; 1FC0 91E0 061B
          ldd    XL, Y+26     ; 1FC2 8DAA
          ldd    XH, Y+27     ; 1FC3 8DBB
          ldd    r24, Y+28    ; 1FC4 8D8C
          ldd    r25, Y+29    ; 1FC5 8D9D
          clr    ZH           ; 1FC6 27FF
          clr    r22          ; 1FC7 2766
          clr    r23          ; 1FC8 2777
          call   avr2785      ; 1FC9 940E 2785
          std    Y+46, ZL     ; 1FCB A7EE
          std    Y+47, ZH     ; 1FCC A7FF
          cpi    r21, 0x1D    ; 1FCD 315D
           brsh  avr1FD2      ; 1FCE F418
          mov    ZL, r21      ; 1FCF 2FE5
          subi   ZL, 0xFF     ; 1FD0 5FEF
          rjmp   avr1FD3      ; 1FD1 C001
avr1FD2:  ldi    ZL, 0x00     ; 1FD2 E0E0
avr1FD3:  mov    r21, ZL      ; 1FD3 2F5E
avr1FD4:  rjmp   avr1FDF      ; 1FD4 C00A
avr1FD5:  movw   ZL YL        ; 1FD5 01FE
          subi   ZL, 0x8B     ; 1FD6 58EB
          sbci   ZH, 0xFE     ; 1FD7 4FFE
          ld     ZL, Z        ; 1FD8 81E0
          cpi    ZL, 0x00     ; 1FD9 30E0
           brne  avr1FDF      ; 1FDA F421
          ldi    r24, 0x4D    ; 1FDB E48D
          ldi    r25, 0x08    ; 1FDC E098
avr1FDD:  sbiw   r24, 0x01    ; 1FDD 9701
           brne  avr1FDD      ; 1FDE F7F1
avr1FDF:  sbis   ?0x06?, 3    ; 1FDF 9B33
          rjmp   avr1FE3      ; 1FE0 C002
          sbic   ?0x06?, 5    ; 1FE1 9935
          rjmp   avr20E1      ; 1FE2 C0FE
avr1FE3:  sbic   ?0x06?, 3    ; 1FE3 9933
          rjmp   avr1FE7      ; 1FE4 C002
          ldi    ZL, 0x01     ; 1FE5 E0E1
          rjmp   avr1FEA      ; 1FE6 C003
avr1FE7:  sbic   ?0x06?, 5    ; 1FE7 9935
          rjmp   avr1FEC      ; 1FE8 C003
          ldi    ZL, 0x02     ; 1FE9 E0E2
avr1FEA:  sts    0x0627, ZL   ; 1FEA 93E0 0627
avr1FEC:  lds    ZL, 0x063D   ; 1FEC 91E0 063D
          cpi    ZL, 0x00     ; 1FEE 30E0
           breq  avr1FF6      ; 1FEF F031
          ldi    ZL, 0x00     ; 1FF0 E0E0
          sts    0x00B0, ZL   ; 1FF1 93E0 00B0
          sts    0x00B1, ZL   ; 1FF3 93E0 00B1
          rjmp   avr1FFF      ; 1FF5 C009
avr1FF6:  lds    ZL, 0x063C   ; 1FF6 91E0 063C
          cpi    ZL, 0x00     ; 1FF8 30E0
           breq  avr1FFF      ; 1FF9 F029
          ldi    XL, 0x0E     ; 1FFA E0AE
          muls   ZL, XL       ; 1FFB 02EA
          movw   ZL r0        ; 1FFC 01F0
          subi   ZL, 0x8E     ; 1FFD 58EE
          out    ?0x27?, ZL   ; 1FFE BDE7
avr1FFF:  call   avr22AD      ; 1FFF 940E 22AD
          ldi    XL, 0xE4     ; 2001 EEA4
          ldi    XH, 0x04     ; 2002 E0B4
          call   avr22F0      ; 2003 940E 22F0
          lds    XL, 0x0617   ; 2005 91A0 0617
          lds    XH, 0x0618   ; 2007 91B0 0618
          cpi    XL, 0x0D     ; 2009 30AD
          ldi    ZL, 0x09     ; 200A E0E9
          cpc    XH, ZL       ; 200B 07BE
           brsh  avr201F      ; 200C F490
          adiw   XL, 0x31     ; 200D 96D1
          cpi    XL, 0x10     ; 200E 31A0
          ldi    ZL, 0x08     ; 200F E0E8
          cpc    XH, ZL       ; 2010 07BE
           brlo  avr201F      ; 2011 F068
          lds    XL, 0x0617   ; 2012 91A0 0617
          lds    XH, 0x0618   ; 2014 91B0 0618
          ldi    ZL, 0x02     ; 2016 E0E2
          call   avr276C      ; 2017 940E 276C
          subi   ZL, 0xA0     ; 2019 5AE0
          sbci   ZH, 0x0F     ; 201A 40FF
          cpi    ZL, 0x77     ; 201B 37E7
          ldi    XL, 0x02     ; 201C E0A2
          cpc    ZH, XL       ; 201D 07FA
           brlo  avr2020      ; 201E F008
avr201F:  rjmp   avr225E      ; 201F C23E
avr2020:  lds    XL, 0x054B   ; 2020 91A0 054B
          lds    XH, 0x054C   ; 2022 91B0 054C
          cpi    XL, 0x3A     ; 2024 33AA
          ldi    ZL, 0x75     ; 2025 E7E5
          cpc    XH, ZL       ; 2026 07BE
           brlo  avr202C      ; 2027 F020
          lds    XL, 0x0625   ; 2028 91A0 0625
          cpi    XL, 0x2F     ; 202A 32AF
           brsh  avr202D      ; 202B F408
avr202C:  rjmp   avr225E      ; 202C C231
avr202D:  ldi    XL, 0x19     ; 202D E1A9
          ldi    XH, 0x00     ; 202E E0B0
          call   avr2571      ; 202F 940E 2571
          ldi    ZL, 0x00     ; 2031 E0E0
          sts    0x061B, ZL   ; 2032 93E0 061B
avr2034:  lds    XL, 0x061B   ; 2034 91A0 061B
          cpi    XL, 0x09     ; 2036 30A9
           brlo  avr2039      ; 2037 F008
          rjmp   avr2088      ; 2038 C04F
avr2039:  sbis   ?0x06?, 3    ; 2039 9B33
          rjmp   avr203F      ; 203A C004
          lds    XL, 0x0627   ; 203B 91A0 0627
          cpi    XL, 0x01     ; 203D 30A1
           brne  avr2043      ; 203E F421
avr203F:  lds    XL, 0x0623   ; 203F 91A0 0623
          cpi    XL, 0x14     ; 2041 31A4
           brlo  avr2044      ; 2042 F008
avr2043:  rjmp   avr204C      ; 2043 C008
avr2044:  lds    ZL, 0x0623   ; 2044 91E0 0623
          subi   ZL, 0xFF     ; 2046 5FEF
          sts    0x0623, ZL   ; 2047 93E0 0623
          ldi    ZL, 0x01     ; 2049 E0E1
          sts    0x061B, ZL   ; 204A 93E0 061B
avr204C:  sbis   ?0x06?, 5    ; 204C 9B35
          rjmp   avr2052      ; 204D C004
          lds    XL, 0x0627   ; 204E 91A0 0627
          cpi    XL, 0x02     ; 2050 30A2
           brne  avr2056      ; 2051 F421
avr2052:  lds    XL, 0x0623   ; 2052 91A0 0623
          cpi    XL, 0x02     ; 2054 30A2
           brsh  avr2057      ; 2055 F408
avr2056:  rjmp   avr205F      ; 2056 C008
avr2057:  lds    ZL, 0x0623   ; 2057 91E0 0623
          subi   ZL, 0x01     ; 2059 50E1
          sts    0x0623, ZL   ; 205A 93E0 0623
          ldi    ZL, 0x01     ; 205C E0E1
          sts    0x061B, ZL   ; 205D 93E0 061B
avr205F:  ldi    ZL, 0x41     ; 205F E4E1
          ldi    ZH, 0x06     ; 2060 E0F6
          st     -Y, ZH       ; 2061 93FA
          st     -Y, ZL       ; 2062 93EA
          ldi    ZL, 0xEA     ; 2063 EEEA
          ldi    ZH, 0x03     ; 2064 E0F3
          st     -Y, ZH       ; 2065 93FA
          st     -Y, ZL       ; 2066 93EA
          lds    ZL, 0x0623   ; 2067 91E0 0623
          clr    ZH           ; 2069 27FF
          clr    r22          ; 206A 2766
          clr    r23          ; 206B 2777
          call   avr27B5      ; 206C 940E 27B5
          ldi    r24, 0x04    ; 206E E084
          call   avr248B      ; 206F 940E 248B
          adiw   YL, 0x08     ; 2071 9628
          ldi    ZL, 0x07     ; 2072 E0E7
          st     -Y, ZL       ; 2073 93EA
          ldi    XL, 0x01     ; 2074 E0A1
          call   avr229C      ; 2075 940E 229C
          ldi    XL, 0x41     ; 2077 E4A1
          ldi    XH, 0x06     ; 2078 E0B6
          call   avr22E1      ; 2079 940E 22E1
          ldi    XL, 0xAF     ; 207B EAAF
          ldi    XH, 0x00     ; 207C E0B0
          call   avr2571      ; 207D 940E 2571
          ldi    ZL, 0x00     ; 207F E0E0
          sts    0x0627, ZL   ; 2080 93E0 0627
          lds    ZL, 0x061B   ; 2082 91E0 061B
          subi   ZL, 0xFF     ; 2084 5FEF
          sts    0x061B, ZL   ; 2085 93E0 061B
          rjmp   avr2034      ; 2087 CFAC
avr2088:  clr    r2           ; 2088 2422
          clr    r3           ; 2089 2433
          ldi    ZL, 0x01     ; 208A E0E1
          sts    0x061B, ZL   ; 208B 93E0 061B
avr208D:  lds    XL, 0x061B   ; 208D 91A0 061B
          cpi    XL, 0x11     ; 208F 31A1
           brsh  avr20AC      ; 2090 F4D8
          lds    ZL, 0x061B   ; 2091 91E0 061B
          ldi    ZH, 0x00     ; 2093 E0F0
          movw   r0 ZL        ; 2094 010F
          subi   ZL, 0xAA     ; 2095 5AEA
          sbci   ZH, 0xF9     ; 2096 4FF9
          ld     XL, Z        ; 2097 81A0
          ldi    XH, 0x00     ; 2098 E0B0
          sbrc   XL, 7        ; 2099 FDA7
          ldi    XH, 0xFF     ; 209A EFBF
          movw   ZL r0        ; 209B 01F0
          subi   ZL, 0x99     ; 209C 59E9
          sbci   ZH, 0xF9     ; 209D 4FF9
          ld     ZL, Z        ; 209E 81E0
          ldi    ZH, 0x00     ; 209F E0F0
          sbrc   ZL, 7        ; 20A0 FDE7
          ldi    ZH, 0xFF     ; 20A1 EFFF
          add    ZL, XL       ; 20A2 0FEA
          adc    ZH, XH       ; 20A3 1FFB
          add    r2, ZL       ; 20A4 0E2E
          adc    r3, ZH       ; 20A5 1E3F
          lds    ZL, 0x061B   ; 20A6 91E0 061B
          subi   ZL, 0xFF     ; 20A8 5FEF
          sts    0x061B, ZL   ; 20A9 93E0 061B
          rjmp   avr208D      ; 20AB CFE1
avr20AC:  movw   ZL r2        ; 20AC 01F1
          ldi    XL, 0x03     ; 20AD E0A3
          ldi    XH, 0x00     ; 20AE E0B0
          call   avr2764      ; 20AF 940E 2764
          cpi    ZL, 0x68     ; 20B1 36E8
          ldi    XL, 0x16     ; 20B2 E1A6
          cpc    ZH, XL       ; 20B3 07FA
           breq  avr20B6      ; 20B4 F009
          rjmp   avr225E      ; 20B5 C1A8
avr20B6:  lds    ZL, 0x0623   ; 20B6 91E0 0623
          ldi    ZH, 0x00     ; 20B8 E0F0
          subi   ZL, 0xB4     ; 20B9 5BE4
          sbci   ZH, 0xFF     ; 20BA 4FFF
          lpm    r17, Z       ; 20BB 9114
          lds    XL, 0x0623   ; 20BC 91A0 0623
          cpi    XL, 0x02     ; 20BE 30A2
           brlo  avr20CA      ; 20BF F050
          lds    ZL, 0x0623   ; 20C0 91E0 0623
          subi   ZL, 0x01     ; 20C2 50E1
          ldi    ZH, 0x00     ; 20C3 E0F0
          subi   ZL, 0xB4     ; 20C4 5BE4
          sbci   ZH, 0xFF     ; 20C5 4FFF
          lpm    ZL, Z        ; 20C6 91E4
          sub    ZL, r17      ; 20C7 1BE1
          lsl    ZL           ; 20C8 0FEE
          rjmp   avr20CB      ; 20C9 C001
avr20CA:  ldi    ZL, 0x3C     ; 20CA E3EC
avr20CB:  mov    r16, ZL      ; 20CB 2F0E
          ldi    ZL, 0x00     ; 20CC E0E0
          sts    0x0628, ZL   ; 20CD 93E0 0628
          movw   XL YL        ; 20CF 01DE
          subi   XL, 0x8E     ; 20D0 58AE
          sbci   XH, 0xFE     ; 20D1 4FBE
          st     X, ZL        ; 20D2 93EC
          sts    0x0620, ZL   ; 20D3 93E0 0620
          movw   XL YL        ; 20D5 01DE
          subi   XL, 0x8B     ; 20D6 58AB
          sbci   XH, 0xFE     ; 20D7 4FBE
          st     X, ZL        ; 20D8 93EC
          movw   XL YL        ; 20D9 01DE
          subi   XL, 0x8F     ; 20DA 58AF
          sbci   XH, 0xFE     ; 20DB 4FBE
          st     X, ZL        ; 20DC 93EC
          call   avr22AD      ; 20DD 940E 22AD
          call   avr03CB      ; 20DF 940E 03CB
avr20E1:  sbic   ?0x06?, 4    ; 20E1 9934
          rjmp   avr2106      ; 20E2 C023
          ldi    ZL, 0x00     ; 20E3 E0E0
          sts    0x00B0, ZL   ; 20E4 93E0 00B0
          sts    0x00B1, ZL   ; 20E6 93E0 00B1
          lds    XL, 0x0622   ; 20E8 91A0 0622
          cpi    XL, 0x02     ; 20EA 30A2
           brsh  avr20F0      ; 20EB F420
          lds    ZL, 0x0622   ; 20EC 91E0 0622
          subi   ZL, 0xFF     ; 20EE 5FEF
          rjmp   avr20F1      ; 20EF C001
avr20F0:  ldi    ZL, 0x00     ; 20F0 E0E0
avr20F1:  sts    0x0622, ZL   ; 20F1 93E0 0622
          call   avr03CB      ; 20F3 940E 03CB
          ldi    ZL, 0x00     ; 20F5 E0E0
          movw   XL YL        ; 20F6 01DE
          subi   XL, 0x8E     ; 20F7 58AE
          sbci   XH, 0xFE     ; 20F8 4FBE
          st     X, ZL        ; 20F9 93EC
          movw   XL YL        ; 20FA 01DE
          subi   XL, 0x90     ; 20FB 59A0
          sbci   XH, 0xFE     ; 20FC 4FBE
          st     X, ZL        ; 20FD 93EC
          movw   XL YL        ; 20FE 01DE
          subi   XL, 0x8F     ; 20FF 58AF
          sbci   XH, 0xFE     ; 2100 4FBE
          st     X, ZL        ; 2101 93EC
          ldi    XL, 0xC8     ; 2102 ECA8
          ldi    XH, 0x00     ; 2103 E0B0
          call   avr2571      ; 2104 940E 2571
avr2106:  movw   XL YL        ; 2106 01DE
          subi   XL, 0x94     ; 2107 59A4
          sbci   XH, 0xFE     ; 2108 4FBE
          ld     r0, X+       ; 2109 900D
          ld     XH, X        ; 210A 91BC
          mov    XL, r0       ; 210B 2DA0
          cpi    XL, 0x91     ; 210C 39A1
          ldi    ZL, 0x00     ; 210D E0E0
          cpc    XH, ZL       ; 210E 07BE
           brsh  avr2117      ; 210F F438
          ldi    XL, 0x19     ; 2110 E1A9
          ldi    XH, 0x06     ; 2111 E0B6
          ld     ZL, X+       ; 2112 91ED
          ld     ZH, X+       ; 2113 91FD
          adiw   ZL, 0x01     ; 2114 9631
          st     -X, ZH       ; 2115 93FE
          st     -X, ZL       ; 2116 93EE
avr2117:  lds    XL, 0x0619   ; 2117 91A0 0619
          lds    XH, 0x061A   ; 2119 91B0 061A
          ldi    ZL, 0x03     ; 211B E0E3
          call   avr276C      ; 211C 940E 276C
          cp     r4, ZL       ; 211E 164E
          cpc    r5, ZH       ; 211F 065F
           brsh  avr2123      ; 2120 F410
          call   avr0FBD      ; 2121 940E 0FBD
avr2123:  ldi    ZL, 0xEF     ; 2123 EEEF
          ldi    ZH, 0x0C     ; 2124 E0FC
          movw   r12 ZL       ; 2125 016F
          lds    XL, 0x0654   ; 2126 91A0 0654
          ldi    ZL, 0x1F     ; 2128 E1EF
          mul    ZL, XL       ; 2129 9FEA
          movw   ZL r0        ; 212A 01F0
          add    r12, ZL      ; 212B 0ECE
          adc    r13, ZH      ; 212C 1EDF
          movw   ZL YL        ; 212D 01FE
          subi   ZL, 0x8B     ; 212E 58EB
          sbci   ZH, 0xFE     ; 212F 4FFE
          ld     ZL, Z        ; 2130 81E0
          cpi    ZL, 0x00     ; 2131 30E0
           breq  avr2137      ; 2132 F021
          movw   ZL r12       ; 2133 01F6
          subi   ZL, 0x50     ; 2134 55E0
          sbci   ZH, 0xFB     ; 2135 4FFB
          rjmp   avr2140      ; 2136 C009
avr2137:  lds    ZL, 0x053F   ; 2137 91E0 053F
          lds    ZH, 0x0540   ; 2139 91F0 0540
          sbiw   ZL, 0x00     ; 213B 9730
           breq  avr2141      ; 213C F021
          movw   ZL r12       ; 213D 01F6
          subi   ZL, 0x70     ; 213E 57E0
          sbci   ZH, 0xFE     ; 213F 4FFE
avr2140:  movw   r12 ZL       ; 2140 016F
avr2141:  lds    XL, 0x0622   ; 2141 91A0 0622
          cpi    XL, 0x01     ; 2143 30A1
           brne  avr2149      ; 2144 F421
          movw   ZL r12       ; 2145 01F6
          subi   ZL, 0x94     ; 2146 59E4
          sbci   ZH, 0xFD     ; 2147 4FFD
          movw   r12 ZL       ; 2148 016F
avr2149:  lds    XL, 0x0622   ; 2149 91A0 0622
          cpi    XL, 0x02     ; 214B 30A2
           brne  avr2151      ; 214C F421
          movw   ZL r12       ; 214D 01F6
          subi   ZL, 0xEC     ; 214E 5EEC
          sbci   ZH, 0xFA     ; 214F 4FFA
          movw   r12 ZL       ; 2150 016F
avr2151:  cp     r12, r6      ; 2151 14C6
          cpc    r13, r7      ; 2152 04D7
           brsh  avr215B      ; 2153 F438
          movw   ZL r6        ; 2154 01F3
          sub    ZL, r12      ; 2155 19EC
          sbc    ZH, r13      ; 2156 09FD
          adiw   ZL, 0x06     ; 2157 9636
          movw   XL ZL        ; 2158 01DF
          call   avr0350      ; 2159 940E 0350
avr215B:  rjmp   avr216A      ; 215B C00E
avr215C:  ldi    ZL, 0x41     ; 215C E4E1
          sts    0x007C, ZL   ; 215D 93E0 007C
          ldi    XL, 0x96     ; 215F E9A6
          ldi    XH, 0x00     ; 2160 E0B0
          call   avr2571      ; 2161 940E 2571
          ldi    ZL, 0x00     ; 2163 E0E0
          st     -Y, ZL       ; 2164 93EA
          ldi    XL, 0x01     ; 2165 E0A1
          rcall  avr229C      ; 2166 D135
          ldi    XL, 0xF3     ; 2167 EFA3
          ldi    XH, 0x04     ; 2168 E0B4
          rcall  avr22F0      ; 2169 D186
avr216A:  sbic   ?0x03?, 5    ; 216A 991D
          rjmp   avr217B      ; 216B C00F
          call   avr0824      ; 216C 940E 0824
          ldi    ZL, 0x00     ; 216E E0E0
          movw   XL YL        ; 216F 01DE
          subi   XL, 0x8F     ; 2170 58AF
          sbci   XH, 0xFE     ; 2171 4FBE
          st     X, ZL        ; 2172 93EC
          movw   XL YL        ; 2173 01DE
          subi   XL, 0x8E     ; 2174 58AE
          sbci   XH, 0xFE     ; 2175 4FBE
          st     X, ZL        ; 2176 93EC
          movw   XL YL        ; 2177 01DE
          subi   XL, 0x8B     ; 2178 58AB
          sbci   XH, 0xFE     ; 2179 4FBE
          st     X, ZL        ; 217A 93EC
avr217B:  sbic   ?0x06?, 2    ; 217B 9932
          rjmp   avr218C      ; 217C C00F
          call   avr0430      ; 217D 940E 0430
          ldi    ZL, 0x00     ; 217F E0E0
          movw   XL YL        ; 2180 01DE
          subi   XL, 0x8E     ; 2181 58AE
          sbci   XH, 0xFE     ; 2182 4FBE
          st     X, ZL        ; 2183 93EC
          movw   XL YL        ; 2184 01DE
          subi   XL, 0x8F     ; 2185 58AF
          sbci   XH, 0xFE     ; 2186 4FBE
          st     X, ZL        ; 2187 93EC
          movw   XL YL        ; 2188 01DE
          subi   XL, 0x8B     ; 2189 58AB
          sbci   XH, 0xFE     ; 218A 4FBE
          st     X, ZL        ; 218B 93EC
avr218C:  ldi    ZL, 0x41     ; 218C E4E1
          sts    0x007C, ZL   ; 218D 93E0 007C
          movw   ZL YL        ; 218F 01FE
          subi   ZL, 0x8B     ; 2190 58EB
          sbci   ZH, 0xFE     ; 2191 4FFE
          ld     ZL, Z        ; 2192 81E0
          cpi    ZL, 0x00     ; 2193 30E0
           breq  avr21A0      ; 2194 F059
          movw   XL YL        ; 2195 01DE
          subi   XL, 0x94     ; 2196 59A4
          sbci   XH, 0xFE     ; 2197 4FBE
          ld     r0, X+       ; 2198 900D
          ld     XH, X        ; 2199 91BC
          mov    XL, r0       ; 219A 2DA0
          cpi    XL, 0x92     ; 219B 39A2
          ldi    ZL, 0x00     ; 219C E0E0
          cpc    XH, ZL       ; 219D 07BE
           brlo  avr21A0      ; 219E F008
          rjmp   avr221A      ; 219F C07A
avr21A0:  lds    ZL, 0x007A   ; 21A0 91E0 007A
          ori    ZL, 0x40     ; 21A2 64E0
          sts    0x007A, ZL   ; 21A3 93E0 007A
avr21A5:  lds    ZL, 0x007A   ; 21A5 91E0 007A
          andi   ZL, 0x40     ; 21A7 74E0
           brne  avr21A5      ; 21A8 F7E1
          lds    ZL, 0x0078   ; 21A9 91E0 0078
          lds    ZH, 0x0079   ; 21AB 91F0 0079
          movw   XL YL        ; 21AD 01DE
          subi   XL, 0x94     ; 21AE 59A4
          sbci   XH, 0xFE     ; 21AF 4FBE
          st     X+, ZL       ; 21B0 93ED
          st     X, ZH        ; 21B1 93FC
          clr    r22          ; 21B2 2766
          clr    r23          ; 21B3 2777
          call   avr25F8      ; 21B4 940E 25F8
          ldi    XL, 0xB2     ; 21B6 EBA2
          ldi    XH, 0x2E     ; 21B7 E2BE
          ldi    r24, 0x8E    ; 21B8 E88E
          ldi    r25, 0x3E    ; 21B9 E39E
          call   avr2682      ; 21BA 940E 2682
          ldi    XL, 0x33     ; 21BC E3A3
          ldi    XH, 0x33     ; 21BD E3B3
          ldi    r24, 0x53    ; 21BE E583
          ldi    r25, 0x40    ; 21BF E490
          call   avr2632      ; 21C0 940E 2632
          movw   XL YL        ; 21C2 01DE
          subi   XL, 0x94     ; 21C3 59A4
          sbci   XH, 0xFE     ; 21C4 4FBE
          call   avr25BF      ; 21C5 940E 25BF
          st     X+, ZL       ; 21C7 93ED
          st     X, ZH        ; 21C8 93FC
          movw   XL YL        ; 21C9 01DE
          subi   XL, 0x94     ; 21CA 59A4
          sbci   XH, 0xFE     ; 21CB 4FBE
          ld     r0, X+       ; 21CC 900D
          ld     XH, X        ; 21CD 91BC
          mov    XL, r0       ; 21CE 2DA0
          cpi    XL, 0x91     ; 21CF 39A1
          ldi    ZL, 0x00     ; 21D0 E0E0
          cpc    XH, ZL       ; 21D1 07BE
           brsh  avr21DE      ; 21D2 F458
          ldi    ZL, 0x00     ; 21D3 E0E0
          sts    0x00B0, ZL   ; 21D4 93E0 00B0
          sts    0x00B1, ZL   ; 21D6 93E0 00B1
          st     -Y, ZL       ; 21D8 93EA
          ldi    XL, 0x01     ; 21D9 E0A1
          rcall  avr229C      ; 21DA D0C1
          ldi    XL, 0xFF     ; 21DB EFAF
          ldi    XH, 0x04     ; 21DC E0B4
          rcall  avr22F0      ; 21DD D112
avr21DE:  ldi    ZL, 0x41     ; 21DE E4E1
          ldi    ZH, 0x06     ; 21DF E0F6
          st     -Y, ZH       ; 21E0 93FA
          st     -Y, ZL       ; 21E1 93EA
          ldi    ZL, 0x0B     ; 21E2 E0EB
          ldi    ZH, 0x05     ; 21E3 E0F5
          st     -Y, ZH       ; 21E4 93FA
          st     -Y, ZL       ; 21E5 93EA
          movw   XL YL        ; 21E6 01DE
          subi   XL, 0x90     ; 21E7 59A0
          sbci   XH, 0xFE     ; 21E8 4FBE
          ld     r0, X+       ; 21E9 900D
          ld     XH, X        ; 21EA 91BC
          mov    XL, r0       ; 21EB 2DA0
          ldi    ZL, 0x0A     ; 21EC E0EA
          ldi    ZH, 0x00     ; 21ED E0F0
          call   avr2772      ; 21EE 940E 2772
          clr    r22          ; 21F0 2766
          clr    r23          ; 21F1 2777
          call   avr27B5      ; 21F2 940E 27B5
          movw   XL YL        ; 21F4 01DE
          subi   XL, 0x8C     ; 21F5 58AC
          sbci   XH, 0xFE     ; 21F6 4FBE
          ld     r0, X+       ; 21F7 900D
          ld     XH, X        ; 21F8 91BC
          mov    XL, r0       ; 21F9 2DA0
          ldi    ZL, 0x0A     ; 21FA E0EA
          ldi    ZH, 0x00     ; 21FB E0F0
          call   avr27AA      ; 21FC 940E 27AA
          clr    r22          ; 21FE 2766
          clr    r23          ; 21FF 2777
          call   avr27B5      ; 2200 940E 27B5
          ldi    r24, 0x08    ; 2202 E088
          call   avr248B      ; 2203 940E 248B
          adiw   YL, 0x0C     ; 2205 962C
          ldi    ZL, 0x0C     ; 2206 E0EC
          st     -Y, ZL       ; 2207 93EA
          ldi    XL, 0x01     ; 2208 E0A1
          rcall  avr229C      ; 2209 D092
          ldi    XL, 0x41     ; 220A E4A1
          ldi    XH, 0x06     ; 220B E0B6
          rcall  avr22E1      ; 220C D0D4
          movw   XL YL        ; 220D 01DE
          subi   XL, 0x94     ; 220E 59A4
          sbci   XH, 0xFE     ; 220F 4FBE
          ld     r0, X+       ; 2210 900D
          ld     XH, X        ; 2211 91BC
          mov    XL, r0       ; 2212 2DA0
          cpi    XL, 0x64     ; 2213 36A4
          ldi    ZL, 0x00     ; 2214 E0E0
          cpc    XH, ZL       ; 2215 07BE
           brsh  avr221A      ; 2216 F418
          ldi    XL, 0xB3     ; 2217 EBA3
          ldi    XH, 0x02     ; 2218 E0B2
          rcall  avr22F0      ; 2219 D0D6
avr221A:  ldi    ZL, 0x40     ; 221A E4E0
          sts    0x007C, ZL   ; 221B 93E0 007C
          ldd    ZL, Y+18     ; 221D 89EA
          ldd    ZH, Y+19     ; 221E 89FB
          ldd    r22, Y+20    ; 221F 896C
          ldd    r23, Y+21    ; 2220 897D
          subi   ZL, 0xFF     ; 2221 5FEF
          sbci   ZH, 0xFF     ; 2222 4FFF
          sbci   r22, 0xFF    ; 2223 4F6F
          sbci   r23, 0xFF    ; 2224 4F7F
          std    Y+18, ZL     ; 2225 8BEA
          std    Y+19, ZH     ; 2226 8BFB
          std    Y+20, r22    ; 2227 8B6C
          std    Y+21, r23    ; 2228 8B7D
          lds    ZL, 0x0624   ; 2229 91E0 0624
          cpi    ZL, 0x00     ; 222B 30E0
           breq  avr2230      ; 222C F019
          ldi    ZL, 0x5D     ; 222D E5ED
          ldi    ZH, 0x00     ; 222E E0F0
          rjmp   avr2231      ; 222F C001
avr2230:  movw   ZL r4        ; 2230 01F2
avr2231:  movw   r12 ZL       ; 2231 016F
          ldd    XL, Y+18     ; 2232 89AA
          ldd    XH, Y+19     ; 2233 89BB
          ldd    r24, Y+20    ; 2234 898C
          ldd    r25, Y+21    ; 2235 899D
          clr    r22          ; 2236 2766
          clr    r23          ; 2237 2777
          call   avr2785      ; 2238 940E 2785
          cpi    ZL, 0x00     ; 223A 30E0
          ldi    XL, 0x03     ; 223B E0A3
          cpc    ZH, XL       ; 223C 07FA
          ldi    XL, 0x00     ; 223D E0A0
          cpc    r22, XL      ; 223E 076A
          ldi    XL, 0x00     ; 223F E0A0
          cpc    r23, XL      ; 2240 077A
           brlo  avr225C      ; 2241 F0D0
          ldi    XL, 0x04     ; 2242 E0A4
          ldi    XH, 0x00     ; 2243 E0B0
          call   avr27CC      ; 2244 940E 27CC
          adiw   ZL, 0x01     ; 2246 9631
          call   avr27DC      ; 2247 940E 27DC
          ldi    XL, 0x49     ; 2249 E4A9
          ldi    XH, 0x05     ; 224A E0B5
          ld     ZL, X+       ; 224B 91ED
          ld     ZH, X+       ; 224C 91FD
          adiw   ZL, 0x01     ; 224D 9631
          st     -X, ZH       ; 224E 93FE
          st     -X, ZL       ; 224F 93EE
          ldi    ZL, 0x00     ; 2250 E0E0
          std    Y+18, ZL     ; 2251 8BEA
          std    Y+19, ZL     ; 2252 8BEB
          std    Y+20, ZL     ; 2253 8BEC
          std    Y+21, ZL     ; 2254 8BED
          ldi    XL, 0x17     ; 2255 E1A7
          ldi    XH, 0x06     ; 2256 E0B6
          ld     ZL, X+       ; 2257 91ED
          ld     ZH, X+       ; 2258 91FD
          adiw   ZL, 0x01     ; 2259 9631
          st     -X, ZH       ; 225A 93FE
          st     -X, ZL       ; 225B 93EE
avr225C:  jmp    avr13FE      ; 225C 940C 13FE
avr225E:  adiw   YL, 0x3F     ; 225E 96EF
          adiw   YL, 0x37     ; 225F 96E7
          subi   YH, 0xFF     ; 2260 5FDF
avr2261:  rjmp   $            ; 2261 CFFF
avr2262:  st     -Y, XL       ; 2262 93AA
          ld     ZL, Y        ; 2263 81E8
          andi   ZL, 0x10     ; 2264 71E0
           breq  avr2268      ; 2265 F011
          sbi    USR, 2       ; 2266 9A5A
          rjmp   avr2269      ; 2267 C001
avr2268:  cbi    USR, 2       ; 2268 985A
avr2269:  ld     ZL, Y        ; 2269 81E8
          andi   ZL, 0x20     ; 226A 72E0
           breq  avr226E      ; 226B F011
          sbi    USR, 3       ; 226C 9A5B
          rjmp   avr226F      ; 226D C001
avr226E:  cbi    USR, 3       ; 226E 985B
avr226F:  ld     ZL, Y        ; 226F 81E8
          andi   ZL, 0x40     ; 2270 74E0
           breq  avr2274      ; 2271 F011
          sbi    USR, 4       ; 2272 9A5C
          rjmp   avr2275      ; 2273 C001
avr2274:  cbi    USR, 4       ; 2274 985C
avr2275:  ld     ZL, Y        ; 2275 81E8
          andi   ZL, 0x80     ; 2276 78E0
           breq  avr227A      ; 2277 F011
          sbi    ?0x05?, 0    ; 2278 9A28
          rjmp   avr227B      ; 2279 C001
avr227A:  cbi    ?0x05?, 0    ; 227A 9828
avr227B:  ldi    r24, 0x21    ; 227B E281
avr227C:  dec    r24          ; 227C 958A
           brne  avr227C      ; 227D F7F1
          sbi    USR, 1       ; 227E 9A59
          ldi    r24, 0x21    ; 227F E281
avr2280:  dec    r24          ; 2280 958A
           brne  avr2280      ; 2281 F7F1
          cbi    USR, 1       ; 2282 9859
          ldi    r24, 0x21    ; 2283 E281
avr2284:  dec    r24          ; 2284 958A
           brne  avr2284      ; 2285 F7F1
          rjmp   avr233D      ; 2286 C0B6
avr2287:  st     -Y, XL       ; 2287 93AA
          ld     XL, Y        ; 2288 81A8
          rcall  avr2262      ; 2289 DFD8
          ld     ZL, Y        ; 228A 81E8
          swap   ZL           ; 228B 95E2
          st     Y, ZL        ; 228C 83E8
          ld     XL, Y        ; 228D 81A8
          rcall  avr2262      ; 228E DFD3
          ldi    r24, 0xFA    ; 228F EF8A
          ldi    r25, 0x00    ; 2290 E090
avr2291:  sbiw   r24, 0x01    ; 2291 9701
           brne  avr2291      ; 2292 F7F1
          rjmp   avr233D      ; 2293 C0A9
avr2294:  st     -Y, XL       ; 2294 93AA
          ldd    XL, Y+1      ; 2295 81A9
          rcall  avr2287      ; 2296 DFF0
          sbi    USR, 0       ; 2297 9A58
          ld     XL, Y        ; 2298 81A8
          rcall  avr2287      ; 2299 DFED
          cbi    USR, 0       ; 229A 9858
          rjmp   avr22AB      ; 229B C00F
avr229C:  st     -Y, XL       ; 229C 93AA
          ld     ZL, Y        ; 229D 81E8
          ldi    ZH, 0x00     ; 229E E0F0
          subi   ZL, 0x88     ; 229F 58E8
          sbci   ZH, 0xF9     ; 22A0 4FF9
          ld     ZL, Z        ; 22A1 81E0
          ldd    XL, Y+1      ; 22A2 81A9
          add    XL, ZL       ; 22A3 0FAE
          rcall  avr2287      ; 22A4 DFE2
          ldd    ZL, Y+1      ; 22A5 81E9
          sts    0x067C, ZL   ; 22A6 93E0 067C
          ld     ZL, Y        ; 22A8 81E8
          sts    0x067D, ZL   ; 22A9 93E0 067D
avr22AB:  adiw   YL, 0x02     ; 22AB 9622
          ret                 ; 22AC 9508
************************************************ Return from Subroutine


avr22AD:  ldi    XL, 0x02     ; 22AD E0A2
          rcall  avr2287      ; 22AE DFD8
          ldi    XL, 0x03     ; 22AF E0A3
          ldi    XH, 0x00     ; 22B0 E0B0
          call   avr2571      ; 22B1 940E 2571
          ldi    XL, 0x0C     ; 22B3 E0AC
          rcall  avr2287      ; 22B4 DFD2
          ldi    XL, 0x01     ; 22B5 E0A1
          rcall  avr2287      ; 22B6 DFD0
          ldi    XL, 0x03     ; 22B7 E0A3
          ldi    XH, 0x00     ; 22B8 E0B0
          call   avr2571      ; 22B9 940E 2571
          ldi    ZL, 0x00     ; 22BB E0E0
          sts    0x067D, ZL   ; 22BC 93E0 067D
          sts    0x067C, ZL   ; 22BE 93E0 067C
          ret                 ; 22C0 9508
************************************************ Return from Subroutine
avr22C1:  st     -Y, XL       ; 22C1 93AA
          ld     XL, Y        ; 22C2 81A8
          cpi    XL, 0x0A     ; 22C3 30AA
           breq  avr22CB      ; 22C4 F031
          lds    ZL, 0x067E   ; 22C5 91E0 067E
          lds    XL, 0x067C   ; 22C7 91A0 067C
          cp     XL, ZL       ; 22C9 17AE
           brlo  avr22D7      ; 22CA F060
avr22CB:  ldi    ZL, 0x00     ; 22CB E0E0
          st     -Y, ZL       ; 22CC 93EA
          lds    XL, 0x067D   ; 22CD 91A0 067D
          subi   XL, 0xFF     ; 22CF 5FAF
          sts    0x067D, XL   ; 22D0 93A0 067D
          rcall  avr229C      ; 22D2 DFC9
          ld     XL, Y        ; 22D3 81A8
          cpi    XL, 0x0A     ; 22D4 30AA
           brne  avr22D7      ; 22D5 F409
          rjmp   avr233D      ; 22D6 C066
avr22D7:  lds    ZL, 0x067C   ; 22D7 91E0 067C
          subi   ZL, 0xFF     ; 22D9 5FEF
          sts    0x067C, ZL   ; 22DA 93E0 067C
          sbi    USR, 0       ; 22DC 9A58
          ld     XL, Y        ; 22DD 81A8
          rcall  avr2287      ; 22DE DFA8
          cbi    USR, 0       ; 22DF 9858
          rjmp   avr233D      ; 22E0 C05C
avr22E1:  st     -Y, XH       ; 22E1 93BA
          st     -Y, XL       ; 22E2 93AA
          st     -Y, r17      ; 22E3 931A
avr22E4:  ldd    XL, Y+1      ; 22E4 81A9
          ldd    XH, Y+2      ; 22E5 81BA
          ld     ZL, X+       ; 22E6 91ED
          std    Y+1, XL      ; 22E7 83A9
          std    Y+2, XH      ; 22E8 83BA
          mov    r17, ZL      ; 22E9 2F1E
          cpi    ZL, 0x00     ; 22EA 30E0
           breq  avr22EF      ; 22EB F019
          mov    XL, r17      ; 22EC 2FA1
          rcall  avr22C1      ; 22ED DFD3
          rjmp   avr22E4      ; 22EE CFF5
avr22EF:  rjmp   avr2300      ; 22EF C010
avr22F0:  st     -Y, XH       ; 22F0 93BA
          st     -Y, XL       ; 22F1 93AA
          st     -Y, r17      ; 22F2 931A
avr22F3:  ldd    ZL, Y+1      ; 22F3 81E9
          ldd    ZH, Y+2      ; 22F4 81FA
          adiw   ZL, 0x01     ; 22F5 9631
          std    Y+1, ZL      ; 22F6 83E9
          std    Y+2, ZH      ; 22F7 83FA
          sbiw   ZL, 0x01     ; 22F8 9731
          lpm    ZL, Z        ; 22F9 91E4
          mov    r17, ZL      ; 22FA 2F1E
          cpi    ZL, 0x00     ; 22FB 30E0
           breq  avr2300      ; 22FC F019
          mov    XL, r17      ; 22FD 2FA1
          rcall  avr22C1      ; 22FE DFC2
          rjmp   avr22F3      ; 22FF CFF3
avr2300:  ld     r17, Y       ; 2300 8118
          adiw   YL, 0x03     ; 2301 9623
          ret                 ; 2302 9508
************************************************ Return from Subroutine
avr2303:  st     -Y, XL       ; 2303 93AA
          sbi    UCR, 2       ; 2304 9A52
          sbi    UCR, 3       ; 2305 9A53
          sbi    UCR, 4       ; 2306 9A54
          sbi    ?0x04?, 0    ; 2307 9A20
          sbi    UCR, 1       ; 2308 9A51
          sbi    UCR, 0       ; 2309 9A50
          sbi    UCR, 7       ; 230A 9A57
          cbi    USR, 1       ; 230B 9859
          cbi    USR, 0       ; 230C 9858
          cbi    USR, 7       ; 230D 985F
          ld     ZL, Y        ; 230E 81E8
          sts    0x067E, ZL   ; 230F 93E0 067E
          subi   ZL, 0x80     ; 2311 58E0
          sts    0x067A, ZL   ; 2312 93E0 067A
          ld     ZL, Y        ; 2314 81E8
          subi   ZL, 0x40     ; 2315 54E0
          sts    0x067B, ZL   ; 2316 93E0 067B
          ldi    XL, 0x14     ; 2318 E1A4
          ldi    XH, 0x00     ; 2319 E0B0
          call   avr2571      ; 231A 940E 2571
          ldi    XL, 0x30     ; 231C E3A0
          rcall  avr2262      ; 231D DF44
          ldi    r24, 0xF4    ; 231E EF84
          ldi    r25, 0x01    ; 231F E091
avr2320:  sbiw   r24, 0x01    ; 2320 9701
           brne  avr2320      ; 2321 F7F1
          ldi    XL, 0x30     ; 2322 E3A0
          rcall  avr2262      ; 2323 DF3E
          ldi    r24, 0xF4    ; 2324 EF84
          ldi    r25, 0x01    ; 2325 E091
avr2326:  sbiw   r24, 0x01    ; 2326 9701
           brne  avr2326      ; 2327 F7F1
          ldi    XL, 0x30     ; 2328 E3A0
          rcall  avr2262      ; 2329 DF38
          ldi    r24, 0xF4    ; 232A EF84
          ldi    r25, 0x01    ; 232B E091
avr232C:  sbiw   r24, 0x01    ; 232C 9701
           brne  avr232C      ; 232D F7F1
          ldi    XL, 0x20     ; 232E E2A0
          rcall  avr2262      ; 232F DF32
          ldi    r24, 0xF4    ; 2330 EF84
          ldi    r25, 0x01    ; 2331 E091
avr2332:  sbiw   r24, 0x01    ; 2332 9701
           brne  avr2332      ; 2333 F7F1
          ldi    XL, 0x28     ; 2334 E2A8
          rcall  avr2287      ; 2335 DF51
          ldi    XL, 0x04     ; 2336 E0A4
          rcall  avr2287      ; 2337 DF4F
          ldi    XL, 0x85     ; 2338 E8A5
          rcall  avr2287      ; 2339 DF4D
          ldi    XL, 0x06     ; 233A E0A6
          rcall  avr2287      ; 233B DF4B
          rcall  avr22AD      ; 233C DF70
avr233D:  adiw   YL, 0x01     ; 233D 9621
          ret                 ; 233E 9508
************************************************ Return from Subroutine
          st     -Y, XH       ; 233F 93BA
          st     -Y, XL       ; 2340 93AA
          st     -Y, r17      ; 2341 931A
          st     -Y, r16      ; 2342 930A
          ldd    XL, Y+2      ; 2343 81AA
          ldd    XH, Y+3      ; 2344 81BB
          adiw   XL, 0x02     ; 2345 9612
          call   avr27AD      ; 2346 940E 27AD
          sbiw   ZL, 0x00     ; 2348 9730
           breq  avr2375      ; 2349 F159
          ldd    XL, Y+2      ; 234A 81AA
          ldd    XH, Y+3      ; 234B 81BB
          adiw   XL, 0x04     ; 234C 9614
          call   avr27AD      ; 234D 940E 27AD
          movw   r16 ZL       ; 234F 018F
          sbiw   ZL, 0x00     ; 2350 9730
           breq  avr235E      ; 2351 F061
          cpi    r16, 0x02    ; 2352 3002
          ldi    ZL, 0x00     ; 2353 E0E0
          cpc    r17, ZL      ; 2354 071E
           brlo  avr2369      ; 2355 F098
          movw   ZL r16       ; 2356 01F8
          sbiw   ZL, 0x01     ; 2357 9731
          movw   r16 ZL       ; 2358 018F
          ldd    XL, Y+2      ; 2359 81AA
          ldd    XH, Y+3      ; 235A 81BB
          adiw   XL, 0x04     ; 235B 9614
          st     X+, ZL       ; 235C 93ED
          st     X, ZH        ; 235D 93FC
avr235E:  ldd    XL, Y+2      ; 235E 81AA
          ldd    XH, Y+3      ; 235F 81BB
          adiw   XL, 0x02     ; 2360 9612
          ld     ZL, X+       ; 2361 91ED
          ld     ZH, X+       ; 2362 91FD
          adiw   ZL, 0x01     ; 2363 9631
          st     -X, ZH       ; 2364 93FE
          st     -X, ZL       ; 2365 93EE
          sbiw   ZL, 0x01     ; 2366 9731
          ldd    XL, Y+4      ; 2367 81AC
          st     Z, XL        ; 2368 83A0
avr2369:  ldd    XL, Y+2      ; 2369 81AA
          ldd    XH, Y+3      ; 236A 81BB
          call   avr27AD      ; 236B 940E 27AD
          tst    ZH           ; 236D 23FF
           brmi  avr2374      ; 236E F02A
          ld     ZL, X+       ; 236F 91ED
          ld     ZH, X+       ; 2370 91FD
          adiw   ZL, 0x01     ; 2371 9631
          st     -X, ZH       ; 2372 93FE
          st     -X, ZL       ; 2373 93EE
avr2374:  rjmp   avr237B      ; 2374 C006
avr2375:  ldd    XL, Y+2      ; 2375 81AA
          ldd    XH, Y+3      ; 2376 81BB
          ldi    ZL, 0xFF     ; 2377 EFEF
          ldi    ZH, 0xFF     ; 2378 EFFF
          st     X+, ZL       ; 2379 93ED
          st     X, ZH        ; 237A 93FC
avr237B:  ldd    r17, Y+1     ; 237B 8119
          ld     r16, Y       ; 237C 8108
          adiw   YL, 0x05     ; 237D 9625
          ret                 ; 237E 9508
************************************************ Return from Subroutine
avr237F:  st     -Y, XH       ; 237F 93BA
          st     -Y, XL       ; 2380 93AA
          sbiw   YL, 0x04     ; 2381 9724
          call   avr27FB      ; 2382 940E 27FB
          ldi    r17, 0x00    ; 2384 E010
          ldd    XL, Y+10     ; 2385 85AA
          ldd    XH, Y+11     ; 2386 85BB
          ldi    ZL, 0x00     ; 2387 E0E0
          ldi    ZH, 0x00     ; 2388 E0F0
          st     X+, ZL       ; 2389 93ED
          st     X, ZH        ; 238A 93FC
avr238B:  ldd    ZL, Y+16     ; 238B 89E8
          ldd    ZH, Y+17     ; 238C 89F9
          adiw   ZL, 0x01     ; 238D 9631
          std    Y+16, ZL     ; 238E 8BE8
          std    Y+17, ZH     ; 238F 8BF9
          sbiw   ZL, 0x01     ; 2390 9731
          lpm    ZL, Z        ; 2391 91E4
          mov    r19, ZL      ; 2392 2F3E
          cpi    ZL, 0x00     ; 2393 30E0
           brne  avr2396      ; 2394 F409
          rjmp   avr2483      ; 2395 C0ED
avr2396:  mov    ZL, r17      ; 2396 2FE1
          cpi    ZL, 0x00     ; 2397 30E0
           brne  avr23A4      ; 2398 F459
          cpi    r19, 0x25    ; 2399 3235
           brne  avr239D      ; 239A F411
          ldi    r17, 0x01    ; 239B E011
          rjmp   avr23A3      ; 239C C006
avr239D:  st     -Y, r19      ; 239D 933A
          ldd    XL, Y+11     ; 239E 85AB
          ldd    XH, Y+12     ; 239F 85BC
          ldd    ZL, Y+13     ; 23A0 85ED
          ldd    ZH, Y+14     ; 23A1 85FE
          icall               ; 23A2 9509
avr23A3:  rjmp   avr2482      ; 23A3 C0DE
avr23A4:  cpi    ZL, 0x01     ; 23A4 30E1
           brne  avr23BB      ; 23A5 F4A9
          cpi    r19, 0x25    ; 23A6 3235
           brne  avr23AF      ; 23A7 F439
          st     -Y, r19      ; 23A8 933A
          ldd    XL, Y+11     ; 23A9 85AB
          ldd    XH, Y+12     ; 23AA 85BC
          ldd    ZL, Y+13     ; 23AB 85ED
          ldd    ZH, Y+14     ; 23AC 85FE
          icall               ; 23AD 9509
          rjmp   avr2481      ; 23AE C0D2
avr23AF:  ldi    r17, 0x02    ; 23AF E012
          ldi    r18, 0x00    ; 23B0 E020
          ldi    r16, 0x00    ; 23B1 E000
          cpi    r19, 0x2B    ; 23B2 323B
           brne  avr23B6      ; 23B3 F411
          ldi    r18, 0x2B    ; 23B4 E22B
          rjmp   avr2482      ; 23B5 C0CC
avr23B6:  cpi    r19, 0x20    ; 23B6 3230
           brne  avr23BA      ; 23B7 F411
          ldi    r18, 0x20    ; 23B8 E220
          rjmp   avr2482      ; 23B9 C0C8
avr23BA:  rjmp   avr23BD      ; 23BA C002
avr23BB:  cpi    ZL, 0x02     ; 23BB 30E2
           brne  avr23C3      ; 23BC F431
avr23BD:  cpi    r19, 0x30    ; 23BD 3330
           brne  avr23C2      ; 23BE F419
          ori    r16, 0x10    ; 23BF 6100
          ldi    r17, 0x05    ; 23C0 E015
          rjmp   avr2482      ; 23C1 C0C0
avr23C2:  rjmp   avr23C6      ; 23C2 C003
avr23C3:  cpi    ZL, 0x05     ; 23C3 30E5
           breq  avr23C6      ; 23C4 F009
          rjmp   avr2482      ; 23C5 C0BC
avr23C6:  mov    ZL, r19      ; 23C6 2FE3
          cpi    ZL, 0x63     ; 23C7 36E3
           brne  avr23D6      ; 23C8 F469
          ldd    ZL, Y+14     ; 23C9 85EE
          ldd    ZH, Y+15     ; 23CA 85FF
          sbiw   ZL, 0x04     ; 23CB 9734
          std    Y+14, ZL     ; 23CC 87EE
          std    Y+15, ZH     ; 23CD 87FF
          ldd    XL, Z+4      ; 23CE 81A4
          st     -Y, XL       ; 23CF 93AA
          ldd    XL, Y+11     ; 23D0 85AB
          ldd    XH, Y+12     ; 23D1 85BC
          ldd    ZL, Y+13     ; 23D2 85ED
          ldd    ZH, Y+14     ; 23D3 85FE
          icall               ; 23D4 9509
          rjmp   avr2481      ; 23D5 C0AB
avr23D6:  cpi    ZL, 0x73     ; 23D6 37E3
           brne  avr23F4      ; 23D7 F4E1
          ldd    ZL, Y+14     ; 23D8 85EE
          ldd    ZH, Y+15     ; 23D9 85FF
          sbiw   ZL, 0x04     ; 23DA 9734
          std    Y+14, ZL     ; 23DB 87EE
          std    Y+15, ZH     ; 23DC 87FF
          ldd    XL, Y+14     ; 23DD 85AE
          ldd    XH, Y+15     ; 23DE 85BF
          adiw   XL, 0x04     ; 23DF 9614
          call   avr27AD      ; 23E0 940E 27AD
          std    Y+6, ZL      ; 23E2 83EE
          std    Y+7, ZH      ; 23E3 83FF
avr23E4:  ldd    XL, Y+6      ; 23E4 81AE
          ldd    XH, Y+7      ; 23E5 81BF
          ld     ZL, X+       ; 23E6 91ED
          std    Y+6, XL      ; 23E7 83AE
          std    Y+7, XH      ; 23E8 83BF
          mov    r19, ZL      ; 23E9 2F3E
          cpi    ZL, 0x00     ; 23EA 30E0
           breq  avr23F3      ; 23EB F039
          st     -Y, r19      ; 23EC 933A
          ldd    XL, Y+11     ; 23ED 85AB
          ldd    XH, Y+12     ; 23EE 85BC
          ldd    ZL, Y+13     ; 23EF 85ED
          ldd    ZH, Y+14     ; 23F0 85FE
          icall               ; 23F1 9509
          rjmp   avr23E4      ; 23F2 CFF1
avr23F3:  rjmp   avr2481      ; 23F3 C08D
avr23F4:  cpi    ZL, 0x70     ; 23F4 37E0
           brne  avr2414      ; 23F5 F4F1
          ldd    ZL, Y+14     ; 23F6 85EE
          ldd    ZH, Y+15     ; 23F7 85FF
          sbiw   ZL, 0x04     ; 23F8 9734
          std    Y+14, ZL     ; 23F9 87EE
          std    Y+15, ZH     ; 23FA 87FF
          ldd    XL, Y+14     ; 23FB 85AE
          ldd    XH, Y+15     ; 23FC 85BF
          adiw   XL, 0x04     ; 23FD 9614
          call   avr27AD      ; 23FE 940E 27AD
          std    Y+6, ZL      ; 2400 83EE
          std    Y+7, ZH      ; 2401 83FF
avr2402:  ldd    ZL, Y+6      ; 2402 81EE
          ldd    ZH, Y+7      ; 2403 81FF
          adiw   ZL, 0x01     ; 2404 9631
          std    Y+6, ZL      ; 2405 83EE
          std    Y+7, ZH      ; 2406 83FF
          sbiw   ZL, 0x01     ; 2407 9731
          lpm    ZL, Z        ; 2408 91E4
          mov    r19, ZL      ; 2409 2F3E
          cpi    ZL, 0x00     ; 240A 30E0
           breq  avr2413      ; 240B F039
          st     -Y, r19      ; 240C 933A
          ldd    XL, Y+11     ; 240D 85AB
          ldd    XH, Y+12     ; 240E 85BC
          ldd    ZL, Y+13     ; 240F 85ED
          ldd    ZH, Y+14     ; 2410 85FE
          icall               ; 2411 9509
          rjmp   avr2402      ; 2412 CFEF
avr2413:  rjmp   avr2481      ; 2413 C06D
avr2414:  cpi    ZL, 0x64     ; 2414 36E4
           breq  avr2418      ; 2415 F011
          cpi    ZL, 0x69     ; 2416 36E9
           brne  avr241A      ; 2417 F411
avr2418:  ori    r16, 0x01    ; 2418 6001
          rjmp   avr241C      ; 2419 C002
avr241A:  cpi    ZL, 0x75     ; 241A 37E5
           brne  avr241F      ; 241B F419
avr241C:  ldi    ZL, 0x62     ; 241C E6E2
          ldi    ZH, 0x00     ; 241D E0F0
          rjmp   avr2428      ; 241E C009
avr241F:  cpi    ZL, 0x58     ; 241F 35E8
           brne  avr2423      ; 2420 F411
          ori    r16, 0x02    ; 2421 6002
          rjmp   avr2426      ; 2422 C003
avr2423:  cpi    ZL, 0x78     ; 2423 37E8
           breq  avr2426      ; 2424 F009
          rjmp   avr2481      ; 2425 C05B
avr2426:  ldi    ZL, 0x6C     ; 2426 E6EC
          ldi    ZH, 0x00     ; 2427 E0F0
avr2428:  std    Y+6, ZL      ; 2428 83EE
          std    Y+7, ZH      ; 2429 83FF
          sbrs   r16, 0       ; 242A FF00
          rjmp   avr2446      ; 242B C01A
          ldd    ZL, Y+14     ; 242C 85EE
          ldd    ZH, Y+15     ; 242D 85FF
          sbiw   ZL, 0x04     ; 242E 9734
          std    Y+14, ZL     ; 242F 87EE
          std    Y+15, ZH     ; 2430 87FF
          ldd    XL, Y+14     ; 2431 85AE
          ldd    XH, Y+15     ; 2432 85BF
          adiw   XL, 0x04     ; 2433 9614
          ld     r20, X+      ; 2434 914D
          ld     r21, X       ; 2435 915C
          tst    r21          ; 2436 2355
           brpl  avr243D      ; 2437 F42A
          movw   ZL r20       ; 2438 01FA
          call   avr2743      ; 2439 940E 2743
          movw   r20 ZL       ; 243B 01AF
          ldi    r18, 0x2D    ; 243C E22D
avr243D:  cpi    r18, 0x00    ; 243D 3020
           breq  avr2445      ; 243E F031
          st     -Y, r18      ; 243F 932A
          ldd    XL, Y+11     ; 2440 85AB
          ldd    XH, Y+12     ; 2441 85BC
          ldd    ZL, Y+13     ; 2442 85ED
          ldd    ZH, Y+14     ; 2443 85FE
          icall               ; 2444 9509
avr2445:  rjmp   avr2450      ; 2445 C00A
avr2446:  ldd    ZL, Y+14     ; 2446 85EE      // ldd - Load Indirect From Data Space to Register using Index Z
          ldd    ZH, Y+15     ; 2447 85FF      // ldd - Load Indirect From Data Space to Register using Index Z
          sbiw   ZL, 0x04     ; 2448 9734      // sbiw – Subtract Immediate from Word
          std    Y+14, ZL     ; 2449 87EE      // std – Store Indirect From Register to Data Space using Index Z
          std    Y+15, ZH     ; 244A 87FF      // std – Store Indirect From Register to Data Space using Index Z
          ldd    XL, Y+14     ; 244B 85AE      // ldd - Load Indirect From Data Space to Register using Index Z
          ldd    XH, Y+15     ; 244C 85BF      // ldd - Load Indirect From Data Space to Register using Index Z
          adiw   XL, 0x04     ; 244D 9614      // adiw - Add Immediate to Word
          ld     r20, X+      ; 244E 914D      // ld - Load Indirect from Data Space to Register using Index X
          ld     r21, X       ; 244F 915C      // ld - Load Indirect from Data Space to Register using Index X
avr2450:  ldi    r19, 0x30    ; 2450 E330
          ldd    ZL, Y+6      ; 2451 81EE
          ldd    ZH, Y+7      ; 2452 81FF
          call   avr27B1      ; 2453 940E 27B1    // Poziva rutinu pre ispisa na LCD
          std    Y+8, ZL      ; 2455 87E8
          std    Y+9, ZH      ; 2456 87F9
          ldd    ZL, Y+6      ; 2457 81EE
          ldd    ZH, Y+7      ; 2458 81FF
          adiw   ZL, 0x02     ; 2459 9632
          std    Y+6, ZL      ; 245A 83EE
          std    Y+7, ZH      ; 245B 83FF
avr245C:  ldd    ZL, Y+8      ; 245C 85E8
          ldd    ZH, Y+9      ; 245D 85F9
          cp     r20, ZL      ; 245E 174E
          cpc    r21, ZH      ; 245F 075F
           brlo  avr2467      ; 2460 F030
          subi   r19, 0xFF    ; 2461 5F3F
          ldd    XL, Y+8      ; 2462 85A8
          ldd    XH, Y+9      ; 2463 85B9
          sub    r20, XL      ; 2464 1B4A
          sbc    r21, XH      ; 2465 0B5B
          rjmp   avr245C      ; 2466 CFF5
avr2467:  sbrc   r16, 4       ; 2467 FD04
          rjmp   avr246F      ; 2468 C006
          cpi    r19, 0x31    ; 2469 3331
           brsh  avr246F      ; 246A F420
          ldd    XL, Y+8      ; 246B 85A8
          ldd    XH, Y+9      ; 246C 85B9
          sbiw   XL, 0x01     ; 246D 9711
           brne  avr247D      ; 246E F471
avr246F:  ori    r16, 0x10    ; 246F 6100
          cpi    r19, 0x3A    ; 2470 333A
           brlo  avr2477      ; 2471 F028
          sbrs   r16, 1       ; 2472 FF01
          rjmp   avr2476      ; 2473 C002
          subi   r19, 0xF9    ; 2474 5F39
          rjmp   avr2477      ; 2475 C001
avr2476:  subi   r19, 0xD9    ; 2476 5D39
avr2477:  st     -Y, r19      ; 2477 933A
          ldd    XL, Y+11     ; 2478 85AB
          ldd    XH, Y+12     ; 2479 85BC
          ldd    ZL, Y+13     ; 247A 85ED
          ldd    ZH, Y+14     ; 247B 85FE
          icall               ; 247C 9509
avr247D:  ldd    XL, Y+8      ; 247D 85A8
          ldd    XH, Y+9      ; 247E 85B9
          sbiw   XL, 0x02     ; 247F 9712
           brsh  avr2450      ; 2480 F678
avr2481:  ldi    r17, 0x00    ; 2481 E010
avr2482:  rjmp   avr238B      ; 2482 CF08
avr2483:  ldd    XL, Y+10     ; 2483 85AA
          ldd    XH, Y+11     ; 2484 85BB
          call   avr27AD      ; 2485 940E 27AD
          call   avr2802      ; 2487 940E 2802
          adiw   YL, 0x12     ; 2489 9662
          ret                 ; 248A 9508
************************************************ Return from Subroutine
avr248B:  push   r15          ; 248B 92FF
          mov    r15, r24     ; 248C 2EF8
          sbiw   YL, 0x06     ; 248D 9726
          call   avr27FD      ; 248E 940E 27FD
          movw   XL YL        ; 2490 01DE
          adiw   XL, 0x0C     ; 2491 961C
          call   avr2735      ; 2492 940E 2735
          call   avr27AD      ; 2494 940E 27AD
          sbiw   ZL, 0x00     ; 2496 9730
           brne  avr249B      ; 2497 F419
          ldi    ZL, 0xFF     ; 2498 EFEF
          ldi    ZH, 0xFF     ; 2499 EFFF
          rjmp   avr24C2      ; 249A C027
avr249B:  movw   XL YL        ; 249B 01DE
          adiw   XL, 0x06     ; 249C 9616
          call   avr2735      ; 249D 940E 2735
          movw   r16 XL       ; 249F 018D
          movw   XL YL        ; 24A0 01DE
          adiw   XL, 0x0C     ; 24A1 961C
          call   avr2735      ; 24A2 940E 2735
          call   avr27AD      ; 24A4 940E 27AD
          std    Y+6, ZL      ; 24A6 83EE
          std    Y+7, ZH      ; 24A7 83FF
          ldi    ZL, 0x00     ; 24A8 E0E0
          std    Y+8, ZL      ; 24A9 87E8
          std    Y+9, ZL      ; 24AA 87E9
          movw   XL YL        ; 24AB 01DE
          adiw   XL, 0x0A     ; 24AC 961A
          call   avr2735      ; 24AD 940E 2735
          call   avr27AD      ; 24AF 940E 27AD
          st     -Y, ZH       ; 24B1 93FA
          st     -Y, ZL       ; 24B2 93EA
          st     -Y, r17      ; 24B3 931A
          st     -Y, r16      ; 24B4 930A
          ldi    ZL, 0x3F     ; 24B5 E3EF
          ldi    ZH, 0x23     ; 24B6 E2F3
          st     -Y, ZH       ; 24B7 93FA
          st     -Y, ZL       ; 24B8 93EA
          movw   XL YL        ; 24B9 01DE
          adiw   XL, 0x0A     ; 24BA 961A
          rcall  avr237F      ; 24BB DEC3
          movw   r18 ZL       ; 24BC 019F
          ldd    XL, Y+6      ; 24BD 81AE
          ldd    XH, Y+7      ; 24BE 81BF
          ldi    ZL, 0x00     ; 24BF E0E0
          st     X, ZL        ; 24C0 93EC
          movw   ZL r18       ; 24C1 01F9
avr24C2:  call   avr2804      ; 24C2 940E 2804
          adiw   YL, 0x0A     ; 24C4 962A
          pop    r15          ; 24C5 90FF
          ret                 ; 24C6 9508
************************************************ Return from Subroutine
avr24C7:  call   avr27BA      ; 24C7 940E 27BA
          sbiw   YL, 0x04     ; 24C9 9724
          st     -Y, r17      ; 24CA 931A
          st     -Y, r16      ; 24CB 930A
          ldd    XL, Y+6      ; 24CC 81AE
          ldd    XH, Y+7      ; 24CD 81BF
          ldd    r24, Y+8     ; 24CE 8588
          ldd    r25, Y+9     ; 24CF 8599
          call   avr27F5      ; 24D0 940E 27F5
           brlt  avr24D8      ; 24D2 F02C
          ldi    ZL, 0xFF     ; 24D3 EFEF
          ldi    ZH, 0xFF     ; 24D4 EFFF
          ldi    r22, 0x7F    ; 24D5 E76F
          ldi    r23, 0xFF    ; 24D6 EF7F
          rjmp   avr256D      ; 24D7 C095
avr24D8:  ldd    ZL, Y+6      ; 24D8 81EE
          ldd    ZH, Y+7      ; 24D9 81FF
          ldd    r22, Y+8     ; 24DA 8568
          ldd    r23, Y+9     ; 24DB 8579
          call   avr27B5      ; 24DC 940E 27B5
          in     XL, SPL      ; 24DE B7AD
          in     XH, SPH      ; 24DF B7BE
          sbiw   XL, 0x01     ; 24E0 9711
          push   r17          ; 24E1 931F
          push   r16          ; 24E2 930F
          call   avr257B      ; 24E3 940E 257B
          pop    r16          ; 24E5 910F
          pop    r17          ; 24E6 911F
          std    Y+6, ZL      ; 24E7 83EE
          std    Y+7, ZH      ; 24E8 83FF
          std    Y+8, r22     ; 24E9 8768
          std    Y+9, r23     ; 24EA 8779
          ldd    XL, Y+6      ; 24EB 81AE
          ldd    XH, Y+7      ; 24EC 81BF
          ldd    r24, Y+8     ; 24ED 8588
          ldd    r25, Y+9     ; 24EE 8599
          ldi    ZL, 0xF3     ; 24EF EFE3
          ldi    ZH, 0x04     ; 24F0 E0F4
          ldi    r22, 0x35    ; 24F1 E365
          ldi    r23, 0x3F    ; 24F2 E37F
          call   avr2715      ; 24F3 940E 2715
           brsh  avr2502      ; 24F5 F460
          ldd    ZL, Y+6      ; 24F6 81EE
          ldd    ZH, Y+7      ; 24F7 81FF
          ldd    r22, Y+8     ; 24F8 8568
          ldd    r23, Y+9     ; 24F9 8579
          call   avr2632      ; 24FA 940E 2632
          std    Y+6, ZL      ; 24FC 83EE
          std    Y+7, ZH      ; 24FD 83FF
          std    Y+8, r22     ; 24FE 8768
          std    Y+9, r23     ; 24FF 8779
          subi   r16, 0x01    ; 2500 5001
          sbci   r17, 0x00    ; 2501 4010
avr2502:  ldd    ZL, Y+6      ; 2502 81EE
          ldd    ZH, Y+7      ; 2503 81FF
          ldd    r22, Y+8     ; 2504 8568
          ldd    r23, Y+9     ; 2505 8579
          ldi    XL, 0x00     ; 2506 E0A0
          ldi    XH, 0x00     ; 2507 E0B0
          ldi    r24, 0x80    ; 2508 E880
          ldi    r25, 0x3F    ; 2509 E39F
          call   avr262B      ; 250A 940E 262B
          push   r23          ; 250C 937F
          push   r22          ; 250D 936F
          push   ZH           ; 250E 93FF
          push   ZL           ; 250F 93EF
          ldd    ZL, Y+6      ; 2510 81EE
          ldd    ZH, Y+7      ; 2511 81FF
          ldd    r22, Y+8     ; 2512 8568
          ldd    r23, Y+9     ; 2513 8579
          ldi    XL, 0x00     ; 2514 E0A0
          ldi    XH, 0x00     ; 2515 E0B0
          ldi    r24, 0x80    ; 2516 E880
          ldi    r25, 0x3F    ; 2517 E39F
          call   avr2632      ; 2518 940E 2632
          pop    XL           ; 251A 91AF
          pop    XH           ; 251B 91BF
          pop    r24          ; 251C 918F
          pop    r25          ; 251D 919F
          call   avr26D0      ; 251E 940E 26D0
          std    Y+6, ZL      ; 2520 83EE
          std    Y+7, ZH      ; 2521 83FF
          std    Y+8, r22     ; 2522 8768
          std    Y+9, r23     ; 2523 8779
          ldd    XL, Y+6      ; 2524 81AE
          ldd    XH, Y+7      ; 2525 81BF
          ldd    r24, Y+8     ; 2526 8588
          ldd    r25, Y+9     ; 2527 8599
          call   avr2682      ; 2528 940E 2682
          std    Y+2, ZL      ; 252A 83EA
          std    Y+3, ZH      ; 252B 83FB
          std    Y+4, r22     ; 252C 836C
          std    Y+5, r23     ; 252D 837D
          ldi    XL, 0x26     ; 252E E2A6
          ldi    XH, 0x42     ; 252F E4B2
          ldi    r24, 0x65    ; 2530 E685
          ldi    r25, 0x3F    ; 2531 E39F
          call   avr2682      ; 2532 940E 2682
          movw   XL ZL        ; 2534 01DF
          movw   r24 r22      ; 2535 01CB
          ldi    ZL, 0x4E     ; 2536 E4EE
          ldi    ZH, 0x11     ; 2537 E1F1
          ldi    r22, 0x54    ; 2538 E564
          ldi    r23, 0x40    ; 2539 E470
          call   avr27BF      ; 253A 940E 27BF
          call   avr262B      ; 253C 940E 262B
          ldd    XL, Y+6      ; 253E 81AE
          ldd    XH, Y+7      ; 253F 81BF
          ldd    r24, Y+8     ; 2540 8588
          ldd    r25, Y+9     ; 2541 8599
          call   avr2682      ; 2542 940E 2682
          push   r23          ; 2544 937F
          push   r22          ; 2545 936F
          push   ZH           ; 2546 93FF
          push   ZL           ; 2547 93EF
          ldd    ZL, Y+2      ; 2548 81EA
          ldd    ZH, Y+3      ; 2549 81FB
          ldd    r22, Y+4     ; 254A 816C
          ldd    r23, Y+5     ; 254B 817D
          ldi    XL, 0x4D     ; 254C E4AD
          ldi    XH, 0x11     ; 254D E1B1
          ldi    r24, 0xD4    ; 254E ED84
          ldi    r25, 0x3F    ; 254F E39F
          call   avr262B      ; 2550 940E 262B
          pop    XL           ; 2552 91AF
          pop    XH           ; 2553 91BF
          pop    r24          ; 2554 918F
          pop    r25          ; 2555 919F
          call   avr26D0      ; 2556 940E 26D0
          push   r23          ; 2558 937F
          push   r22          ; 2559 936F
          push   ZH           ; 255A 93FF
          push   ZL           ; 255B 93EF
          movw   ZL r16       ; 255C 01F8
          call   avr275F      ; 255D 940E 275F
          call   avr25F8      ; 255F 940E 25F8
          ldi    XL, 0x18     ; 2561 E1A8
          ldi    XH, 0x72     ; 2562 E7B2
          ldi    r24, 0x31    ; 2563 E381
          ldi    r25, 0x3F    ; 2564 E39F
          call   avr2682      ; 2565 940E 2682
          pop    XL           ; 2567 91AF
          pop    XH           ; 2568 91BF
          pop    r24          ; 2569 918F
          pop    r25          ; 256A 919F
          call   avr2632      ; 256B 940E 2632
avr256D:  ldd    r17, Y+1     ; 256D 8119
          ld     r16, Y       ; 256E 8108
          adiw   YL, 0x0A     ; 256F 962A
          ret                 ; 2570 9508
************************************************ Return from Subroutine
avr2571:  adiw   XL, 0x00     ; 2571 9610
           breq  avr257A      ; 2572 F039
avr2573:  ldi    r24, 0x88    ; 2573 E888
          ldi    r25, 0x13    ; 2574 E193
avr2575:  sbiw   r24, 0x01    ; 2575 9701
           brne  avr2575      ; 2576 F7F1
          wdr                 ; 2577 95A8    // // Watchdog Reset
          sbiw   XL, 0x01     ; 2578 9711
           brne  avr2573      ; 2579 F7C9
avr257A:  ret                 ; 257A 9508
************************************************ Return from Subroutine
avr257B:  ld     ZL, Y+       ; 257B 91E9
          ld     ZH, Y+       ; 257C 91F9
          ld     r22, Y+      ; 257D 9169
          ld     r23, Y+      ; 257E 9179
          bst    r23, 7       ; 257F FB77
          lsl    r22          ; 2580 0F66
          rol    r23          ; 2581 1F77
          clr    r24          ; 2582 2788
          subi   r23, 0x7E    ; 2583 577E
          sbc    r24, r24     ; 2584 0B88
          st     X+, r23      ; 2585 937D
          st     X, r24       ; 2586 938C
          ldi    r23, 0x7E    ; 2587 E77E
          lsr    r23          ; 2588 9576
          ror    r22          ; 2589 9567
           brts  avr258C      ; 258A F00E
          ret                 ; 258B 9508
************************************************ Return from Subroutine
avr258C:  sbiw   ZL, 0x00     ; 258C 9730
          sbci   r22, 0x00    ; 258D 4060
          sbci   r23, 0x00    ; 258E 4070
           breq  avr2591      ; 258F F009
          subi   r23, 0x80    ; 2590 5870
avr2591:  ret                 ; 2591 9508
************************************************ Return from Subroutine
avr2592:  tst    r21          ; 2592 2355
           brpl  avr259C      ; 2593 F442
          cpi    r21, 0x80    ; 2594 3850
           brne  avr2598      ; 2595 F411
          sbrs   ZL, 0        ; 2596 FFE0
          rjmp   avr259C      ; 2597 C004
avr2598:  adiw   ZL, 0x01     ; 2598 9631
          adc    r22, r25     ; 2599 1F69
          adc    r23, r25     ; 259A 1F79
           brvs  avr25A9      ; 259B F06B
avr259C:  ldi    r21, 0x80    ; 259C E850
          eor    r21, r23     ; 259D 2757
           brne  avr25A1      ; 259E F411
          push   r21          ; 259F 935F
          rjmp   avr2670      ; 25A0 C0CF
avr25A1:  cpi    r21, 0xFF    ; 25A1 3F5F
           breq  avr25A9      ; 25A2 F031
          lsl    r22          ; 25A3 0F66
          lsl    r0           ; 25A4 0C00
          ror    r21          ; 25A5 9557
          ror    r22          ; 25A6 9567
          mov    r23, r21     ; 25A7 2F75
          ret                 ; 25A8 9508
************************************************ Return from Subroutine
avr25A9:  push   r21          ; 25A9 935F
          tst    r0           ; 25AA 2000
           brmi  avr25AD      ; 25AB F00A
          rjmp   avr267C      ; 25AC C0CF
avr25AD:  rjmp   avr2676      ; 25AD C0C8
avr25AE:  ldi    r21, 0x80    ; 25AE E850
          mov    r1, r25      ; 25AF 2E19
          and    r1, r21      ; 25B0 2215
          lsl    r24          ; 25B1 0F88
          rol    r25          ; 25B2 1F99
          eor    r25, r21     ; 25B3 2795
          lsl    r21          ; 25B4 0F55
          ror    r24          ; 25B5 9587
avr25B6:  ldi    r21, 0x80    ; 25B6 E850
          mov    r0, r23      ; 25B7 2E07
          and    r0, r21      ; 25B8 2205
          lsl    r22          ; 25B9 0F66
          rol    r23          ; 25BA 1F77
          eor    r23, r21     ; 25BB 2775
          lsl    r21          ; 25BC 0F55
          ror    r22          ; 25BD 9567
          ret                 ; 25BE 9508
************************************************ Return from Subroutine
avr25BF:  set                 ; 25BF 9468
          rjmp   avr25C2      ; 25C0 C001
          clt                 ; 25C1 94E8
avr25C2:  push   r21          ; 25C2 935F
          rcall  avr25B6      ; 25C3 DFF2
          cpi    r23, 0x80    ; 25C4 3870
           brlo  avr25C9      ; 25C5 F018
          cpi    r23, 0xFF    ; 25C6 3F7F
           brsh  avr25C9      ; 25C7 F408
          rjmp   avr2670      ; 25C8 C0A7
avr25C9:  ldi    r21, 0x16    ; 25C9 E156
          sub    r21, r23     ; 25CA 1B57
           brpl  avr25E1      ; 25CB F4AA
          neg    r21          ; 25CC 9551
          cpi    r21, 0x08    ; 25CD 3058
           brtc  avr25D0      ; 25CE F40E
          cpi    r21, 0x09    ; 25CF 3059
avr25D0:   brlo  avr25D7      ; 25D0 F030
          ldi    ZL, 0xFF     ; 25D1 EFEF
          ldi    ZH, 0xFF     ; 25D2 EFFF
          ldi    r22, 0xFF    ; 25D3 EF6F
          ldi    r23, 0x7F    ; 25D4 E77F
          bld    r23, 7       ; 25D5 F977
          rjmp   avr25F1      ; 25D6 C01A
avr25D7:  clr    r23          ; 25D7 2777
          tst    r21          ; 25D8 2355
           breq  avr25F1      ; 25D9 F0B9
avr25DA:  lsl    ZL           ; 25DA 0FEE
          rol    ZH           ; 25DB 1FFF
          rol    r22          ; 25DC 1F66
          rol    r23          ; 25DD 1F77
          dec    r21          ; 25DE 955A
           brne  avr25DA      ; 25DF F7D1
          rjmp   avr25F1      ; 25E0 C010
avr25E1:  clr    r23          ; 25E1 2777
avr25E2:  cpi    r21, 0x08    ; 25E2 3058
           brlo  avr25E9      ; 25E3 F028
          mov    ZL, ZH       ; 25E4 2FEF
          mov    ZH, r22      ; 25E5 2FF6
          mov    r22, r23     ; 25E6 2F67
          subi   r21, 0x08    ; 25E7 5058
          rjmp   avr25E2      ; 25E8 CFF9
avr25E9:  tst    r21          ; 25E9 2355
           breq  avr25F1      ; 25EA F031
avr25EB:  lsr    r23          ; 25EB 9576
          ror    r22          ; 25EC 9567
          ror    ZH           ; 25ED 95F7
          ror    ZL           ; 25EE 95E7
          dec    r21          ; 25EF 955A
           brne  avr25EB      ; 25F0 F7D1
avr25F1:  tst    r0           ; 25F1 2000
           brpl  avr25F4      ; 25F2 F40A
          rcall  avr2747      ; 25F3 D153
avr25F4:  pop    r21          ; 25F4 915F
          ret                 ; 25F5 9508
************************************************ Return from Subroutine
          set                 ; 25F6 9468
          rjmp   avr25F9      ; 25F7 C001
avr25F8:  clt                 ; 25F8 94E8
avr25F9:  sbiw   ZL, 0x00     ; 25F9 9730
          sbci   r22, 0x00    ; 25FA 4060
          sbci   r23, 0x00    ; 25FB 4070
           breq  avr2613      ; 25FC F0B1
          clr    r0           ; 25FD 2400
           brts  avr2603      ; 25FE F026
          tst    r23          ; 25FF 2377
           brpl  avr2603      ; 2600 F412
          com    r0           ; 2601 9400
          rcall  avr2747      ; 2602 D144
avr2603:  mov    r1, r23      ; 2603 2E17
          ldi    r23, 0x1E    ; 2604 E17E
          tst    r1           ; 2605 2011
avr2606:   brmi  avr260D      ; 2606 F032
          dec    r23          ; 2607 957A
          lsl    ZL           ; 2608 0FEE
          rol    ZH           ; 2609 1FFF
          rol    r22          ; 260A 1F66
          rol    r1           ; 260B 1C11
          rjmp   avr2606      ; 260C CFF9
avr260D:  mov    ZL, ZH       ; 260D 2FEF
          mov    ZH, r22      ; 260E 2FF6
          mov    r22, r1      ; 260F 2D61
          push   r21          ; 2610 935F
          rcall  avr259C      ; 2611 DF8A
          pop    r21          ; 2612 915F
avr2613:  ret                 ; 2613 9508
************************************************ Return from Subroutine
avr2614:  push   r20          ; 2614 934F
          movw   r20 ZL       ; 2615 01AF
          movw   ZL XL        ; 2616 01FD
          movw   XL r20       ; 2617 01DA
          movw   r20 r22      ; 2618 01AB
          movw   r22 r24      ; 2619 01BC
          movw   r24 r20      ; 261A 01CA
          mov    r20, r0      ; 261B 2D40
          mov    r0, r1       ; 261C 2C01
          mov    r1, r20      ; 261D 2E14
          pop    r20          ; 261E 914F
          ret                 ; 261F 9508
************************************************ Return from Subroutine
avr2620:  add    ZL, XL       ; 2620 0FEA
          adc    ZH, XH       ; 2621 1FFB
          adc    r22, r24     ; 2622 1F68
          ret                 ; 2623 9508
************************************************ Return from Subroutine
avr2624:  com    ZL           ; 2624 95E0
          com    ZH           ; 2625 95F0
          com    r22          ; 2626 9560
          subi   ZL, 0xFF     ; 2627 5FEF
          sbci   ZH, 0xFF     ; 2628 4FFF
          sbci   r22, 0xFF    ; 2629 4F6F
          ret                 ; 262A 9508
************************************************ Return from Subroutine
avr262B:  push   r21          ; 262B 935F
          rcall  avr25AE      ; 262C DF81
          cpi    r25, 0x80    ; 262D 3890
           breq  avr265D      ; 262E F171
          ldi    r21, 0x80    ; 262F E850
          eor    r1, r21      ; 2630 2615
          rjmp   avr2636      ; 2631 C004
avr2632:  push   r21          ; 2632 935F
          rcall  avr25AE      ; 2633 DF7A
          cpi    r25, 0x80    ; 2634 3890
           breq  avr265D      ; 2635 F139
avr2636:  cpi    r23, 0x80    ; 2636 3870
           breq  avr265C      ; 2637 F121
avr2638:  mov    r21, r23     ; 2638 2F57
          sub    r21, r25     ; 2639 1B59
           brvs  avr2660      ; 263A F12B
           brpl  avr263E      ; 263B F412
          rcall  avr2614      ; 263C DFD7
          rjmp   avr2638      ; 263D CFFA
avr263E:  cpi    r21, 0x18    ; 263E 3158
           brlo  avr2643      ; 263F F018
          clr    XL           ; 2640 27AA
          clr    XH           ; 2641 27BB
          clr    r24          ; 2642 2788
avr2643:  cpi    r21, 0x08    ; 2643 3058
           brlo  avr264A      ; 2644 F028
          mov    XL, XH       ; 2645 2FAB
          mov    XH, r24      ; 2646 2FB8
          clr    r24          ; 2647 2788
          subi   r21, 0x08    ; 2648 5058
          rjmp   avr2643      ; 2649 CFF9
avr264A:  tst    r21          ; 264A 2355
           breq  avr2651      ; 264B F029
avr264C:  lsr    r24          ; 264C 9586
          ror    XH           ; 264D 95B7
          ror    XL           ; 264E 95A7
          dec    r21          ; 264F 955A
           brne  avr264C      ; 2650 F7D9
avr2651:  mov    r21, r0      ; 2651 2D50
          eor    r21, r1      ; 2652 2551
           brmi  avr2662      ; 2653 F072
          rcall  avr2620      ; 2654 DFCB
           brsh  avr265D      ; 2655 F438
          ror    r22          ; 2656 9567
          ror    ZH           ; 2657 95F7
          ror    ZL           ; 2658 95E7
          inc    r23          ; 2659 9573
           brvc  avr265D      ; 265A F413
          rjmp   avr267C      ; 265B C020
avr265C:  rcall  avr2614      ; 265C DFB7
avr265D:  rcall  avr259C      ; 265D DF3E
          pop    r21          ; 265E 915F
          ret                 ; 265F 9508
************************************************ Return from Subroutine
avr2660:   brsh  avr265C      ; 2660 F7D8
          rjmp   avr265D      ; 2661 CFFB
avr2662:  sub    ZL, XL       ; 2662 1BEA
          sbc    ZH, XH       ; 2663 0BFB
          sbc    r22, r24     ; 2664 0B68
           breq  avr2670      ; 2665 F051
           brsh  avr2669      ; 2666 F410
          com    r0           ; 2667 9400
          rcall  avr2624      ; 2668 DFBB
avr2669:  tst    r22          ; 2669 2366
           brmi  avr265D      ; 266A F392
          lsl    ZL           ; 266B 0FEE
          rol    ZH           ; 266C 1FFF
          rol    r22          ; 266D 1F66
          dec    r23          ; 266E 957A
           brvc  avr2669      ; 266F F7CB
avr2670:  clr    ZL           ; 2670 27EE
          clr    ZH           ; 2671 27FF
          clr    r22          ; 2672 2766
          clr    r23          ; 2673 2777
          pop    r21          ; 2674 915F
          ret                 ; 2675 9508
************************************************ Return from Subroutine
avr2676:  ldi    ZL, 0xFF     ; 2676 EFEF
          ldi    ZH, 0xFF     ; 2677 EFFF
          ldi    r22, 0x7F    ; 2678 E76F
          ldi    r23, 0xFF    ; 2679 EF7F
          pop    r21          ; 267A 915F
          ret                 ; 267B 9508
************************************************ Return from Subroutine
avr267C:  ldi    ZL, 0xFF     ; 267C EFEF
          ldi    ZH, 0xFF     ; 267D EFFF
          ldi    r22, 0x7F    ; 267E E76F
          ldi    r23, 0x7F    ; 267F E77F
          pop    r21          ; 2680 915F
          ret                 ; 2681 9508
************************************************ Return from Subroutine
avr2682:  push   r21          ; 2682 935F
          rcall  avr25AE      ; 2683 DF2A
          cpi    r23, 0x80    ; 2684 3870
           breq  avr2670      ; 2685 F351
          cpi    r25, 0x80    ; 2686 3890
           breq  avr2670      ; 2687 F341
          eor    r0, r1       ; 2688 2401
          sec                 ; 2689 9408
          adc    r23, r25     ; 268A 1F79
           brvc  avr2690      ; 268B F423
           brlt  avr2670      ; 268C F31C
avr268D:  tst    r0           ; 268D 2000
           brmi  avr2676      ; 268E F33A
          rjmp   avr267C      ; 268F CFEC
avr2690:  push   r0           ; 2690 920F
          push   r17          ; 2691 931F
          push   r18          ; 2692 932F
          push   r19          ; 2693 933F
          push   r20          ; 2694 934F
          clr    r17          ; 2695 2711
          clr    r18          ; 2696 2722
          clr    r25          ; 2697 2799
          mul    r22, r24     ; 2698 9F68
          movw   r20 r0       ; 2699 01A0
          mul    r24, ZH      ; 269A 9F8F
          mov    r19, r0      ; 269B 2D30
          add    r20, r1      ; 269C 0D41
          adc    r21, r25     ; 269D 1F59
          mul    r22, XH      ; 269E 9F6B
          add    r19, r0      ; 269F 0D30
          adc    r20, r1      ; 26A0 1D41
          adc    r21, r25     ; 26A1 1F59
          mul    r24, ZL      ; 26A2 9F8E
          rcall  avr26CB      ; 26A3 D027
          mul    XH, ZH       ; 26A4 9FBF
          rcall  avr26CB      ; 26A5 D025
          mul    r22, XL      ; 26A6 9F6A
          rcall  avr26CB      ; 26A7 D023
          mul    XH, ZL       ; 26A8 9FBE
          rcall  avr26C7      ; 26A9 D01D
          mul    XL, ZH       ; 26AA 9FAF
          rcall  avr26C7      ; 26AB D01B
          mul    XL, ZL       ; 26AC 9FAE
          add    r17, r1      ; 26AD 0D11
          adc    r18, r25     ; 26AE 1F29
          adc    r19, r25     ; 26AF 1F39
          adc    r20, r25     ; 26B0 1F49
          adc    r21, r25     ; 26B1 1F59
          mov    ZL, r19      ; 26B2 2FE3
          mov    ZH, r20      ; 26B3 2FF4
          mov    r22, r21     ; 26B4 2F65
          mov    r21, r18     ; 26B5 2F52
          pop    r20          ; 26B6 914F
          pop    r19          ; 26B7 913F
          pop    r18          ; 26B8 912F
          pop    r17          ; 26B9 911F
          pop    r0           ; 26BA 900F
          tst    r22          ; 26BB 2366
           brmi  avr26C2      ; 26BC F02A
          lsl    r21          ; 26BD 0F55
          rol    ZL           ; 26BE 1FEE
          rol    ZH           ; 26BF 1FFF
          rol    r22          ; 26C0 1F66
          rjmp   avr26C4      ; 26C1 C002
avr26C2:  inc    r23          ; 26C2 9573
           brvs  avr268D      ; 26C3 F24B
avr26C4:  rcall  avr2592      ; 26C4 DECD
          pop    r21          ; 26C5 915F
          ret                 ; 26C6 9508
************************************************ Return from Subroutine
avr26C7:  add    r17, r0      ; 26C7 0D10
          adc    r18, r1      ; 26C8 1D21
          adc    r19, r25     ; 26C9 1F39
          rjmp   avr26CD      ; 26CA C002
avr26CB:  add    r18, r0      ; 26CB 0D20
          adc    r19, r1      ; 26CC 1D31
avr26CD:  adc    r20, r25     ; 26CD 1F49
          adc    r21, r25     ; 26CE 1F59
          ret                 ; 26CF 9508
************************************************ Return from Subroutine
avr26D0:  push   r21          ; 26D0 935F
          rcall  avr25AE      ; 26D1 DEDC
          cpi    r23, 0x80    ; 26D2 3870
           brne  avr26D8      ; 26D3 F421
          tst    r1           ; 26D4 2011
avr26D5:   brpl  avr26D7      ; 26D5 F40A
          rjmp   avr2676      ; 26D6 CF9F
avr26D7:  rjmp   avr267C      ; 26D7 CFA4
avr26D8:  cpi    r25, 0x80    ; 26D8 3890
           brne  avr26DB      ; 26D9 F409
avr26DA:  rjmp   avr2670      ; 26DA CF95
avr26DB:  eor    r0, r1       ; 26DB 2401
          sec                 ; 26DC 9408
          sbc    r25, r23     ; 26DD 0B97
           brvc  avr26E2      ; 26DE F41B
           brlt  avr26DA      ; 26DF F3D4
          tst    r0           ; 26E0 2000
          rjmp   avr26D5      ; 26E1 CFF3
avr26E2:  mov    r23, r25     ; 26E2 2F79
          push   r17          ; 26E3 931F
          push   r18          ; 26E4 932F
          push   r19          ; 26E5 933F
          push   r20          ; 26E6 934F
          clr    r1           ; 26E7 2411
          clr    r17          ; 26E8 2711
          clr    r18          ; 26E9 2722
          clr    r19          ; 26EA 2733
          clr    r20          ; 26EB 2744
          clr    r21          ; 26EC 2755
          ldi    r25, 0x20    ; 26ED E290
avr26EE:  cp     XL, ZL       ; 26EE 17AE
          cpc    XH, ZH       ; 26EF 07BF
          cpc    r24, r22     ; 26F0 0786
          cpc    r20, r17     ; 26F1 0741
           brlo  avr26F9      ; 26F2 F030
          sub    XL, ZL       ; 26F3 1BAE
          sbc    XH, ZH       ; 26F4 0BBF
          sbc    r24, r22     ; 26F5 0B86
          sbc    r20, r17     ; 26F6 0B41
          sec                 ; 26F7 9408
          rjmp   avr26FA      ; 26F8 C001
avr26F9:  clc                 ; 26F9 9488
avr26FA:  rol    r21          ; 26FA 1F55
          rol    r18          ; 26FB 1F22
          rol    r19          ; 26FC 1F33
          rol    r1           ; 26FD 1C11
          rol    XL           ; 26FE 1FAA
          rol    XH           ; 26FF 1FBB
          rol    r24          ; 2700 1F88
          rol    r20          ; 2701 1F44
          dec    r25          ; 2702 959A
           brne  avr26EE      ; 2703 F751
          movw   ZL r18       ; 2704 01F9
          mov    r22, r1      ; 2705 2D61
          pop    r20          ; 2706 914F
          pop    r19          ; 2707 913F
          pop    r18          ; 2708 912F
          pop    r17          ; 2709 911F
          tst    r22          ; 270A 2366
           brmi  avr2712      ; 270B F032
          lsl    r21          ; 270C 0F55
          rol    ZL           ; 270D 1FEE
          rol    ZH           ; 270E 1FFF
          rol    r22          ; 270F 1F66
          dec    r23          ; 2710 957A
           brvs  avr26DA      ; 2711 F243
avr2712:  rcall  avr2592      ; 2712 DE7F
          pop    r21          ; 2713 915F
          ret                 ; 2714 9508
************************************************ Return from Subroutine
avr2715:  tst    r25          ; 2715 2399
           brmi  avr272A      ; 2716 F09A
          tst    r23          ; 2717 2377
           brmi  avr2721      ; 2718 F042
          cp     r25, r23     ; 2719 1797
           brlo  avr2724      ; 271A F048
           brne  avr2721      ; 271B F429
          cp     XL, ZL       ; 271C 17AE
          cpc    XH, ZH       ; 271D 07BF
          cpc    r24, r22     ; 271E 0786
           brlo  avr2724      ; 271F F020
           breq  avr2727      ; 2720 F031
avr2721:  clz                 ; 2721 9498
          clc                 ; 2722 9488
          ret                 ; 2723 9508
************************************************ Return from Subroutine
avr2724:  clz                 ; 2724 9498
          sec                 ; 2725 9408
          ret                 ; 2726 9508
************************************************ Return from Subroutine
avr2727:  sez                 ; 2727 9418
          clc                 ; 2728 9488
          ret                 ; 2729 9508
************************************************ Return from Subroutine
avr272A:  tst    r23          ; 272A 2377
           brpl  avr2724      ; 272B F7C2
          cp     r25, r23     ; 272C 1797
           brlo  avr2721      ; 272D F398
           brne  avr2724      ; 272E F7A9
          cp     ZL, XL       ; 272F 17EA
          cpc    ZH, XH       ; 2730 07FB
          cpc    r22, r24     ; 2731 0768
           brlo  avr2724      ; 2732 F388
           breq  avr2727      ; 2733 F399
          rjmp   avr2721      ; 2734 CFEC
avr2735:  clr    r0           ; 2735 2400
          add    XL, r15      ; 2736 0DAF
          adc    XH, r0       ; 2737 1DB0
          ret                 ; 2738 9508
************************************************ Return from Subroutine
avr2739:  add    ZL, XL       ; 2739 0FEA
          adc    ZH, XH       ; 273A 1FFB
          adc    r22, r24     ; 273B 1F68
          adc    r23, r25     ; 273C 1F79
          ret                 ; 273D 9508
************************************************ Return from Subroutine
avr273E:  add    XL, ZL       ; 273E 0FAE
          adc    XH, ZH       ; 273F 1FBF
          adc    r24, r22     ; 2740 1F86
          adc    r25, r23     ; 2741 1F97
          ret                 ; 2742 9508
************************************************ Return from Subroutine
avr2743:  neg    ZH           ; 2743 95F1
          neg    ZL           ; 2744 95E1
          sbci   ZH, 0x00     ; 2745 40F0
          ret                 ; 2746 9508
************************************************ Return from Subroutine
avr2747:  com    ZH           ; 2747 95F0
          com    r22          ; 2748 9560
          com    r23          ; 2749 9570
          neg    ZL           ; 274A 95E1
          sbci   ZH, 0xFF     ; 274B 4FFF
          sbci   r22, 0xFF    ; 274C 4F6F
          sbci   r23, 0xFF    ; 274D 4F7F
          ret                 ; 274E 9508
************************************************ Return from Subroutine
avr274F:  lsl    ZL           ; 274F 0FEE
          rol    ZH           ; 2750 1FFF
          lsl    ZL           ; 2751 0FEE
          rol    ZH           ; 2752 1FFF
          ret                 ; 2753 9508
************************************************ Return from Subroutine
avr2754:  lsr    r23          ; 2754 9576
          ror    r22          ; 2755 9567
          ror    ZH           ; 2756 95F7
          ror    ZL           ; 2757 95E7
          ret                 ; 2758 9508
************************************************ Return from Subroutine
avr2759:  mov    ZH, ZL       ; 2759 2FFE
          lsl    ZH           ; 275A 0FFF
          sbc    ZH, ZH       ; 275B 0BFF
          mov    r22, ZH      ; 275C 2F6F
          mov    r23, ZH      ; 275D 2F7F
          ret                 ; 275E 9508
************************************************ Return from Subroutine
avr275F:  mov    r22, ZH      ; 275F 2F6F
          lsl    r22          ; 2760 0F66
          sbc    r22, r22     ; 2761 0B66
          mov    r23, r22     ; 2762 2F76
          ret                 ; 2763 9508
************************************************ Return from Subroutine
avr2764:  mul    ZH, XL       ; 2764 9FFA
          mov    ZH, r0       ; 2765 2DF0
          mul    ZL, XH       ; 2766 9FEB
          add    ZH, r0       ; 2767 0DF0
          mul    ZL, XL       ; 2768 9FEA
          mov    ZL, r0       ; 2769 2DE0
          add    ZH, r1       ; 276A 0DF1
          ret                 ; 276B 9508
************************************************ Return from Subroutine
avr276C:  mov    r22, ZL      ; 276C 2F6E
          mul    r22, XL      ; 276D 9F6A
          movw   ZL r0        ; 276E 01F0
          mul    r22, XH      ; 276F 9F6B
          add    ZH, r0       ; 2770 0DF0
          ret                 ; 2771 9508
************************************************ Return from Subroutine
avr2772:  clr    r0           ; 2772 2400
          clr    r1           ; 2773 2411
          ldi    r25, 0x10    ; 2774 E190
avr2775:  lsl    XL           ; 2775 0FAA
          rol    XH           ; 2776 1FBB
          rol    r0           ; 2777 1C00
          rol    r1           ; 2778 1C11
          sub    r0, ZL       ; 2779 1A0E
          sbc    r1, ZH       ; 277A 0A1F
           brsh  avr277F      ; 277B F418
          add    r0, ZL       ; 277C 0E0E
          adc    r1, ZH       ; 277D 1E1F
          rjmp   avr2780      ; 277E C001
avr277F:  ori    XL, 0x01     ; 277F 60A1
avr2780:  dec    r25          ; 2780 959A
           brne  avr2775      ; 2781 F799
          movw   ZL XL        ; 2782 01FD
          movw   XL r0        ; 2783 01D0
          ret                 ; 2784 9508
************************************************ Return from Subroutine
avr2785:  push   r19          ; 2785 933F
          push   r20          ; 2786 934F
          push   r21          ; 2787 935F
          clr    r0           ; 2788 2400
          clr    r1           ; 2789 2411
          clr    r20          ; 278A 2744
          clr    r21          ; 278B 2755
          ldi    r19, 0x20    ; 278C E230
avr278D:  lsl    XL           ; 278D 0FAA
          rol    XH           ; 278E 1FBB
          rol    r24          ; 278F 1F88
          rol    r25          ; 2790 1F99
          rol    r0           ; 2791 1C00
          rol    r1           ; 2792 1C11
          rol    r20          ; 2793 1F44
          rol    r21          ; 2794 1F55
          sub    r0, ZL       ; 2795 1A0E
          sbc    r1, ZH       ; 2796 0A1F
          sbc    r20, r22     ; 2797 0B46
          sbc    r21, r23     ; 2798 0B57
           brsh  avr279F      ; 2799 F428
          add    r0, ZL       ; 279A 0E0E
          adc    r1, ZH       ; 279B 1E1F
          adc    r20, r22     ; 279C 1F46
          adc    r21, r23     ; 279D 1F57
          rjmp   avr27A0      ; 279E C001
avr279F:  ori    XL, 0x01     ; 279F 60A1
avr27A0:  dec    r19          ; 27A0 953A
           brne  avr278D      ; 27A1 F759
          movw   ZL XL        ; 27A2 01FD
          movw   r22 r24      ; 27A3 01BC
          movw   XL r0        ; 27A4 01D0
          movw   r24 r20      ; 27A5 01CA
          pop    r21          ; 27A6 915F
          pop    r20          ; 27A7 914F
          pop    r19          ; 27A8 913F
          ret                 ; 27A9 9508
************************************************ Return from Subroutine
avr27AA:  rcall  avr2772      ; 27AA DFC7
          movw   ZL XL        ; 27AB 01FD
          ret                 ; 27AC 9508
************************************************ Return from Subroutine
avr27AD:  ld     ZL, X+       ; 27AD 91ED
          ld     ZH, X        ; 27AE 91FC
          sbiw   XL, 0x01     ; 27AF 9711
          ret                 ; 27B0 9508
************************************************ Return from Subroutine

***************************************************     pre ispisa na LCD  *************************************************
avr27B1:  lpm    r0, Z+       ; 27B1 9005       lpm - Load Program Memory and Post-Increment                         
          lpm    ZH, Z        ; 27B2 91F4       lpm - Load Program Memory                             
          mov    ZL, r0       ; 27B3 2DE0                               
          ret                 ; 27B4 9508 

***************************************************     pre ispisa na LCD  *************************************************   
                        
************************************************ Return from Subroutine
avr27B5:  st     -Y, r23      ; 27B5 937A
          st     -Y, r22      ; 27B6 936A
          st     -Y, ZH       ; 27B7 93FA
          st     -Y, ZL       ; 27B8 93EA
          ret                 ; 27B9 9508
************************************************ Return from Subroutine
avr27BA:  st     -Y, r25      ; 27BA 939A
          st     -Y, r24      ; 27BB 938A
          st     -Y, XH       ; 27BC 93BA
          st     -Y, XL       ; 27BD 93AA
          ret                 ; 27BE 9508
************************************************ Return from Subroutine
avr27BF:  mov    r1, r24      ; 27BF 2E18
          mov    r24, r22     ; 27C0 2F86
          mov    r22, r1      ; 27C1 2D61
          mov    r1, r25      ; 27C2 2E19
          mov    r25, r23     ; 27C3 2F97
          mov    r23, r1      ; 27C4 2D71
          mov    r1, XH       ; 27C5 2E1B
          mov    XH, ZH       ; 27C6 2FBF
          mov    ZH, r1       ; 27C7 2DF1
avr27C8:  mov    r1, XL       ; 27C8 2E1A
          mov    XL, ZL       ; 27C9 2FAE
          mov    ZL, r1       ; 27CA 2DE1
          ret                 ; 27CB 9508
************************************************ Return from Subroutine
avr27CC:  adiw   XL, 0x01     ; 27CC 9611
          rcall  avr27D0      ; 27CD D002
          mov    ZH, ZL       ; 27CE 2FFE
          sbiw   XL, 0x01     ; 27CF 9711
avr27D0:  sbic   EEARH, 1     ; 27D0 99F9 // Store Register to I/O Location.EEARH (2 (Bits 0 to 1))) Address high order bits
                                                //EEAR = Address reg. Contains EEPROM address to which data is read/written
          rjmp   avr27D0      ; 27D1 CFFE
          push   ZH           ; 27D2 93FF
          in     ZH, SREG     ; 27D3 B7FF
          cli                 ; 27D4 94F8
          out    WDTCR, XL    ; 27D5 BDA1
          out    ?0x22?, XH   ; 27D6 BDB2
          sbi    EEARH, 0     ; 27D7 9AF8 // Store Register to I/O Location.EEARH (2 (Bits 0 to 1))) Address high order bits
                                                //EEAR = Address reg. Contains EEPROM address to which data is read/written
          in     ZL, UBRRH    ; 27D8 B5E0
          out    SREG, ZH     ; 27D9 BFFF
          pop    ZH           ; 27DA 91FF
          ret                 ; 27DB 9508
************************************************ Return from Subroutine
avr27DC:  rcall  avr27E4      ; 27DC D007
          adiw   XL, 0x01     ; 27DD 9611
          push   ZL           ; 27DE 93EF
          mov    ZL, ZH       ; 27DF 2FEF
          rcall  avr27E4      ; 27E0 D003
          pop    ZL           ; 27E1 91EF
          sbiw   XL, 0x01     ; 27E2 9711
          ret                 ; 27E3 9508
************************************************ Return from Subroutine
avr27E4:  sbis   EEARH, 1     ; 27E4 9BF9       // Store Register to I/O Location.EEARH (2 (Bits 0 to 1))) Address high order bits
                                                // EEAR = Address reg. Contains EEPROM address to which data is read/written
          rjmp   avr27E8      ; 27E5 C002
          wdr                 ; 27E6 95A8       // Watchdog Reset
          rjmp   avr27E4      ; 27E7 CFFC
avr27E8:  in     r25, SREG    ; 27E8 B79F
          cli                 ; 27E9 94F8
          out    WDTCR, XL    ; 27EA BDA1
          out    ?0x22?, XH   ; 27EB BDB2
          sbi    EEARH, 0     ; 27EC 9AF8       // Store Register to I/O Location.EEARH (2 (Bits 0 to 1))) Address high order bits
                                                // EEAR = Address reg. Contains EEPROM address to which data is read/written
          in     r24, UBRRH   ; 27ED B580
          cp     ZL, r24      ; 27EE 17E8
           breq  avr27F3      ; 27EF F019
          out    UBRRH, ZL    ; 27F0 BDE0
          sbi    EEARH, 2     ; 27F1 9AFA      // Store Register to I/O Location.EEARH (2 (Bits 0 to 1))) Address high order bits
                                               // EEAR = Address reg. Contains EEPROM address to which data is read/written
          sbi    EEARH, 1     ; 27F2 9AF9      // Store Register to I/O Location.EEARH (2 (Bits 0 to 1))) Address high order bits
                                               // EEAR = Address reg. Contains EEPROM address to which data is read/written
avr27F3:  out    SREG, r25    ; 27F3 BF9F
          ret                 ; 27F4 9508
************************************************ Return from Subroutine
avr27F5:  clr    r0           ; 27F5 2400
          cp     r0, XL       ; 27F6 160A
          cpc    r0, XH       ; 27F7 060B
          cpc    r0, r24      ; 27F8 0608
          cpc    r0, r25      ; 27F9 0609
          ret                 ; 27FA 9508
************************************************ Return from Subroutine
avr27FB:  st     -Y, r21      ; 27FB 935A
          st     -Y, r20      ; 27FC 934A
avr27FD:  st     -Y, r19      ; 27FD 933A
          st     -Y, r18      ; 27FE 932A
          st     -Y, r17      ; 27FF 931A
          st     -Y, r16      ; 2800 930A
          ret                 ; 2801 9508
************************************************ Return from Subroutine
avr2802:  ldd    r21, Y+5     ; 2802 815D
          ldd    r20, Y+4     ; 2803 814C
avr2804:  ldd    r19, Y+3     ; 2804 813B
          ldd    r18, Y+2     ; 2805 812A
          ldd    r17, Y+1     ; 2806 8119
          ld     r16, Y       ; 2807 8108
          ret                 ; 2808 9508
************************************************ Return from Subroutine
avr2809:  clr    r25          ; 2809 2799
avr280A:  add    XL, YL       ; 280A 0FAC
          adc    XH, YH       ; 280B 1FBD
avr280C:  lpm    r0, Z+       ; 280C 9005
          st     X+, r0       ; 280D 920D
          sbiw   r24, 0x01    ; 280E 9701
           brne  avr280C      ; 280F F7E1
          ret                 ; 2810 9508
************************************************ Return from Subroutine

         .exit