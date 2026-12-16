      * ==================================================================
      * COPYBOOK : COVH03NU - GULF HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH03NU.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(12).
           05  COVH-SETTLEMENT-DATE       PIC 9(8).
           05  COVH-SETTLEMENT-DATE-R REDEFINES COVH-SETTLEMENT-DATE.
               10  COVH-YYYY  PIC 9(4).
               10  COVH-MM    PIC 99.
               10  COVH-DD    PIC 99.
           05  COVH-CANCELLED-FLAG        PIC X.
           05  COVH-LINE-COUNT            PIC S9(9) COMP.
           05  COVH-PORT-OF-LOADING       PIC X(5).
           05  COVH-CREATED-TS            PIC X(26).
           05  COVH-TREATY-REF            PIC X(12).
           05  COVH-CURRENCY-CODE         PIC X(3).
           05  COVH-REMARKS               PIC X(120).
           05  COVH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVH-FILLER          PIC X(34).
