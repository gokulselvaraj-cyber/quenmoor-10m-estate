      * ==================================================================
      * COPYBOOK : RECS02LW - NORDIC STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS02LW.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(16).
           05  RECS-COUNTRY-CODE          PIC X(2).
           05  RECS-QUANTITY              PIC S9(9) COMP.
           05  RECS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECS-VESSEL-NAME           PIC X(40).
           05  RECS-STATUS-CODE           PIC X(3).
           05  RECS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-FILLER          PIC X(36).
