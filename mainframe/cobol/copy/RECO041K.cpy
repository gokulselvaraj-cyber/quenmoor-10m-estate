      * ==================================================================
      * COPYBOOK : RECO041K - BALTIC OFFSHORE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECO041K.
           05  RECO-REC-TYPE        PIC X(2).
           05  RECO-RECOVERY-NO           PIC X(12).
           05  RECO-OFFSHORE-REF          PIC X(16).
           05  RECO-LIEN-FLAG             PIC X.
           05  RECO-VESSEL-NAME           PIC X(40).
           05  RECO-STATUS-CODE           PIC X(3).
           05  RECO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECO-BROKER-REF            PIC X(14).
           05  RECO-SETTLEMENT-DATE       PIC 9(8).
           05  RECO-SETTLEMENT-DATE-R REDEFINES RECO-SETTLEMENT-DATE.
               10  RECO-YYYY  PIC 9(4).
               10  RECO-MM    PIC 99.
               10  RECO-DD    PIC 99.
           05  RECO-VOYAGE-REF            PIC X(16).
           05  RECO-PORT-OF-LOADING       PIC X(5).
           05  RECO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECO-LINE-COUNT            PIC S9(9) COMP.
           05  RECO-CONTACT-EMAIL         PIC X(80).
           05  RECO-FILLER          PIC X(24).
