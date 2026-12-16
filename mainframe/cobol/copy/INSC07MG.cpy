      * ==================================================================
      * COPYBOOK : INSC07MG - IBERIA1CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC07MG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-CREATED-TS            PIC X(26).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-CURRENCY-CODE         PIC X(3).
           05  INSC-PRIORITY              PIC S9(9) COMP.
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-CREATED-BY            PIC X(12).
           05  INSC-UPDATED-TS            PIC X(26).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-FILLER          PIC X(32).
