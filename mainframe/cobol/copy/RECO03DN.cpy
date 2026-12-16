      * ==================================================================
      * COPYBOOK : RECO03DN - GULF OFFSHORE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO03DN.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECONCILIATION-NO     PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(10).
           05  RECO-UPDATED-TS            PIC X(26).
           05  RECO-CANCELLED-FLAG        PIC X.
           05  RECO-INSURED-NAME          PIC X(60).
           05  RECO-COUNTRY-CODE          PIC X(2).
           05  RECO-CREATED-BY            PIC X(12).
           05  RECO-CURRENCY-CODE         PIC X(3).
           05  RECO-REMARKS               PIC X(120).
           05  RECO-CONTACT-EMAIL         PIC X(80).
           05  RECO-FILLER          PIC X(27).
