      * ==================================================================
      * COPYBOOK : COVT05LU - APAC1TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT05LU.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(10).
           05  COVT-VOYAGE-REF            PIC X(16).
           05  COVT-CANCELLED-FLAG        PIC X.
           05  COVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVT-UPDATED-TS            PIC X(26).
           05  COVT-CONTACT-EMAIL         PIC X(80).
           05  COVT-INSURED-NAME          PIC X(60).
           05  COVT-CARGO-CLASS           PIC X(4).
           05  COVT-FILLER          PIC X(34).
