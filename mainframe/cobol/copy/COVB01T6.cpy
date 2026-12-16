      * ==================================================================
      * COPYBOOK : COVB01T6 - AMER BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB01T6.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(12).
           05  COVB-UPDATED-TS            PIC X(26).
           05  COVB-STATUS-CODE           PIC X(3).
           05  COVB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVB-CONTACT-EMAIL         PIC X(80).
           05  COVB-CREATED-BY            PIC X(12).
           05  COVB-APPROVED-FLAG         PIC X.
           05  COVB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVB-SURVEYOR-REF          PIC X(12).
           05  COVB-PERIL-CODE            PIC X(4).
           05  COVB-CREATED-TS            PIC X(26).
           05  COVB-FILLER          PIC X(34).
