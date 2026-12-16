      * ==================================================================
      * COPYBOOK : PORO087E - GULF1OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO087E.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(10).
           05  PORO-CANCELLED-FLAG        PIC X.
           05  PORO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORO-EXPIRY-DATE           PIC 9(8).
           05  PORO-EXPIRY-DATE-R REDEFINES PORO-EXPIRY-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-EFFECTIVE-DATE        PIC 9(8).
           05  PORO-EFFECTIVE-DATE-R REDEFINES PORO-EFFECTIVE-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-UPDATED-TS            PIC X(26).
           05  PORO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORO-SETTLEMENT-DATE       PIC 9(8).
           05  PORO-SETTLEMENT-DATE-R REDEFINES PORO-SETTLEMENT-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORO-PORT-OF-LOADING       PIC X(5).
           05  PORO-LINE-COUNT            PIC S9(9) COMP.
           05  PORO-FILLER          PIC X(18).
