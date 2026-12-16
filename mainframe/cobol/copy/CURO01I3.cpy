      * ==================================================================
      * COPYBOOK : CURO01I3 - APAC OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO01I3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(16).
           05  CURO-VOYAGE-REF            PIC X(16).
           05  CURO-QUANTITY              PIC S9(9) COMP.
           05  CURO-PORT-OF-LOADING       PIC X(5).
           05  CURO-REMARKS               PIC X(120).
           05  CURO-UPDATED-TS            PIC X(26).
           05  CURO-CURRENCY-CODE         PIC X(3).
           05  CURO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURO-SETTLEMENT-DATE       PIC 9(8).
           05  CURO-SETTLEMENT-DATE-R REDEFINES CURO-SETTLEMENT-DATE.
               10  CURO-YYYY  PIC 9(4).
               10  CURO-MM    PIC 99.
               10  CURO-DD    PIC 99.
           05  CURO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURO-INSURED-NAME          PIC X(60).
           05  CURO-BROKER-REF            PIC X(14).
           05  CURO-COUNTRY-CODE          PIC X(2).
           05  CURO-FILLER          PIC X(19).
