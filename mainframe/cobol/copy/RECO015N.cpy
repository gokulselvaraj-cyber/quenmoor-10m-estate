      * ==================================================================
      * COPYBOOK : RECO015N - APAC OFFSHORE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO015N.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECONCILIATION-NO     PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(10).
           05  RECO-QUANTITY              PIC S9(9) COMP.
           05  RECO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECO-COUNTRY-CODE          PIC X(2).
           05  RECO-STATUS-CODE           PIC X(3).
           05  RECO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECO-PORT-OF-DISCHARGE     PIC X(5).
           05  RECO-VOYAGE-REF            PIC X(16).
           05  RECO-FILLER          PIC X(27).
