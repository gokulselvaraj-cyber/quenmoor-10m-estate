      * ==================================================================
      * COPYBOOK : CANL0296 - NORDIC LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL0296.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(10).
           05  CANL-SETTLEMENT-DATE       PIC 9(8).
           05  CANL-SETTLEMENT-DATE-R REDEFINES CANL-SETTLEMENT-DATE.
               10  CANL-YYYY  PIC 9(4).
               10  CANL-MM    PIC 99.
               10  CANL-DD    PIC 99.
           05  CANL-CREATED-TS            PIC X(26).
           05  CANL-PORT-OF-LOADING       PIC X(5).
           05  CANL-PERIL-CODE            PIC X(4).
           05  CANL-INSURED-NAME          PIC X(60).
           05  CANL-QUANTITY              PIC S9(9) COMP.
           05  CANL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANL-COUNTRY-CODE          PIC X(2).
           05  CANL-FILLER          PIC X(34).
