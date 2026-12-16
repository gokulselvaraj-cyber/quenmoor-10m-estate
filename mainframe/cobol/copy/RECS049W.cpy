      * ==================================================================
      * COPYBOOK : RECS049W - BALTIC STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS049W.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-QUANTITY              PIC S9(9) COMP.
           05  RECS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECS-PRIORITY              PIC S9(9) COMP.
           05  RECS-CREATED-TS            PIC X(26).
           05  RECS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECS-CURRENCY-CODE         PIC X(3).
           05  RECS-FILLER          PIC X(36).
