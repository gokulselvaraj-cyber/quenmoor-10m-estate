      * ==================================================================
      * COPYBOOK : EXPS084X - GULF1STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS084X.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(12).
           05  EXPS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPS-REMARKS               PIC X(120).
           05  EXPS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPS-CANCELLED-FLAG        PIC X.
           05  EXPS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPS-CURRENCY-CODE         PIC X(3).
           05  EXPS-VESSEL-NAME           PIC X(40).
           05  EXPS-FILLER          PIC X(25).
