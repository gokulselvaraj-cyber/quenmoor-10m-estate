      * ==================================================================
      * COPYBOOK : RECO079N - IBERIA1OFFSHORE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO079N.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECONCILIATION-NO     PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(12).
           05  RECO-PERIL-CODE            PIC X(4).
           05  RECO-EXPIRY-DATE           PIC 9(8).
           05  RECO-EXPIRY-DATE-R REDEFINES RECO-EXPIRY-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECO-PRIORITY              PIC S9(9) COMP.
           05  RECO-INSURED-NAME          PIC X(60).
           05  RECO-CONTACT-EMAIL         PIC X(80).
           05  RECO-CURRENCY-CODE         PIC X(3).
           05  RECO-FILLER          PIC X(27).
