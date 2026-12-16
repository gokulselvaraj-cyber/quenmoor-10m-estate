      * ==================================================================
      * COPYBOOK : COVB0416 - BALTIC BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB0416.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(16).
           05  COVB-CARGO-CLASS           PIC X(4).
           05  COVB-INSURED-NAME          PIC X(60).
           05  COVB-APPROVED-FLAG         PIC X.
           05  COVB-QUANTITY              PIC S9(9) COMP.
           05  COVB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVB-CREATED-TS            PIC X(26).
           05  COVB-EFFECTIVE-DATE        PIC 9(8).
           05  COVB-EFFECTIVE-DATE-R REDEFINES COVB-EFFECTIVE-DATE.
               10  COVB-YYYY  PIC 9(4).
               10  COVB-MM    PIC 99.
               10  COVB-DD    PIC 99.
           05  COVB-FILLER          PIC X(34).
