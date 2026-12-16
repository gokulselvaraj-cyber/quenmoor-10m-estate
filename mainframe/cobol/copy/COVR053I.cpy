      * ==================================================================
      * COPYBOOK : COVR053I - EMEA1REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR053I.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(10).
           05  COVR-INSURED-NAME          PIC X(60).
           05  COVR-UPDATED-TS            PIC X(26).
           05  COVR-LIEN-FLAG             PIC X.
           05  COVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVR-LINE-COUNT            PIC S9(9) COMP.
           05  COVR-SETTLEMENT-DATE       PIC 9(8).
           05  COVR-SETTLEMENT-DATE-R REDEFINES COVR-SETTLEMENT-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-EXPIRY-DATE           PIC 9(8).
           05  COVR-EXPIRY-DATE-R REDEFINES COVR-EXPIRY-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVR-CREATED-BY            PIC X(12).
           05  COVR-FILLER          PIC X(22).
