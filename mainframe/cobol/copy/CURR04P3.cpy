      * ==================================================================
      * COPYBOOK : CURR04P3 - LEVANT REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR04P3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(16).
           05  CURR-CREATED-TS            PIC X(26).
           05  CURR-CONTACT-EMAIL         PIC X(80).
           05  CURR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURR-CREATED-BY            PIC X(12).
           05  CURR-TREATY-REF            PIC X(12).
           05  CURR-APPROVED-FLAG         PIC X.
           05  CURR-PORT-OF-DISCHARGE     PIC X(5).
           05  CURR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURR-REMARKS               PIC X(120).
           05  CURR-FILLER          PIC X(31).
