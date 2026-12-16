      * ==================================================================
      * COPYBOOK : CANR054I - EMEA1REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR054I.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(12).
           05  CANR-SETTLEMENT-DATE       PIC 9(8).
           05  CANR-SETTLEMENT-DATE-R REDEFINES CANR-SETTLEMENT-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-LIEN-FLAG             PIC X.
           05  CANR-CREATED-TS            PIC X(26).
           05  CANR-CANCELLED-FLAG        PIC X.
           05  CANR-INSURED-NAME          PIC X(60).
           05  CANR-REMARKS               PIC X(120).
           05  CANR-EXPIRY-DATE           PIC 9(8).
           05  CANR-EXPIRY-DATE-R REDEFINES CANR-EXPIRY-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-FILLER          PIC X(34).
