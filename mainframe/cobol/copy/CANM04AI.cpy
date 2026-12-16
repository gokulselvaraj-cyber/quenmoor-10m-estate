      * ==================================================================
      * COPYBOOK : CANM04AI - BALTIC MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM04AI.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(16).
           05  CANM-PRIORITY              PIC S9(9) COMP.
           05  CANM-CREATED-BY            PIC X(12).
           05  CANM-REMARKS               PIC X(120).
           05  CANM-LINE-COUNT            PIC S9(9) COMP.
           05  CANM-CREATED-TS            PIC X(26).
           05  CANM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANM-FILLER          PIC X(34).
