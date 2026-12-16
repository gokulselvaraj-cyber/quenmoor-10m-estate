      * ==================================================================
      * COPYBOOK : RECO07XK - GULF1OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO07XK.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(16).
           05  RECO-CARGO-CLASS           PIC X(4).
           05  RECO-CREATED-TS            PIC X(26).
           05  RECO-CURRENCY-CODE         PIC X(3).
           05  RECO-EXPIRY-DATE           PIC 9(8).
           05  RECO-EXPIRY-DATE-R REDEFINES RECO-EXPIRY-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-EFFECTIVE-DATE        PIC 9(8).
           05  RECO-EFFECTIVE-DATE-R REDEFINES RECO-EFFECTIVE-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-LIEN-FLAG             PIC X.
           05  RECO-COUNTRY-CODE          PIC X(2).
           05  RECO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECO-SETTLEMENT-DATE       PIC 9(8).
           05  RECO-SETTLEMENT-DATE-R REDEFINES RECO-SETTLEMENT-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-SURVEYOR-REF          PIC X(12).
           05  RECO-FILLER          PIC X(24).
