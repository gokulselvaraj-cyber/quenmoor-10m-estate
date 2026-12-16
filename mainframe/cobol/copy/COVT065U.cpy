      * ==================================================================
      * COPYBOOK : COVT065U - AMER1TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT065U.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(12).
           05  COVT-CANCELLED-FLAG        PIC X.
           05  COVT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVT-APPROVED-FLAG         PIC X.
           05  COVT-SETTLEMENT-DATE       PIC 9(8).
           05  COVT-SETTLEMENT-DATE-R REDEFINES COVT-SETTLEMENT-DATE.
               10  COVT-YYYY  PIC 9(4).
               10  COVT-MM    PIC 99.
               10  COVT-DD    PIC 99.
           05  COVT-INSURED-NAME          PIC X(60).
           05  COVT-QUANTITY              PIC S9(9) COMP.
           05  COVT-PERIL-CODE            PIC X(4).
           05  COVT-COUNTRY-CODE          PIC X(2).
           05  COVT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVT-REMARKS               PIC X(120).
           05  COVT-BROKER-REF            PIC X(14).
           05  COVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVT-FILLER          PIC X(34).
