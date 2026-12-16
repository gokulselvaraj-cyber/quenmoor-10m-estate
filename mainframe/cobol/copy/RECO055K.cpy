      * ==================================================================
      * COPYBOOK : RECO055K - EMEA1OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO055K.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(12).
           05  RECO-PORT-OF-DISCHARGE     PIC X(5).
           05  RECO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECO-CREATED-TS            PIC X(26).
           05  RECO-VOYAGE-REF            PIC X(16).
           05  RECO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECO-BROKER-REF            PIC X(14).
           05  RECO-CONTACT-EMAIL         PIC X(80).
           05  RECO-CURRENCY-CODE         PIC X(3).
           05  RECO-PRIORITY              PIC S9(9) COMP.
           05  RECO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECO-SURVEYOR-REF          PIC X(12).
           05  RECO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECO-FILLER          PIC X(24).
