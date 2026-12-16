      * ==================================================================
      * COPYBOOK : CURB082R - GULF1BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB082R.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(12).
           05  CURB-COUNTRY-CODE          PIC X(2).
           05  CURB-QUANTITY              PIC S9(9) COMP.
           05  CURB-PRIORITY              PIC S9(9) COMP.
           05  CURB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURB-PORT-OF-DISCHARGE     PIC X(5).
           05  CURB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURB-STATUS-CODE           PIC X(3).
           05  CURB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURB-CREATED-TS            PIC X(26).
           05  CURB-FILLER          PIC X(19).
