      * ==================================================================
      * COPYBOOK : COVH04RU - LEVANT HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH04RU.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(16).
           05  COVH-PORT-OF-DISCHARGE     PIC X(5).
           05  COVH-BROKER-REF            PIC X(14).
           05  COVH-LINE-COUNT            PIC S9(9) COMP.
           05  COVH-CANCELLED-FLAG        PIC X.
           05  COVH-EXPIRY-DATE           PIC 9(8).
           05  COVH-EXPIRY-DATE-R REDEFINES COVH-EXPIRY-DATE.
               10  COVH-YYYY  PIC 9(4).
               10  COVH-MM    PIC 99.
               10  COVH-DD    PIC 99.
           05  COVH-INSURED-NAME          PIC X(60).
           05  COVH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVH-EFFECTIVE-DATE        PIC 9(8).
           05  COVH-EFFECTIVE-DATE-R REDEFINES COVH-EFFECTIVE-DATE.
               10  COVH-YYYY  PIC 9(4).
               10  COVH-MM    PIC 99.
               10  COVH-DD    PIC 99.
           05  COVH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVH-FILLER          PIC X(34).
