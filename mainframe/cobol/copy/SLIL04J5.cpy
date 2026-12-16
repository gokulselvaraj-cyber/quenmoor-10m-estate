      * ==================================================================
      * COPYBOOK : SLIL04J5 - LEVANT LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL04J5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(16).
           05  SLIL-CURRENCY-CODE         PIC X(3).
           05  SLIL-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIL-VESSEL-NAME           PIC X(40).
           05  SLIL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIL-INSURED-NAME          PIC X(60).
           05  SLIL-PRIORITY              PIC S9(9) COMP.
           05  SLIL-QUANTITY              PIC S9(9) COMP.
           05  SLIL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIL-CONTACT-EMAIL         PIC X(80).
           05  SLIL-FILLER          PIC X(33).
