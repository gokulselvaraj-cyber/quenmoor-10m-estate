      * ==================================================================
      * COPYBOOK : LEDM00MD - EMEA MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM00MD.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(10).
           05  LEDM-CREATED-BY            PIC X(12).
           05  LEDM-CARGO-CLASS           PIC X(4).
           05  LEDM-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDM-CREATED-TS            PIC X(26).
           05  LEDM-EXPIRY-DATE           PIC 9(8).
           05  LEDM-EXPIRY-DATE-R REDEFINES LEDM-EXPIRY-DATE.
               10  LEDM-YYYY  PIC 9(4).
               10  LEDM-MM    PIC 99.
               10  LEDM-DD    PIC 99.
           05  LEDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDM-SETTLEMENT-DATE       PIC 9(8).
           05  LEDM-SETTLEMENT-DATE-R REDEFINES LEDM-SETTLEMENT-DATE.
               10  LEDM-YYYY  PIC 9(4).
               10  LEDM-MM    PIC 99.
               10  LEDM-DD    PIC 99.
           05  LEDM-PRIORITY              PIC S9(9) COMP.
           05  LEDM-COUNTRY-CODE          PIC X(2).
           05  LEDM-FILLER          PIC X(29).
