      * ==================================================================
      * COPYBOOK : CANF007U - FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF007U.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(12).
           05  CANF-STATUS-CODE           PIC X(3).
           05  CANF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANF-BROKER-REF            PIC X(14).
           05  CANF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANF-CURRENCY-CODE         PIC X(3).
           05  CANF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANF-CARGO-CLASS           PIC X(4).
           05  CANF-FILLER          PIC X(34).
