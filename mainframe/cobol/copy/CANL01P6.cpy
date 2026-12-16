      * ==================================================================
      * COPYBOOK : CANL01P6 - AMER LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL01P6.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(16).
           05  CANL-LIEN-FLAG             PIC X.
           05  CANL-SETTLEMENT-DATE       PIC 9(8).
           05  CANL-SETTLEMENT-DATE-R REDEFINES CANL-SETTLEMENT-DATE.
               10  CANL-YYYY  PIC 9(4).
               10  CANL-MM    PIC 99.
               10  CANL-DD    PIC 99.
           05  CANL-SURVEYOR-REF          PIC X(12).
           05  CANL-PORT-OF-LOADING       PIC X(5).
           05  CANL-APPROVED-FLAG         PIC X.
           05  CANL-PRIORITY              PIC S9(9) COMP.
           05  CANL-UPDATED-TS            PIC X(26).
           05  CANL-FILLER          PIC X(34).
