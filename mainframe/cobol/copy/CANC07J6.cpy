      * ==================================================================
      * COPYBOOK : CANC07J6 - IBERIA1CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC07J6.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(12).
           05  CANC-INSURED-NAME          PIC X(60).
           05  CANC-PORT-OF-DISCHARGE     PIC X(5).
           05  CANC-PRIORITY              PIC S9(9) COMP.
           05  CANC-SETTLEMENT-DATE       PIC 9(8).
           05  CANC-SETTLEMENT-DATE-R REDEFINES CANC-SETTLEMENT-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-VESSEL-NAME           PIC X(40).
           05  CANC-PERIL-CODE            PIC X(4).
           05  CANC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANC-VOYAGE-REF            PIC X(16).
           05  CANC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANC-CREATED-BY            PIC X(12).
           05  CANC-FILLER          PIC X(34).
