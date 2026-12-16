      * ==================================================================
      * COPYBOOK : LINO03LU - GULF OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO03LU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(10).
           05  LINO-PORT-OF-LOADING       PIC X(5).
           05  LINO-APPROVED-FLAG         PIC X.
           05  LINO-INSURED-NAME          PIC X(60).
           05  LINO-CURRENCY-CODE         PIC X(3).
           05  LINO-PORT-OF-DISCHARGE     PIC X(5).
           05  LINO-CARGO-CLASS           PIC X(4).
           05  LINO-SETTLEMENT-DATE       PIC 9(8).
           05  LINO-SETTLEMENT-DATE-R REDEFINES LINO-SETTLEMENT-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-FILLER          PIC X(34).
