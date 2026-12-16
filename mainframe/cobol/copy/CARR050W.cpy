      * ==================================================================
      * COPYBOOK : CARR050W - EMEA1REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR050W.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(12).
           05  CARR-CARGO-CLASS           PIC X(4).
           05  CARR-UPDATED-TS            PIC X(26).
           05  CARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARR-CANCELLED-FLAG        PIC X.
           05  CARR-REMARKS               PIC X(120).
           05  CARR-EXPIRY-DATE           PIC 9(8).
           05  CARR-EXPIRY-DATE-R REDEFINES CARR-EXPIRY-DATE.
               10  CARR-YYYY  PIC 9(4).
               10  CARR-MM    PIC 99.
               10  CARR-DD    PIC 99.
           05  CARR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARR-FILLER          PIC X(24).
