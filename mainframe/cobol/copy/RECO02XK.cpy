      * ==================================================================
      * COPYBOOK : RECO02XK - IBERIA OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO02XK.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(16).
           05  RECO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECO-CREATED-BY            PIC X(12).
           05  RECO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECO-CARGO-CLASS           PIC X(4).
           05  RECO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECO-LINE-COUNT            PIC S9(9) COMP.
           05  RECO-CURRENCY-CODE         PIC X(3).
           05  RECO-INSURED-NAME          PIC X(60).
           05  RECO-VOYAGE-REF            PIC X(16).
           05  RECO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECO-FILLER          PIC X(24).
