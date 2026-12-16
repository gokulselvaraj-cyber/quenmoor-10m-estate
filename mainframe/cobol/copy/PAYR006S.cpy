      * ==================================================================
      * COPYBOOK : PAYR006S - REINSURANCE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYR006S.
           05  PAYR-REC-TYPE        PIC X(2).
           05  PAYR-PAYMENT-NO            PIC X(12).
           05  PAYR-REINSURANCE-REF       PIC X(10).
           05  PAYR-PERIL-CODE            PIC X(4).
           05  PAYR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYR-CREATED-BY            PIC X(12).
           05  PAYR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYR-QUANTITY              PIC S9(9) COMP.
           05  PAYR-EXPIRY-DATE           PIC 9(8).
           05  PAYR-EXPIRY-DATE-R REDEFINES PAYR-EXPIRY-DATE.
               10  PAYR-YYYY  PIC 9(4).
               10  PAYR-MM    PIC 99.
               10  PAYR-DD    PIC 99.
           05  PAYR-CARGO-CLASS           PIC X(4).
           05  PAYR-FILLER          PIC X(20).
