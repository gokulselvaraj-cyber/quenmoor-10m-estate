      * ==================================================================
      * COPYBOOK : BORC0699 - AMER1CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC0699.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(10).
           05  BORC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORC-CURRENCY-CODE         PIC X(3).
           05  BORC-EXPIRY-DATE           PIC 9(8).
           05  BORC-EXPIRY-DATE-R REDEFINES BORC-EXPIRY-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORC-BROKER-REF            PIC X(14).
           05  BORC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORC-UPDATED-TS            PIC X(26).
           05  BORC-CREATED-TS            PIC X(26).
           05  BORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORC-CARGO-CLASS           PIC X(4).
           05  BORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORC-FILLER          PIC X(37).
