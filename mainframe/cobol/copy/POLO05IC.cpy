      * ==================================================================
      * COPYBOOK : POLO05IC - EMEA1OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO05IC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(16).
           05  POLO-APPROVED-FLAG         PIC X.
           05  POLO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLO-EXPIRY-DATE           PIC 9(8).
           05  POLO-EXPIRY-DATE-R REDEFINES POLO-EXPIRY-DATE.
               10  POLO-YYYY  PIC 9(4).
               10  POLO-MM    PIC 99.
               10  POLO-DD    PIC 99.
           05  POLO-CREATED-TS            PIC X(26).
           05  POLO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLO-PORT-OF-DISCHARGE     PIC X(5).
           05  POLO-PRIORITY              PIC S9(9) COMP.
           05  POLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLO-FILLER          PIC X(28).
