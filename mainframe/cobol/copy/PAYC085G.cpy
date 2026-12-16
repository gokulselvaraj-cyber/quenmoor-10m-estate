      * ==================================================================
      * COPYBOOK : PAYC085G - GULF1CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC085G.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(16).
           05  PAYC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYC-STATUS-CODE           PIC X(3).
           05  PAYC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYC-LINE-COUNT            PIC S9(9) COMP.
           05  PAYC-LIEN-FLAG             PIC X.
           05  PAYC-EXPIRY-DATE           PIC 9(8).
           05  PAYC-EXPIRY-DATE-R REDEFINES PAYC-EXPIRY-DATE.
               10  PAYC-YYYY  PIC 9(4).
               10  PAYC-MM    PIC 99.
               10  PAYC-DD    PIC 99.
           05  PAYC-FILLER          PIC X(20).
