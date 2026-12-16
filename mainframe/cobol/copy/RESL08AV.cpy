      * ==================================================================
      * COPYBOOK : RESL08AV - GULF1LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL08AV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(10).
           05  RESL-CANCELLED-FLAG        PIC X.
           05  RESL-INSURED-NAME          PIC X(60).
           05  RESL-UPDATED-TS            PIC X(26).
           05  RESL-CURRENCY-CODE         PIC X(3).
           05  RESL-LINE-COUNT            PIC S9(9) COMP.
           05  RESL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESL-PORT-OF-DISCHARGE     PIC X(5).
           05  RESL-EXPIRY-DATE           PIC 9(8).
           05  RESL-EXPIRY-DATE-R REDEFINES RESL-EXPIRY-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-APPROVED-FLAG         PIC X.
           05  RESL-FILLER          PIC X(23).
