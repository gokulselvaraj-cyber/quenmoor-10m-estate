      * ==================================================================
      * COPYBOOK : DEDO006V - OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO006V.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(16).
           05  DEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDO-SETTLEMENT-DATE       PIC 9(8).
           05  DEDO-SETTLEMENT-DATE-R REDEFINES DEDO-SETTLEMENT-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDO-CANCELLED-FLAG        PIC X.
           05  DEDO-LINE-COUNT            PIC S9(9) COMP.
           05  DEDO-SURVEYOR-REF          PIC X(12).
           05  DEDO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDO-CARGO-CLASS           PIC X(4).
           05  DEDO-EFFECTIVE-DATE        PIC 9(8).
           05  DEDO-EFFECTIVE-DATE-R REDEFINES DEDO-EFFECTIVE-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-CURRENCY-CODE         PIC X(3).
           05  DEDO-FILLER          PIC X(23).
