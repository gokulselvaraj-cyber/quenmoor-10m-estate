      * ==================================================================
      * COPYBOOK : RESL01MV - APAC LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL01MV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(12).
           05  RESL-CURRENCY-CODE         PIC X(3).
           05  RESL-PORT-OF-DISCHARGE     PIC X(5).
           05  RESL-PERIL-CODE            PIC X(4).
           05  RESL-EXPIRY-DATE           PIC 9(8).
           05  RESL-EXPIRY-DATE-R REDEFINES RESL-EXPIRY-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESL-BROKER-REF            PIC X(14).
           05  RESL-LINE-COUNT            PIC S9(9) COMP.
           05  RESL-CREATED-BY            PIC X(12).
           05  RESL-INSURED-NAME          PIC X(60).
           05  RESL-SETTLEMENT-DATE       PIC 9(8).
           05  RESL-SETTLEMENT-DATE-R REDEFINES RESL-SETTLEMENT-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-CREATED-TS            PIC X(26).
           05  RESL-FILLER          PIC X(23).
