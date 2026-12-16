      * ==================================================================
      * COPYBOOK : COVO030I - IBERIA OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO030I.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(10).
           05  COVO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVO-EFFECTIVE-DATE        PIC 9(8).
           05  COVO-EFFECTIVE-DATE-R REDEFINES COVO-EFFECTIVE-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVO-CURRENCY-CODE         PIC X(3).
           05  COVO-CREATED-BY            PIC X(12).
           05  COVO-SURVEYOR-REF          PIC X(12).
           05  COVO-APPROVED-FLAG         PIC X.
           05  COVO-BROKER-REF            PIC X(14).
           05  COVO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVO-FILLER          PIC X(34).
