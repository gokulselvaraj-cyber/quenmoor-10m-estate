      * ==================================================================
      * COPYBOOK : INVH088R - GULF1HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH088R.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(12).
           05  INVH-SETTLEMENT-DATE       PIC 9(8).
           05  INVH-SETTLEMENT-DATE-R REDEFINES INVH-SETTLEMENT-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVH-VOYAGE-REF            PIC X(16).
           05  INVH-CARGO-CLASS           PIC X(4).
           05  INVH-CREATED-TS            PIC X(26).
           05  INVH-EFFECTIVE-DATE        PIC 9(8).
           05  INVH-EFFECTIVE-DATE-R REDEFINES INVH-EFFECTIVE-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-SURVEYOR-REF          PIC X(12).
           05  INVH-PERIL-CODE            PIC X(4).
           05  INVH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVH-FILLER          PIC X(19).
