      * ==================================================================
      * COPYBOOK : CESL02RV - NORDIC LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL02RV.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(10).
           05  CESL-CANCELLED-FLAG        PIC X.
           05  CESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESL-CURRENCY-CODE         PIC X(3).
           05  CESL-CREATED-TS            PIC X(26).
           05  CESL-UPDATED-TS            PIC X(26).
           05  CESL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESL-SETTLEMENT-DATE       PIC 9(8).
           05  CESL-SETTLEMENT-DATE-R REDEFINES CESL-SETTLEMENT-DATE.
               10  CESL-YYYY  PIC 9(4).
               10  CESL-MM    PIC 99.
               10  CESL-DD    PIC 99.
           05  CESL-REMARKS               PIC X(120).
           05  CESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-FILLER          PIC X(35).
