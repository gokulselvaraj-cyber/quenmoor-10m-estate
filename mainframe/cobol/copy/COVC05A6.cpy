      * ==================================================================
      * COPYBOOK : COVC05A6 - EMEA1CARGO COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVC05A6.
           05  COVC-REC-TYPE        PIC X(2).
           05  COVC-COVERAGE-NO           PIC X(12).
           05  COVC-CARGO-REF             PIC X(16).
           05  COVC-VESSEL-NAME           PIC X(40).
           05  COVC-CURRENCY-CODE         PIC X(3).
           05  COVC-EXPIRY-DATE           PIC 9(8).
           05  COVC-EXPIRY-DATE-R REDEFINES COVC-EXPIRY-DATE.
               10  COVC-YYYY  PIC 9(4).
               10  COVC-MM    PIC 99.
               10  COVC-DD    PIC 99.
           05  COVC-SURVEYOR-REF          PIC X(12).
           05  COVC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVC-CARGO-CLASS           PIC X(4).
           05  COVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVC-PORT-OF-LOADING       PIC X(5).
           05  COVC-PRIORITY              PIC S9(9) COMP.
           05  COVC-QUANTITY              PIC S9(9) COMP.
           05  COVC-CREATED-TS            PIC X(26).
           05  COVC-FILLER          PIC X(22).
