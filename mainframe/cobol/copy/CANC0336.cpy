      * ==================================================================
      * COPYBOOK : CANC0336 - IBERIA CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC0336.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(12).
           05  CANC-COUNTRY-CODE          PIC X(2).
           05  CANC-UPDATED-TS            PIC X(26).
           05  CANC-CURRENCY-CODE         PIC X(3).
           05  CANC-EFFECTIVE-DATE        PIC 9(8).
           05  CANC-EFFECTIVE-DATE-R REDEFINES CANC-EFFECTIVE-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-INSURED-NAME          PIC X(60).
           05  CANC-EXPIRY-DATE           PIC 9(8).
           05  CANC-EXPIRY-DATE-R REDEFINES CANC-EXPIRY-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANC-CREATED-BY            PIC X(12).
           05  CANC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANC-PORT-OF-DISCHARGE     PIC X(5).
           05  CANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANC-FILLER          PIC X(34).
