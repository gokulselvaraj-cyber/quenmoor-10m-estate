      * ==================================================================
      * COPYBOOK : CESL027V - AMER LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL027V.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(10).
           05  CESL-LINE-COUNT            PIC S9(9) COMP.
           05  CESL-SETTLEMENT-DATE       PIC 9(8).
           05  CESL-SETTLEMENT-DATE-R REDEFINES CESL-SETTLEMENT-DATE.
               10  CESL-YYYY  PIC 9(4).
               10  CESL-MM    PIC 99.
               10  CESL-DD    PIC 99.
           05  CESL-EFFECTIVE-DATE        PIC 9(8).
           05  CESL-EFFECTIVE-DATE-R REDEFINES CESL-EFFECTIVE-DATE.
               10  CESL-YYYY  PIC 9(4).
               10  CESL-MM    PIC 99.
               10  CESL-DD    PIC 99.
           05  CESL-CURRENCY-CODE         PIC X(3).
           05  CESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESL-CREATED-BY            PIC X(12).
           05  CESL-PRIORITY              PIC S9(9) COMP.
           05  CESL-UPDATED-TS            PIC X(26).
           05  CESL-INSURED-NAME          PIC X(60).
           05  CESL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESL-APPROVED-FLAG         PIC X.
           05  CESL-FILLER          PIC X(35).
