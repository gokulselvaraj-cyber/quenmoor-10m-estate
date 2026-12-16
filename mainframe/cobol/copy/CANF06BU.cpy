      * ==================================================================
      * COPYBOOK : CANF06BU - AMER1FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF06BU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(16).
           05  CANF-CANCELLED-FLAG        PIC X.
           05  CANF-APPROVED-FLAG         PIC X.
           05  CANF-CURRENCY-CODE         PIC X(3).
           05  CANF-CARGO-CLASS           PIC X(4).
           05  CANF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANF-PORT-OF-DISCHARGE     PIC X(5).
           05  CANF-UPDATED-TS            PIC X(26).
           05  CANF-BROKER-REF            PIC X(14).
           05  CANF-FILLER          PIC X(34).
