      * ==================================================================
      * COPYBOOK : CANF06VU - NORDIC1FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF06VU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(16).
           05  CANF-QUANTITY              PIC S9(9) COMP.
           05  CANF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANF-REMARKS               PIC X(120).
           05  CANF-APPROVED-FLAG         PIC X.
           05  CANF-SETTLEMENT-DATE       PIC 9(8).
           05  CANF-SETTLEMENT-DATE-R REDEFINES CANF-SETTLEMENT-DATE.
               10  CANF-YYYY  PIC 9(4).
               10  CANF-MM    PIC 99.
               10  CANF-DD    PIC 99.
           05  CANF-UPDATED-TS            PIC X(26).
           05  CANF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANF-EFFECTIVE-DATE        PIC 9(8).
           05  CANF-EFFECTIVE-DATE-R REDEFINES CANF-EFFECTIVE-DATE.
               10  CANF-YYYY  PIC 9(4).
               10  CANF-MM    PIC 99.
               10  CANF-DD    PIC 99.
           05  CANF-CARGO-CLASS           PIC X(4).
           05  CANF-FILLER          PIC X(34).
