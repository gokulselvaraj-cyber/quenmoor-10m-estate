      * ==================================================================
      * COPYBOOK : CANF05RU - APAC1FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF05RU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(10).
           05  CANF-CURRENCY-CODE         PIC X(3).
           05  CANF-EXPIRY-DATE           PIC 9(8).
           05  CANF-EXPIRY-DATE-R REDEFINES CANF-EXPIRY-DATE.
               10  CANF-YYYY  PIC 9(4).
               10  CANF-MM    PIC 99.
               10  CANF-DD    PIC 99.
           05  CANF-SETTLEMENT-DATE       PIC 9(8).
           05  CANF-SETTLEMENT-DATE-R REDEFINES CANF-SETTLEMENT-DATE.
               10  CANF-YYYY  PIC 9(4).
               10  CANF-MM    PIC 99.
               10  CANF-DD    PIC 99.
           05  CANF-APPROVED-FLAG         PIC X.
           05  CANF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANF-CREATED-BY            PIC X(12).
           05  CANF-TREATY-REF            PIC X(12).
           05  CANF-VOYAGE-REF            PIC X(16).
           05  CANF-CANCELLED-FLAG        PIC X.
           05  CANF-PORT-OF-LOADING       PIC X(5).
           05  CANF-SURVEYOR-REF          PIC X(12).
           05  CANF-INSURED-NAME          PIC X(60).
           05  CANF-FILLER          PIC X(34).
