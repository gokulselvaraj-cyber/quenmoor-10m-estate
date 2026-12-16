      * ==================================================================
      * COPYBOOK : POLO012C - EMEA OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO012C.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(10).
           05  POLO-QUANTITY              PIC S9(9) COMP.
           05  POLO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLO-VESSEL-NAME           PIC X(40).
           05  POLO-CURRENCY-CODE         PIC X(3).
           05  POLO-PORT-OF-DISCHARGE     PIC X(5).
           05  POLO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLO-CANCELLED-FLAG        PIC X.
           05  POLO-FILLER          PIC X(28).
