      * ==================================================================
      * COPYBOOK : COVB0196 - APAC BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB0196.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(10).
           05  COVB-UPDATED-TS            PIC X(26).
           05  COVB-CREATED-TS            PIC X(26).
           05  COVB-CARGO-CLASS           PIC X(4).
           05  COVB-CURRENCY-CODE         PIC X(3).
           05  COVB-SURVEYOR-REF          PIC X(12).
           05  COVB-REMARKS               PIC X(120).
           05  COVB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVB-FILLER          PIC X(34).
