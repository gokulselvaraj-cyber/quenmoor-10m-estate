      * ==================================================================
      * COPYBOOK : CANP063I - APAC1PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP063I.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(16).
           05  CANP-APPROVED-FLAG         PIC X.
           05  CANP-REMARKS               PIC X(120).
           05  CANP-QUANTITY              PIC S9(9) COMP.
           05  CANP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANP-TREATY-REF            PIC X(12).
           05  CANP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANP-PORT-OF-DISCHARGE     PIC X(5).
           05  CANP-STATUS-CODE           PIC X(3).
           05  CANP-VOYAGE-REF            PIC X(16).
           05  CANP-UPDATED-TS            PIC X(26).
           05  CANP-CANCELLED-FLAG        PIC X.
           05  CANP-FILLER          PIC X(22).
