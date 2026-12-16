      * ==================================================================
      * COPYBOOK : RECS01XZ - AMER STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS01XZ.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(12).
           05  RECS-CARGO-CLASS           PIC X(4).
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-SETTLEMENT-DATE       PIC 9(8).
           05  RECS-SETTLEMENT-DATE-R REDEFINES RECS-SETTLEMENT-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-TREATY-REF            PIC X(12).
           05  RECS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECS-LINE-COUNT            PIC S9(9) COMP.
           05  RECS-QUANTITY              PIC S9(9) COMP.
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-LIEN-FLAG             PIC X.
           05  RECS-FILLER          PIC X(39).
