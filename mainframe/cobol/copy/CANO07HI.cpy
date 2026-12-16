      * ==================================================================
      * COPYBOOK : CANO07HI - IBERIA1OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO07HI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(16).
           05  CANO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANO-BROKER-REF            PIC X(14).
           05  CANO-CONTACT-EMAIL         PIC X(80).
           05  CANO-VESSEL-NAME           PIC X(40).
           05  CANO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANO-LINE-COUNT            PIC S9(9) COMP.
           05  CANO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANO-CURRENCY-CODE         PIC X(3).
           05  CANO-EXPIRY-DATE           PIC 9(8).
           05  CANO-EXPIRY-DATE-R REDEFINES CANO-EXPIRY-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-LIEN-FLAG             PIC X.
           05  CANO-PORT-OF-DISCHARGE     PIC X(5).
           05  CANO-FILLER          PIC X(22).
