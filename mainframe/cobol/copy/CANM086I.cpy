      * ==================================================================
      * COPYBOOK : CANM086I - GULF1MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM086I.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(10).
           05  CANM-LINE-COUNT            PIC S9(9) COMP.
           05  CANM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANM-PORT-OF-DISCHARGE     PIC X(5).
           05  CANM-UPDATED-TS            PIC X(26).
           05  CANM-CONTACT-EMAIL         PIC X(80).
           05  CANM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANM-INSURED-NAME          PIC X(60).
           05  CANM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANM-FILLER          PIC X(34).
