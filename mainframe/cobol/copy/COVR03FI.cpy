      * ==================================================================
      * COPYBOOK : COVR03FI - GULF REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR03FI.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(16).
           05  COVR-SETTLEMENT-DATE       PIC 9(8).
           05  COVR-SETTLEMENT-DATE-R REDEFINES COVR-SETTLEMENT-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVR-CANCELLED-FLAG        PIC X.
           05  COVR-PRIORITY              PIC S9(9) COMP.
           05  COVR-VOYAGE-REF            PIC X(16).
           05  COVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVR-EXPIRY-DATE           PIC 9(8).
           05  COVR-EXPIRY-DATE-R REDEFINES COVR-EXPIRY-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVR-CURRENCY-CODE         PIC X(3).
           05  COVR-FILLER          PIC X(22).
