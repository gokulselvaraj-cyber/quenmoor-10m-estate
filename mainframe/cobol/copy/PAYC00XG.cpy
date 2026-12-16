      * ==================================================================
      * COPYBOOK : PAYC00XG - EMEA CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC00XG.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(16).
           05  PAYC-INSURED-NAME          PIC X(60).
           05  PAYC-CURRENCY-CODE         PIC X(3).
           05  PAYC-EXPIRY-DATE           PIC 9(8).
           05  PAYC-EXPIRY-DATE-R REDEFINES PAYC-EXPIRY-DATE.
               10  PAYC-YYYY  PIC 9(4).
               10  PAYC-MM    PIC 99.
               10  PAYC-DD    PIC 99.
           05  PAYC-LIEN-FLAG             PIC X.
           05  PAYC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYC-VOYAGE-REF            PIC X(16).
           05  PAYC-SETTLEMENT-DATE       PIC 9(8).
           05  PAYC-SETTLEMENT-DATE-R REDEFINES PAYC-SETTLEMENT-DATE.
               10  PAYC-YYYY  PIC 9(4).
               10  PAYC-MM    PIC 99.
               10  PAYC-DD    PIC 99.
           05  PAYC-CREATED-BY            PIC X(12).
           05  PAYC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYC-UPDATED-TS            PIC X(26).
           05  PAYC-APPROVED-FLAG         PIC X.
           05  PAYC-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYC-FILLER          PIC X(20).
