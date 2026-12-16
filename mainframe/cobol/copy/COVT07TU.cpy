      * ==================================================================
      * COPYBOOK : COVT07TU - GULF1TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT07TU.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(12).
           05  COVT-CONTACT-EMAIL         PIC X(80).
           05  COVT-CARGO-CLASS           PIC X(4).
           05  COVT-PORT-OF-LOADING       PIC X(5).
           05  COVT-APPROVED-FLAG         PIC X.
           05  COVT-VOYAGE-REF            PIC X(16).
           05  COVT-SETTLEMENT-DATE       PIC 9(8).
           05  COVT-SETTLEMENT-DATE-R REDEFINES COVT-SETTLEMENT-DATE.
               10  COVT-YYYY  PIC 9(4).
               10  COVT-MM    PIC 99.
               10  COVT-DD    PIC 99.
           05  COVT-VESSEL-NAME           PIC X(40).
           05  COVT-FILLER          PIC X(34).
