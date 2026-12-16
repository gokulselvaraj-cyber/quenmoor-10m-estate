      * ==================================================================
      * COPYBOOK : RECM01EK - APAC MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM01EK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-PORT-OF-LOADING       PIC X(5).
           05  RECM-REMARKS               PIC X(120).
           05  RECM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECM-VESSEL-NAME           PIC X(40).
           05  RECM-INSURED-NAME          PIC X(60).
           05  RECM-CURRENCY-CODE         PIC X(3).
           05  RECM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECM-PORT-OF-DISCHARGE     PIC X(5).
           05  RECM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECM-FILLER          PIC X(36).
