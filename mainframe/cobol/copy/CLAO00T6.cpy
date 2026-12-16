      * ==================================================================
      * COPYBOOK : CLAO00T6 - EMEA OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO00T6.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-SURVEYOR-REF          PIC X(12).
           05  CLAO-REMARKS               PIC X(120).
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAO-EXPIRY-DATE           PIC 9(8).
           05  CLAO-EXPIRY-DATE-R REDEFINES CLAO-EXPIRY-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-PERIL-CODE            PIC X(4).
           05  CLAO-SETTLEMENT-DATE       PIC 9(8).
           05  CLAO-SETTLEMENT-DATE-R REDEFINES CLAO-SETTLEMENT-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-CREATED-TS            PIC X(26).
           05  CLAO-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAO-FILLER          PIC X(34).
