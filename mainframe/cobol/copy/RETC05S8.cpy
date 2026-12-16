      * ==================================================================
      * COPYBOOK : RETC05S8 - APAC1CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC05S8.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(10).
           05  RETC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETC-CREATED-TS            PIC X(26).
           05  RETC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETC-BROKER-REF            PIC X(14).
           05  RETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETC-SURVEYOR-REF          PIC X(12).
           05  RETC-CARGO-CLASS           PIC X(4).
           05  RETC-QUANTITY              PIC S9(9) COMP.
           05  RETC-FILLER          PIC X(24).
