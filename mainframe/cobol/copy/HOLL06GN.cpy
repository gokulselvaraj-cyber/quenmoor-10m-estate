      * ==================================================================
      * COPYBOOK : HOLL06GN - AMER1LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL06GN.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(10).
           05  HOLL-CREATED-TS            PIC X(26).
           05  HOLL-COUNTRY-CODE          PIC X(2).
           05  HOLL-PRIORITY              PIC S9(9) COMP.
           05  HOLL-SETTLEMENT-DATE       PIC 9(8).
           05  HOLL-SETTLEMENT-DATE-R REDEFINES HOLL-SETTLEMENT-DATE.
               10  HOLL-YYYY  PIC 9(4).
               10  HOLL-MM    PIC 99.
               10  HOLL-DD    PIC 99.
           05  HOLL-INSURED-NAME          PIC X(60).
           05  HOLL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLL-CREATED-BY            PIC X(12).
           05  HOLL-LIEN-FLAG             PIC X.
           05  HOLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLL-LINE-COUNT            PIC S9(9) COMP.
           05  HOLL-FILLER          PIC X(39).
