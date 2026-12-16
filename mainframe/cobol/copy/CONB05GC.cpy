      * ==================================================================
      * COPYBOOK : CONB05GC - EMEA1BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB05GC.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-VOYAGE-REF            PIC X(16).
           05  CONB-CREATED-BY            PIC X(12).
           05  CONB-LINE-COUNT            PIC S9(9) COMP.
           05  CONB-SETTLEMENT-DATE       PIC 9(8).
           05  CONB-SETTLEMENT-DATE-R REDEFINES CONB-SETTLEMENT-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-EFFECTIVE-DATE        PIC 9(8).
           05  CONB-EFFECTIVE-DATE-R REDEFINES CONB-EFFECTIVE-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-EXPIRY-DATE           PIC 9(8).
           05  CONB-EXPIRY-DATE-R REDEFINES CONB-EXPIRY-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-CARGO-CLASS           PIC X(4).
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-QUANTITY              PIC S9(9) COMP.
           05  CONB-CURRENCY-CODE         PIC X(3).
           05  CONB-FILLER          PIC X(28).
