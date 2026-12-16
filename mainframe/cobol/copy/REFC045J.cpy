      * ==================================================================
      * COPYBOOK : REFC045J - BALTIC CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC045J.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(10).
           05  REFC-TREATY-REF            PIC X(12).
           05  REFC-REMARKS               PIC X(120).
           05  REFC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFC-CARGO-CLASS           PIC X(4).
           05  REFC-VESSEL-NAME           PIC X(40).
           05  REFC-PRIORITY              PIC S9(9) COMP.
           05  REFC-LIEN-FLAG             PIC X.
           05  REFC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFC-PORT-OF-DISCHARGE     PIC X(5).
           05  REFC-STATUS-CODE           PIC X(3).
           05  REFC-APPROVED-FLAG         PIC X.
           05  REFC-FILLER          PIC X(23).
