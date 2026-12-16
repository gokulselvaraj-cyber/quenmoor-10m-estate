      * ==================================================================
      * COPYBOOK : PAYC05DG - EMEA1CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC05DG.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(10).
           05  PAYC-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYC-CARGO-CLASS           PIC X(4).
           05  PAYC-REMARKS               PIC X(120).
           05  PAYC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYC-CREATED-TS            PIC X(26).
           05  PAYC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYC-EFFECTIVE-DATE        PIC 9(8).
           05  PAYC-EFFECTIVE-DATE-R REDEFINES PAYC-EFFECTIVE-DATE.
               10  PAYC-YYYY  PIC 9(4).
               10  PAYC-MM    PIC 99.
               10  PAYC-DD    PIC 99.
           05  PAYC-FILLER          PIC X(20).
