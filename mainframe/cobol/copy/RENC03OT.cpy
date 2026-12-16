      * ==================================================================
      * COPYBOOK : RENC03OT - GULF CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC03OT.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(10).
           05  RENC-SETTLEMENT-DATE       PIC 9(8).
           05  RENC-SETTLEMENT-DATE-R REDEFINES RENC-SETTLEMENT-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-VOYAGE-REF            PIC X(16).
           05  RENC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENC-EFFECTIVE-DATE        PIC 9(8).
           05  RENC-EFFECTIVE-DATE-R REDEFINES RENC-EFFECTIVE-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-UPDATED-TS            PIC X(26).
           05  RENC-REMARKS               PIC X(120).
           05  RENC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-SURVEYOR-REF          PIC X(12).
           05  RENC-CONTACT-EMAIL         PIC X(80).
           05  RENC-EXPIRY-DATE           PIC 9(8).
           05  RENC-EXPIRY-DATE-R REDEFINES RENC-EXPIRY-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-FILLER          PIC X(21).
