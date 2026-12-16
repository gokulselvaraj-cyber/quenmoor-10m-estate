      * ==================================================================
      * COPYBOOK : HOLL04SN - LEVANT LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL04SN.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(16).
           05  HOLL-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLL-SURVEYOR-REF          PIC X(12).
           05  HOLL-UPDATED-TS            PIC X(26).
           05  HOLL-CREATED-BY            PIC X(12).
           05  HOLL-QUANTITY              PIC S9(9) COMP.
           05  HOLL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLL-PERIL-CODE            PIC X(4).
           05  HOLL-TREATY-REF            PIC X(12).
           05  HOLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLL-FILLER          PIC X(39).
