      * ==================================================================
      * COPYBOOK : COVP04EI - BALTIC PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP04EI.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(10).
           05  COVP-CREATED-TS            PIC X(26).
           05  COVP-VESSEL-NAME           PIC X(40).
           05  COVP-PORT-OF-DISCHARGE     PIC X(5).
           05  COVP-CREATED-BY            PIC X(12).
           05  COVP-UPDATED-TS            PIC X(26).
           05  COVP-CARGO-CLASS           PIC X(4).
           05  COVP-SETTLEMENT-DATE       PIC 9(8).
           05  COVP-SETTLEMENT-DATE-R REDEFINES COVP-SETTLEMENT-DATE.
               10  COVP-YYYY  PIC 9(4).
               10  COVP-MM    PIC 99.
               10  COVP-DD    PIC 99.
           05  COVP-BROKER-REF            PIC X(14).
           05  COVP-FILLER          PIC X(34).
