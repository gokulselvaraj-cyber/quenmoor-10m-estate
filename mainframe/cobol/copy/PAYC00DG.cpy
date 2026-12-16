      * ==================================================================
      * COPYBOOK : PAYC00DG - CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC00DG.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(16).
           05  PAYC-PORT-OF-LOADING       PIC X(5).
           05  PAYC-CREATED-TS            PIC X(26).
           05  PAYC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYC-QUANTITY              PIC S9(9) COMP.
           05  PAYC-CANCELLED-FLAG        PIC X.
           05  PAYC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYC-APPROVED-FLAG         PIC X.
           05  PAYC-PRIORITY              PIC S9(9) COMP.
           05  PAYC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYC-REMARKS               PIC X(120).
           05  PAYC-CURRENCY-CODE         PIC X(3).
           05  PAYC-PERIL-CODE            PIC X(4).
           05  PAYC-FILLER          PIC X(20).
