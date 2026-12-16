      * ==================================================================
      * COPYBOOK : RECO01PN - AMER OFFSHORE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO01PN.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECONCILIATION-NO     PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(16).
           05  RECO-EFFECTIVE-DATE        PIC 9(8).
           05  RECO-EFFECTIVE-DATE-R REDEFINES RECO-EFFECTIVE-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-SETTLEMENT-DATE       PIC 9(8).
           05  RECO-SETTLEMENT-DATE-R REDEFINES RECO-SETTLEMENT-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-INSURED-NAME          PIC X(60).
           05  RECO-CREATED-BY            PIC X(12).
           05  RECO-EXPIRY-DATE           PIC 9(8).
           05  RECO-EXPIRY-DATE-R REDEFINES RECO-EXPIRY-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECO-PORT-OF-DISCHARGE     PIC X(5).
           05  RECO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECO-FILLER          PIC X(27).
