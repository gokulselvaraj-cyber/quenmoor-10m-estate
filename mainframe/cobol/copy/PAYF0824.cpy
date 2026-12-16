      * ==================================================================
      * COPYBOOK : PAYF0824 - GULF1FLEET PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYF0824.
           05  PAYF-REC-TYPE        PIC X(2).
           05  PAYF-PAYMENT-NO            PIC X(12).
           05  PAYF-FLEET-REF             PIC X(12).
           05  PAYF-LINE-COUNT            PIC S9(9) COMP.
           05  PAYF-VESSEL-NAME           PIC X(40).
           05  PAYF-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYF-CURRENCY-CODE         PIC X(3).
           05  PAYF-SURVEYOR-REF          PIC X(12).
           05  PAYF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYF-FILLER          PIC X(20).
