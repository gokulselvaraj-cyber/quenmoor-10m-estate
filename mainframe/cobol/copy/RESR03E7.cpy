      * ==================================================================
      * COPYBOOK : RESR03E7 - GULF REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR03E7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(12).
           05  RESR-EXPIRY-DATE           PIC 9(8).
           05  RESR-EXPIRY-DATE-R REDEFINES RESR-EXPIRY-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-CREATED-TS            PIC X(26).
           05  RESR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESR-PERIL-CODE            PIC X(4).
           05  RESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESR-UPDATED-TS            PIC X(26).
           05  RESR-CANCELLED-FLAG        PIC X.
           05  RESR-BROKER-REF            PIC X(14).
           05  RESR-APPROVED-FLAG         PIC X.
           05  RESR-REMARKS               PIC X(120).
           05  RESR-PRIORITY              PIC S9(9) COMP.
           05  RESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESR-FILLER          PIC X(23).
