      * ==================================================================
      * COPYBOOK : RECS05DW - EMEA1STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS05DW.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECS-SURVEYOR-REF          PIC X(12).
           05  RECS-LINE-COUNT            PIC S9(9) COMP.
           05  RECS-VESSEL-NAME           PIC X(40).
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-PERIL-CODE            PIC X(4).
           05  RECS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECS-LIEN-FLAG             PIC X.
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-FILLER          PIC X(36).
