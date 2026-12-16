      * ==================================================================
      * COPYBOOK : CANM036I - IBERIA MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM036I.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(10).
           05  CANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANM-REMARKS               PIC X(120).
           05  CANM-SETTLEMENT-DATE       PIC 9(8).
           05  CANM-SETTLEMENT-DATE-R REDEFINES CANM-SETTLEMENT-DATE.
               10  CANM-YYYY  PIC 9(4).
               10  CANM-MM    PIC 99.
               10  CANM-DD    PIC 99.
           05  CANM-TREATY-REF            PIC X(12).
           05  CANM-VOYAGE-REF            PIC X(16).
           05  CANM-LINE-COUNT            PIC S9(9) COMP.
           05  CANM-APPROVED-FLAG         PIC X.
           05  CANM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-INSURED-NAME          PIC X(60).
           05  CANM-VESSEL-NAME           PIC X(40).
           05  CANM-CANCELLED-FLAG        PIC X.
           05  CANM-FILLER          PIC X(34).
