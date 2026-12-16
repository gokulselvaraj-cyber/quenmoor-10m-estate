      * ==================================================================
      * COPYBOOK : CANL0656 - AMER1LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL0656.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(16).
           05  CANL-QUANTITY              PIC S9(9) COMP.
           05  CANL-LINE-COUNT            PIC S9(9) COMP.
           05  CANL-COUNTRY-CODE          PIC X(2).
           05  CANL-CREATED-TS            PIC X(26).
           05  CANL-BROKER-REF            PIC X(14).
           05  CANL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-REMARKS               PIC X(120).
           05  CANL-UPDATED-TS            PIC X(26).
           05  CANL-FILLER          PIC X(34).
