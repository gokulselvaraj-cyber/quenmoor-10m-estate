      * ==================================================================
      * COPYBOOK : RECO005K - OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO005K.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(12).
           05  RECO-SETTLEMENT-DATE       PIC 9(8).
           05  RECO-SETTLEMENT-DATE-R REDEFINES RECO-SETTLEMENT-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECO-APPROVED-FLAG         PIC X.
           05  RECO-PERIL-CODE            PIC X(4).
           05  RECO-CURRENCY-CODE         PIC X(3).
           05  RECO-CREATED-BY            PIC X(12).
           05  RECO-CARGO-CLASS           PIC X(4).
           05  RECO-CREATED-TS            PIC X(26).
           05  RECO-QUANTITY              PIC S9(9) COMP.
           05  RECO-EFFECTIVE-DATE        PIC 9(8).
           05  RECO-EFFECTIVE-DATE-R REDEFINES RECO-EFFECTIVE-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECO-FILLER          PIC X(24).
