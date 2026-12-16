      * ==================================================================
      * COPYBOOK : COVB04L6 - LEVANT BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB04L6.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(10).
           05  COVB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVB-VESSEL-NAME           PIC X(40).
           05  COVB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVB-STATUS-CODE           PIC X(3).
           05  COVB-APPROVED-FLAG         PIC X.
           05  COVB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVB-SURVEYOR-REF          PIC X(12).
           05  COVB-REMARKS               PIC X(120).
           05  COVB-EFFECTIVE-DATE        PIC 9(8).
           05  COVB-EFFECTIVE-DATE-R REDEFINES COVB-EFFECTIVE-DATE.
               10  COVB-YYYY  PIC 9(4).
               10  COVB-MM    PIC 99.
               10  COVB-DD    PIC 99.
           05  COVB-FILLER          PIC X(34).
