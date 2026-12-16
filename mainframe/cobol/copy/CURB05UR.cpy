      * ==================================================================
      * COPYBOOK : CURB05UR - APAC1BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB05UR.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(12).
           05  CURB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURB-LIEN-FLAG             PIC X.
           05  CURB-CURRENCY-CODE         PIC X(3).
           05  CURB-APPROVED-FLAG         PIC X.
           05  CURB-QUANTITY              PIC S9(9) COMP.
           05  CURB-CREATED-BY            PIC X(12).
           05  CURB-REMARKS               PIC X(120).
           05  CURB-UPDATED-TS            PIC X(26).
           05  CURB-FILLER          PIC X(19).
