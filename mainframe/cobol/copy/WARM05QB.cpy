      * ==================================================================
      * COPYBOOK : WARM05QB - APAC1MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM05QB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(12).
           05  WARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-CREATED-TS            PIC X(26).
           05  WARM-EXPIRY-DATE           PIC 9(8).
           05  WARM-EXPIRY-DATE-R REDEFINES WARM-EXPIRY-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARM-CREATED-BY            PIC X(12).
           05  WARM-PERIL-CODE            PIC X(4).
           05  WARM-CARGO-CLASS           PIC X(4).
           05  WARM-UPDATED-TS            PIC X(26).
           05  WARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-QUANTITY              PIC S9(9) COMP.
           05  WARM-SETTLEMENT-DATE       PIC 9(8).
           05  WARM-SETTLEMENT-DATE-R REDEFINES WARM-SETTLEMENT-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARM-FILLER          PIC X(27).
