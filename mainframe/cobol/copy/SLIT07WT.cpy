      * ==================================================================
      * COPYBOOK : SLIT07WT - GULF1TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT07WT.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(10).
           05  SLIT-LINE-COUNT            PIC S9(9) COMP.
           05  SLIT-PORT-OF-LOADING       PIC X(5).
           05  SLIT-PERIL-CODE            PIC X(4).
           05  SLIT-SETTLEMENT-DATE       PIC 9(8).
           05  SLIT-SETTLEMENT-DATE-R REDEFINES SLIT-SETTLEMENT-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-UPDATED-TS            PIC X(26).
           05  SLIT-CURRENCY-CODE         PIC X(3).
           05  SLIT-BROKER-REF            PIC X(14).
           05  SLIT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIT-FILLER          PIC X(21).
