      * ==================================================================
      * COPYBOOK : QUOC07OQ - IBERIA1CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC07OQ.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(10).
           05  QUOC-CREATED-TS            PIC X(26).
           05  QUOC-BROKER-REF            PIC X(14).
           05  QUOC-EFFECTIVE-DATE        PIC 9(8).
           05  QUOC-EFFECTIVE-DATE-R REDEFINES QUOC-EFFECTIVE-DATE.
               10  QUOC-YYYY  PIC 9(4).
               10  QUOC-MM    PIC 99.
               10  QUOC-DD    PIC 99.
           05  QUOC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOC-EXPIRY-DATE           PIC 9(8).
           05  QUOC-EXPIRY-DATE-R REDEFINES QUOC-EXPIRY-DATE.
               10  QUOC-YYYY  PIC 9(4).
               10  QUOC-MM    PIC 99.
               10  QUOC-DD    PIC 99.
           05  QUOC-REMARKS               PIC X(120).
           05  QUOC-PORT-OF-LOADING       PIC X(5).
           05  QUOC-STATUS-CODE           PIC X(3).
           05  QUOC-FILLER          PIC X(18).
