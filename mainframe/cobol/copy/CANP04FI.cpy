      * ==================================================================
      * COPYBOOK : CANP04FI - BALTIC PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP04FI.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(10).
           05  CANP-VESSEL-NAME           PIC X(40).
           05  CANP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANP-EXPIRY-DATE           PIC 9(8).
           05  CANP-EXPIRY-DATE-R REDEFINES CANP-EXPIRY-DATE.
               10  CANP-YYYY  PIC 9(4).
               10  CANP-MM    PIC 99.
               10  CANP-DD    PIC 99.
           05  CANP-PRIORITY              PIC S9(9) COMP.
           05  CANP-CURRENCY-CODE         PIC X(3).
           05  CANP-UPDATED-TS            PIC X(26).
           05  CANP-FILLER          PIC X(22).
