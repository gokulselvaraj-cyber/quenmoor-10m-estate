      * ==================================================================
      * COPYBOOK : LINF06C6 - AMER1FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF06C6.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(16).
           05  LINF-QUANTITY              PIC S9(9) COMP.
           05  LINF-CURRENCY-CODE         PIC X(3).
           05  LINF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINF-VESSEL-NAME           PIC X(40).
           05  LINF-PORT-OF-DISCHARGE     PIC X(5).
           05  LINF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINF-CREATED-BY            PIC X(12).
           05  LINF-FILLER          PIC X(22).
