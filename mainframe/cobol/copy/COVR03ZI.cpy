      * ==================================================================
      * COPYBOOK : COVR03ZI - BALTIC REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR03ZI.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(10).
           05  COVR-SURVEYOR-REF          PIC X(12).
           05  COVR-SETTLEMENT-DATE       PIC 9(8).
           05  COVR-SETTLEMENT-DATE-R REDEFINES COVR-SETTLEMENT-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-PRIORITY              PIC S9(9) COMP.
           05  COVR-COUNTRY-CODE          PIC X(2).
           05  COVR-EXPIRY-DATE           PIC 9(8).
           05  COVR-EXPIRY-DATE-R REDEFINES COVR-EXPIRY-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVR-FILLER          PIC X(22).
