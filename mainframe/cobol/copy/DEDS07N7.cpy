      * ==================================================================
      * COPYBOOK : DEDS07N7 - IBERIA1STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS07N7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(16).
           05  DEDS-UPDATED-TS            PIC X(26).
           05  DEDS-CANCELLED-FLAG        PIC X.
           05  DEDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDS-REMARKS               PIC X(120).
           05  DEDS-COUNTRY-CODE          PIC X(2).
           05  DEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDS-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDS-FILLER          PIC X(35).
