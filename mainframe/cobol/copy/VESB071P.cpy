      * ==================================================================
      * COPYBOOK : VESB071P - NORDIC1BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB071P.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(16).
           05  VESB-PRIORITY              PIC S9(9) COMP.
           05  VESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESB-EFFECTIVE-DATE        PIC 9(8).
           05  VESB-EFFECTIVE-DATE-R REDEFINES VESB-EFFECTIVE-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESB-SETTLEMENT-DATE       PIC 9(8).
           05  VESB-SETTLEMENT-DATE-R REDEFINES VESB-SETTLEMENT-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-CARGO-CLASS           PIC X(4).
           05  VESB-FILLER          PIC X(29).
