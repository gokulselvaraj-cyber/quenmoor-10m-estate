      * ==================================================================
      * COPYBOOK : VESB085P - GULF1BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB085P.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(12).
           05  VESB-CREATED-BY            PIC X(12).
           05  VESB-CANCELLED-FLAG        PIC X.
           05  VESB-INSURED-NAME          PIC X(60).
           05  VESB-EFFECTIVE-DATE        PIC 9(8).
           05  VESB-EFFECTIVE-DATE-R REDEFINES VESB-EFFECTIVE-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESB-CARGO-CLASS           PIC X(4).
           05  VESB-PORT-OF-DISCHARGE     PIC X(5).
           05  VESB-VOYAGE-REF            PIC X(16).
           05  VESB-UPDATED-TS            PIC X(26).
           05  VESB-FILLER          PIC X(29).
