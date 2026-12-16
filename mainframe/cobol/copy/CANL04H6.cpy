      * ==================================================================
      * COPYBOOK : CANL04H6 - LEVANT LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL04H6.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(12).
           05  CANL-EXPIRY-DATE           PIC 9(8).
           05  CANL-EXPIRY-DATE-R REDEFINES CANL-EXPIRY-DATE.
               10  CANL-YYYY  PIC 9(4).
               10  CANL-MM    PIC 99.
               10  CANL-DD    PIC 99.
           05  CANL-TREATY-REF            PIC X(12).
           05  CANL-CREATED-BY            PIC X(12).
           05  CANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANL-UPDATED-TS            PIC X(26).
           05  CANL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANL-PERIL-CODE            PIC X(4).
           05  CANL-LIEN-FLAG             PIC X.
           05  CANL-PORT-OF-DISCHARGE     PIC X(5).
           05  CANL-PORT-OF-LOADING       PIC X(5).
           05  CANL-CANCELLED-FLAG        PIC X.
           05  CANL-FILLER          PIC X(34).
