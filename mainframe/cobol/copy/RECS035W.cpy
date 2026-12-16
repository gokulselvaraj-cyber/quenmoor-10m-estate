      * ==================================================================
      * COPYBOOK : RECS035W - IBERIA STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS035W.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(16).
           05  RECS-PERIL-CODE            PIC X(4).
           05  RECS-LIEN-FLAG             PIC X.
           05  RECS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECS-PORT-OF-DISCHARGE     PIC X(5).
           05  RECS-UPDATED-TS            PIC X(26).
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-CONTACT-EMAIL         PIC X(80).
           05  RECS-CREATED-TS            PIC X(26).
           05  RECS-FILLER          PIC X(36).
