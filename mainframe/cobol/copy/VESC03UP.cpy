      * ==================================================================
      * COPYBOOK : VESC03UP - GULF CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC03UP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(12).
           05  VESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESC-CREATED-TS            PIC X(26).
           05  VESC-PORT-OF-DISCHARGE     PIC X(5).
           05  VESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESC-CREATED-BY            PIC X(12).
           05  VESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESC-FILLER          PIC X(17).
