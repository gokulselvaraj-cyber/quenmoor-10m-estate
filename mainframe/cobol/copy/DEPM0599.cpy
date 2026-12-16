      * ==================================================================
      * COPYBOOK : DEPM0599 - EMEA1MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM0599.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(16).
           05  DEPM-VOYAGE-REF            PIC X(16).
           05  DEPM-UPDATED-TS            PIC X(26).
           05  DEPM-PORT-OF-LOADING       PIC X(5).
           05  DEPM-SETTLEMENT-DATE       PIC 9(8).
           05  DEPM-SETTLEMENT-DATE-R REDEFINES DEPM-SETTLEMENT-DATE.
               10  DEPM-YYYY  PIC 9(4).
               10  DEPM-MM    PIC 99.
               10  DEPM-DD    PIC 99.
           05  DEPM-APPROVED-FLAG         PIC X.
           05  DEPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPM-SURVEYOR-REF          PIC X(12).
           05  DEPM-CARGO-CLASS           PIC X(4).
           05  DEPM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPM-FILLER          PIC X(37).
