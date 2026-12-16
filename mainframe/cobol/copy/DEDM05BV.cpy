      * ==================================================================
      * COPYBOOK : DEDM05BV - EMEA1MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM05BV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(16).
           05  DEDM-COUNTRY-CODE          PIC X(2).
           05  DEDM-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDM-STATUS-CODE           PIC X(3).
           05  DEDM-CURRENCY-CODE         PIC X(3).
           05  DEDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDM-APPROVED-FLAG         PIC X.
           05  DEDM-CANCELLED-FLAG        PIC X.
           05  DEDM-FILLER          PIC X(35).
