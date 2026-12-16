      * ==================================================================
      * COPYBOOK : EXPB00L9 - EMEA BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB00L9.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(16).
           05  EXPB-INSURED-NAME          PIC X(60).
           05  EXPB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPB-CREATED-BY            PIC X(12).
           05  EXPB-APPROVED-FLAG         PIC X.
           05  EXPB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPB-CANCELLED-FLAG        PIC X.
           05  EXPB-REMARKS               PIC X(120).
           05  EXPB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPB-SURVEYOR-REF          PIC X(12).
           05  EXPB-CREATED-TS            PIC X(26).
           05  EXPB-SETTLEMENT-DATE       PIC 9(8).
           05  EXPB-SETTLEMENT-DATE-R REDEFINES EXPB-SETTLEMENT-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-FILLER          PIC X(37).
