      * ==================================================================
      * COPYBOOK : CANC03N6 - GULF CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC03N6.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(16).
           05  CANC-SETTLEMENT-DATE       PIC 9(8).
           05  CANC-SETTLEMENT-DATE-R REDEFINES CANC-SETTLEMENT-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-BROKER-REF            PIC X(14).
           05  CANC-CANCELLED-FLAG        PIC X.
           05  CANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANC-TREATY-REF            PIC X(12).
           05  CANC-PRIORITY              PIC S9(9) COMP.
           05  CANC-UPDATED-TS            PIC X(26).
           05  CANC-SURVEYOR-REF          PIC X(12).
           05  CANC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANC-COUNTRY-CODE          PIC X(2).
           05  CANC-FILLER          PIC X(34).
