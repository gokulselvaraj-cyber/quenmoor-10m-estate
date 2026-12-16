      * ==================================================================
      * COPYBOOK : RECO05LN - APAC1OFFSHORE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO05LN.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECONCILIATION-NO     PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(16).
           05  RECO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECO-UPDATED-TS            PIC X(26).
           05  RECO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECO-APPROVED-FLAG         PIC X.
           05  RECO-SURVEYOR-REF          PIC X(12).
           05  RECO-CANCELLED-FLAG        PIC X.
           05  RECO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECO-EXPIRY-DATE           PIC 9(8).
           05  RECO-EXPIRY-DATE-R REDEFINES RECO-EXPIRY-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-TREATY-REF            PIC X(12).
           05  RECO-STATUS-CODE           PIC X(3).
           05  RECO-LINE-COUNT            PIC S9(9) COMP.
           05  RECO-FILLER          PIC X(27).
