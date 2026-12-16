      * ==================================================================
      * COPYBOOK : RECO069K - AMER1OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO069K.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(16).
           05  RECO-LINE-COUNT            PIC S9(9) COMP.
           05  RECO-COUNTRY-CODE          PIC X(2).
           05  RECO-UPDATED-TS            PIC X(26).
           05  RECO-STATUS-CODE           PIC X(3).
           05  RECO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECO-CREATED-TS            PIC X(26).
           05  RECO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECO-FILLER          PIC X(24).
