      * ==================================================================
      * COPYBOOK : HOLT05EB - EMEA1TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT05EB.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(12).
           05  HOLT-EXPIRY-DATE           PIC 9(8).
           05  HOLT-EXPIRY-DATE-R REDEFINES HOLT-EXPIRY-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLT-EFFECTIVE-DATE        PIC 9(8).
           05  HOLT-EFFECTIVE-DATE-R REDEFINES HOLT-EFFECTIVE-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLT-STATUS-CODE           PIC X(3).
           05  HOLT-CURRENCY-CODE         PIC X(3).
           05  HOLT-VOYAGE-REF            PIC X(16).
           05  HOLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLT-FILLER          PIC X(27).
