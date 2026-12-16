      * ==================================================================
      * COPYBOOK : QUOR0822 - GULF1REINSURANCE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOR0822.
           05  QUOR-REC-TYPE        PIC X(2).
           05  QUOR-QUOTE-NO              PIC X(12).
           05  QUOR-REINSURANCE-REF       PIC X(12).
           05  QUOR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOR-EFFECTIVE-DATE        PIC 9(8).
           05  QUOR-EFFECTIVE-DATE-R REDEFINES QUOR-EFFECTIVE-DATE.
               10  QUOR-YYYY  PIC 9(4).
               10  QUOR-MM    PIC 99.
               10  QUOR-DD    PIC 99.
           05  QUOR-PERIL-CODE            PIC X(4).
           05  QUOR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOR-EXPIRY-DATE           PIC 9(8).
           05  QUOR-EXPIRY-DATE-R REDEFINES QUOR-EXPIRY-DATE.
               10  QUOR-YYYY  PIC 9(4).
               10  QUOR-MM    PIC 99.
               10  QUOR-DD    PIC 99.
           05  QUOR-REMARKS               PIC X(120).
           05  QUOR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOR-LINE-COUNT            PIC S9(9) COMP.
           05  QUOR-CREATED-TS            PIC X(26).
           05  QUOR-QUANTITY              PIC S9(9) COMP.
           05  QUOR-FILLER          PIC X(18).
