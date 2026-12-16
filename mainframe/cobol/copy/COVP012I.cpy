      * ==================================================================
      * COPYBOOK : COVP012I - EMEA PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP012I.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(12).
           05  COVP-PERIL-CODE            PIC X(4).
           05  COVP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVP-CURRENCY-CODE         PIC X(3).
           05  COVP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVP-APPROVED-FLAG         PIC X.
           05  COVP-REMARKS               PIC X(120).
           05  COVP-BROKER-REF            PIC X(14).
           05  COVP-UPDATED-TS            PIC X(26).
           05  COVP-EFFECTIVE-DATE        PIC 9(8).
           05  COVP-EFFECTIVE-DATE-R REDEFINES COVP-EFFECTIVE-DATE.
               10  COVP-YYYY  PIC 9(4).
               10  COVP-MM    PIC 99.
               10  COVP-DD    PIC 99.
           05  COVP-FILLER          PIC X(34).
