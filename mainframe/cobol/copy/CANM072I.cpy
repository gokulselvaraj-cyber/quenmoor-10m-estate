      * ==================================================================
      * COPYBOOK : CANM072I - NORDIC1MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM072I.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(16).
           05  CANM-CURRENCY-CODE         PIC X(3).
           05  CANM-PERIL-CODE            PIC X(4).
           05  CANM-APPROVED-FLAG         PIC X.
           05  CANM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANM-CANCELLED-FLAG        PIC X.
           05  CANM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-CONTACT-EMAIL         PIC X(80).
           05  CANM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-FILLER          PIC X(34).
