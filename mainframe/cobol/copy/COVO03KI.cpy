      * ==================================================================
      * COPYBOOK : COVO03KI - GULF OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO03KI.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(10).
           05  COVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVO-INSURED-NAME          PIC X(60).
           05  COVO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVO-EXPIRY-DATE           PIC 9(8).
           05  COVO-EXPIRY-DATE-R REDEFINES COVO-EXPIRY-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-STATUS-CODE           PIC X(3).
           05  COVO-SETTLEMENT-DATE       PIC 9(8).
           05  COVO-SETTLEMENT-DATE-R REDEFINES COVO-SETTLEMENT-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-SURVEYOR-REF          PIC X(12).
           05  COVO-CANCELLED-FLAG        PIC X.
           05  COVO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVO-BROKER-REF            PIC X(14).
           05  COVO-CREATED-TS            PIC X(26).
           05  COVO-FILLER          PIC X(34).
