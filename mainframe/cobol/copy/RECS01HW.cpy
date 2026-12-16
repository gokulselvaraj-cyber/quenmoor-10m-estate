      * ==================================================================
      * COPYBOOK : RECS01HW - APAC STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS01HW.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECS-STATUS-CODE           PIC X(3).
           05  RECS-QUANTITY              PIC S9(9) COMP.
           05  RECS-SURVEYOR-REF          PIC X(12).
           05  RECS-FILLER          PIC X(36).
