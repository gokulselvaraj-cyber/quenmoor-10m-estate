      * ==================================================================
      * COPYBOOK : COVL02S6 - IBERIA LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL02S6.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(16).
           05  COVL-CREATED-TS            PIC X(26).
           05  COVL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVL-SURVEYOR-REF          PIC X(12).
           05  COVL-PORT-OF-LOADING       PIC X(5).
           05  COVL-QUANTITY              PIC S9(9) COMP.
           05  COVL-COUNTRY-CODE          PIC X(2).
           05  COVL-BROKER-REF            PIC X(14).
           05  COVL-CANCELLED-FLAG        PIC X.
           05  COVL-APPROVED-FLAG         PIC X.
           05  COVL-FILLER          PIC X(22).
