      * ==================================================================
      * COPYBOOK : PAYP07TS - GULF1PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP07TS.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(16).
           05  PAYP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYP-CONTACT-EMAIL         PIC X(80).
           05  PAYP-CANCELLED-FLAG        PIC X.
           05  PAYP-SETTLEMENT-DATE       PIC 9(8).
           05  PAYP-SETTLEMENT-DATE-R REDEFINES PAYP-SETTLEMENT-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYP-VESSEL-NAME           PIC X(40).
           05  PAYP-CURRENCY-CODE         PIC X(3).
           05  PAYP-FILLER          PIC X(32).
