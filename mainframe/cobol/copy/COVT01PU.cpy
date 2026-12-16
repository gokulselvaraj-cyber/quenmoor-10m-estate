      * ==================================================================
      * COPYBOOK : COVT01PU - AMER TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT01PU.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(16).
           05  COVT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVT-COUNTRY-CODE          PIC X(2).
           05  COVT-PERIL-CODE            PIC X(4).
           05  COVT-QUANTITY              PIC S9(9) COMP.
           05  COVT-TREATY-REF            PIC X(12).
           05  COVT-SETTLEMENT-DATE       PIC 9(8).
           05  COVT-SETTLEMENT-DATE-R REDEFINES COVT-SETTLEMENT-DATE.
               10  COVT-YYYY  PIC 9(4).
               10  COVT-MM    PIC 99.
               10  COVT-DD    PIC 99.
           05  COVT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVT-FILLER          PIC X(34).
