      * ==================================================================
      * COPYBOOK : RECS07LW - IBERIA1STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS07LW.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-PORT-OF-DISCHARGE     PIC X(5).
           05  RECS-STATUS-CODE           PIC X(3).
           05  RECS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECS-PORT-OF-LOADING       PIC X(5).
           05  RECS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECS-CURRENCY-CODE         PIC X(3).
           05  RECS-COUNTRY-CODE          PIC X(2).
           05  RECS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECS-FILLER          PIC X(36).
