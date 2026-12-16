      * ==================================================================
      * COPYBOOK : COVR003I - REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR003I.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(12).
           05  COVR-APPROVED-FLAG         PIC X.
           05  COVR-PORT-OF-LOADING       PIC X(5).
           05  COVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVR-CURRENCY-CODE         PIC X(3).
           05  COVR-SETTLEMENT-DATE       PIC 9(8).
           05  COVR-SETTLEMENT-DATE-R REDEFINES COVR-SETTLEMENT-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-EFFECTIVE-DATE        PIC 9(8).
           05  COVR-EFFECTIVE-DATE-R REDEFINES COVR-EFFECTIVE-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-PRIORITY              PIC S9(9) COMP.
           05  COVR-CREATED-BY            PIC X(12).
           05  COVR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVR-QUANTITY              PIC S9(9) COMP.
           05  COVR-STATUS-CODE           PIC X(3).
           05  COVR-TREATY-REF            PIC X(12).
           05  COVR-FILLER          PIC X(22).
