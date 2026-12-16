      * ==================================================================
      * COPYBOOK : CARR06OW - NORDIC1REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR06OW.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(10).
           05  CARR-REMARKS               PIC X(120).
           05  CARR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARR-UPDATED-TS            PIC X(26).
           05  CARR-PORT-OF-DISCHARGE     PIC X(5).
           05  CARR-TREATY-REF            PIC X(12).
           05  CARR-CANCELLED-FLAG        PIC X.
           05  CARR-SURVEYOR-REF          PIC X(12).
           05  CARR-SETTLEMENT-DATE       PIC 9(8).
           05  CARR-SETTLEMENT-DATE-R REDEFINES CARR-SETTLEMENT-DATE.
               10  CARR-YYYY  PIC 9(4).
               10  CARR-MM    PIC 99.
               10  CARR-DD    PIC 99.
           05  CARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARR-CARGO-CLASS           PIC X(4).
           05  CARR-FILLER          PIC X(24).
