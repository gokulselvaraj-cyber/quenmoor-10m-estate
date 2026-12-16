      * ==================================================================
      * COPYBOOK : RECS00XW - EMEA STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS00XW.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(16).
           05  RECS-PERIL-CODE            PIC X(4).
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-SURVEYOR-REF          PIC X(12).
           05  RECS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-VESSEL-NAME           PIC X(40).
           05  RECS-CREATED-TS            PIC X(26).
           05  RECS-FILLER          PIC X(36).
