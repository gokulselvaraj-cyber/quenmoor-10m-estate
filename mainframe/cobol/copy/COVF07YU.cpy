      * ==================================================================
      * COPYBOOK : COVF07YU - GULF1FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF07YU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(16).
           05  COVF-APPROVED-FLAG         PIC X.
           05  COVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVF-EFFECTIVE-DATE        PIC 9(8).
           05  COVF-EFFECTIVE-DATE-R REDEFINES COVF-EFFECTIVE-DATE.
               10  COVF-YYYY  PIC 9(4).
               10  COVF-MM    PIC 99.
               10  COVF-DD    PIC 99.
           05  COVF-EXPIRY-DATE           PIC 9(8).
           05  COVF-EXPIRY-DATE-R REDEFINES COVF-EXPIRY-DATE.
               10  COVF-YYYY  PIC 9(4).
               10  COVF-MM    PIC 99.
               10  COVF-DD    PIC 99.
           05  COVF-QUANTITY              PIC S9(9) COMP.
           05  COVF-LINE-COUNT            PIC S9(9) COMP.
           05  COVF-FILLER          PIC X(22).
