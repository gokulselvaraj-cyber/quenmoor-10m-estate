      * ==================================================================
      * COPYBOOK : COVR04JI - LEVANT REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR04JI.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(16).
           05  COVR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVR-LIEN-FLAG             PIC X.
           05  COVR-TREATY-REF            PIC X(12).
           05  COVR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVR-BROKER-REF            PIC X(14).
           05  COVR-EFFECTIVE-DATE        PIC 9(8).
           05  COVR-EFFECTIVE-DATE-R REDEFINES COVR-EFFECTIVE-DATE.
               10  COVR-YYYY  PIC 9(4).
               10  COVR-MM    PIC 99.
               10  COVR-DD    PIC 99.
           05  COVR-FILLER          PIC X(22).
