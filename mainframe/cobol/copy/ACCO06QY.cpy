      * ==================================================================
      * COPYBOOK : ACCO06QY - NORDIC1OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO06QY.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(12).
           05  ACCO-CREATED-TS            PIC X(26).
           05  ACCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCO-CURRENCY-CODE         PIC X(3).
           05  ACCO-REMARKS               PIC X(120).
           05  ACCO-CARGO-CLASS           PIC X(4).
           05  ACCO-SURVEYOR-REF          PIC X(12).
           05  ACCO-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCO-PERIL-CODE            PIC X(4).
           05  ACCO-FILLER          PIC X(26).
