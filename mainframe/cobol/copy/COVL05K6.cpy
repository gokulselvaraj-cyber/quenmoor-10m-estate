      * ==================================================================
      * COPYBOOK : COVL05K6 - APAC1LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL05K6.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(16).
           05  COVL-CREATED-BY            PIC X(12).
           05  COVL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVL-CONTACT-EMAIL         PIC X(80).
           05  COVL-QUANTITY              PIC S9(9) COMP.
           05  COVL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVL-PERIL-CODE            PIC X(4).
           05  COVL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVL-FILLER          PIC X(22).
