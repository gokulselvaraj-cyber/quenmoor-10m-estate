      * ==================================================================
      * COPYBOOK : ACCO02AY - NORDIC OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO02AY.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(16).
           05  ACCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCO-CURRENCY-CODE         PIC X(3).
           05  ACCO-EXPIRY-DATE           PIC 9(8).
           05  ACCO-EXPIRY-DATE-R REDEFINES ACCO-EXPIRY-DATE.
               10  ACCO-YYYY  PIC 9(4).
               10  ACCO-MM    PIC 99.
               10  ACCO-DD    PIC 99.
           05  ACCO-SETTLEMENT-DATE       PIC 9(8).
           05  ACCO-SETTLEMENT-DATE-R REDEFINES ACCO-SETTLEMENT-DATE.
               10  ACCO-YYYY  PIC 9(4).
               10  ACCO-MM    PIC 99.
               10  ACCO-DD    PIC 99.
           05  ACCO-STATUS-CODE           PIC X(3).
           05  ACCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCO-CARGO-CLASS           PIC X(4).
           05  ACCO-FILLER          PIC X(26).
