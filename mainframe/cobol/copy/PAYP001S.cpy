      * ==================================================================
      * COPYBOOK : PAYP001S - PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP001S.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(16).
           05  PAYP-BROKER-REF            PIC X(14).
           05  PAYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-EXPIRY-DATE           PIC 9(8).
           05  PAYP-EXPIRY-DATE-R REDEFINES PAYP-EXPIRY-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYP-CREATED-TS            PIC X(26).
           05  PAYP-VESSEL-NAME           PIC X(40).
           05  PAYP-SURVEYOR-REF          PIC X(12).
           05  PAYP-CARGO-CLASS           PIC X(4).
           05  PAYP-UPDATED-TS            PIC X(26).
           05  PAYP-FILLER          PIC X(32).
