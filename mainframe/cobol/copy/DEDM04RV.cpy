      * ==================================================================
      * COPYBOOK : DEDM04RV - LEVANT MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM04RV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(10).
           05  DEDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDM-CREATED-TS            PIC X(26).
           05  DEDM-TREATY-REF            PIC X(12).
           05  DEDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDM-PORT-OF-LOADING       PIC X(5).
           05  DEDM-CREATED-BY            PIC X(12).
           05  DEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDM-FILLER          PIC X(35).
