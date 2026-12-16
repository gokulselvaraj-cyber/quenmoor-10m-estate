      * ==================================================================
      * COPYBOOK : CANB01A6 - APAC BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB01A6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(16).
           05  CANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANB-REMARKS               PIC X(120).
           05  CANB-LINE-COUNT            PIC S9(9) COMP.
           05  CANB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANB-CURRENCY-CODE         PIC X(3).
           05  CANB-TREATY-REF            PIC X(12).
           05  CANB-INSURED-NAME          PIC X(60).
           05  CANB-FILLER          PIC X(22).
