      * ==================================================================
      * COPYBOOK : COVC05U6 - APAC1CARGO COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVC05U6.
           05  COVC-REC-TYPE        PIC X(2).
           05  COVC-COVERAGE-NO           PIC X(12).
           05  COVC-CARGO-REF             PIC X(10).
           05  COVC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVC-UPDATED-TS            PIC X(26).
           05  COVC-PORT-OF-LOADING       PIC X(5).
           05  COVC-PRIORITY              PIC S9(9) COMP.
           05  COVC-SURVEYOR-REF          PIC X(12).
           05  COVC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVC-PERIL-CODE            PIC X(4).
           05  COVC-VOYAGE-REF            PIC X(16).
           05  COVC-QUANTITY              PIC S9(9) COMP.
           05  COVC-VESSEL-NAME           PIC X(40).
           05  COVC-SETTLEMENT-DATE       PIC 9(8).
           05  COVC-SETTLEMENT-DATE-R REDEFINES COVC-SETTLEMENT-DATE.
               10  COVC-YYYY  PIC 9(4).
               10  COVC-MM    PIC 99.
               10  COVC-DD    PIC 99.
           05  COVC-FILLER          PIC X(22).
