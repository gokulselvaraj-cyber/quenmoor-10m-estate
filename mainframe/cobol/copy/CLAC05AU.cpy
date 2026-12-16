      * ==================================================================
      * COPYBOOK : CLAC05AU - EMEA1CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC05AU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(12).
           05  CLAC-COUNTRY-CODE          PIC X(2).
           05  CLAC-PERIL-CODE            PIC X(4).
           05  CLAC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAC-CREATED-TS            PIC X(26).
           05  CLAC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAC-APPROVED-FLAG         PIC X.
           05  CLAC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAC-SETTLEMENT-DATE       PIC 9(8).
           05  CLAC-SETTLEMENT-DATE-R REDEFINES CLAC-SETTLEMENT-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-VOYAGE-REF            PIC X(16).
           05  CLAC-FILLER          PIC X(22).
