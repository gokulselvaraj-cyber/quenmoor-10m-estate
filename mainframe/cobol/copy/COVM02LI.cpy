      * ==================================================================
      * COPYBOOK : COVM02LI - NORDIC MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM02LI.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(10).
           05  COVM-EFFECTIVE-DATE        PIC 9(8).
           05  COVM-EFFECTIVE-DATE-R REDEFINES COVM-EFFECTIVE-DATE.
               10  COVM-YYYY  PIC 9(4).
               10  COVM-MM    PIC 99.
               10  COVM-DD    PIC 99.
           05  COVM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVM-CARGO-CLASS           PIC X(4).
           05  COVM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVM-SETTLEMENT-DATE       PIC 9(8).
           05  COVM-SETTLEMENT-DATE-R REDEFINES COVM-SETTLEMENT-DATE.
               10  COVM-YYYY  PIC 9(4).
               10  COVM-MM    PIC 99.
               10  COVM-DD    PIC 99.
           05  COVM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVM-TREATY-REF            PIC X(12).
           05  COVM-PRIORITY              PIC S9(9) COMP.
           05  COVM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVM-CURRENCY-CODE         PIC X(3).
           05  COVM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVM-FILLER          PIC X(22).
