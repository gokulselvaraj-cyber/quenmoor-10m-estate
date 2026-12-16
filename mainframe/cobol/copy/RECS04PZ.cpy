      * ==================================================================
      * COPYBOOK : RECS04PZ - LEVANT STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS04PZ.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(12).
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-QUANTITY              PIC S9(9) COMP.
           05  RECS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECS-VESSEL-NAME           PIC X(40).
           05  RECS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECS-LIEN-FLAG             PIC X.
           05  RECS-FILLER          PIC X(39).
