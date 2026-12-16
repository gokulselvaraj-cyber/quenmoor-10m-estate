      * ==================================================================
      * COPYBOOK : BORT038X - IBERIA TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT038X.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(10).
           05  BORT-LINE-COUNT            PIC S9(9) COMP.
           05  BORT-EFFECTIVE-DATE        PIC 9(8).
           05  BORT-EFFECTIVE-DATE-R REDEFINES BORT-EFFECTIVE-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-CREATED-TS            PIC X(26).
           05  BORT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORT-SETTLEMENT-DATE       PIC 9(8).
           05  BORT-SETTLEMENT-DATE-R REDEFINES BORT-SETTLEMENT-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-PORT-OF-LOADING       PIC X(5).
           05  BORT-BROKER-REF            PIC X(14).
           05  BORT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORT-APPROVED-FLAG         PIC X.
           05  BORT-CURRENCY-CODE         PIC X(3).
           05  BORT-FILLER          PIC X(25).
