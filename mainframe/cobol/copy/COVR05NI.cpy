      * ==================================================================
      * COPYBOOK : COVR05NI - APAC1REINSURANCE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVR05NI.
           05  COVR-REC-TYPE        PIC X(2).
           05  COVR-COVERAGE-NO           PIC X(12).
           05  COVR-REINSURANCE-REF       PIC X(12).
           05  COVR-CONTACT-EMAIL         PIC X(80).
           05  COVR-STATUS-CODE           PIC X(3).
           05  COVR-TREATY-REF            PIC X(12).
           05  COVR-SURVEYOR-REF          PIC X(12).
           05  COVR-COUNTRY-CODE          PIC X(2).
           05  COVR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVR-LINE-COUNT            PIC S9(9) COMP.
           05  COVR-FILLER          PIC X(22).
