      * ==================================================================
      * COPYBOOK : LEDL0091 - LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL0091.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(16).
           05  LEDL-REMARKS               PIC X(120).
           05  LEDL-SURVEYOR-REF          PIC X(12).
           05  LEDL-EXPIRY-DATE           PIC 9(8).
           05  LEDL-EXPIRY-DATE-R REDEFINES LEDL-EXPIRY-DATE.
               10  LEDL-YYYY  PIC 9(4).
               10  LEDL-MM    PIC 99.
               10  LEDL-DD    PIC 99.
           05  LEDL-CREATED-TS            PIC X(26).
           05  LEDL-COUNTRY-CODE          PIC X(2).
           05  LEDL-CARGO-CLASS           PIC X(4).
           05  LEDL-TREATY-REF            PIC X(12).
           05  LEDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDL-UPDATED-TS            PIC X(26).
           05  LEDL-CONTACT-EMAIL         PIC X(80).
           05  LEDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDL-FILLER          PIC X(29).
