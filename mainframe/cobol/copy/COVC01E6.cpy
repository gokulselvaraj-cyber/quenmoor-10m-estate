      * ==================================================================
      * COPYBOOK : COVC01E6 - APAC CARGO COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVC01E6.
           05  COVC-REC-TYPE        PIC X(2).
           05  COVC-COVERAGE-NO           PIC X(12).
           05  COVC-CARGO-REF             PIC X(12).
           05  COVC-EXPIRY-DATE           PIC 9(8).
           05  COVC-EXPIRY-DATE-R REDEFINES COVC-EXPIRY-DATE.
               10  COVC-YYYY  PIC 9(4).
               10  COVC-MM    PIC 99.
               10  COVC-DD    PIC 99.
           05  COVC-EFFECTIVE-DATE        PIC 9(8).
           05  COVC-EFFECTIVE-DATE-R REDEFINES COVC-EFFECTIVE-DATE.
               10  COVC-YYYY  PIC 9(4).
               10  COVC-MM    PIC 99.
               10  COVC-DD    PIC 99.
           05  COVC-SURVEYOR-REF          PIC X(12).
           05  COVC-APPROVED-FLAG         PIC X.
           05  COVC-CREATED-BY            PIC X(12).
           05  COVC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVC-REMARKS               PIC X(120).
           05  COVC-PORT-OF-DISCHARGE     PIC X(5).
           05  COVC-FILLER          PIC X(22).
