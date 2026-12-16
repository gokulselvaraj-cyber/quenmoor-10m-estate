      * ==================================================================
      * COPYBOOK : LINT03F6 - GULF TRANSIT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINT03F6.
           05  LINT-REC-TYPE        PIC X(2).
           05  LINT-LINESLIP-NO           PIC X(12).
           05  LINT-TRANSIT-REF           PIC X(16).
           05  LINT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINT-CREATED-TS            PIC X(26).
           05  LINT-EFFECTIVE-DATE        PIC 9(8).
           05  LINT-EFFECTIVE-DATE-R REDEFINES LINT-EFFECTIVE-DATE.
               10  LINT-YYYY  PIC 9(4).
               10  LINT-MM    PIC 99.
               10  LINT-DD    PIC 99.
           05  LINT-PERIL-CODE            PIC X(4).
           05  LINT-QUANTITY              PIC S9(9) COMP.
           05  LINT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINT-VOYAGE-REF            PIC X(16).
           05  LINT-CARGO-CLASS           PIC X(4).
           05  LINT-FILLER          PIC X(34).
