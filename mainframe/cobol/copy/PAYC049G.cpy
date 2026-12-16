      * ==================================================================
      * COPYBOOK : PAYC049G - BALTIC CARGO PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYC049G.
           05  PAYC-REC-TYPE        PIC X(2).
           05  PAYC-PAYMENT-NO            PIC X(12).
           05  PAYC-CARGO-REF             PIC X(10).
           05  PAYC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYC-BROKER-REF            PIC X(14).
           05  PAYC-TREATY-REF            PIC X(12).
           05  PAYC-EXPIRY-DATE           PIC 9(8).
           05  PAYC-EXPIRY-DATE-R REDEFINES PAYC-EXPIRY-DATE.
               10  PAYC-YYYY  PIC 9(4).
               10  PAYC-MM    PIC 99.
               10  PAYC-DD    PIC 99.
           05  PAYC-PRIORITY              PIC S9(9) COMP.
           05  PAYC-CREATED-TS            PIC X(26).
           05  PAYC-APPROVED-FLAG         PIC X.
           05  PAYC-SETTLEMENT-DATE       PIC 9(8).
           05  PAYC-SETTLEMENT-DATE-R REDEFINES PAYC-SETTLEMENT-DATE.
               10  PAYC-YYYY  PIC 9(4).
               10  PAYC-MM    PIC 99.
               10  PAYC-DD    PIC 99.
           05  PAYC-FILLER          PIC X(20).
