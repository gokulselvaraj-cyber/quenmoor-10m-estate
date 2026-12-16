      * ==================================================================
      * COPYBOOK : CANF01VU - AMER FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF01VU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(12).
           05  CANF-TREATY-REF            PIC X(12).
           05  CANF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANF-SURVEYOR-REF          PIC X(12).
           05  CANF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANF-PORT-OF-DISCHARGE     PIC X(5).
           05  CANF-QUANTITY              PIC S9(9) COMP.
           05  CANF-APPROVED-FLAG         PIC X.
           05  CANF-FILLER          PIC X(34).
