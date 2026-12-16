      * ==================================================================
      * COPYBOOK : RECO03HK - GULF OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO03HK.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(16).
           05  RECO-COUNTRY-CODE          PIC X(2).
           05  RECO-CARGO-CLASS           PIC X(4).
           05  RECO-QUANTITY              PIC S9(9) COMP.
           05  RECO-PRIORITY              PIC S9(9) COMP.
           05  RECO-SURVEYOR-REF          PIC X(12).
           05  RECO-CANCELLED-FLAG        PIC X.
           05  RECO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECO-CREATED-BY            PIC X(12).
           05  RECO-REMARKS               PIC X(120).
           05  RECO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECO-FILLER          PIC X(24).
