      * ==================================================================
      * COPYBOOK : CANF02FU - NORDIC FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF02FU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(12).
           05  CANF-CARGO-CLASS           PIC X(4).
           05  CANF-BROKER-REF            PIC X(14).
           05  CANF-VESSEL-NAME           PIC X(40).
           05  CANF-VOYAGE-REF            PIC X(16).
           05  CANF-PERIL-CODE            PIC X(4).
           05  CANF-STATUS-CODE           PIC X(3).
           05  CANF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANF-PRIORITY              PIC S9(9) COMP.
           05  CANF-FILLER          PIC X(34).
