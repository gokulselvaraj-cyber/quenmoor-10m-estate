      * ==================================================================
      * COPYBOOK : EXCO0121 - EMEA OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO0121.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(16).
           05  EXCO-PERIL-CODE            PIC X(4).
           05  EXCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCO-PRIORITY              PIC S9(9) COMP.
           05  EXCO-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCO-COUNTRY-CODE          PIC X(2).
           05  EXCO-VOYAGE-REF            PIC X(16).
           05  EXCO-FILLER          PIC X(17).
