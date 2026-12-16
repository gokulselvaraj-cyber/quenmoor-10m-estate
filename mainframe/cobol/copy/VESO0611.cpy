      * ==================================================================
      * COPYBOOK : VESO0611 - APAC1OFFSHORE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESO0611.
           05  VESO-REC-TYPE        PIC X(2).
           05  VESO-VESSEL-NO             PIC X(12).
           05  VESO-OFFSHORE-REF          PIC X(16).
           05  VESO-LIEN-FLAG             PIC X.
           05  VESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESO-CANCELLED-FLAG        PIC X.
           05  VESO-INSURED-NAME          PIC X(60).
           05  VESO-CURRENCY-CODE         PIC X(3).
           05  VESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESO-FILLER          PIC X(29).
