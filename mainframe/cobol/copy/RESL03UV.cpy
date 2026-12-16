      * ==================================================================
      * COPYBOOK : RESL03UV - GULF LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL03UV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(16).
           05  RESL-PORT-OF-LOADING       PIC X(5).
           05  RESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESL-STATUS-CODE           PIC X(3).
           05  RESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESL-EXPIRY-DATE           PIC 9(8).
           05  RESL-EXPIRY-DATE-R REDEFINES RESL-EXPIRY-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-UPDATED-TS            PIC X(26).
           05  RESL-EFFECTIVE-DATE        PIC 9(8).
           05  RESL-EFFECTIVE-DATE-R REDEFINES RESL-EFFECTIVE-DATE.
               10  RESL-YYYY  PIC 9(4).
               10  RESL-MM    PIC 99.
               10  RESL-DD    PIC 99.
           05  RESL-FILLER          PIC X(23).
