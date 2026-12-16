      * ==================================================================
      * COPYBOOK : BINC07MS - IBERIA1CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC07MS.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(10).
           05  BINC-EFFECTIVE-DATE        PIC 9(8).
           05  BINC-EFFECTIVE-DATE-R REDEFINES BINC-EFFECTIVE-DATE.
               10  BINC-YYYY  PIC 9(4).
               10  BINC-MM    PIC 99.
               10  BINC-DD    PIC 99.
           05  BINC-CREATED-BY            PIC X(12).
           05  BINC-COUNTRY-CODE          PIC X(2).
           05  BINC-EXPIRY-DATE           PIC 9(8).
           05  BINC-EXPIRY-DATE-R REDEFINES BINC-EXPIRY-DATE.
               10  BINC-YYYY  PIC 9(4).
               10  BINC-MM    PIC 99.
               10  BINC-DD    PIC 99.
           05  BINC-CREATED-TS            PIC X(26).
           05  BINC-INSURED-NAME          PIC X(60).
           05  BINC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINC-SURVEYOR-REF          PIC X(12).
           05  BINC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINC-FILLER          PIC X(20).
