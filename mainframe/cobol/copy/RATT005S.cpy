      * ==================================================================
      * COPYBOOK : RATT005S - TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT005S.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(10).
           05  RATT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATT-SETTLEMENT-DATE       PIC 9(8).
           05  RATT-SETTLEMENT-DATE-R REDEFINES RATT-SETTLEMENT-DATE.
               10  RATT-YYYY  PIC 9(4).
               10  RATT-MM    PIC 99.
               10  RATT-DD    PIC 99.
           05  RATT-COUNTRY-CODE          PIC X(2).
           05  RATT-LINE-COUNT            PIC S9(9) COMP.
           05  RATT-EFFECTIVE-DATE        PIC 9(8).
           05  RATT-EFFECTIVE-DATE-R REDEFINES RATT-EFFECTIVE-DATE.
               10  RATT-YYYY  PIC 9(4).
               10  RATT-MM    PIC 99.
               10  RATT-DD    PIC 99.
           05  RATT-FILLER          PIC X(32).
