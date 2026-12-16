      * ==================================================================
      * COPYBOOK : RECO065N - AMER1OFFSHORE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO065N.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECONCILIATION-NO     PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(10).
           05  RECO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECO-VESSEL-NAME           PIC X(40).
           05  RECO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECO-PERIL-CODE            PIC X(4).
           05  RECO-INSURED-NAME          PIC X(60).
           05  RECO-QUANTITY              PIC S9(9) COMP.
           05  RECO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECO-REMARKS               PIC X(120).
           05  RECO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECO-FILLER          PIC X(27).
