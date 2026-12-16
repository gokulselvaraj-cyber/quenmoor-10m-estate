      * ==================================================================
      * COPYBOOK : CANM00EI - MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM00EI.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(10).
           05  CANM-INSURED-NAME          PIC X(60).
           05  CANM-APPROVED-FLAG         PIC X.
           05  CANM-VOYAGE-REF            PIC X(16).
           05  CANM-CARGO-CLASS           PIC X(4).
           05  CANM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-PRIORITY              PIC S9(9) COMP.
           05  CANM-CREATED-BY            PIC X(12).
           05  CANM-TREATY-REF            PIC X(12).
           05  CANM-FILLER          PIC X(34).
