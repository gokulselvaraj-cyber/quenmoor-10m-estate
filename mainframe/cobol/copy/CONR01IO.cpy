      * ==================================================================
      * COPYBOOK : CONR01IO - APAC REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR01IO.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-SETTLEMENT-DATE       PIC 9(8).
           05  CONR-SETTLEMENT-DATE-R REDEFINES CONR-SETTLEMENT-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-APPROVED-FLAG         PIC X.
           05  CONR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONR-INSURED-NAME          PIC X(60).
           05  CONR-UPDATED-TS            PIC X(26).
           05  CONR-REMARKS               PIC X(120).
           05  CONR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONR-EFFECTIVE-DATE        PIC 9(8).
           05  CONR-EFFECTIVE-DATE-R REDEFINES CONR-EFFECTIVE-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-PORT-OF-DISCHARGE     PIC X(5).
           05  CONR-EXPIRY-DATE           PIC 9(8).
           05  CONR-EXPIRY-DATE-R REDEFINES CONR-EXPIRY-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-FILLER          PIC X(16).
