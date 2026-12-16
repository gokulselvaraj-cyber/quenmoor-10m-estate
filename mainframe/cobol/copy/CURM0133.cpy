      * ==================================================================
      * COPYBOOK : CURM0133 - EMEA MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM0133.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(16).
           05  CURM-COUNTRY-CODE          PIC X(2).
           05  CURM-PORT-OF-DISCHARGE     PIC X(5).
           05  CURM-UPDATED-TS            PIC X(26).
           05  CURM-CREATED-TS            PIC X(26).
           05  CURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURM-SURVEYOR-REF          PIC X(12).
           05  CURM-VOYAGE-REF            PIC X(16).
           05  CURM-REMARKS               PIC X(120).
           05  CURM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURM-CANCELLED-FLAG        PIC X.
           05  CURM-QUANTITY              PIC S9(9) COMP.
           05  CURM-SETTLEMENT-DATE       PIC 9(8).
           05  CURM-SETTLEMENT-DATE-R REDEFINES CURM-SETTLEMENT-DATE.
               10  CURM-YYYY  PIC 9(4).
               10  CURM-MM    PIC 99.
               10  CURM-DD    PIC 99.
           05  CURM-FILLER          PIC X(31).
