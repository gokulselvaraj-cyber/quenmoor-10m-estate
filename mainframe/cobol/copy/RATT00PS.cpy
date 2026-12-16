      * ==================================================================
      * COPYBOOK : RATT00PS - EMEA TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT00PS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(10).
           05  RATT-CANCELLED-FLAG        PIC X.
           05  RATT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATT-CREATED-TS            PIC X(26).
           05  RATT-VOYAGE-REF            PIC X(16).
           05  RATT-PERIL-CODE            PIC X(4).
           05  RATT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATT-EFFECTIVE-DATE        PIC 9(8).
           05  RATT-EFFECTIVE-DATE-R REDEFINES RATT-EFFECTIVE-DATE.
               10  RATT-YYYY  PIC 9(4).
               10  RATT-MM    PIC 99.
               10  RATT-DD    PIC 99.
           05  RATT-SETTLEMENT-DATE       PIC 9(8).
           05  RATT-SETTLEMENT-DATE-R REDEFINES RATT-SETTLEMENT-DATE.
               10  RATT-YYYY  PIC 9(4).
               10  RATT-MM    PIC 99.
               10  RATT-DD    PIC 99.
           05  RATT-FILLER          PIC X(32).
