      * ==================================================================
      * COPYBOOK : CURB05AR - EMEA1BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB05AR.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(16).
           05  CURB-PRIORITY              PIC S9(9) COMP.
           05  CURB-TREATY-REF            PIC X(12).
           05  CURB-CURRENCY-CODE         PIC X(3).
           05  CURB-PORT-OF-DISCHARGE     PIC X(5).
           05  CURB-VOYAGE-REF            PIC X(16).
           05  CURB-STATUS-CODE           PIC X(3).
           05  CURB-APPROVED-FLAG         PIC X.
           05  CURB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURB-FILLER          PIC X(19).
