      * ==================================================================
      * COPYBOOK : CANM05YI - APAC1MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM05YI.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(16).
           05  CANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANM-REMARKS               PIC X(120).
           05  CANM-PORT-OF-LOADING       PIC X(5).
           05  CANM-PERIL-CODE            PIC X(4).
           05  CANM-VOYAGE-REF            PIC X(16).
           05  CANM-TREATY-REF            PIC X(12).
           05  CANM-CREATED-BY            PIC X(12).
           05  CANM-FILLER          PIC X(34).
