      * ==================================================================
      * COPYBOOK : BINB05TS - APAC1BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB05TS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-EXPIRY-DATE           PIC 9(8).
           05  BINB-EXPIRY-DATE-R REDEFINES BINB-EXPIRY-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-CARGO-CLASS           PIC X(4).
           05  BINB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINB-REMARKS               PIC X(120).
           05  BINB-COUNTRY-CODE          PIC X(2).
           05  BINB-UPDATED-TS            PIC X(26).
           05  BINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-TREATY-REF            PIC X(12).
           05  BINB-CONTACT-EMAIL         PIC X(80).
           05  BINB-FILLER          PIC X(32).
