      * ==================================================================
      * COPYBOOK : COVP07QI - IBERIA1PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP07QI.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(12).
           05  COVP-CARGO-CLASS           PIC X(4).
           05  COVP-INSURED-NAME          PIC X(60).
           05  COVP-REMARKS               PIC X(120).
           05  COVP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVP-BROKER-REF            PIC X(14).
           05  COVP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVP-CURRENCY-CODE         PIC X(3).
           05  COVP-SETTLEMENT-DATE       PIC 9(8).
           05  COVP-SETTLEMENT-DATE-R REDEFINES COVP-SETTLEMENT-DATE.
               10  COVP-YYYY  PIC 9(4).
               10  COVP-MM    PIC 99.
               10  COVP-DD    PIC 99.
           05  COVP-FILLER          PIC X(34).
