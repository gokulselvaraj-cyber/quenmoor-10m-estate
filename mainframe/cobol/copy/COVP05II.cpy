      * ==================================================================
      * COPYBOOK : COVP05II - EMEA1PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP05II.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(12).
           05  COVP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVP-COUNTRY-CODE          PIC X(2).
           05  COVP-CREATED-TS            PIC X(26).
           05  COVP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVP-EXPIRY-DATE           PIC 9(8).
           05  COVP-EXPIRY-DATE-R REDEFINES COVP-EXPIRY-DATE.
               10  COVP-YYYY  PIC 9(4).
               10  COVP-MM    PIC 99.
               10  COVP-DD    PIC 99.
           05  COVP-SURVEYOR-REF          PIC X(12).
           05  COVP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVP-FILLER          PIC X(34).
