      * ==================================================================
      * COPYBOOK : RECS03PW - GULF STORAGE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS03PW.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECOVERY-NO           PIC X(12).
           05  RECS-STORAGE-REF           PIC X(16).
           05  RECS-VESSEL-NAME           PIC X(40).
           05  RECS-PERIL-CODE            PIC X(4).
           05  RECS-CARGO-CLASS           PIC X(4).
           05  RECS-STATUS-CODE           PIC X(3).
           05  RECS-LIEN-FLAG             PIC X.
           05  RECS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-CANCELLED-FLAG        PIC X.
           05  RECS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECS-BROKER-REF            PIC X(14).
           05  RECS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECS-FILLER          PIC X(36).
