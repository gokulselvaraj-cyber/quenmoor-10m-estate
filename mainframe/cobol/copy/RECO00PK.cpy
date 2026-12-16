      * ==================================================================
      * COPYBOOK : RECO00PK - EMEA OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO00PK.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(10).
           05  RECO-QUANTITY              PIC S9(9) COMP.
           05  RECO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECO-PORT-OF-DISCHARGE     PIC X(5).
           05  RECO-INSURED-NAME          PIC X(60).
           05  RECO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECO-TREATY-REF            PIC X(12).
           05  RECO-FILLER          PIC X(24).
