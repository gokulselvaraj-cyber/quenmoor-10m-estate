      * ==================================================================
      * COPYBOOK : COVB05P6 - APAC1BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB05P6.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(16).
           05  COVB-APPROVED-FLAG         PIC X.
           05  COVB-CURRENCY-CODE         PIC X(3).
           05  COVB-STATUS-CODE           PIC X(3).
           05  COVB-CONTACT-EMAIL         PIC X(80).
           05  COVB-CREATED-BY            PIC X(12).
           05  COVB-VOYAGE-REF            PIC X(16).
           05  COVB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVB-PRIORITY              PIC S9(9) COMP.
           05  COVB-CANCELLED-FLAG        PIC X.
           05  COVB-REMARKS               PIC X(120).
           05  COVB-UPDATED-TS            PIC X(26).
           05  COVB-FILLER          PIC X(34).
