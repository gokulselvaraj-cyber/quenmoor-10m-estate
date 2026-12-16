      * ==================================================================
      * COPYBOOK : COVT06PU - NORDIC1TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT06PU.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(16).
           05  COVT-CARGO-CLASS           PIC X(4).
           05  COVT-VOYAGE-REF            PIC X(16).
           05  COVT-CANCELLED-FLAG        PIC X.
           05  COVT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVT-REMARKS               PIC X(120).
           05  COVT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVT-EXPIRY-DATE           PIC 9(8).
           05  COVT-EXPIRY-DATE-R REDEFINES COVT-EXPIRY-DATE.
               10  COVT-YYYY  PIC 9(4).
               10  COVT-MM    PIC 99.
               10  COVT-DD    PIC 99.
           05  COVT-LINE-COUNT            PIC S9(9) COMP.
           05  COVT-FILLER          PIC X(34).
