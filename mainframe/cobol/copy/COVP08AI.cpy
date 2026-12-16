      * ==================================================================
      * COPYBOOK : COVP08AI - GULF1PROJECT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVP08AI.
           05  COVP-REC-TYPE        PIC X(2).
           05  COVP-COVERAGE-NO           PIC X(12).
           05  COVP-PROJECT-REF           PIC X(16).
           05  COVP-INSURED-NAME          PIC X(60).
           05  COVP-CANCELLED-FLAG        PIC X.
           05  COVP-EFFECTIVE-DATE        PIC 9(8).
           05  COVP-EFFECTIVE-DATE-R REDEFINES COVP-EFFECTIVE-DATE.
               10  COVP-YYYY  PIC 9(4).
               10  COVP-MM    PIC 99.
               10  COVP-DD    PIC 99.
           05  COVP-CONTACT-EMAIL         PIC X(80).
           05  COVP-APPROVED-FLAG         PIC X.
           05  COVP-CREATED-TS            PIC X(26).
           05  COVP-BROKER-REF            PIC X(14).
           05  COVP-FILLER          PIC X(34).
